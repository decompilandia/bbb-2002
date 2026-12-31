# Relatório de Análise e Reimplementação: BBB 2002 (Engine de Entidades/Modos)

> **Origem**: Código descompilado (x86, `__fastcall`, base `0x00400000`).
> **Convenção**: `param_1` = `this` (ponteiro para `GameContext` ou `EntityManager`). Offsets relativos a `param_1`.
> **Notação**: `(inferência)` marca deduções não explícitas no binário.

---

## 1. Visão Geral da Arquitetura

O código implementa uma **máquina de estados de "modos" de jogo** (Modo A/B) centrados no gerenciamento de **entidades visuais temporizadas** (sprites animados) e **seleção de alvos** com balanceamento de uso.

Principais subsistemas identificados:
- **Timing de alta resolução** (`FUN_0042b660` → `QueryPerformanceCounter`).
- **Sistema de Sprites** (`DrawSpriteRect`, tabelas de retângulos em `DAT_00449590`/`DAT_004495c0`).
- **Gerenciamento de Estado Global** (`DAT_004491c4`, `DAT_004491e0`, `DAT_004491e2`, `DAT_004491cc`/`cd`/`da`/`dc`).
- **Áudio** (`FUN_004035b0` → `PlaySoundEffect`).

---

## 2. Mapeamento de Estruturas (Offsets → Campos)

> Baseado em `param_1` (contexto principal). Tamanho estimado: **≥ 0x920 bytes**.

| Offset | Tipo | Nome Sugerido | Função Relacionada | Descrição |
| :--- | :--- | :--- | :--- | :--- |
| `+0x120` | `int64` | `spawnLastTime` | `SpawnOrAdvanceEntity` | Timestamp do último spawn/advance (QPC). |
| `+0x128` | `uint32` | `spawnInterval` | `SpawnOrAdvanceEntity` | Intervalo alvo em microssegundos (ex: 1.000.000 = 1s). |
| `+0x12C` | `int32` | `spawnLastTimeHi` | `SpawnOrAdvanceEntity` | Parte alta do timestamp (manual 64-bit). |
| `+0x130` | `int32[12]` | `targetUseCount[12]` | `PickLeastUsedTarget`, `SpawnOrAdvanceEntity` | Contador de quantas vezes cada alvo (0-11) foi usado. |
| `+0x160` | `int32` | `targetsRemaining` | `SpawnOrAdvanceEntity` | Quantos alvos restam para spawnar na onda atual. |
| `+0x164` | `int32` | `targetsToSpawn` | `SpawnOrAdvanceEntity` | Cópia/Decremento de `targetsRemaining`. |
| `+0x168` | `int32` | `currentTargetIndex` | `SpawnOrAdvanceEntity`, `Unknown_004117e0` | Índice do alvo atual (0-11). |
| `+0x16C` | `int32` | `pickedTarget` | `SpawnOrAdvanceEntity` | Alvo sorteado no frame atual. |
| `+0x170` | `int32` | `modeBActive` | `ResetAndInitModeB`, `SpawnOrAdvanceEntity` | Flag: Modo B ativo? |
| `+0x174` | `int32` | `spawnPhase` | `SpawnOrAdvanceEntity` | 0=Selecionando, 1=Spawnado (aguardando tempo). |
| `+0x178` | `int64` | `animLastTime` | `Unknown_004117e0` | Timestamp da última atualização de animação (Modo A?). |
| `+0x180` | `uint32` | `animInterval` | `Unknown_004117e0` | Intervalo de animação (baixa parte). |
| `+0x184` | `int32` | `animTargetFrame` | `Unknown_004117e0` | Frame alvo / tempo alvo para transição. |
| `+0x188` | `int32` | `animLoopCount` / `targetCount` | `Unknown_004117e0`, `Unknown_00411a40` | Contador de loops de desenho OU número de alvos ativos (2 ou 3). |
| `+0x18C` | `int32` | `animTargetPtr` | `Unknown_004117e0` | Ponteiro/Índice para tabela de transição (`+0x19C`). |
| `+0x198` | `int32` | `totalWeightTime` | `Unknown_00411a40` | Tempo total calculado para distribuição. |
| `+0x19C` | `uint16` | `weightA` | `Unknown_00411a40` | Peso do alvo A (para cálculo de intervalo). |
| `+0x19E` | `uint16` | `weightB` | `Unknown_00411a40` | Peso do alvo B. |
| `+0x1A0` | `uint16` | `weightC` | `Unknown_00411a40` | Peso do alvo C (se 3 alvos). |
| `+0x1A8` | `int32` | `intervalA` | `Unknown_00411a40` | Intervalo calculado para A (microssegundos). |
| `+0x1AC` | `int32` | `intervalB` | `Unknown_00411a40` | Intervalo calculado para B. |
| `+0x1B0` | `int32` | `intervalC` | `Unknown_00411a40` | Intervalo calculado para C. |
| `+0x8C8` | `int32` | `animFrameCounter` | `Unknown_004117e0` | Contador de frames desenhados na animação atual. |
| `+0x8D0` | `uint32[0x4B]` | `modeBExtraState[75]` | `ResetAndInitModeB`, `Unknown_004117a0` | Buffer zerado ao iniciar modos (75 * 4 = 300 bytes). |

