# Relatório de Análise: `FUN_00401b90` (BBB 2002 / DirectDraw 2D)

## 1. Assinatura e Nome Provável
```cpp
// __thiscall indica método de classe C++
int __thiscall ProcessPlayerTurn(void* this, uint playerIdOrAction);
```
**Nome sugerido:** `ProcessPlayerTurn` / `EvaluateAndExecuteAction` (inferência)  
**Retorno:** `1` (ação executada) ou `0` (nenhuma ação / tempo não decorrido).

---

## 2. Parâmetros
| Nome | Tipo | Descrição |
|------|------|-----------|
| `this` | `void*` | Ponteiro para o gerenciador de partida / estado global do jogo (`GameManager*`). |
| `param_1` | `uint` | **Baixo 16 bits**: índice do jogador atual (0–12). **Alto 16 bits**: possivelmente ID de ação/contexto (usado em `case 2,4,5,6`). |

---

## 3. Variáveis Globais / Estruturas (Offsets)

### Globais (endereços fixos)
| Símbolo | Tipo | Descrição |
|---------|------|-----------|
| `DAT_004495c0` | `GameConfig*` | Configuração global (tem `tickLimit` em `+0xe14`, `bonusScore` em `+0xe28`). |
| `DAT_004495ac` | `Timer*` | Fonte de tempo (passada para `FUN_004378e0`). |
| `DAT_0044958c` | `GameContext*` | Contexto principal; `+0x40` = array de 13 ponteiros para `Player*`. |
| `DAT_004491cc` | `byte[13]` | Flags de jogador ativo/vivo (`!= 0` = ativo). |
| `DAT_00448200` | `ushort[?]` | Buffer temporário: índices de jogadores ordenados por prioridade. |
| `DAT_004482a8` | `ushort[?]` | Buffer auxiliar (usado no `case 3`). |
| `DAT_004482c0` | `byte[?]` | Buffer de saída de `FUN_004202a0` (pares `actionId, targetId`). |
| `DAT_004491da` | `ushort` | Índice de jogador "especial" (ex.: líder, dono da vez). |
| `DAT_004491dc` | `uint` (low=ushort, high=ushort) | Jogador alvo principal (`low`) + flag extra (`high`). |
| `DAT_004491e2` | `byte` | Flag de estado global (ex.: "rodada travada"). |

### Estrutura `Player*` (apontado por `DAT_0044958c+0x40[i]`)
| Offset | Tipo | Descrição |
|--------|------|-----------|
| `+0x0e` | `short` | Estado do jogador (`0, 0x10, 0x22, 0x23, ...`). |
| `+0xd8` | `int` | Timer/contador (comparado com `1000`, `0x3e9`). |
| `+0xa8` | `int[?]` | Array de contadores por ação (índice `actionId-0xb`). |
| `+0x128` | `int[13]` | **Score/prioridade por alvo** (indexado por índice de jogador 1–12). |
| `+0x300` | `int[13]` | **Score secundário** (usado para ordenação nos `case 1,2,4`). |

### Estrutura `GameManager*` (`this`)
| Offset | Tipo | Descrição |
|--------|------|-----------|
| `+0x00` | `uint[13]` | Timestamp da última ação por jogador. |
| `+0x34` | `uint[13]` | **Modo de IA/comportamento** por jogador (1–6). |
| `+0x68` | `ushort[13]` | Alvo preferido/guardado por jogador. |
| `+0x84` | `int` | Contador de ações especiais executadas. |

---

