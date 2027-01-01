# Auditoria de `src/fsm.c` — BBB 2002 (Recompilação Fiel)

> **Legenda**: `GAME_MAX_PARTICIPANTS` = 12 (definido em `game.h`). `PARTICIPANT_STATE_COUNT` = 12 (estados 0–11).  
> Linhas aproximadas baseadas no trecho fornecido.

---

## (A) Correções Seguras — Implementáveis Já

| # | Função | Linha | Cenário que Quebra | Correção Mínima (C) |
|---|--------|-------|---------------------|----------------------|
| A1 | `fsm_update` | ~22 | `game_get_state()` retorna `NULL` → desreferência em `g->paused` e `g->participant_count`. | ```c\n    GameState *g = game_get_state();\n    if (!initialized || !g || g->paused) return;\n``` |
| A2 | `fsm_update` | ~24 | `g->participant_count > GAME_MAX_PARTICIPANTS` (corrupção de save/estado) → acesso fora de `live_needs[12]` e `participants[]`. | ```c\n    int count = g->participant_count;\n    if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;\n    for (int i = 0; i < count; i++)\n``` |
| A3 | `fsm_get_character_state` | ~38 | `game_get_state()` retorna `NULL` → desreferência em `->participant_count` e `->participants`. | ```c\n    GameState *g = game_get_state();\n    if (!g) return -1;\n    return (slot >= 0 && slot < g->participant_count) ? (int)g->participants[slot].state : -1;\n``` |
| A4 | `fsm_get_character_pos` | ~43 | `game_get_state()` retorna `NULL` → desreferência imediata. | ```c\n    GameState *g = game_get_state();\n    if (!g) return;\n    if (slot < 0 || slot >= g->participant_count) return;\n``` |
| A5 | `fsm_run_simulation` | ~50 | Chamada antes de `fsm_init()` → `initialized == false` → `fsm_init()` roda, mas `live_needs` pode ser `NULL` se `fsm_bind_needs(NULL)` foi chamado antes. | ```c\n    if (!initialized) fsm_init();\n    if (!live_needs) live_needs = defaults; // garante ponteiro válido\n``` |
| A6 | `fsm_bind_needs` | ~18 | `needs == NULL` → `live_needs = defaults` (ok), mas se `defaults` não foi inicializado (ex.: `fsm_init` não chamado) → uso de lixo. | ```c\n    void fsm_bind_needs(Needs *needs) {\n        if (!initialized) fsm_init();\n        live_needs = needs ? needs : defaults;\n    }\n``` |
| A7 | `fsm_get_state_name` | ~33 | `state == PARTICIPANT_STATE_COUNT` (12) → índice 12 fora do array `names[12]` → UB. | ```c\n    return (state >= 0 && state < PARTICIPANT_STATE_COUNT) ? names[state] : \"UNKNOWN\";\n``` |

---

## (B) Hipóteses Sem Evidência Direta no Arquivo

| # | Hipótese | Por Que Não Há Evidência Aqui |
|---|----------|-------------------------------|
| B1 | `autonomy_actor_update` lê/escreve fora de `live_needs[i]` | `autonomy.c` não foi fornecido; o contrato aqui passa ponteiro válido se A1–A5 forem aplicados. |
| B2 | `game_get_state()->participants` tem menos de 12 slots alocados | `GameState` definition não visível; assume-se `Participant participants[GAME_MAX_PARTICIPANTS]` no original. |
| B3 | `needs_init` pode falhar/retornar erro | Assinatura `void needs_init(Needs*)`; sem código, não dá para auditar. |
| B4 | `dt` negativo ou NaN em `fsm_update` quebra `autonomy_actor_update` | Validação de `dt` pertence à camada de simulação/autonomia, não ao FSM. |
| B5 | `fsm_handle_key` / `fsm_handle_mouse` deveriam validar `slot` alvo | Funções são stubs `(void)…`; sem especificação original, não se pode inferir regra. |
| B6 | `fsm_run_simulation` com `ticks < 0` ou enorme causa loop infinito/overflow | `ticks` é `int`; loop `for (int i=0; i<ticks; i++)` já protege contra negativos; overflow de `i` só ocorreria com `ticks > INT_MAX` (improvável no uso real). |

---

## Resumo de Ações Imediatas

1. Aplicar **A1–A7** (7 alterações de 1–2 linhas cada).  
2. Compilar com `-Wall -Wextra -Werror -fsanitize=address,undefined`.  
3. Rodar suite de testes existente; se não houver, criar testes de fuzzing para `slot ∈ [-1, 13]`, `state ∈ [-1, 13]`, `participant_count ∈ [0, 20]`, `game_get_state() == NULL`.  
4. Não alterar regras de jogo (estados, transições, necessidades) — apenas endurecer fronteiras.