---

## 3. Análise Detalhada das Funções

### 3.1 `ResetAndInitModeB` (`0x00411270`)
**Propósito**: Inicialização completa do **Modo B** (provavelmente "Paredão" ou "Prova do Líder").
```cpp
void ResetAndInitModeB(Context* ctx) {
    ClearStateBlocks(ctx);           // Zera contadores, timers, flags.
    SpawnOrAdvanceEntity(ctx);       // Tenta spawnar primeira entidade imediatamente.
    if (g_GameFlags & MODE_B_ENABLED) { // DAT_004491c4
        InitModeBSpecifics(ctx);     // FUN_00415480
        InitSharedSystems(ctx);      // FUN_004169d0
        memset(ctx->modeBExtraState, 0, sizeof(ctx->modeBExtraState)); // 0x4B dwords
    }
}
```
**Lógica**: `ClearStateBlocks` prepara o estado limpo. `SpawnOrAdvanceEntity` é chamado uma vez para popular o primeiro alvo se o tempo permitir (geralmente `spawnInterval` inicia alto/zero forçando spawn imediato).

---

### 3.2 `SpawnOrAdvanceEntity` (`0x004112B0`) — **Núcleo do Gameplay**
**Fluxo Principal**: Controla o ciclo de vida de "entidades" (brothers? câmeras? votos?) na tela.

#### Variáveis Globais Críticas
- `DAT_004491E0` (`g_CurrentTargetID`): Alvo ativo global (short).
- `DAT_004491CD` (`g_TargetAvailability[12]`): Byte array, 1=disponível, 0=indisponível.
- `DAT_004491DA` / `DAT_004491DC`: IDs de alvos "protegidos" ou "imunes" (não sorteáveis).

#### Lógica de Timing (QPC)
```cpp
// Verifica se passou tempo suficiente desde último spawn
int64 now = QueryPerformanceCounter(g_Freq);
int64 elapsed = now - ctx->spawnLastTime;
if (elapsed >= ctx->spawnInterval) { ... }
```
*Intervalo padrão*: `1.000.000` (1s) ou `10.000.000` (10s) dependendo da fase.

#### Fases (State Machine `spawnPhase`)

