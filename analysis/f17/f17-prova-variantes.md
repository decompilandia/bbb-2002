# Relatório — Frente 17: Prova do Líder

## 1. API pública exata do módulo (`prova.c`)

### Tipos observados no código

- `ProvaState`: `PROVA_STATE_IDLE`, `PROVA_STATE_RUNNING`, `PROVA_STATE_FINISHED` (inferência pelos usos).
- `ProvaMode`: `PROVA_MODE_SIMULATED`, `PROVA_MODE_PLAYABLE`.
- `ProvaEntry`: `participant_id`, buffer `name`, `stamina`, `social`, `days_in_game`, `random_roll`, `score`.
- `ProvaContext`: `seed`, `headless`, `mode`, `state`, `winner_id`, buffer `winner_name`, `participant_count`, `entries[]`, `log[]`, `log_len`.

Os tamanhos exatos dos buffers e o tipo exato dos campos `unsigned` não são visíveis no `.c`; são definidos em `prova.h` (não fornecido).

### Funções públicas

| Função | Assinatura |
|---|---|
| Inicialização | `bool prova_init(void);` |
| Encerramento | `void prova_shutdown(void);` |
| Execução | `ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode);` |
| Execução com jogo | `ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed, bool headless, ProvaMode mode);` |
| Atalhos | `int prova_run(uint32_t seed, bool headless);` |
|  | `int prova_run_leader_challenge(uint32_t seed, bool headless);` |
|  | `int prova_run_leader(uint32_t seed, bool headless);` |
|  | `int prova_simulate(uint32_t seed);` |
|  | `int prova_play(uint32_t seed);` |
|  | `int prova_do_lider(uint32_t seed, bool headless);` |
|  | `int prova_lider(uint32_t seed, bool headless);` |
|  | `int prova_executar(uint32_t seed, bool headless);` |
|  | `int prova_run_on_game(GameState *game, uint32_t seed, bool headless);` |
| Início sem retorno de contexto | `bool prova_start(uint32_t seed, bool headless);` |
|  | `bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode);` |
|  | `bool prova_start_on_game(GameState *game, uint32_t seed, bool headless, ProvaMode mode);` |
| Atualização/estado | `bool prova_update(float dt);` |
|  | `bool prova_is_finished(void);` |
|  | `int prova_finish(void);` |
| Consulta | `int prova_get_winner(void);` |
|  | `const char *prova_get_winner_name(void);` |
|  | `const ProvaContext *prova_get_context(void);` |
|  | `const char *prova_get_log(void);` |
| Reset/log | `void prova_reset(void);` |
|  | `bool prova_write_log(const char *path);` |

Observação: todos os atalhos delegam para `prova_run`/`prova_run_ex`; `prova_play` usa `PROVA_MODE_PLAYABLE`; os demais usam `PROVA_MODE_SIMULATED`.

## 2. Onde ligar no jogo real

Estado atual verificado no trecho: o módulo é autocontido, usa `game_get_state()` quando `game == NULL`, e não aparece integrado a fluxo de jogo no código fornecido; portanto, hoje está efetivamente disponível apenas para selftest (inferência).

Pontos prováveis de ligação:

| Arquivo | Função provável | Uso sugerido |
|---|---|---|
| `main.c` | inicialização/encerramento do programa | `prova_init()` no startup; `prova_shutdown()` no exit. |
| `game.c` | gatilho semanal da Prova do Líder | chamar `prova_run_on_game_ex(game, seed, false, mode)` e usar `ctx.winner_id`. |
| `simulation.c` | simulação headless/autônoma | `prova_run_on_game(game, seed, true)` ou `prova_simulate(seed)`. |
| `menu.c` | opção jogável da prova | `prova_start_ex(seed, false, PROVA_MODE_PLAYABLE)` e polling com `prova_is_finished()`. |
| `hud.c` | exibição pós-prova | ler `prova_get_winner_name()` e `prova_get_log()`; não recalcular. |
| `house_render.c` | renderização da casa/ambiente | apenas visual; não deve chamar cálculo (inferência). |
| `autonomy.c` | decisão de IA após prova | consumir `prova_get_winner()`; não invocar nova prova. |

Variantes/strings 198–219: o módulo não referencia essas strings nem possui campo de variante. Inferência: a rotação semanal de 22 variantes (`198..219`) deve ficar na camada de apresentação/seleção, usando o resultado do módulo apenas para vencedor/log. Se a pontuação precisar depender da variante, será necessário estender `ProvaContext` em frente futura.

## 3. Patch mínimo sugerido (gnu99, compatível com `-DBBB_SDL_STUB`)

```c
/* main.c */
#include "prova.h"

int main(int argc, char **argv) {
    /* ... inicializacao existente ... */
    if (!prova_init()) {
        return 1;
    }

    /* ... loop principal ... */

    prova_shutdown();
    return 0;
}

/* game.c */
#include "prova.h"

int game_run_leader_challenge(GameState *game, uint32_t seed, bool playable) {
    ProvaContext ctx;
    ProvaMode mode = playable ? PROVA_MODE_PLAYABLE : PROVA_MODE_SIMULATED;

    if (game == NULL) {
        return -1;
    }

    ctx = prova_run_on_game_ex(game, seed, false, mode);

    /* TODO: atribuir ctx.winner_id ao campo real de lider do jogo, se existir. */
    return ctx.winner_id;
}

/* Inferencia: rotacao semanal de 22 variantes (strings 198-219). */
static int prova_variant_string_for_week(int week) {
    int idx = week % 22;
    if (idx < 0) {
        idx += 22;
    }
    return 198 + idx;
}
```

A chamada de simulação fica fora de blocos específicos de SDL; renderização sob `-DBBB_SDL_STUB` permanece no-op no código existente.

## 4. Asserts de selftest nomeados para provar a ligação

```c
void test_prova_init_state_idle(void);
void test_prova_run_ex_finishes_and_sets_winner(void);
void test_prova_run_on_game_uses_passed_game(void);
void test_prova_play_sets_playable_mode(void);
void test_prova_update_returns_finished_after_run(void);
void test_prova_get_winner_name_matches_context(void);
void test_prova_write_log_contains_header(void);
void test_game_run_leader_challenge_calls_prova(void);
```

Exemplos de asserções:

```c
assert(prova_init() == true);
assert(prova_get_context()->state == PROVA_STATE_IDLE);
assert(prova_get_winner() == -1);

ProvaContext ctx = prova_run_ex(1234u, true, PROVA_MODE_SIMULATED);
assert(ctx.state == PROVA_STATE_FINISHED);
assert(prova_is_finished() == true);
assert(prova_update(0.0f) == true);

assert(prova_get_winner_name() != NULL);
assert(strstr(prova_get_log(), "PROVA DO LIDER") != NULL);
```