# Relatório de Auditoria de Validação — `src/simulation.c` (BBB 2002)

> **Escopo**: Apenas o código apresentado. Funções/offsets não inventados. Inferências marcadas com **(inferência)**.

---

## 1. Entradas que o Módulo Aceita sem Validar

| # | Ponto de Entrada / Estado | O que não é validado | Risco / Consequência |
|---|---------------------------|----------------------|----------------------|
| 1 | `simulation_load(FILE *fp)` → `restored` (struct `sim` inteira) | `week`, `leader`, `indicated`, `group`, `eliminated`, `winner`, `selected`, `stage`, `player_vote`, `seed`, `watching`, `final`, `trait[16]`, `ball[16]`, `popularity[16]`, `ballots[16]`, `percent[16]`, `ranking[16]`, `needs[16]` | Índices fora de `[-1, 11]`, `week` negativo, `popularity` fora de `[0,100]`, `needs` com NaN/Inf → UB em `open_envelope`, `scheduled`, `fsm_bind_needs`, `public_result`. |
| 2 | `simulation_load` → `rel` (struct `Relations`) | Matriz de afinidade, array `conspiracy` | `relations_get_affinity` / `conspiracy[who]` com lixo → UB em `least_liked`, `count_group`. |
| 3 | `simulation_update(float dt)` | `dt` = `NaN` ou `+INFINITY` | `dt <= 0` é falso para NaN; `while(dt > .00001f)` loopa infinitamente para `+INFINITY` (infinito - 0.1f = infinito). |
| 4 | `public_result()` → `g->voting.nominee_count` | Limite superior (array `weights[3]` no stack) | Se `nominee_count > 3` → **stack buffer overflow** em `weights[j]`. |
| 5 | `simulation_table_message()` / `simulation_table_busy_message()` | `menu_get_string(467/466)` espera `%s` (autor), mas código passa `""` como 1º argumento | Nome do autor ignorado ou lixo no 2º `%s`; mensagem incorreta ao jogador. |
| 6 | `open_envelope()` / `public_result()` / `simulation_prova_variant()` | `sim.week` negativo (carregado de save corrompido) | Cast para `unsigned` gigante em `draw`/`seed`; `% 2` com sinal indefinido em C99; variante de prova errada. |
| 7 | `simulation_init()` / `assign_balls()` / `simulation_load()` fallback | `game_get_state()->participant_count != 12` | Loops fixos em 12 (`assign_balls`, `choices[12]`) vs contagem real → OOB ou participantes não inicializados. |
| 8 | `simulation_save(FILE *fp)` / `simulation_load(FILE *fp)` | `fp == NULL` | Crash imediato em `fwrite`/`fread`. |
| 9 | `simulation_load()` caminho de sucesso (`ok == true`) | `game_get_state()` pode não ter sido inicializado (`game_start_new()` não chamado) | `saved_tick = game_get_state()->day_tick` lê lixo; `daycycle_init()` zera, depois restaura lixo → dessincronia de dia/hora. |
|10| `daycycle` state | Não serializado em `simulation_save` / não restaurado em `simulation_load` (apenas `game_get_state()->day_tick`) | **(inferência)** Se `daycycle` mantém tick/phase próprios, `daycycle_r