| Fase | `spawnPhase` | `targetsToSpawn` | Ação |
| :--- | :--- | :--- | :--- |
| **Inicial** | 0 | > 0 | **Seleção Aleatória Ponderada** (`PickLeastUsedTarget`). Desenha "Card" do alvo sorteado + UI fixa. Toca som `0x17`. |
| **Final (Último)** | 0 | == 1 | **Lógica Especial**: Simula incremento temporário de todos os contadores para achar o **único menos usado** (desempate). Desenha sequência elaborada (5 `DrawSpriteRect`). Toca som `0x23`. |
| **Vazio** | 0 | == 0 | **Scan Circular**: Procura próximo alvo disponível em `g_TargetAvailability` pulando imunes. Atualiza `currentTargetIndex`. Prepara próximo spawn (`spawnPhase=1`, `spawnInterval=10s`). Toca som `0x17`. |
| **Aguardando** | 1 | - | **Desenha Alvo Ativo**: Apenas desenha o sprite do `pickedTarget` + UI fixa. Zera `spawnPhase`, reseta timer para 1s. |

#### Desenho (`DrawSpriteRect`)
- **Origem dos Retângulos**: Tabela base `DAT_00449590 + 0x220c` (índice * 0x3F = 63 bytes/entrada → 15 dwords + 2 words + 1 byte = 67 bytes? Provavelmente struct `SpriteRect { int x,y,w,h; ... }`).
- **UI Fixa**: Retângulos hardcoded em `DAT_004495C0` (offsets `0xF8, 0xFA, 0x100, 0x102, 0x118, 0x11A, 0x11C, 0x11E, 0x1A0, 0x1A2`...).

---

### 3.3 `PickLeastUsedTarget` (`0x004116B0`)
**Algoritmo**: **Menor Contador de Uso** com desempate complexo no último alvo.

```cpp
uint PickLeastUsedTarget(Context* ctx) {
    // 1. Pega lista de candidatos válidos (FUN_00420100 filtra g_TargetAvailability?)
    int candidateCount = GetValidCandidates(ctx->currentTargetIndex, g_TargetBuffer); 

    // 2. CASO ESPECIAL: Último alvo restante (targetsToSpawn == 1)
    if (ctx->targetsToSpawn == 1 && candidateCount > 0) {
        for each candidate in g_TargetBuffer {
            // Simula: incrementa contador desse candidato
            ctx->targetUseCount[candidate]++; 
            
            // Encontra o MAIOR contador atual (maxUse)
            int maxUse = Max(ctx->targetUseCount[0..11]);
            
            // Conta quantos têm esse maxUse (countMax)
            int countMax = Count(ctx->targetUseCount[0..11] == maxUse);
            
            // Reverte simulação
            ctx->targetUseCount[candidate]--;

            // Se EXATAMENTE UM tem o maior uso, esse candidato é o "menos usado" relativo?
            // LÓGICA INVERTIDA: Se countMax == 1, retorna ESTE candidato.
            // (inferência): Tenta forçar o alvo que NÃO está no topo? 
            // Na verdade: Se ao adicionar 1 a 'candidate', apenas UM alvo fica no topo,
            // significa que 'candidate' ERA o único no topo-1. Logo, ele é o "menos usado" entre os empatados no topo-1.
            if (countMax == 1) return candidate;
        }
    }

    // 3. Fallback: Retorna o primeiro do buffer (menor índice disponível).
    return g_TargetBuffer[0];
}
```
**Nota**: A lógica do `countMax == 1` é heurística de desempate para o último sorteio.

---

### 3.4 `Unknown_004117A0` / `Unknown_004117E0` — **Modo A (Animação/Transição)**
**Propósito**: Gerencia uma **animação de transição** (ex: entrada/saída de brother, vinheta).

#### `Unknown_004117A0` (Init)
Igual a `ResetAndInitModeB` mas chama `Unknown_004117E0` (Update) e `FUN_00415DA0` (Init Mode A).

#### `Unknown_004117E0` (Update/Render)
**Estado**: Controlado por `DAT_004491E2` (`g_AnimState`). Se 0 → Rodando.

