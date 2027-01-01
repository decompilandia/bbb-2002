## (A) Correções seguras implementáveis já

| Função | Linha aprox. | Cenário que quebra | Correção mínima sugerida em C |
|---|---:|---|---|
| `center` | ~13 | `text == NULL` chega a `font_measure_text(NULL)` | `if (!text) return;` no início |
| `contestants` | ~32 | `game_get_state()` retorna `NULL` antes da inicialização | `GameState *g = game_get_state(); if (!g) return;` |
| `contestants` | ~41 | `g->participants[i].name == NULL` | `const char *name = g->participants[i].name; font_draw_text(name ? name : "", ...);` |
| `contestants` (bloco `selection`) | ~57 | `simulation_selected()` fora de `0..11` ou `roster_get()` retorna `NULL` | `int id = simulation_selected(); if (id < 0 \|\| id >= 12) return; const RosterEntry *r = roster_get(id); if (!r \|\| !r->name) return;` e usar `r->job ? r->job : ""` |
| `paredao_screen_render` | ~74 | `game_get_state()` retorna `NULL` | `GameState *g = game_get_state(); if (!g) return;` após o teste `SIM_HOUSE` |
| `paredao_screen_render` | ~77, ~85, ~97, ~112 | `simulation_message()` ou `menu_get_string(...)` retorna `NULL` | Guardar ponteiros e só chamar `center` se não forem `NULL` |
| `paredao_screen_render` | ~87 | `simulation_indicated()` fora de `0..11` | `int indicated = simulation_indicated(); if (indicated >= 0 && indicated < 12) { ... }` |
| `paredao_screen_render` | ~91 | `simulation_group()` fora de `0..11` | `int group = simulation_group(); if (group >= 0 && group < 12) { ... }` |
| `paredao_screen_render` | ~103-104 | `simulation_leader()` fora de `0..11` | Desenhar retrato/nome apenas se `id >= 0 && id < 12` |
| `paredao_screen_render` | ~111 | `strcmp(NULL, ...)` ou `strcmp(..., NULL)` | `const char *msg = simulation_message(); const char *title = menu_get_string(title_id(s)); if (msg && (!title \|\| strcmp(msg, title) != 0)) center(msg, 79, 0xffff, 1);` |
| `paredao_screen_render` | ~113 | `nominee_count` negativo, maior que a capacidade de `nominees` ou grande o suficiente para overflow em `n*w+(n-1)*gap` | `int n = g->voting.nominee_count; int cap = (int)(sizeof g->voting.nominees / sizeof g->voting.nominees[0]); if (n < 0 \|\| n > cap) return;` |
| `paredao_screen_render` | ~115 | `g->voting.nominees[i]` fora de `0..11` | `int id = g->voting.nominees[i]; if (id < 0 \|\| id >= 12) continue;` |
| `paredao_screen_render` | ~120 | `simulation_percent(id)` negativo/maior que 100, inclusive overflow em `150*...` | `int pct = simulation_percent(id); if (pct < 0) pct = 0; if (pct > 100) pct = 100;` e usar `pct` no `snprintf` e na largura |
| `paredao_screen_render` | ~124 | `roster_eliminated_string_id(id)` inválido ou `menu_get_string()` retorna `NULL` | `const char *elim = menu_get_string(roster_eliminated_string_id(id)); if (elim) { snprintf(..., elim, ""); font_draw_text(...); }` |
| `paredao_screen_render` | ~130, ~132 | `simulation_player()` ou `simulation_winner()` fora de `0..11` | Desenhar apenas se o id estiver em `0..11`; não inventar fallback |
| `paredao_screen_render` | ~135 | `simulation_eliminated()` fora de `0..11` | `int eliminated = simulation_eliminated(); if (eliminated >= 0 && eliminated < 12) center(g->participants