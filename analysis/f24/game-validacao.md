## Auditoria de `src/game.c` – BBB 2002

### (A) Correções seguras implementáveis já

| # | Função | Linha aprox. | Cenário que quebra | Correção mínima (C) |
|---|--------|--------------|---------------------|----------------------|
| 1 | `game_start_new` | 55–65 | `roster_get(i)` retorna `NULL` (roster com < 12 entradas) → dereferência nula em `->name`. Se `game_add_participant` falhar (retorna `-1`), `g_game.participants[-1]` escreve fora dos limites. | ```c\nfor (int i = 0; i < 12; i++) {\n    const char *nm = roster_get(i) ? roster_get(i)->name : \"Desconhecido\";\n    int id = game_add_participant(nm);\n    if (id >= 0) {\n        g_game.participants[id].x = spawn[i][0];\n        g_game.participants[id].y = spawn[i][1];\n    }\n}\n``` |
| 2 | `game_add_participant` | 115 | Chamada com `name == NULL` → `strncpy` dereferencia ponteiro nulo. | ```c\nif (!name) return -1;\n``` |
| 3 | `game_get_day_of_week` | 43 | Regra do comentário: “Paredão ocorre todo domingo (dia 7, 14, 21…)”. Fórmula atual `((current_day + 1) % 7)` faz dia 7 → 1 (segunda), dia 6 → 0 (domingo). Paredão dispara no dia errado. | ```c\nreturn (g_game.current_day % 7); /* 0=domingo, 1=segunda… */\n``` |
| 4 | `game_cast_vote` | 190–195 | `to_participant` está na lista de indicados mas já foi eliminado (ex.: `game_remove_participant` chamado durante votação). Voto é aceito (retorna 0) mas não incrementa `votes_received` nem `votes_cast`, deixando contagem inconsistente. | ```c\nif (target->state == PARTICIPANT_STATE_ELIMINATED) {\n    return -7; /* Indicado já eliminado */\n}\n``` |
| 5 | `game_resolve_elimination` | 225–230 | Se `nominee_count == 0` (estado corrompido), `elimination_active` permanece `true` e função retorna `-1`, travando votação永久. | ```c\nif (g_game.voting.nominee_count == 0) {\n    g_game.voting.elimination_active = false;\n    return -1;\n}\n``` |
| 6 | `game_simulate_week` | 300–310 | `roster_get(i)` pode retornar `NULL` (roster com < 8 entradas) → dereferência nula em `->name`. | ```c\nconst char *nm = roster_get(i) ? roster_get(i)->name : \"Participante\";\nint id = game_add_participant(nm);\n``` |

---

### (B) Hipóteses sem evidência direta no código fornecido

| # | Função / Área | Hipótese | Por que não há evidência |
|---|---------------|----------|---------------------------|
| 1 | `s_voted_mask` (uint32_t) | Overflow se `GAME_MAX_PARTICIPANTS > 32` (shift ≥ 32 é UB). | Código usa 12 slots; constante não vista, mas limite atual é seguro. |
| 2 | `game_advance_phase` | Se `DAY_PHASE_COUNT` não for 5, wrap `ELIMINATION → MORNING` falha. | Enum não mostrado; assume-se 5 fases conforme `phase_names`. |
| 3 | `game_add_participant` | `sizeof(p->name)` desconhecido; `strncpy` + terminação manual é seguro se buffer ≥ 1. | Estrutura `Participant` não incluída; prática atual é defensiva. |
| 4 | `game_simulate_week` | Dispara Paredão na fase `NIGHT`, mas máquina de estados tem fase `ELIMINATION` separada. | Função de simulação *headless*; não afeta lógica principal. |
| 5 | `game_start_voting` | Retorno `void` impede saber se votação iniciou; chamador deve checar `game_is_voting_active()`. | Projeto original pode depender dessa verificação posterior. |

---

**Nota de fidelidade**: Todas as correções em (A) apenas recusam entradas impossíveis (NULL, índices fora do intervalo, estados inválidos) sem alterar regras de jogo válidas. A correção do dia da semana (item 3) alinha o comportamento ao comentário original (“dia 7, 14, 21…”).