**Loop de Desenho Duplo**:
```cpp
// Desenha 'animLoopCount' frames da Sequência 1 (offsets 0x134, 0x136, 0x138, 0x13A, step 0x148)
for i in 0..animLoopCount: DrawSpriteRect(ctx, seq1_x, seq1_y + i*step, seq1_w, seq1_h);

// Desenha 'animLoopCount' frames da Sequência 2 (offsets 0x13C, 0x142, 0x144, 0x146, step 0x148)
for i in 0..animLoopCount: DrawSpriteRect(ctx, seq2_x, seq2_y + i*step, seq2_w, seq2_h);
```
*Inferência*: Desenha duas fileiras/colunas de sprites (ex: barra de progresso dupla, ou dois personagens).

**Transição (`animFrameCounter > 0x30`)**:
1.  Pega próximo estado em `ctx->transitionTable[ctx->animTargetPtr]` (offset `+0x19C`).
2.  Marca alvo como indisponível: `g_TargetAvailability[newState] = 0`.
3.  Desenha **4 sprites fixos de finalização** (offsets `0xF8..0x116`).
4.  Carrega sprite especial (`0x5A9` na tabela de sprites).
5.  Toca som `0x23` (Fim de fase).
6.  Seta `g_AnimState = newState` (sai do loop).

---

### 3.5 `Unknown_00411A40` — **Calculadora de Intervalos Pesados**
**Propósito**: Distribui um **tempo total aleatório** entre 2 ou 3 alvos proporcionalmente a **pesos** (`weightA`, `weightB`, `weightC`), garantindo que o **maior intervalo receba um bônus aleatório (1-2ms)**.

```cpp
void CalcIntervals(Context* ctx) {
    int totalTime = RandomRange(g_Rng, min, max); // 2s-4s (2 alvos) ou 5s-10s (3 alvos)
    ctx->totalWeightTime = totalTime;

    int wA = DecodeWeight(ctx->weightA); // FUN_00417190 (provavelmente fixed-point ou lookup)
    int wB = DecodeWeight(ctx->weightB);
    int wC = (ctx->targetCount == 3) ? DecodeWeight(ctx->weightC) : 0;

    int sumW = wA + wB + wC;
    int unit = totalTime / sumW; // Divisão inteira

    ctx->intervalA = unit * wA;
    ctx->intervalB = unit * wB;
    if (3 targets) ctx->intervalC = unit * wC;

    // Ajuste: O MAIOR intervalo ganha +Random(1000, 2000) microssegundos
    if (targetCount == 2) {
        if (intervalA == intervalB) intervalA += bonus;
        else if (intervalA > intervalB) intervalA += bonus;
        else intervalB += bonus;
    } else { // 3 targets
        // Encontra o maior estrito (A > B e A > C) -> A += bonus
        // Senão se B > C -> B += bonus
        // Senão -> C += bonus
    }
}
```
**Uso**: Provavelmente define `spawnInterval` ou `animInterval` para os alvos sorteados no Modo B.

---

## 4. Variáveis Globais (Data Segment `0x00449000+`)

| Endereço | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `004491C4` | `int` | `g_ModeBEnabled` | Master switch Modo B. |
| `004491CC` | `byte[12]` | `g_TargetAvailability` | `DAT_004491CD` é índice 1. 1=Livre, 0=Usado/Bloqueado. |
| `004491DA` | `ushort` | `g_ImmuneTarget1` | ID imune ao sorteio (Modo B). |
| `004491DC` | `ushort` | `g_ImmuneTarget2` | ID imune secundário. |
| `004491E0` | `ushort` | `g_CurrentTargetID` | Alvo atualmente na tela/ativo. |
| `004491E2` | `ushort` | `g_AnimState` | 0=Rodando Anim, !=0=Parado/Próximo Estado. |
| `0044958C` | `ptr` | `g_GameConfigPtr` | Ponteiro para config (usado em `PickLeastUsedTarget`). |
| `00449590` | `ptr` | `g_SpriteTablePtr` | Base da tabela de sprites (offset `+0x220c` = dados). |
| `004495AC` | `ptr` | `g_RngState` | Estado do RNG (`FUN_00437960`). |
| `004495B0` | `ptr` | `g_SoundSystem` | Player de som (`FUN_004035b0`). |
| `004495C0` | `ptr` | `g_UISpriteTable` | Tabela de retângulos UI fixos (hardcoded offsets). |
| `0044BDC4` | `ushort[12]` | `g_TargetCandidateBuffer` | Buffer temporário para candidatos válidos. |

