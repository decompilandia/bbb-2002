# Relatório de Análise e Reimplementação: Código Descompilado BBB 2002

## 1. Visão Geral
O código apresentado implementa a lógica de **sistema de menus animados**, **escalonamento de valores de combate** e **máquinas de estado para ataques corpo-a-corpo (State 13) e ataque à distância/especial (State 14)**. A arquitetura sugere um motor de jogo orientado a entidades (`this` pointer) com dados globais centralizados (`DAT_...`).

---

## 2. Estruturas de Dados Inferidas

### 2.1 Entidade (`Entity` / `Character`)
Tamanho estimado: **> 0x258 bytes**. Campos identificados:

| Offset | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x0` | `void**` | `vtable` | Ponteiro para tabela virtual (método `+0x50` = `SetAnimation`). |
| `+0xE` | `uint16` | `currentState` | ID do estado atual (13, 14). |
| `+0x10` | `uint16` | `entityIndex` | Índice desta entidade no array global. |
| `+0x12` | `uint8` | `flags` | Bit 0: `isFinished`/`shouldRemove`. |
| `+0x8A` | `int32` | `stateTimer` | Contador regressivo de frames/ticks do estado. |
| `+0x8B` | `int32` | `statePhase` | Sub-fase do estado (0, 1, 2...). |
| `+0x8C` | `int32` | `phaseCounter` | Contador auxiliar de fase. |
| `+0x8D` | `int32` | `combatValuePrimary` | Valor de dano/força principal (escalado). |
| `+0x91` | `int32` | `combatValueSecondary` | Valor secundário (State 14). |
| `+0x93` | `int32` | `combatValueTertiary` | Valor terciário (escalado vs global). |
| `+0x94` | `int32` | `stateDuration` | Duração total do estado (config global). |
| `+0x95` | `uint16` | `targetIndex` | Índice da entidade alvo. |
| `+0x128` | `int32[?]` | `menuAnimValues` | Array de valores de animação de menu (índice * 4). |
| `+0x15C` | `int32[?]` | `menuAccumulators` | Acumuladores disparados em thresholds (800k, 200k). |
| `+0x1FC` | `int32[5]` | `menuValues[5]` | Valores persistentes do menu (0 a 1.000.000). |
| `+0x228` | `int32` | `syncStartValue` | Valor inicial sincronizado com alvo. |
| `+0x230` | `int32` | `syncAccumulator` | Acumulador de delta de animação (compartilhado com alvo). |
| `+0x234` | `int32` | `syncAnimSpeed` | Velocidade atual da animação de menu. |
| `+0x238` | `int32[5]` | `syncMenuDeltas[5]` | Deltas para `Menu_GetValue` (offsets 0x238-0x248). |
| `+0x24C` | `int32` | `syncTertiaryValue` | Valor terciário sincronizado. |
| `+0x250` | `int32` | `syncDuration` | Duração sincronizada com alvo. |
| `+0x254` | `uint16` | `activeMenuIndex` | Índice do menu ativo (0-3?). |

### 2.2 Globais (`GameGlobals`)
| Símbolo | Offset/Descrição | Uso |
| :--- | :--- | :--- |
| `DAT_0044958c` | `+0x40` → `Entity** entityArray` | Array global de ponteiros para entidades. |
| `DAT_004495c0` | `GlobalConfig*` | Configurações de balanceamento (durações, IDs de animação, stats base). |
| `DAT_004495cc` | `AnimData*` | Banco de dados de animações. |
| `DAT_004495ac` | `CombatTable*` | Tabela de cálculo de combate (usada por `FUN_00437960`). |
| `DAT_004495bc` | `void*` | Contexto para `FUN_004011c0` (som/evento?). |
| `DAT_004495bc` | `void*` | Contexto para `FUN_0041fdd0` (partículas/UI?). |

**Offsets conhecidos em `GlobalConfig` (`DAT_004495c0`):**
*   `+0xC80`: `meleeStateDuration` (State 13)
*   `+0xC84`: `attackStateDuration` (State 14)
*   `+0x7EC`: `meleeAnimIdStart` (short)
*   `+0x7EE`: `meleeAnimIdEnd` (short)
*   `+0x7F0`: `attackAnimId1Start` (short)
*   `+0x7F2`: `attackAnimId1End` (short)
*   `+0x7F4`: `attackAnimId2Start` (short)
*   `+0x7F6`: `attackAnimId2End` (short)
*   `+0x7F8`: `attackAnimId3Start` (short)
*   `+0x7FA`: `attackAnimId3End` (short)
*   `+0xAF0`: `meleeTertiaryBase` (short)
*   `+0xAF2`: `meleeTertiaryTargetBase` (short)
*   `+0xAF4`: `attackTertiaryBase` (short)
*   `+0xAF6`: `attackTertiaryTargetBase` (short)
*   `+0x3000` (`0xBB8`): `meleeStatIncrement` (atk/def?)
*   `+0xBBC` (`0xBBC`): `attackStatIncrement`

---

## 3. Análise das Funções

### 3.1 Sistema de Menu (`Menu_GetValue0-4`, `Menu_Animate`, `Menu_Finalize`)

#### `Menu_GetValueN` (N=0..4)
*   **Lógica**: `menuValues[N] += param_1; clamp(0, 1000000);`
*   **Propósito**: Acumular "pontuação" ou "carga" de 5 barras de menu independentes. Clamping hardcoded em 1.000.000.
*   **Reimplementação**: Array `menuValues[5]` + método `AddMenuValue(index, delta)`.

#### `Menu_Animate(this, delta, menuIndex, minClamp, maxClamp)`
*   **Lógica**:
    1.  Atualiza `menuAnimValues[menuIndex] += delta`.
    2.  Clampa entre `minClamp` e `maxClamp`. **Bug/Quirk**: Se fora dos limites, seta para `minClamp` e depois `minClamp = maxClamp` (efeito: trava no `maxClamp`?).
    3.  Sincroniza valor no `entityArray[activeMenuIndex]->menuAnimValues[menuIndex]`.
    4.  **Thresholds Críticos**:
        *   Cruzar **800.000** (subindo): Zera `menuAccumulators` (offset 0x15C e 500), chama `FUN_004011c0` (evento "Max Charge"?).
        *   Cruzar **800.000** (descendo): Incrementa `menuAccumulators[menuIndex]` com `globalConfig.meleeStatIncrement` (ou similar), zera flags, chama `FUN_0041fdd0` (feedback visual/sonoro), retorna delta.
        *   Cruzar **200.000** (descendo): Incrementa `menuAccumulators[menuIndex]`.
*   **Retorno**: Delta real aplicado (`newVal - oldVal`).

#### `Menu_Finalize(this, param_1)`
*   **Lógica**: Finaliza a animação do menu ativo (`activeMenuIndex`).
*   **Modo `param_1 == 0` (Normal)**:
    *   Se valor `< 200k`: Anima para `0` (velocidade `syncAnimSpeed`).
    *   Se valor `< 800k`: Anima para `200k`.
    *   Se valor `>= 800k`: Anima para `800k` (target `1M`).
*   **Modo `param_1 != 0` (Cancel/Reset)**: Anima para `0` com target `1M` (rápido?).
*   **Pós-Animação**:
    1.  Acumula delta retornado em `syncAccumulator` (compartilhado com `targetEntity`).
    2.  **Propaga Valores**: Chama `Menu_GetValue0-4` para `this` e `targetEntity` usando `syncMenuDeltas[0-4]`.
    *   *Isso transfere o resultado do "minigame de menu" para stats permanentes de ambos os combatentes.*

---

### 3.2 Escalonamento de Combate

#### `ScaleCombatValueClamped(int* value, int divisor)`
*   **Fórmula**: `*value = (*value * 1_000_000) / divisor;`
*   **Clamping Exótico (Inferência)**:
    ```c
    // Lógica descompilada literal:
    if (result < 0) { if (result > -1000) result = -1000; }
    else { if (result < 1000) result = 1000; }
    ```
    *   **Efeito**: Força magnitude mínima de **1000**. Valores entre -1000 e 1000 viram -1000 ou 1000. Valores fora mantêm sinal e magnitude.
    *   *Atenção*: Comportamento atípico para clamping padrão. Verificar se `divisor` garante resultados altos.

---

### 3.3 Estado 13: Ataque Corpo-a-Corpo (Melee)

#### `InitMeleeAttackState13(entity)`
1.  Seta `currentState = 13`.
2.  Carrega duração `globalConfig.meleeStateDuration` → `stateDuration` / `stateTimer`.
3.  Seleciona animação aleatória/variada via `FUN_004215e0` / `FUN_004214c0` (range `0x7EC-0x7EE`).
4.  Calcula `combatValuePrimary` (`offset 0x8D`):
    *   Base: `FUN_00437960(combatTable, atkStat, defStat)`.
    *   Escala: `ScaleCombatValueClamped(&val, max(entity.atk, target.def))`.
    *   Normaliza: `val /= stateDuration`.
5.  Incrementa stats globais: `entity.atk += globalConfig.meleeStatIncrement`; `target.def += ...`.
6.  Inicializa Menu: `syncAccumulator=0`, `syncAnimSpeed=combatValuePrimary`, `syncMenuDeltas=0`.
7.  Calcula `combatValueTertiary` (`offset 0x93`) vs `globalEntity[3]` (Player 1?): `ScaleCombatValueClamped(&val, globalEntity[3].stat_0x14)`.
8.  Inicia animação (`vtable->SetAnimation(0, 4)`).
9.  Chama `FUN_004210a0` (setup de IA/Targeting?).
10. Limpa flag `0x1` em `flags` (both entities).

#### `UpdateMeleeAttackState13(entity)` → `bool continueState`
1.  `Menu_Finalize(entity, 0)`.
2.  Decrementa `stateTimer` (sync com target).
3.  **Fim**: Se `timer < 1` → Seta flag `finished`, retorna `false`.
4.  **Fase 0** (`phase == 0`):
    *   Espera `phaseCounter > 5`.
    *   Prepara *target* para próxima fase: seta `target.phaseCounter`, copia `animId`, zera `target.phase`.
    *   Chama `SetAnimation(0, 4)` no target.
5.  **Fase 1** (`phase == 1`):
    *   Espera `target.phaseCounter > 5`.
    *   Seta `entity.phaseCounter = -5 - timer/2`.
    *   Nova animação para `entity`.
    *   `SetAnimation(0, 4)` em `entity`.
    *   Chama `FUN_004210a0` (troca de alvo/foco?).
6.  **Fase 2** (`phase == 2`):
    *   Espera `entity.phaseCounter > 5`.
    *   Prepara target com `phaseCounter = -5 - timer`.
7.  Incrementa `phase`. Retorna `true`.

---

### 3.4 Estado 14: Ataque Especial / Projétil (Ranged/Heavy)

#### `InitAttackState14(entity)`
*   Similar ao State 13, mas:
    *   Duração: `globalConfig.attackStateDuration` (`0xC84`).
    *   Animação fixa ID `3` (inicial).
    *   `phaseCounter` inicial **positivo** (`duration * 3 / 4`).
    *   **Dois valores de combate**:
        *   `primary` (`0x8D`): vs `max(entity.atk2, target.def2)` (`0x2B` vs `0xAC`).
        *   `secondary` (`0x91`): vs mesmo divisor.
        *   `tertiary` (`0x244` no target): vs mesmo divisor.
    *   Stats incrementados: `globalConfig.attackStatIncrement` (`0xBBC`).
    *   `syncAnimSpeed = primary`.
    *   `combatValueTertiary` vs `globalEntity[3].stat_0x18`.
    *   Animação inicial: `SetAnimation(0, 4)`.

#### `UpdateAttackState14(entity)` → `bool continueState`
1.  `Menu_Finalize(entity, 0)`.
2.  Decrementa `stateTimer`.
3.  **Fim**: `timer < 1` → Flag finish, return `false`.
3.  **Fase 0** (`phase == 0`):
    *   Espera `timer > duration / 2` (primeira metade).
    *   `SetAnimation(0, 4)` (loop/hold).
    *   Chama `FUN_004210a0`.
4.  **Fase 1** (`phase == 1`):
    *   Espera `phaseCounter == 0`.
    *   **Dispara Impacto**: `SetAnimation(0, 5)` em **AMBOS** (attacker e target).
    *   **Lógica de Direção/Time** (`FUN_004210a0`):
        *   Se ambos índices `< 7` (Players?): `param_2=0, param_3=4`.
        *   Se ambos `>= 7` (Enemies?): `param_2=0, param_3=5`.
        *   Se misto: `param_2=3, param_3=3` (ou similar).
5.  Retorna `true`.

---

## 4. Funções Externas (Stubs Necessários)

| Assinatura | Descrição | Contexto |
| :--- | :--- | :--- |
| `void SetAnimation(Entity* e, int unk1, int animId)` | VTable `+0x50`. Inicia animação. | `Init/Update` States. |
| `uint32 FUN_004215e0(void* animDB)` | Seleciona ID base de animação (aleatório/peso). | `Init State 13`. |
| `int32 FUN_004214c0(void* animDB, uint32 baseId, int unk)` | Resolve ID final de animação / frame data. | `Init/Update` States. |
| `int32 FUN_00437960(void* combatTable, int atkStat, int defStat)` | Calcula valor bruto de combate (dano/força). | `Init` States. |
| `void FUN_004210a0(Entity* e, uint32 mode, uint16 targetIdx)` | Configura IA / Targeting / Direção / Camera. | `Init/Update` States. |
| `void FUN_004011c0(void* ctx, uint16 attackerIdx, uint16 targetIdx)` | Evento: "Carga Máxima" / "Critical Ready" (800k up). | `Menu_Animate`. |
| `void FUN_0041fdd0(int unk, uint16 entityIdx)` | Feedback: Partícula / Som / Shake (800k down). | `Menu_Animate`. |

---

## 5. Plano de Reimplementação em `src/`

### 5.1 Estrutura de Arquivos Sugerida
```text
src/
├── core/
│   ├── Entity.h/.cpp           // Struct Entity, Componentes, VTable wrapper
│   ├── GameGlobals.h/.cpp      // Singleton/Struct para DAT_0044958c, 0x5c0, etc.
│   └── FixedPoint.h            // Helper para lógica 1.000.000 base (Q16.16 ou int64)
├── systems/
│   ├── MenuSystem.h/.cpp       // Menu_GetValue, Menu_Animate, Menu_Finalize
│   ├── CombatSystem.h/.cpp     // ScaleCombatValueClamped, FUN_00437960 wrapper
│   └── AnimationSystem.h/.cpp  // Wrappers para FUN_004214c0, 0x215e0, VTable
├── states/
│   ├── StateMachine.h/.cpp     // Base, Registry
│   ├── MeleeState13.h/.cpp     // Init/Update State 13
│   └── AttackState14.h/.cpp    // Init/Update State 14
├── config/
│   └── GameConfig.h/.cpp       // Mapeamento offsets DAT_004495c0 -> structs tipados
└── main.cpp                    // Loop principal, integração
```

### 5.2 Detalhes de Implementação Críticos

#### `MenuSystem`
*   **Classe `MenuController`** como membro de `Entity`.
*   `menuValues[5]`: `std::array<int32_t, 5>`.
*   `animValues[]`: `std::vector<int32_t>` (tamanho dinâmico baseado em max menus).
*   `accumulators[]`: `std::vector<int32_t>`.
*   **Método `Animate(index, delta, min, max)`**: Replicar lógica de threshold **exatamente** (800k up/down, 200k down). O bug do `minClamp = maxClamp` deve ser preservado ou corrigido com comentário `(inferência: original clampa no max ao estourar)`.
*   **Método `Finalize(resetMode)`**: Lógica de ramificação 3 níveis (0-200k, 200k-800k, 800k+). Sincronização bidirecional `syncAccumulator` e `Menu_GetValue` para 5 slots.

#### `CombatSystem::ScaleClamped`
```cpp
void ScaleCombatValueClamped(int32_t& val, int32_t divisor) {
    // Usar int64_t para multiplicação 1_000_000 * val evitar overflow
    int64_t scaled = (static_cast<int64_t>(val) * 1000000) / divisor;
    val = static_cast<int32_t>(scaled);
    
    // Clamping "Mínimo de Magnitude 1000" (Inferência da lógica decompilada)
    if (val < 0) {
        if (val > -1000) val = -1000;
    } else {
        if (val < 1000) val = 1000;
    }
}
```

#### `StateMachine`
*   `Entity` possui `currentStateID` (uint16) e `stateData` (union/struct grande ou `void*` para estado específico).
*   Tabela de função estática: `StateFuncs[StateID] = {InitFn, UpdateFn}`.
*   `Update` retorna `bool` (continuar). `false` = transição para `State_Idle` (0?).

#### `MeleeState13` / `AttackState14`
*   Implementar como `struct State13Data { ... campos 0x8A a 0x95 ... }`.
*   `Init`: Popular struct, chamar `CombatSystem`, `MenuSystem::Reset()`, `AnimationSystem::Play()`.
*   `Update`: Chamar `MenuSystem::Finalize()`, decrementar timer, `switch(phase)`.
*   **Sincronização Target**: Acesso direto `globals.entityArray[targetIndex]` (necessário ponteiro para `GameGlobals`).

#### `AnimationSystem`
*   Wrapper `PlayAnimation(entity, animId, mode)`.
*   `ResolveAnimId(baseId, variation)` → chama `FUN_004214c0`.
*   `SelectRandomAnim(rangeStart, rangeEnd)` → chama `FUN_004215e0`.

#### `GameConfig` (Maipamento `DAT_004495c0`)
```cpp
struct GameConfig {
    // Offsets relativos à base DAT_004495c0
    int32_t meleeDuration;        // +0xC80
    int32_t attackDuration;       // +0xC84
    int16_t meleeAnimStart;       // +0x7EC
    int16_t meleeAnimEnd;         // +0x7EE
    int16_t attackAnim1Start;     // +0x7F0
    int16_t attackAnim1End;       // +0x7F2
    int16_t attackAnim2Start;     // +0x7F4
    int16_t attackAnim2End;       // +0x7F6
    int16_t attackAnim3Start;     // +0x7F8
    int16_t attackAnim3End;       // +0x7FA
    int16_t meleeTertiaryBase;    // +0xAF0
    int16_t meleeTertiaryTarget;  // +0xAF2
    int16_t attackTertiaryBase;   // +0xAF4
    int16_t attackTertiaryTarget; // +0xAF6
    int32_t meleeStatInc;         // +0x3000 (0xBB8)
    int32_t attackStatInc;        // +0xBBC
    // ... outros stats base (0x14, 0x18 na entidade global 3)
};
```

---

## 6. Pontos de Atenção / Riscos (Inferências)

1.  **Endianness/Align**: Offsets assumem little-endian, 32-bit pointers. Verificar `sizeof(Entity) == 0x258+`.
2.  **Global Entity Index 3** (`DAT_0044958c + 0x34`): Usado como referência de "World/Player Principal" para escalar valores terciários. Não hardcodear índice 3; buscar por flag `isPlayerMain`.
3.  **`Menu_Animate` Clamping Bug**: Linha `*(int *)((int)this + param_2 * 4 + 0x128) = param_3; param_3 = param_4;`. Se `iVar3 > max`, seta valor para `min` (param_3 original), depois `param_3` vira `max`. O retorno usa `iVar2` (valor *antes* do clamp final?). **Reimplementar com logs de assertiva para validar comportamento exato.**
4.  **`FUN_004210a0` Logic**: A lógica de `uVar3 = 3 - (uVar4 < 7)` no State 14 Update é confusa. Parece definir "lado" (Player vs Enemy) para câmera/IA. Testar com 4 cenários: PvP, PvE, EvP, EvE.
5.  **VTable `+0x50`**: Assinatura `func(entity, int mode, int animId)`. `mode` 4 e 5 usados. Verificar se `mode` é "layer" ou "blend mode".
6.  **Estatísticas Incrementadas**: `Init` modifica `entity.atk` (offset 0x2A/0x2B) e `target.def` (0xA8/0xAC) **permanentemente**. Isso persiste após o estado? Provavelmente sim (RPG stats).
7.  **`Menu_GetValue` Offsets**: `0x238` a `0x248` (5 ints) são lidos como "delta a aplicar". Em `Init` são zerados. Onde são preenchidos? Provavelmente em `Menu_Animate` no threshold 800k down (acumulador `0x15C`?) ou input do jogador. **Verificar código de input não incluso aqui.**

---

## 7. Checklist de Validação Pós-Reimplementação

- [ ] `Menu_Animate` replica thresholds 200k / 800k (subida/descida) e callbacks `FUN_004011c0` / `FUN_0041fdd0`.
- [ ] `Menu_Finalize` sincroniza `syncAccumulator` e propaga 5 valores para attacker e target.
- [ ] `ScaleCombatValueClamped` produz clamping de magnitude mínima 1000.
- [ ] State 13: 3 fases, timers negativos na preparação, animações 4 → 4 → (nova).
- [ ] State 14: 2 fases, animação 4 (hold) → 5 (impacto), lógica de lado (PvE/EvP).
- [ ] Stats `0x2A/0x2B` e `0xA8/0xAC` incrementam permanentemente no `Init`.
- [ ] Entidade global índice 3 (`0x34` no array) acessível para scaling terciário.