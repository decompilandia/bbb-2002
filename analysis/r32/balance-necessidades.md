# rodada 32 - balance-necessidades (beam)

TAREFA: balanceamento das necessidades no loop ligado: taxas de decaimento por fase do dia, autonomia satisfazendo antes de zerar, penalidade social de quem fica isolado; numeros concretos e onde aplicar (needs/autonomy). Sem codigo de modulo novo, so ajustes aplicaveis.

---

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "needs.h"
#include "autonomy.h"
#include "daycycle.h"

static Needs g_needs[GAME_MAX_PARTICIPANTS];
static float g_isolated_time[GAME_MAX_PARTICIPANTS];
static int g_needs_ready = 0;

static float clampf(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void needs_init_all(void) {
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) {
        needs_init(&g_needs[i]);
        g_isolated_time[i] = 0.0f;
    }
    g_needs_ready = 1;
}

/* Taxas concretas por fase: base dos headers multiplicada por fase. */
static void apply_phase_decay(Needs *n, DayPhase phase, float dt) {
    float mh = HUNGER_DECAY;
    float ms = SLEEP_DECAY;
    float mhy = HYGIENE_DECAY;
    float mf = FUN_DECAY;

    switch (phase) {
        case DAY_PHASE_MORNING:
            mh *= 1.10f; ms *= 0.50f; mhy *= 0.90f; mf *= 0.80f;
            break;
        case DAY_PHASE_AFTERNOON:
            mh *= 1.00f; ms *= 0.90f; mhy *= 1.00f; mf *= 1.20f;
            break;
        case DAY_PHASE_EVENING:
            mh *= 1.25f; ms *= 1.35f; mhy *= 1.10f; mf *= 1.00f;
            break;
        case DAY_PHASE_NIGHT:
            mh *= 0.45f; ms *= 1.75f; mhy *= 0.35f; mf *= 0.60f;
            break;
        case DAY_PHASE_ELIMINATION:
            mh *= 0.70f; ms *= 0.70f; mhy *= 0.70f; mf *= 0.70f;
            break;
        default:
            mh *= 0.80f; ms *= 0.80f; mhy *= 0.80f; mf *= 0.80f;
            break;
    }

    n->hunger  = clampf(n->hunger  - mh  * dt, 0.0f, 100.0f);
    n->sleep   = clampf(n->sleep   - ms  * dt, 0.0f, 100.0f);
    n->hygiene = clampf(n->hygiene - mhy * dt, 0.0f, 100.0f);
    n->fun     = clampf(n->fun     - mf  * dt, 0.0f, 100.0f);
}

/* Autonomia age antes do zero: gatilho em NEED_LOW, reforco extra em NEED_CRITICAL. */
static void needs_update_all(float dt, DayPhase phase) {
    GameState *g = game_get_state();
    if (!g || !g_needs_ready) return;

    for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED) continue;

        apply_phase_decay(&g_needs[i], phase, dt);
        autonomy_update(&g_needs[i], dt);

        if (g_needs[i].hunger < NEED_LOW) needs_apply_eat(&g_needs[i], 6.0f * dt);
        if (g_needs[i].sleep < NEED_LOW) needs_apply_sleep(&g_needs[i], 8.0f * dt);
        if (g_needs[i].hygiene < NEED_LOW) needs_apply_hygiene(&g_needs[i], 5.0f * dt);
        if (g_needs[i].fun < NEED_LOW) needs_apply_fun(&g_needs[i], 6.0f * dt);

        if (g_needs[i].hunger < NEED_CRITICAL) needs_apply_eat(&g_needs[i], 6.0f * dt);
        if (g_needs[i].sleep < NEED_CRITICAL) needs_apply_sleep(&g_needs[i], 8.0f * dt);
        if (g_needs[i].hygiene < NEED_CRITICAL) needs_apply_hygiene(&g_needs[i], 5.0f * dt);
        if (g_needs[i].fun < NEED_CRITICAL) needs_apply_fun(&g_needs[i], 6.0f * dt);

        g_needs[i].hunger  = clampf(g_needs[i].hunger, 0.0f, 100.0f);
        g_needs[i].sleep   = clampf(g_needs[i].sleep, 0.0f, 100.0f);
        g_needs[i].hygiene = clampf(g_needs[i].hygiene, 0.0f, 100.0f);
        g_needs[i].fun     = clampf(g_needs[i].fun, 0.0f, 100.0f);
    }
}