---

## 5. Plano de Reimplementação (`src/`)

### 5.1 Estrutura de Arquivos
```text
src/
├── core/
│   ├── types.h           // Structs Context, SpriteRect, Timing
│   ├── globals.h         // Declarations for g_* variables
│   └── timing.cpp        // QueryPerformanceCounter wrapper
├── gameplay/
│   ├── mode_manager.h/cpp    // ResetAndInitModeB, Unknown_004117A0
│   ├── entity_spawner.h/cpp  // SpawnOrAdvanceEntity, PickLeastUsedTarget
│   ├── animation.h/cpp       // Unknown_004117E0
│   └── interval_calc.h/cpp   // Unknown_00411A40
├── render/
│   ├── sprite_renderer.h/cpp // DrawSpriteRect, SpriteTable loading
│   └── ui_renderer.h/cpp     // Hardcoded UI rects from DAT_004495C0
├── audio/
│   └── sound_player.h/cpp    // FUN_004035b0 wrapper
└── utils/
    ├── rng.h/cpp             // FUN_00437960, FUN_00417190
    └── bit_utils.h
```

### 5.2 `core/types.h` (Definições Principais)
```cpp
#pragma once
#include <cstdint>

struct SpriteRect { int16_t x, y, w, h; /* + padding/extra */ };

struct GameContext {
    // Timing Spawn (Modo B)
    int64_t spawnLastTime;      // +0x120
    uint32_t spawnInterval;     // +0x128
    int32_t spawnLastTimeHi;    // +0x12C

    // Target Management
    int32_t targetUseCount[12]; // +0x130
    int32_t targetsRemaining;   // +0x160
    int32_t targetsToSpawn;     // +0x164
    int32_t currentTargetIndex; // +0x168
    int32_t pickedTarget;       // +0x16C

    // Mode Flags
    int32_t modeBActive;        // +0x170
    int32_t spawnPhase;         // +0x174 (0=Pick, 1=Display)

    // Animation Timing (Modo A)
    int64_t animLastTime;       // +0x178
    uint32_t animInterval;      // +0x180
    int32_t animTargetFrame;    // +0x184
    int32_t animLoopCount;      // +0x188 (também targetCount)
    int32_t animTargetPtr;      // +0x18C

    // Interval Calculation (Unknown_00411A40)
    int32_t totalWeightTime;    // +0x198
    uint16_t weightA, weightB, weightC; // +0x19C, +0x19E, +0x1A0
    int32_t intervalA, intervalB, intervalC; // +0x1A8, +0x1AC, +0x1B0

    // Animation Runtime
    int32_t animFrameCounter;   // +0x8C8

    // Mode B Extra State
    uint32_t modeBExtraState[75]; // +0x8D0
};

// Globals (extern in globals.cpp)
extern int g_ModeBEnabled;              // 0x004491C4
extern uint8_t g_TargetAvailability[12]; // 0x004491CC
extern uint16_t g_ImmuneTarget1, g_ImmuneTarget2; // 0x004491DA, 0x004491DC
extern uint16_t g_CurrentTargetID;      // 0x004491E0
extern uint16_t g_AnimState;            // 0x004491E2
extern void* g_SpriteTablePtr;          // 0x00449590
extern void* g_UISpriteTable;           // 0x004495C0
extern void* g_RngState;                // 0x004495AC
extern void* g_SoundSystem;             // 0x004495B0
extern uint16_t g_TargetCandidateBuffer[12]; // 0x0044BDC4
```

