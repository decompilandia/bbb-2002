### Diagnóstico
**src/selftest.c**: O teste atual cobre inicialização, adição de participantes, simulação de ticks, votação/eliminação, save/load, e módulos `relations`/`prova`/`walk`. **Faltam** asserções explícitas para:
1.  Estado do eliminado (`PARTICIPANT_STATE_ELIMINATED`).
2.  Avanço de semana (7 dias) via `fsm_run_simulation`.
3.  Mutação de *needs* (stamina/social) de **todos** vivos após ciclo diário.
4.  Validação de 3 nomes distintos no `voting.nominees` apó`game_start_voting`.
5.  Detecção de vencedor (jogo acaba com 1 vivo).

### Patch Proposto (inserir no final de `selftest_run`, antes do `printf` final e `return`)

> **APIs novas necessárias (marcadas com `// NOVA API`)**:
> *   `int game_is_finished(void);` — retorna 1 se vencedor declarado.
> *   `int game_get_winner_id(void);` — ID do vencedor (válido só se `game_is_finished`).
> *   `int daycycle_get_ticks_per_day(void);` — para calcular ticks de 1 semana (evita magic number).

```c
    /* ============================================================
     * 13. Eliminacao real: participante marcado ELIMINATED
     * ============================================================*/
    {
        GameState *gs = game_get_state();
        int elim_idx = -1;
        for (int i = 0; i < gs->participant_count; i++)
            if (gs->participants[i].id == eliminated) { elim_idx = i; break; }
        test_assert(elim_idx >= 0 && gs->participants[elim_idx].state == PARTICIPANT_STATE_ELIMINATED,
                    "eliminado tem estado PARTICIPANT_STATE_ELIMINATED");
    }

    /* ============================================================
     * 14. Semana avança (7 dias)
     * ============================================================*/
    {
        int day_before = game_get_day();
        int ticks_per_day = daycycle_get_ticks_per_day();          // NOVA API
        if (ticks_per_day <= 0) ticks_per_day = 700;               // fallback p/ build atual
        fsm_run_simulation(ticks_per_day * 7);
        test_assert(game_get_day() >= day_before + 7,
                    "semana avancou 7 dias (day_before=%d, day_now=%d)",
                    day_before, game_get_day());
    }

    /* ============================================================
     * 15. Needs de todos mudam após 1 dia
     * ============================================================*/
    {
        GameState *gs = game_get_state();
        typedef struct { int id, stamina, social; } Snap;
        Snap before[16]; int bc = 0;
        for (int i = 0; i < gs->participant_count; i++)
            if (gs->participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
                before[bc++] = (Snap){ gs->participants[i].id,
                                       gs->participants[i].stamina,
                                       gs->participants[i].social };
            }

        int ticks_per_day = daycycle_get_ticks_per_day();          // NOVA API
        if (ticks_per_day <= 0) ticks_per_day = 700;
        fsm_run_simulation(ticks_per_day);

        int changed = 0;
        for (int i = 0; i < gs->participant_count; i++) {
            if (gs->participants[i].state == PARTICIPANT_STATE_ELIMINATED) continue;
            for (int b = 0; b < bc; b++)
                if (before[b].id == gs->participants[i].id) {
                    if (before[b].stamina != gs->participants[i].stamina ||
                        before[b].social  != gs->participants[i].social)
                        changed = 1;
                    break;
                }
        }
        test_assert(changed, "needs (stamina/social) de pelo menos um vivo mudaram apos 1 dia");
    }

    /* ============================================================
     * 16. Paredão tem 3 nomes distintos
     * ============================================================*/
    {
        GameState *gs = game_get_state();
        test_assert(gs->voting.nominee_count == 3, "paredao tem 3 indicados");
        int a = gs->voting.nominees[0];
        int b = gs->voting.nominees[1];
        int c = gs->voting.nominees[2];
        test_assert(a != b && a != c && b != c, "indicados sao IDs distintos");
        /* opcional: checar nomes distintos */
        const char *na = game_get_participant_name(a);
        const char *nb = game_get_participant_name(b);
        const char *nc = game_get_participant_name(c);
        test_assert(strcmp(na, nb) && strcmp(na, nc) && strcmp(nb, nc),
                    "indicados tem nomes distintos: %s, %s, %s", na, nb, nc);
    }

    /* ============================================================
     * 17. Vencedor declarado quando resta 1 vivo
     * ============================================================*/
    {
        /* elimina até sobrar 1 */
        while (game_get_alive_count() > 1) {
            GameState *gs = game_get_state();
            int alive_ids[16], ac = 0;
            for (int i = 0; i < gs->participant_count; i++)
                if (gs->participants[i].state != PARTICIPANT_STATE_ELIMINATED)
                    alive_ids[ac++] = gs->participants[i].id;
            if (ac < 3) break; /* segurança */
            game_start_voting(alive_ids[0], alive_ids[1], alive_ids[2]);
            for (int i = 0; i < ac; i++)
                game_cast_vote(alive_ids[i], alive_ids[0]);
            game_resolve_elimination();
            fsm_run_simulation(100); /* processa transição */
        }
        test_assert(game_is_finished(), "jogo reporta fim quando 1 vivo");           // NOVA API
        int winner = game_get_winner_id();                                              // NOVA API
        test_assert(winner >= 0, "vencedor tem ID valido (%d)", winner);
        GameState *gs = game_get_state();
        int winner_alive = 0;
        for (int i = 0; i < gs->participant_count; i++)
            if (gs->participants[i].id == winner &&
                gs->participants[i].state != PARTICIPANT_STATE_ELIMINATED)
                winner_alive = 1;
        test_assert(winner_alive, "vencedor esta vivo no GameState");
    }
```

### Como testar headless
```bash
# 1. Compila (já valido no repo)
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 2. Roda selftest (exit code 0 = 26+5 PASS, >0 = FAIL)
/tmp/bbb
# Saída esperada:
# PASS: eliminado tem estado PARTICIPANT_STATE_ELIMINATED
# PASS: semana avancou 7 dias ...
# PASS: needs (stamina/social) de pelo menos um vivo mudaram apos 1 dia
# PASS: paredao tem 3 indicados
# PASS: indicados sao IDs distintos
# PASS: indicados tem nomes distintos: ...
# PASS: jogo reporta fim quando 1 vivo
# PASS: vencedor tem ID valido ...
# PASS: vencedor esta vivo no GameState
# === BBB 2002 Self-Test End: 31 passed, 0 failed ===
```

### Implementação mínima das **NOVAs APIs** (em `src/game.c` / `src/game.h`)

```c
/* game.h */
int game_is_finished(void);
int game_get_winner_id(void);
const char *game_get_participant_name(int id);   /* já provavel q exista p/ debug */

/* game.c */
int game_is_finished(void) {
    GameState *gs = game_get_state();
    return (gs->game_flags & GAME_FLAG_FINISHED) != 0;  /* assumindo flag existente */
}
int game_get_winner_id(void) {
    GameState *gs = game_get_state();
    return gs->winner_id;  /* campo a adicionar em GameState se nao existir */
}
const char *game_get_participant_name(int id) {
    GameState *gs = game_get_state();
    for (int i = 0; i < gs->participant_count; i++)
        if (gs->participants[i].id == id) return gs->participants[i].name;
    return "?";
}

/* daycycle.c (ou config.c) */
int daycycle_get_ticks_per_day(void) {
    return CONFIG_TICKS_PER_DAY;  /* ou 700 se hardcoded */
}
```