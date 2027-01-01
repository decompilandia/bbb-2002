# Relatório — Frente 17: Prova do Líder (prova-variantes)

## 1. Verificação contra código atual

Foram fornecidos apenas dois headers: `src/prova.h` e `src/paredao_screen.h`. O arquivo `src/prova.c` **não** foi incluído no contexto. O documento de análise (`analysis/f17/f17-prova-variantes.md`) é um relatório de design, não código executável.

No `src/prova.h` (linhas 1–87) a API está consistente:
- Tipos `ProvaMode`, `ProvaState`, `ProvaEntry`, `ProvaContext` totalmente definidos.
- Todas as funções declaradas no relatório de análise existem no header.
- `GAME_MAX_PARTICIPANTS` vem de `game.h` (incluído).
- `PROVA_LOG_SIZE = 8192` e buffers `name[32]`, `winner_name[32]`, `log[8192]` dimensionados.

**Nenhum bug concreto** (compilação, assinatura, tipo, buffer overflow óbvio) foi encontrado nos headers fornecidos. A ausência de campo `variant` em `ProvaContext` é **intencional** conforme a própria análise (inferência: rotação de 22 variantes — strings 198–219 — fica na camada de apresentação).

## 2. Selftest de regressão (C11, apenas APIs de `prova.h` e `game.h`)

```c
/* src/prova_selftest.c */
#include "prova.h"
#include "game.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>

static int failures = 0;

#define CHECK(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "FAIL: %s:%d: %s\n", __FILE__, __LINE__, msg); \
            failures++; \
        } \
    } while (0)

static void test_init_state_idle(void) {
    CHECK(prova_init() == true, "prova_init retorna true");
    const ProvaContext *ctx = prova_get_context();
    CHECK(ctx != NULL, "prova_get_context não nulo");
    CHECK(ctx->state == PROVA_STATE_IDLE, "estado inicial IDLE");
    CHECK(prova_get_winner() == -1, "vencedor inicial -1");
    CHECK(prova_get_winner_name() == NULL || strlen(prova_get_winner_name()) == 0, "nome vencedor vazio");
    CHECK(prova_is_finished() == false, "não finalizado no início");
}

static void test_run_ex_simulated(void) {
    ProvaContext ctx = prova_run_ex(0xC0FFEEu, true, PROVA_MODE_SIMULATED);
    CHECK(ctx.state == PROVA_STATE_FINISHED, "run_ex termina em FINISHED");
    CHECK(prova_is_finished() == true, "prova_is_finished true após run_ex");
    CHECK(prova_update(0.0f) == true, "prova_update retorna true quando finished");
    CHECK(prova_get_winner() >= 0, "vencedor válido após run_ex");
    CHECK(prova_get_winner_name() != NULL, "nome vencedor não nulo");
    CHECK(strlen(prova_get_winner_name()) > 0, "nome vencedor não vazio");
    const char *log = prova_get_log();
    CHECK(log != NULL, "log não nulo");
    CHECK(strstr(log, "PROVA DO LIDER") != NULL, "log contém cabeçalho esperado");
}

static void test_run_ex_playable(void) {
    ProvaContext ctx = prova_run_ex(0xBEEFu, true, PROVA_MODE_PLAYABLE);
    CHECK(ctx.state == PROVA_STATE_FINISHED, "playable também termina (headless)");
    CHECK(ctx.mode == PROVA_MODE_PLAYABLE, "modo playable preservado no contexto");
}

static void test_run_on_game_ex(void) {
    GameState *game = game_get_state();
    CHECK(game != NULL, "game_get_state disponível");
    ProvaContext ctx = prova_run_on_game_ex(game, 0xDEADu, true, PROVA_MODE_SIMULATED);
    CHECK(ctx.state == PROVA_STATE_FINISHED, "run_on_game_ex termina");
    CHECK(ctx.participant_count > 0, "participantes > 0");
    CHECK(ctx.participant_count <= GAME_MAX_PARTICIPANTS, "participantes dentro do limite");
    for (int i = 0; i < ctx.participant_count; i++) {
        CHECK(ctx.entries[i].participant_id >= 0, "participant_id válido");
        CHECK(strlen(ctx.entries[i].name) > 0, "nome participante não vazio");
    }
}

static void test_shortcut_functions(void) {
    int winner = prova_simulate(0x1234u);
    CHECK(winner >= 0, "prova_simulate retorna vencedor");
    CHECK(prova_get_winner() == winner, "prova_get_winner consistente com shortcut");

    winner = prova_play(0x5678u);
    CHECK(winner >= 0, "prova_play retorna vencedor");

    winner = prova_run(0x9ABCu, true);
    CHECK(winner >= 0, "prova_run retorna vencedor");

    winner = prova_run_leader_challenge(0xDEF0u, true);
    CHECK(winner >= 0, "prova_run_leader_challenge retorna vencedor");

    winner = prova_do_lider(0x1357u, true);
    CHECK(winner >= 0, "prova_do_lider retorna vencedor");
}

static void test_async_flow(void) {
    CHECK(prova_start_ex(0x2468u, true, PROVA_MODE_SIMULATED) == true, "prova_start_ex inicia");
    CHECK(prova_get_context()->state == PROVA_STATE_RUNNING, "estado RUNNING após start");
    /* headless: uma update deve finalizar */
    CHECK(prova_update(0.0f) == true, "prova_update finaliza em headless");
    CHECK(prova_is_finished() == true, "is_finished true");
    CHECK(prova_finish() >= 0, "prova_finish retorna vencedor");
}

static void test_reset_and_log_write(void) {
    prova_reset();
    CHECK(prova_get_context()->state == PROVA_STATE_IDLE, "reset volta a IDLE");
    CHECK(prova_get_winner() == -1, "vencedor resetado");

    /* prova_write_log requer FS; apenas testa que não crasha com path inválido */
    CHECK(prova_write_log("/tmp/bbb_prova_test.log") == true || prova_write_log("/tmp/bbb_prova_test.log") == false,
          "prova_write_log executa sem crash");
}

static void test_context_persistence(void) {
    ProvaContext ctx1 = prova_run_ex(0xABCDu, true, PROVA_MODE_SIMULATED);
    const ProvaContext *ctx_ptr = prova_get_context();
    CHECK(ctx_ptr != NULL, "contexto global acessível");
    CHECK(ctx_ptr->winner_id == ctx1.winner_id, "contexto global espelha último run_ex");
    CHECK(strcmp(ctx_ptr->winner_name, ctx1.winner_name) == 0, "nome vencedor espelhado");
    CHECK(ctx_ptr->seed == ctx1.seed, "seed espelhada");
    CHECK(ctx_ptr->mode == ctx1.mode, "mode espelhado");
}

int prova_selftest(void) {
    failures = 0;
    test_init_state_idle();
    test_run_ex_simulated();
    test_run_ex_playable();
    test_run_on_game_ex();
    test_shortcut_functions();
    test_async_flow();
    test_reset_and_log_write();
    test_context_persistence();
    printf("prova_selftest: %d falha(s)\n", failures);
    return failures;
}
```

## 3. Integração no build (sem alterar arquivos existentes)

Adicione `src/prova_selftest.c` ao `Makefile`/`CMakeLists.txt` e chame `prova_selftest()` no binário de teste. Compila com o mesmo comando do projeto:

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

**Resultado esperado:** `prova_selftest` retorna `0` (PASS) se a implementação em `prova.c` respeitar o contrato do header.