### 5.3 `gameplay/entity_spawner.cpp` (Lógica Principal)
```cpp
#include "core/types.h"
#include "render/sprite_renderer.h"
#include "audio/sound_player.h"
#include "utils/rng.h"

// Forward decls
int GetValidCandidates(int startIndex, uint16_t* outBuffer); // FUN_00420100
int DecodeWeight(uint16_t encoded); // FUN_00417190

void ClearStateBlocks(GameContext* ctx) {
    memset(ctx->targetUseCount, 0, sizeof(ctx->targetUseCount));
    ctx->targetsRemaining = 12; // (inferência) Default
    ctx->targetsToSpawn = 12;
    ctx->currentTargetIndex = 0;
    ctx->spawnPhase = 0;
    ctx->spawnInterval = 1000000; // 1s inicial
    GetTime(&ctx->spawnLastTime);
    // ... zera outros contadores ...
}

uint16_t PickLeastUsedTarget(GameContext* ctx) {
    int count = GetValidCandidates(ctx->currentTargetIndex, g_TargetCandidateBuffer);
    
    // Special Case: Last Target Standing
    if (ctx->targetsToSpawn == 1 && count > 0) {
        for (int i = 0; i < count; ++i) {
            uint16_t cand = g_TargetCandidateBuffer[i];
            ctx->targetUseCount[cand]++; // Simulate
            
            int maxUse = -1;
            for(int k=0; k<12; ++k) if (ctx->targetUseCount[k] > maxUse) maxUse = ctx->targetUseCount[k];
            
            int numMax = 0;
            for(int k=0; k<12; ++k) if (ctx->targetUseCount[k] == maxUse) numMax++;
            
            ctx->targetUseCount[cand]--; // Revert
            
            if (numMax == 1) return cand; // Tie-break logic
        }
    }
    return g_TargetCandidateBuffer[0]; // Fallback
}

void SpawnOrAdvanceEntity(GameContext* ctx) {
    if (!ctx->modeBActive || g_AnimState != 0) return; // DAT_004491E0 check in original is g_AnimState? No, DAT_004491E0 is CurrentTarget. Check: "DAT_004491E0 == 0". Wait.
    // Original: if (*(int*)(param_1+0x170) != 0 && DAT_004491E0 == 0)
    // DAT_004491E0 is g_CurrentTargetID (ushort). Check == 0 means "No target currently displayed"?
    
    if (!ctx->modeBActive || g_CurrentTargetID != 0) return; 

    int64_t now; GetTime(&now);
    int64_t elapsed = now - ctx->spawnLastTime;
    // Manual 64-bit compare (original does high/low parts)
    if (elapsed < ctx->spawnInterval) return; 

    // --- PHASE 0: PICKING ---
    if (ctx->spawnPhase == 0) {
        if (ctx->targetsToSpawn > 0) {
            // ... Drawing logic for picked target ...
            // 1. Draw Candidate Sprite (from g_SpriteTablePtr + (picked+5)*0x3F)
            // 2. Draw Fixed UI Sprites (g_UISpriteTable offsets 0x118, 0x11A, 0x11C, 0x11E)
            
            if (ctx->targetsToSpawn == 1) {
                // ELABORATE FINAL DRAW SEQUENCE (5 DrawSpriteRect calls)
                // See original: local_40 copy, then 4 fixed UI draws.
                PlaySound(g_SoundSystem, 0x23, 100); // FUN_004035b0
            } else {
                PlaySound(g_SoundSystem, 0x17, 100);
            }

            ctx->pickedTarget = PickLeastUsedTarget(ctx);
            ctx->targetUseCount[ctx->pickedTarget]++;
            ctx->targetsToSpawn--;
            ctx->spawnPhase = 1; // Next frame: Display
            ctx->spawnInterval = 10000000; // 10s display time
            GetTime(&ctx->spawnLastTime);
            return;
        }
        
        // targetsToSpawn == 0: FIND NEXT AVAILABLE (Circular Scan)
        do {
            ctx->currentTargetIndex = (ctx->currentTargetIndex + 1) % 12;
        } while (!g_TargetAvailability[ctx->currentTargetIndex] || 
                 ctx->currentTargetIndex == g_ImmuneTarget1 || 
                 ctx->currentTargetIndex == g_ImmuneTarget2);
        
        ctx->spawnPhase = 1;
        ctx->spawnInterval = 10000000; // 10s
        ctx->pickedTarget = ctx->currentTargetIndex; // Next one to show?
        ctx->targetUseCount[ctx->pickedTarget]++;
        GetTime(&ctx->spawnLastTime);
        PlaySound(g_SoundSystem, 0x17, 100);
        // Draw logic for this new target...
        return;
    }

    // --- PHASE 1: DISPLAYING / WAITING ---
    if (ctx->spawnPhase == 1) {
        // Draw Active Target (pickedTarget)
        // Draw Fixed UI (0x118...)
        ctx->spawnPhase = 0;
        ctx->spawnInterval = 1000000; // 1s until next pick
        GetTime(&ctx->spawnLastTime);
    }
}
```

