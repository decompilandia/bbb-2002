# rodada 32 - play-headless-integrado (beam)

TAREFA: reescreva o corpo do --play headless usando os modulos ligados (daycycle, walk, autonomy, relations, prova, eventlog) em vez de movimento aleatorio solto, mantendo saida em texto por tick/dia e paredao semanal ate restar 1 ou acabar os ticks.

---

```c
/* Cole esta funcao em src/main.c (acima de main). */

#include "game.h"
#include "needs.h"
#include "daycycle.h"
#include "walk.h"
#include "autonomy.h"
#include "relations.h"
#include "eventlog.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Needs bbb_headless_needs[GAME_MAX_PARTICIPANTS];

static int bbb_alive_ids(int *ids) {
    int n = 0;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) {
        Participant *p = game_get_participant(i);
        if (p && p->state != PARTICIPANT_STATE_ELIMINATED &&
            p->state != PARTICIPANT_STATE_DYING) {
            ids[n++] = i;
        }
    }
    return n;
}

static int bbb_collect_nominees(int *nominees) {
    int ids[GAME_MAX_PARTICIPANTS];
    int n = bbb_alive_ids(ids);
    if (n <= 1) return 0;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            Participant *a = game_get_participant(ids[i]);
            Participant *b = game_get_participant(ids[j]);
            if (b && a && b->social < a->social) {
                int t = ids[i]; ids[i] = ids[j]; ids[j] = t;
            }
        }

    int count = (n < 3) ? n : 3;
    for (int i = 0; i < count; i++) nominees[i] = ids[i];
    for (int i = count; i < 3; i++) nominees[i] = -1;
    return count;
}

static void bbb_do_paredao(int day) {
    int nominees[3];
    int ncount = bbb_collect_nominees(nominees);
    if (ncount < 2) return;

    game_start_voting(nominees[0], nominees[1], nominees[2]);

    int ids[GAME_MAX_PARTICIPANTS];
    int alive = bbb_alive_ids(ids);
    for (int i = 0; i < alive; i++) {
        int target = relations_cast_paredao_vote(ids[i], nominees, ncount);
        if (target >= 0) game_cast_vote(ids[i], target);
    }

    int eliminated = game_resolve_elimination();
    if (eliminated >= 0 && eliminated < GAME_MAX_PARTICIPANTS) {
        Participant *p = game_get_participant(eliminated);
        if (p) {
            char name[32];
            snprintf(name, sizeof(name), "%s", p->name[0] ? p->name : "participante");
            if (p->state != PARTICIPANT_STATE_ELIMINATED) game_remove_participant(eliminated);
            float t = daycycle_get_time();
            int hour = (int)t;
            if (hour < 0 || hour > 23) {
                float d = daycycle_get_day_time();
                hour = (int)(d * 24.0f);
                if (hour < 0) hour = 0;
                if (hour > 23) hour = 23;
            }
            eventlog_addf(day, hour, "Paredao: eliminado %s", name);
            printf("PAREDAO dia %d: eliminado %s (id=%d)\n", day, name, eliminated);
        }
    }
}

int bbb_run_play_headless(int argc, char **argv) {
    int max_ticks = 2000;
    int max_days = 100;
    float dt = 1.0f;
    int quiet = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--ticks") && i + 1 < argc) max_ticks = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--days") && i + 1 < argc) max_days = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--dt") && i + 1 < argc) dt = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--quiet")) quiet = 1;
    }
    if (max_ticks < 1) max_ticks = 1;
    if (max_days < 1) max_days = 1;
    if (dt <= 0.0f) dt = 1.0f;

    if (!game_init()) return 1;
    game_start_new();

    if (!daycycle_init()) { game_shutdown(); return 1; }
    if (!relations_init()) { daycycle_shutdown(); game_shutdown(); return 1; }
    if (!eventlog_init()) { relations_shutdown(); daycycle_shutdown(); game_shutdown(); return 1; }

    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&bbb_headless_needs[i]);

    if (game_get_state()->participant_count == 0) {
        const char *names[] = {
            "A", "B", "C", "D", "E", "F", "G", "H",
            "I", "J", "K", "L"
        };
        for (int i = 0; i < 12; i++) game_add_participant(names[i]);
    }
    relations_reset();
    daycycle_reset();
    eventlog_clear();

    int last_day = -1;
    DayPhase last_phase = DAY_PHASE_COUNT;
    int paredao_pending = 0;
    int last_paredao_day = -1;
    int tick = 0;

    while (tick < max_ticks && game_get_alive_count() > 1 && daycycle_get_day() <= max_days) {
        DayPhase phase = daycycle_get_phase();
        int day = daycycle_get_day();

        if (day != last_day) {
            last_day = day;
            paredao_pending = game_is_paredao_day();
            eventlog_addf(day, 0, "Inicio do dia %d", day);
            if (!quiet) printf("=== DIA %d ===\n", day);
        }

        daycycle_update(dt);
        game_update(dt);

        /* Mantem o estado do jogo sincronizado com o relogio do daycycle. */
        while (game_get_day() < daycycle_get_day() && game_get_day() < 100000)
            game_advance_day();
        phase = daycycle_get_phase();
        if (game_get_phase() != phase) {
            int guard = 0;
            while (game_get_phase() != phase && guard++ < DAY_PHASE_COUNT + 4)
                game_advance_phase();
        }
        day = daycycle_get_day();
        phase = daycycle_get_phase();

        /* Necessidades, autonomia e movimento por hotspot de necessidade. */
        for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) {
            Participant *p = game_get_participant(i);
            if (!p || p->state == PARTICIPANT_STATE_ELIMINATED ||
                p->state == PARTICIPANT_STATE_DYING) continue;
            needs_update(&bbb_headless_needs[i], dt);
            autonomy_update(&bbb_headless_needs[i], dt);

            int urgent = needs_get_urgent(&bbb_headless_needs[i]);
            int tx = 320, ty = 240;
            if (urgent == 0) { tx = 520; ty = 260; }      /* fome: cozinha */
            else if (urgent == 1) { tx = 120; ty = 400; } /* sono: quarto */
            else if (urgent == 2) { tx = 60; ty = 220; }  /* higiene: banho */
            else { tx = 300; ty = 120; }                  /* diversao: sala */
            walk_order(i, tx, ty);
        }
        walk_update(dt);

        /* Relacoes: conversas entre participantes proximos. */
        if (tick % 60 == 0) {
            int ids[GAME_MAX_PARTICIPANTS];
            int alive = bbb_alive_ids(ids);
            for (int a = 0; a < alive; a++)
                for (int b = a + 1; b < alive; b++) {
                    Participant *pa = game_get_participant(ids[a]);
                    Participant *pb = game_get_participant(ids[b]);
                    if (!pa || !pb) continue;
                    int dx = pa->x - pb->x;
                    int dy = pa->y - pb->y;
                    if (dx * dx + dy * dy < 900)
                        relations_talk(ids[a], ids[b]);
                }
        }

        if (phase != last_phase) {
            float t = daycycle_get_time();
            int hour = (int)t;
            if (hour < 0 || hour > 23) {
                float d = daycycle_get_day_time();
                hour = (int)(d * 24.0f);
                if (hour < 0) hour = 0;
                if (hour > 23) hour = 23;
            }
            eventlog_addf(day, hour, "Fase: %s", game_get_phase_name(phase));
            last_phase = phase;
        }

        if (paredao_pending && !game_is_voting_active() && last_paredao_day != day) {
            if (phase == DAY_PHASE_ELIMINATION || phase == DAY_PHASE_NIGHT ||
                phase == DAY_PHASE_EVENING || day != last_day) {
                bbb_do_paredao(day);
                last_paredao_day = day;
                paredao_pending = 0;
            }
        }

        if (!quiet) {
            float t = daycycle_get_time();
            int hour = (int)t;
            if (hour < 0 || hour > 23) hour = 0;
            printf("[tick %4d] dia %d %02d:00 %-12s vivos=%d\n",
                   tick, day, hour, game_get_phase_name(phase), game_get_alive_count());
        }

        tick++;
    }

    eventlog_dump_text("eventlog.txt");

    if (!quiet) {
        printf("FIM: ticks=%d dias=%d vivos=%d\n", tick, daycycle_get_day(),
               game_get_alive_count());
    }

    eventlog_shutdown();
    relations_shutdown();
    daycycle_shutdown();
    game_shutdown();
    return 0;
}
```

```c
/* Onde colar (maximo 10 linhas): */
/* 1. Em src/main.c, acima de main(), cole a funcao bbb_run_play_headless acima. */
/* 2. No loop de argumentos de main(), substitua o branch --play por: */
if (!strcmp(argv[i], "--play") || !strcmp(argv[i], "--season")) return bbb_run_play_headless(argc, argv);
/* 3. Nao altere o restante do main; a funcao cuida de init/update/eventos/shutdown. */
```