## 4. Chamadas Importantes
| Endereço | Assinatura Inferida | Papel |
|----------|---------------------|-------|
| `FUN_004378e0(timer, scale)` | `uint GetTickCountScaled(Timer*, int)` | Tempo atual em ms (scale=1000) ou ticks (scale=5). |
| `FUN_004202a0(Player* self, ushort target, byte* outBuf)` | `int GetValidActions(Player*, ushort, byte* out)` | Preenche `outBuf` com pares `(actionId, targetId)`; retorna contagem. |
| `FUN_00402620(ushort actionTarget)` | `int ValidateAction(ushort)` | Valida se ação é permitida; retorna `<5` se ok. |
| `FUN_004027b0(GameManager*, uint param1, byte* actionPair)` | `bool ExecuteAction(GameManager*, uint, byte[2])` | Executa a ação; retorna `true` se consumiu turno. |
| `FUN_004238a0(GameContext*, ushort player, byte* pkt, uint len)` | `void SendPacket(GameContext*, ushort, byte*, uint)` | Envia pacote de rede (ação para cliente/servidor). |

---

## 5. Passo a Passo (Algoritmo)

1. **Checagem de tempo global**  
   - `now = GetTickCountScaled(DAT_004495ac, 1000)`  
   - Se `now >= *(DAT_004495c0+0xe14)` → retorna `0` (ainda não é hora de processar).

2. **Identifica jogador atual**  
   - `idx = param_1 & 0xFFFF` (0–12).  
   - `pPlayer = GameContext->players[idx]`.  
   - `mode = this->mode[idx]` (offset `+0x34`).

3. **Constrói lista de candidatos ordenada (`DAT_00448200`)**  
   - Itera jogadores `1..12` ativos (`DAT_004491cc[u] != 0`) e `!= idx`.  
   - **Switch `mode`** define critério de ordenação/inserção:
     - **Case 1**: Prioriza `score2 < 750000` (ordem crescente), depois `750k–900k` (append). Guarda último em `local_20`.
     - **Case 2**: Divide por time (`param_1 < 7` vs `>=7`). Dois passes: primeiro `<750k`, depois `<400k`.
     - **Case 3**: Todos ativos → ordena por `score` crescente. Pega primeiro terço `<750k`, depois restantes `<400k`. Se `local_20` (score `>800k`) válido, adiciona no fim.
     - **Case 4**: Espelha case 2 mas invertendo times (primeiro time alto, depois baixo).
     - **Case 5**: Se `DAT_004491da` válido e condições, coloca ele primeiro. Depois demais `<750k` exceto alvo guardado (`this+0x68[idx]`).
     - **Case 6**: Se alvo guardado (`this+0x68[idx]`) tem `score>100k` e `pPlayer->timer==1000`, coloca ele primeiro. Depois demais `<500k` exceto esse alvo.

4. **Itera candidatos ordenados** (`local_30` entradas em `DAT_00448200`)  
   Para cada `targetIdx`:
   - `pTarget = players[targetIdx]`.
   - **Filtro de estado**: `pTarget->state ∈ {0, 0x10, 0x23}` E `pTarget->timer < 1000` E  
     `(this->specialCount < 1 OU target != DAT_004491dc.low OU state ∈ {0x22,0x20})`.
   - `actionCount = GetValidActions(pPlayer, targetIdx, DAT_004482c0)`.
   - Procura em `DAT_004482c0` (pares `actionId, targetId`) uma ação que satisfaça **regras complexas por `mode` e `actionId`**:
     - `actionId ∈ {0xC,0xF,0x10,0x16}`: ambos jogadores têm `counter[action-0xB] == 1000`.
     - `actionId ∈ {0x11,0x12}`: `targetIdx == local_20` (melhor candidato do case 1/3).
     - `actionId ∈ {0xB,0xD}` ou (`mode==6` e `action==0x17` e `target==alvoGuardado`) ou (`mode==5` e `action==0x13` e `DAT_004491dc.high != alvoGuardado` e `score<500k`).
     - `action==0x11` e `local_20==0` e `counter==1000`.
     - `mode==2` e `action==0x15` e `target==local_20` e `target!=alvoGuardado`.
   - Se achou:
     - `ExecuteAction(this, param_1, &actionPair)`.
     - Se sucesso:
       - Monta pacote: se `action==0x13` → 5 bytes (`0x13, candidateTarget, alvoGuardado`); senão 3 bytes (`actionId, candidateTarget`).
       - `SendPacket(context, param_1, pkt, len)`.
       - Atualiza `this->lastActionTime[idx] = GetTickCountScaled(...,5) + 5`.
       - Se `candidateTarget == DAT_004491dc.low` → `this->specialCount += config->bonusScore`.
       - Retorna `1`.

