# Auditoria de validação — `src/paredao_screen.c`

## 1. Entradas aceitas sem validação

### 1.1 Parâmetros diretos das funções públicas/estáticas

| Função | Entrada | Validação existente no código | Risco |
|---|---|---|---|
| `center(text, y, color, scale)` | `text` | nenhuma | `NULL` pode chegar a `font_measure_text`/`font_draw_text` |
| `center(...)` | `scale` | nenhuma | `0`, negativo ou muito grande altera/quebra o cálculo de centralização |
| `center(...)` | `y`, `color` | nenhuma | valores arbitrários são repassados |
| `button(id)` | `id` | nenhuma | `menu_get_string(id)` pode retornar `NULL` ou string inválida |
| `title_id(s)` | `s` | `default: return 60` | enum desconhecido vira `60`, sem diagnóstico |
| `contestants(selection)` | `selection` | apenas ternário | se `true`, usa `simulation_selected()` sem faixa |
| `paredao_screen_click(x, y)` | `x`, `y` | bounds parciais | aritmética `x-left`, `left+4*width`, `row*4+col` não é protegida contra extremos antes das comparações; `profile_cell_at` só tem `cell>=0` |
| `paredao_screen_key(key)` | `key` | faixa de setas e Enter/Espaço | outras teclas são ignoradas; `simulation_selected()` não é validado antes da aritmética |
| `paredao_screen_show()` | retorno de `simulation_eliminated()` | nenhuma | repassa valor não validado ao chamador |

### 1.2 Estado externo consumido sem validação

| Origem | Valor usado | Onde | Risco |
|---|---|---|---|
| `game_get_state()` | `g` | `contestants`, `paredao_screen_render` | `NULL` leva a `g->...` |
| `simulation_screen()` | `s` | render/click/key | valor fora do enum cai em ramos não previstos ou `default` |
| `simulation_stage()` | `stage` | vários ramos | negativo/estranho altera lógica (`stage ? ...`) |
| `simulation_selected()` | `id` | `contestants(true)`, `paredao_screen_key` | fora de `0..11` causa `roster_get(id)` inválido e aritmética inválida |
| `simulation_leader()` | `id` | `SIM_PROVA`, `SIM_NOMINATION` | fora de `0..11` acessa `g->participants[id]` |
| `simulation_indicated()` | `id` | `SIM_NOMINATION` | fora de `0..11` acessa `g->participants[id]` |
| `simulation_group()` | `id` | `SIM_GROUP` | fora de `0..11` acessa `g->participants[id]` |
| `simulation_player()` | `id` | `SIM_GAMEOVER`, `SIM_WINNER` | fora de `0..11` acessa `g->participants[id]` |
| `simulation_winner()` | `id` | `SIM_WINNER` | fora de `0..11` acessa `g->participants[id]` |
| `simulation_eliminated()` | `id` | `SIM_PAREDAO/SIM_RESULT/SIM_WINNER` | fora de `0..11` acessa `g->participants[id]` e `roster_eliminated_string_id(id)` |
| `g->voting.nominee_count` | `n` | bloco `SIM_PAREDAO/SIM_RESULT/SIM_WINNER` | negativo ou grande causa overflow e laço inválido |
| `g->voting.nominees[i]` | `id` | mesmo bloco | fora de `0..11` acessa participante inválido |
| `simulation_percent(id)` | percentual | barra de votação | negativo gera largura negativa; muito grande pode overflow em `150*...` |
| `simulation_group_votes(i)` | votos | `SIM_GROUP` | negativo é exibido sem validação |
| `simulation_message()` | string | `strcmp`, `center` | `NULL` causa crash/UB |
| `menu_get_string(id)` | string | `center`, `button`, `snprintf` | `NULL` causa crash/UB |
| `roster_get(id)` | ponteiro | `contestants(true)` | `NULL` é dereferenciado |
| `roster_eliminated_string_id(i/id)` | id de string | `snprintf` como formato | id inválido ou string `NULL` causa UB |
| `profile_cell_at(x,y)` | `cell` | `paredao_screen_click` | apenas `cell>=0`; sem limite superior conhecido no módulo |
| `g->participants[i].name/job` | strings | render | `NULL` em `%s`/`font_draw_text` é UB |
| `r->attributes[a]` | inteiros | `contestants(true)` | valores negativos/altos não são validados; o laço interno limita a 5 barras |

### 1.3 Categorias pedidas

- **id fora dos 12 slots**: `simulation_selected`, `simulation_leader`, `simulation_indicated`, `simulation_group`, `simulation_player`, `simulation_winner`, `simulation_eliminated`, `g->voting.nominees[i]`, e o índice fixo `i` de `contestants` assume 12 participantes. (inferência: o número 12 vem do laço `for (int i=0;i<12;i++)` e do módulo 12 na navegação.)