### 5.4 `gameplay/animation.cpp` (Modo A)
```cpp
void Unknown_004117E0(GameContext* ctx) {
    if (g_AnimState != 0) return; // Not running

    int64_t now; GetTime(&now);
    int64_t elapsed = now - ctx->animLastTime;
    if (elapsed < ctx->animInterval) return; // Uses low/high parts like spawn

    GetTime(&ctx->animLastTime);
    ctx->animFrameCounter++;

    // Double Loop Drawing
    SpriteRect* uiTable = (SpriteRect*)g_UISpriteTable;
    // Seq 1: Base +0x134, Step +0x148 (y offset)
    // Seq 2: Base +0x13C, Step +0x148
    // Note: Original reads shorts from table. Assume SpriteRect array.
    
    for (int i=0; i < ctx->animLoopCount; i++) {
        DrawSpriteRect(ctx, &uiTable[SEQ1_IDX + i]); // Infer index mapping
        DrawSpriteRect(ctx, &uiTable[SEQ2_IDX + i]);
    }

    // Transition Check
    if (ctx->animFrameCounter > 0x30) { // 48 frames
        uint16_t nextState = ctx->transitionTable[ctx->animTargetPtr]; // +0x19C
        g_AnimState = nextState;
        g_TargetAvailability[nextState] = 0; // Disable target
        
        // Draw 4 Final Sprites (Fixed UI indices)
        DrawSpriteRect(ctx, &uiTable[END_SEQ_0]);
        DrawSpriteRect(ctx, &uiTable[END_SEQ_1]);
        DrawSpriteRect(ctx, &uiTable[END_SEQ_2]);
        DrawSpriteRect(ctx, &uiTable[END_SEQ_3]);
        
        // Draw Special Sprite (Offset 0x5A9 in Sprite Table)
        DrawSpriteFromMainTable(ctx, 0x5A9); 
        
        PlaySound(g_SoundSystem, 0x23, 100);
    }
}
```

### 5.5 `gameplay/interval_calc.cpp`
```cpp
void CalcWeightedIntervals(GameContext* ctx) {
    if (ctx->animLoopCount == 2) { // targetCount == 2
        ctx->totalWeightTime = RandomRange(g_RngState, 2000000, 4000000);
        int wA = DecodeWeight(ctx->weightA);
        int wB = DecodeWeight(ctx->weightB);
        int unit = ctx->totalWeightTime / (wA + wB);
        ctx->intervalA = unit * wA;
        ctx->intervalB = unit * wB;
        if (ctx->intervalA == ctx->intervalB) ctx->intervalA += RandomRange(g_RngState, 1000, 2000);
        else if (ctx->intervalA > ctx->intervalB) ctx->intervalA += RandomRange(g_RngState, 1000, 2000);
        else ctx->intervalB += RandomRange(g_RngState, 1000, 2000);
    } else { // 3 Targets
        ctx->totalWeightTime = RandomRange(g_RngState, 5000000, 10000000);
        int wA = DecodeWeight(ctx->weightA);
        int wB = DecodeWeight(ctx->weightB);
        int wC = DecodeWeight(ctx->weightC);
        int unit = ctx->totalWeightTime / (wA + wB + wC);
        ctx->intervalA = unit * wA;
        ctx->intervalB = unit * wB;
        ctx->intervalC = unit * wC;
        
        // Bonus to largest
        if (ctx->intervalA > ctx->intervalB && ctx->intervalA > ctx->intervalC) 
            ctx->intervalA += RandomRange(g_RngState, 1000, 2000);
        else if (ctx->intervalB > ctx->intervalC) 
            ctx->intervalB += RandomRange(g_RngState, 1000, 2000);
        else 
            ctx->intervalC += RandomRange(g_RngState, 1000, 2000);
    }
}
```