5. **Fim do loop** → retorna `0`.

---

## 6. Pseudocódigo Limpo (C++ Anotado)

```cpp
// ============================================================
// ProcessPlayerTurn - BBB 2002 (DirectDraw 2D / Continuum)
// ============================================================
// this: GameManager*        param_1: (playerIdx | actionContext<<16)
// Retorna: 1 se executou ação, 0 caso contrário.
// ============================================================

struct Player {
    short  state;           // +0x0E
    int    timer;           // +0xD8
    int    actionCounters[?]; // +0xA8 (index = actionId - 0xB)
    int    score[13];       // +0x128  (por alvo 1..12)
    int    score2[13];      // +0x300  (ordenção secundária)
};

struct GameManager {
    uint   lastActionTime[13]; // +0x00
    uint   mode[13];           // +0x34  (1..6)
    ushort preferredTarget[13];// +0x68
    int    specialCount;       // +0x84
};

extern GameConfig*   g_config;        // DAT_004495c0
extern Timer*        g_timer;         // DAT_004495ac
extern GameContext*  g_context;       // DAT_0044958c
extern byte          g_playerActive[13]; // DAT_004491cc
extern ushort        g_sortedTargets[?]; // DAT_00448200
extern ushort        g_tempTargets[?];   // DAT_004482a8
extern byte          g_actionBuffer[?];  // DAT_004482c0
extern ushort        g_specialPlayer;    // DAT_004491da
extern uint          g_mainTarget;       // DAT_004491dc (low=target, high=flag)
extern byte          g_globalFlag;       // DAT_004491e2

int __thiscall ProcessPlayerTurn(GameManager* this, uint param_1)
{
    uint now = GetTickCountScaled(g_timer, 1000);
    if (now >= g_config->tickLimit) return 0;           // +0xE14

    ushort idx = param_1 & 0xFFFF;
    Player* me = g_context->players[idx];
    uint mode = this->mode[idx];
    int  sortedCount = 0;
    ushort bestHighScoreTarget = 0;   // local_20

    // --------------------------------------------------------
    // 1. BUILD SORTED CANDIDATE LIST (g_sortedTargets)
    // --------------------------------------------------------
    switch (mode) {
        case 1: // Prioridade: score2 < 750k (cresc), depois 750k-900k (append)
            for (u=1; u<13; ++u) if (g_playerActive[u] && u!=idx) {
                if (me->score2[u] < 750000) InsertSortedByScore2(u);
                else if (me->score2[u] < 900000) Append(u), bestHighScoreTarget = u;
            }
            break;

        case 2: // Time split: param_1<7 = time A (idx<7), else time B (idx>=7)
            // Pass 1: score2 < 750k (cresc) para meu time
            // Pass 2: score2 < 400k (cresc) para time inimigo
            break;

        case 3: // Todos ativos, ordena por score cresc.
            // Pega 1/3 primeiro com score<750k, depois restantes <400k.
            // Se bestHighScoreTarget (score>800k) válido, adiciona no fim.
            break;

        case 4: // Inverso do case 2 (time inimigo primeiro)
            break;

        case 5: // Se g_specialPlayer válido e condições, coloca ele 1º.
            // Depois demais <750k exceto preferredTarget[idx].
            break;

        case 6: // Se preferredTarget[idx] tem score>100k e me->timer==1000, 1º.
            // Depois demais <500k exceto esse preferredTarget.
            break;
    }

    // --------------------------------------------------------
    // 2. TRY EXECUTE ACTION ON EACH CANDIDATE
    // --------------------------------------------------------
    for (int i = 0; i < sortedCount; ++i) {
        ushort tgtIdx = g_sortedTargets[i];
        Player* tgt = g_context->players[tgtIdx];

        // Filtro de estado do alvo
        if (!IsTargetStateValid(tgt->state, tgt->timer)) continue;
        if (this->specialCount >= 1 && tgtIdx == g_mainTarget.low &&
            tgt->state != 0x22 && tgt->state != 0x20) continue;

        int actCount = GetValidActions(me, tgtIdx, g_actionBuffer);
        for (int a = 0; a < actCount; ++a) {
            byte actionId = g_actionBuffer[a*2];
            byte actTgt   = g_actionBuffer[a*2+1];
            int  actIdx   = actionId - 0xB;

            bool ok = false;
            // Regras por actionId e mode
            if (actionId == 0xC || actionId == 0xF || actionId == 0x10 || actionId == 0x16) {
                ok = (me->actionCounters[actIdx] == 1000 && tgt->actionCounters[actIdx] == 1000);
            }
            else if (actionId == 0x11 || actionId == 0x12) {
                ok = (tgtIdx == bestHighScoreTarget);
            }
            else if (actionId == 0xB || actionId == 0xD) {
                ok = true;
            }
            else if (mode == 6 && actionId == 0x17 && tgtIdx == this->preferredTarget[idx]) {
                ok = true;
            }
            else if (mode == 5 && actionId == 0x13 &&
                     g_mainTarget.high != this->preferredTarget[idx] &&
                     tgt->score[this->preferredTarget[idx]] < 500000) {
                ok = true;
            }
            else if (actionId == 0x11 && bestHighScoreTarget == 0 &&
                     me->actionCounters[actIdx] == 1000) {
                ok = true;
            }
            else if (mode == 2 && actionId == 0x15 &&
                     tgtIdx == bestHighScoreTarget &&
                     tgtIdx != this->preferredTarget[idx]) {
                ok = true;
            }

            if (!ok) continue;

            // ------------------------------------------------
            // EXECUTA AÇÃO
            // ------------------------------------------------
            if (!ExecuteAction(this, param_1, &g_actionBuffer[a*2])) return 1;

            // Monta pacote de rede
            byte pkt[5]; uint pktLen;
            if (actionId == 0x13) {
                pkt[0] = 0x13;
                pkt[1] = g_sortedTargets[i];
                pkt[2] = this->preferredTarget[idx];
                pktLen = 5; // (inferência: 3+2 padding?)
            } else {
                pkt[0] = actionId;
                pkt[1] = g_sortedTargets[i];
                pktLen = 3;
            }
            SendPacket(g_context, (ushort)param_1, pkt, pktLen);

            // Atualiza timestamps e contadores
            this->lastActionTime[idx] = GetTickCountScaled(g_timer, 5) + 5;
            if (g_sortedTargets[i] == g_mainTarget.low)
                this->specialCount += g_config->bonusScore; // +0xE28

            return 1;
        }
    }
    return 0;
}

// Helpers (inferidos)
bool IsTargetStateValid(short state, int timer) {
    return (state==0 || state==0x10 || state==0x23) && timer < 1000;
}

void InsertSortedByScore2(ushort u) { /* insertion sort crescente por me->score2[u] */ }
void Append(ushort u) { g_sortedTargets[sortedCount++] = u; }
```

---

## 7. Observações Finais
- **Lógica de IA por modo (1–6)**: cada `case` implementa uma "personalidade" ou regra de prioridade de alvos (ex.: time A vs B, líder, proteção, agressão).
- **Estrutura de dados orientada a índices 1–12**: índice `0` não usado (provavelmente espectador/sistema).
- **Rede**: `SendPacket` envia ação para sincronização (cliente-servidor ou P2P).
- **Temporização**: dois relógios — `scale=1000` (ms) para cooldown global, `scale=5` (ticks de 5ms?) para cooldown por jogador.
- **Inferências marcadas**: nomes de structs, significado de flags, tamanho de pacotes, semântica exata de `score`/`score2`.