# rodada 31 - teste-headless-jogavel (nemotron)

TAREFA: src/selftest.c/.h com selftest_run(void) headless: inicia jogo, roda 700 ticks, forma paredao, elimina, salva e recarrega save conferindo igualdade, imprime PASS/FAIL por etapa e retorna 0 se tudo passar. Para ligar como --selftest no main.

---

```c
/* ===== src/selftest.h ===== */
#ifndef BBB_SELFTEST_H
#define BBB_SELFTEST_H

#ifdef __cplusplus
extern "C" {
#endif

int selftest_run(void);

#ifdef __cplusplus
}
#endif

#endif /* BBB_SELFTEST_H */


/* ===== src/selftest.c ===== */
#include "selftest.h"
#include "game.h"
#include "fsm.h"
#include "save.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int g_tests_passed = 0;
static int g_tests_failed = 0;

static void test_assert(int cond, const char *stage) {
    if (cond) {
        printf("PASS: %s\n", stage);
        g_tests_passed++;
    } else {
        printf("FAIL: %s\n", stage);
        g_tests_failed++;
    }
}

static void compare_game_state(const GameState *a, const GameState *b, const char *stage) {
    int eq = 1;
    if (a->current_day != b->current_day) eq = 0;
    if (a->current_phase != b->current_phase) eq = 0;
    if (a->day_tick != b->day_tick) eq = 0;
    if (a->participant_count != b->participant_count) eq = 0;
    if (a->active_participant_id != b->active_participant_id) eq = 0;
    if (a->voting.nominee_count != b->voting.nominee_count) eq = 0;
    if (a->voting.votes_cast != b->voting.votes_cast) eq = 0;
    if (a->voting.elimination_active != b->voting.elimination_active) eq = 0;
    if (a->game_flags != b->game_flags) eq = 0;
    if (a->paused != b->paused) eq = 0;
    for (int i = 0; i < a->voting.nominee_count; i++) {
        if (a->voting.nominees[i] != b->voting.nominees[i]) eq = 0;
    }
    for (int i = 0; i < a->participant_count; i++) {
        if (strcmp(a->participants[i].name, b->participants[i].name) != 0) eq = 0;
        if (a->participants[i].state != b->participants[i].state) eq = 0;
        if (a->participants[i].room_id != b->participants[i].room_id) eq = 0;
        if (a->participants[i].x != b->participants[i].x) eq = 0;
        if (a->participants[i].y != b->participants[i].y) eq = 0;
        if (a->participants[i].flags != b->participants[i].flags) eq = 0;
        if (a->participants[i].days_in_game != b->participants[i].days_in_game) eq = 0;
        if (a->participants[i].votes_received != b->participants[i].votes_received) eq = 0;
        if (a->participants[i].stamina != b->participants[i].stamina) eq = 0;
        if (a->participants[i].social != b->participants[i].social) eq = 0;
    }
    test_assert(eq, stage);
}

int selftest_run(void) {
    char save_path[256];
    GameState *state_before = NULL;
    GameState *state_after = NULL;

    printf("=== BBB 2002 Self-Test Start ===\n");

    /* 1. Initialize subsystems */
    test_assert(game_init(), "game_init");
    test_assert(fsm_init(), "fsm_init");

    /* 2. Start new game */
    game_start_new();
    test_assert(game_get_alive_count() == 0, "initial alive count zero");

    /* 3. Add participants (need at least 3 for paredão) */
    int ids[4];
    ids[0] = game_add_participant("Alice");
    ids[1] = game_add_participant("Bruno");
    ids[2] = game_add_participant("Carla");
    ids[3] = game_add_participant("Diego");
    test_assert(game_get_alive_count() == 4, "add 4 participants");

    /* 4. Run 700 ticks headless */
    fsm_run_simulation(700);
    test_assert(game_get_day() > 0, "day advanced after 700 ticks");

    /* 5. Force paredão voting (pick first 3 alive) */
    game_start_voting(ids[0], ids[1], ids[2]);
    test_assert(game_is_voting_active(), "voting active after start_voting");

    /* 6. Cast votes: each alive votes for first nominee */
    for (int i = 0; i < 4; i++) {
        game_cast_vote(ids[i], ids[0]);
    }
    test_assert(game_get_voting_results(NULL) >= 0, "voting results accessible");

    /* 7. Resolve elimination */
    int eliminated = game_resolve_elimination();
    test_assert(eliminated == ids[0], "correct participant eliminated");
    test_assert(game_get_alive_count() == 3, "alive count after elimination");

    /* 8. Save game */
    Save_MakeFilename(save_path, sizeof(save_path), ".");
    test_assert(Save_Save(save_path) == 0, "save game");

    /* Capture state before load */
    state_before = game_get_state();

    /* 9. Shutdown and re-init to simulate fresh load */
    fsm_shutdown();
    game_shutdown();
    test_assert(game_init(), "game_init after shutdown");
    test_assert(fsm_init(), "fsm_init after shutdown");

    /* 10. Load game */
    test_assert(Save_Load(save_path) == 0, "load game");

    /* 11. Compare state */
    state_after = game_get_state();
    compare_game_state(state_before, state_after, "save/load state equality");

    /* 12. Cleanup */
    fsm_shutdown();
    game_shutdown();

    printf("=== Summary: %d passed, %d failed ===\n", g_tests_passed, g_tests_failed);
    return g_tests_failed == 0 ? 0 : 1;
}
```

**Integração (≤10 linhas):**  
1. Inclua `selftest.h` no `main.c`.  
2. No `main()`, antes do loop principal, verifique `if (argc>1 && strcmp(argv[1],"--selftest")==0) return selftest_run();`.  
3. Compile normalmente: `selftest.c` usa apenas APIs expostas nos headers fornecidos.  
4. Rode `./bbb2002 --selftest`; retorna 0 se tudo passar, 1 caso contrário.  
5. O teste cria save no diretório corrente (`Save_MakeFilename`); apague `savegame.*` após rodar se desejar.
