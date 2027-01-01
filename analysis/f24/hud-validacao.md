# Auditoria de `src/hud.c` — BBB 2002 (recompilação fiel)

## (A) Correções seguras implementáveis já

| # | Função / Linha | Bug concreto | Cenário que quebra | Correção mínima (C) |
|---|----------------|--------------|---------------------|----------------------|
| 1 | `hud_render` ~108–109 | `hour` e `minute` podem ficar negativos porque `%` em C com operando negativo resulta negativo. | `daycycle_get_time()` retorna valor < −60 (ex.: estado não inicializado). Ex.: −100 → `hour = -4`, `minute = 0` → impressão `"-04:00"`. | ```c\nint raw_hour = (int)(daycycle_get_time() / 10 + 6);\nint hour = ((raw_hour % 24) + 24) % 24;\nint raw_min = (int)(daycycle_get_time() * 6);\nint minute = ((raw_min % 60) + 60) % 60;\n``` |
| 2 | `hud_render` ~150 e ~208 | Loops usam `gs->participant_count` sem teto de 12 slots. Se `participant_count > 12` (estado inválido vindo de `game_get_state()`), acessa `gs->participants[i]` fora do array de 12 e passa índices ≥12 a `game_is_participant_active`. | Save corrompido ou bug em `simulation` define `participant_count = 13`. Loop de relações lê `gs->participants[12]` (UB). | ```c\nint max_part = gs->participant_count < 12 ? gs->participant_count : 12;\nfor (int i = 0; i < max_part; i++) { ... }\n``` (aplicar nos dois loops: busca de player ativo e painel de relações). |
| 3 | `hud_set_status` ~30 | `leader_id` e `game_speed` aceitos sem validação. `leader_id` fora de 0–11 é “impossível” (só 12 slots); `game_speed` negativo propaga para simulação via `hud_get_speed`. | Chamada externa passa `leader_id = 100` ou `game_speed = -5`. `leader_id` é filtrado no render, mas `game_speed` vaza. | ```c\nvoid hud_set_status(const Needs *needs, int leader_id, int game_speed) {\n    live_needs = needs;\n    leader = (leader_id >= 0 && leader_id < 12) ? leader_id : -1;\n    speed = (game_speed >= 0) ? game_speed : 0;\n}\n``` |
| 4 | `fit_text` ~68 | Se `max_width < 0` (não ocorre nos chamadores atuais, mas API exposta), laço trunca até `"..."` sem nunca satisfazer a condição (lado esquerdo ≥0). Resultado: string vira `"..."` silenciosamente. | Uso futuro com largura negativa (ex.: cálculo de `pop_x` anômalo). | ```c\nif (max_width < 0) max_width = 0;\n``` no início da função. |

---

## (B) Hipóteses sem evidência direta no arquivo

| # | Ponto | Por que é hipótese (sem evidência no `hud.c`) |
|---|-------|-----------------------------------------------|
| 1 | `live_needs` tamanho insuficiente | `hud_set_status` recebe `const Needs *needs` sem conferir se o array tem ≥ `participant_count` elementos. O chamador *deve* passar array de 12, mas não há como verificar aqui. |
| 2 | `simulation_popularity` / `relations_get_affinity` não validam índices | O HUD garante `player, i < participant_count ≤ 12` (após correção 2), mas se esses módulos internos não checarem limites, índices ≥12 (vazados por bug 2 original) causariam UB. |
| 3 | `menu_get_string(450)` string de formato incompatível | `snprintf(text, sizeof text, menu_get_string(450), "");` assume exatamente um `%s` (ou compatível). Se a string original tiver `%d`, nenhum ou múltiplos especificadores, comportamento indefinido. Não temos a tabela de strings. |
| 4 | `remain` negativo em `status_lines_format` | `remain = 240 - daycycle_get_day_time()` pode ser negativo se tempo do dia > 240. O módulo `status_lines` pode não lidar com negativo. Não é bug do HUD, mas entrada inválida possível. |
| 5 | `daycycle_get_time()` / `daycycle_get_day_time()` fora do esperado | Podem retornar negativos ou >240 se módulo de ciclo não inicializado. O HUD faz clamp parcial (`progress`), mas `hour/minute` (corrigido no item 1) e `remain` não. |

---

**Nota de fidelidade**: Todas as correções (A) apenas recusam entradas impossíveis (índices ≥12, velocidade negativa, hora/minuto negativos, largura negativa) sem alterar regras válidas do jogo original. Nenhuma mudança de comportamento legítimo.