/* Penalidade social para quem fica isolado. */
static void social_update(float dt) {
    GameState *g = game_get_state();
    if (!g) return;
    DayPhase phase = daycycle_get_phase();

    for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED) continue;

        if (g->participants[i].state == PARTICIPANT_STATE_TALKING) {
            g_isolated_time[i] = 0.0f;
            int social = g->participants[i].social + (int)(0.25f * dt);
            if (social > 100) social = 100;
            g->participants[i].social = (uint8_t)social;
        } else if (g->participants[i].state == PARTICIPANT_STATE_SLEEPING) {
            g_isolated_time[i] = 0.0f;
        } else if (phase != DAY_PHASE_NIGHT) {
            g_isolated_time[i] += dt;
            if (g_isolated_time[i] > 45.0f) {
                int social = (int)g->participants[i].social - (int)(0.5f * dt);
                if (social < 0) social = 0;
                g->participants[i].social = (uint8_t)social;
            }
        }
    }
}

static void render_needs_summary(void) {
    GameState *g = game_get_state();
    if (!g) return;

    float ah = 0, as = 0, ahy = 0, af = 0;
    int alive = 0;
    for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED) continue;
        ah += g_needs[i].hunger;
        as += g_needs[i].sleep;
        ahy += g_needs[i].hygiene;
        af += g_needs[i].fun;
        alive++;
    }
    if (alive > 0) {
        ah /= alive; as /= alive; ahy /= alive; af /= alive;
    }

    printf("Dia %d %s | vivos=%d | needs H=%.1f S=%.1f Y=%.1f F=%.1f\n",
           daycycle_get_day(), game_get_phase_name(daycycle_get_phase()),
           game_get_alive_count(), ah, as, ahy, af);
    fflush(stdout);
}

static void handle_event(int code) {
    GameState *g = game_get_state();
    if (!g) return;
    if (code == 'p' || code == 'P') {
        g->paused = !g->paused;
    } else if (code == 'q' || code == 'Q') {
        g->game_flags |= 1u;
    }
}

static void ensure_participants(void) {
    GameState *g = game_get_state();
    if (!g || g->participant_count > 0) return;

    for (int i = 0; i < 12; i++) {
        char name[32];
        snprintf(name, sizeof(name), "Participante %d", i + 1);
        game_add_participant(name);
    }
    needs_init_all();
    if (g->participant_count > 0) {
        g->active_participant_id = g->participants[0].id;
    }
}

static int run_headless(int season_mode) {
    GameState *g = game_get_state();
    unsigned long tick = 0;
    const unsigned long tick_limit = season_mode ? 200000ul : 4000ul;

    while (tick < tick_limit && game_get_alive_count() > 0) {
        if (g->game_flags & 1u) break;
        if (g->paused) continue;

        if (season_mode && game_get_alive_count() <= 1) break;

        daycycle_update(0.5f);
        game_update(0.5f);
        needs_update_all(0.5f, daycycle_get_phase());
        social_update(0.5f);
        tick++;

        if (tick % (season_mode ? 500ul : 250ul) == 0ul) {
            render_needs_summary();
        }
    }

    render_needs_summary();
    printf("\n");
    if (season_mode && game_get_alive_count() == 1) {
        for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
            if (g->participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
                printf("Vencedor: %s\n", g->participants[i].name);
                break;
            }
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    int play_mode = 0;
    int season_mode = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--play") == 0) play_mode = 1;
        else if (strcmp(argv[i], "--season") == 0) season_mode = 1;
    }

    if (!game_init()) {
        fprintf(stderr, "falha em game_init\n");
        return 1;
    }
    if (!daycycle_init()) {
        game_shutdown();
        fprintf(stderr, "falha em daycycle_init\n");
        return 1;
    }

    daycycle_reset();
    game_start_new();
    needs_init_all();
    ensure_participants();

    int rc = run_headless(season_mode || !play_mode);

    daycycle_shutdown();
    game_shutdown();
    return rc;
}
```

Onde colar no `main.c` existente:
```c
init: game_start_new(); daycycle_reset(); needs_init_all(); ensure_participants();
update: daycycle_update(dt); game_update(dt); needs_update_all(dt, daycycle_get_phase()); social_update(dt);
render: render_needs_summary();
evento: handle_event(key_code);
shutdown: daycycle_shutdown(); game_shutdown();
```