---

## 6. Pontos de Atenção / TODOs para Reimplementação

1.  **`FUN_00420100` (GetValidCandidates)**: Essencial para `PickLeastUsedTarget`. Precisa de RE para saber como filtra `g_TargetAvailability` usando `g_GameConfigPtr` (`DAT_0044958C`).
2.  **`FUN_00417190` (DecodeWeight)**: Usado em `Unknown_00411A40`. Provavelmente converte `uint16` (fixed point 8.8?) para `int` peso.
3.  **Tabelas de Sprites (`DAT_00449590`, `DAT_004495C0`)**: Formato exato do struct (63 bytes vs 64/68). Offsets hardcoded (`0xF8`, `0x118`, `0x5A9`, `0x56A`) precisam ser mapeados para índices de array ou structs nomeadas.
4.  **`ClearStateBlocks`**: Não fornecido, mas zera `targetUseCount`, `targetsRemaining`, timers, `modeBExtraState`.
5.  **Concorrência Modo A vs B**: `g_AnimState` (`DAT_004491E2`) trava Modo B (`SpawnOrAdvanceEntity` checa `DAT_004491E0 == 0` - *Correção: O código checa `DAT_004491E0 == 0` no início de SpawnOrAdvanceEntity. `DAT_004491E0` é `g_CurrentTargetID`. Se Modo A seta `g_AnimState` (0x4491E2), Modo B checa `g_CurrentTargetID` (0x4491E0). São variáveis diferentes. Modo A zera `g_TargetAvailability` ao finalizar.*)
6.  **Endianness/Align**: Struct `GameContext` deve ser `pack(1)` ou `pack(4)` para bater offsets exatos (0x120, 0x130, 0x160, 0x170, 0x178, 0x8C8, 0x8D0).
7.  **`DrawSpriteRect`**: Assinatura original: `DrawSpriteRect(param_1, x, y, w, h)`. `param_1` provavelmente passa para renderer (device context/surface).

---

## 7. Resumo da Lógica de Jogo (High Level)

1.  **Início (Modo B)**: `ResetAndInitModeB` → Zera tudo → Spawn imediato do primeiro "Brother/Entidade".
2.  **Loop Principal (Modo B)**:
    *   A cada **1s**: Sorteia próximo alvo (`PickLeastUsedTarget` = menos votado/usado).
    *   **Último alvo**: Lógica especial de desempate para garantir variedade.
    *   Exibe alvo por **10s** (desenha sprite + UI).
    *   Se acabaram alvos (`targetsToSpawn == 0`): Entra em "Patrulha" circular procurando alvos livres (pulando imunes), exibindo cada um por 10s.
3.  **Modo A (Paralelo/Sequencial)**: Animação de transição (48 frames). Desenha duas sequências paralelas. Ao finalizar, toca som "Fim", marca alvo como usado globalmente (`g_TargetAvailability[state]=0`), seta `g_AnimState` para próximo estado.
4.  **Balanceamento**: `Unknown_00411A40` calcula tempos de exibição variáveis (2-10s) baseados em pesos, dando vantagem aleatória ao maior tempo.

--- 

*Fim do Relatório.*