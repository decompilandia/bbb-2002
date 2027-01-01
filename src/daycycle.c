/* src/daycycle.c */
#include "daycycle.h"
#include "game.h"
#include "party.h"
#include "bigfone.h"
#include "angel.h"

#include <math.h>
#include <string.h>

#define DAY_SECONDS 240.0f
#define PHASE_SECONDS 60.0f
#define MAX_CALLBACKS 16

typedef struct {
    DaycycleEventCallback cb;
    void *user;
    bool used;
} CallbackSlot;

static CallbackSlot callbacks[MAX_CALLBACKS];
static bool triggered[DAYCYCLE_EVENT_COUNT];
static float day_time = 0.0f;

static void fire_event(DaycycleEvent event)
{
    GameState *gs = game_get_state();
    int day = (gs && gs->current_day > 0) ? gs->current_day : 1;
    DayPhase phase = (gs) ? gs->current_phase : DAY_PHASE_MORNING;

    for (int i = 0; i < MAX_CALLBACKS; i++) {
        if (callbacks[i].used && callbacks[i].cb != NULL) {
            callbacks[i].cb(event, day, phase, callbacks[i].user);
        }
    }
}

static void reset_triggered(void)
{
    memset(triggered, 0, sizeof(triggered));
}

static void set_phase(DayPhase phase)
{
    GameState *gs = game_get_state();
    if (gs) {
        gs->current_phase = phase;
    }
}

static void trigger_scheduled(DayPhase phase)
{
    GameState *gs = game_get_state();
    if (!gs) {
        return;
    }

    int day = (gs->current_day > 0) ? gs->current_day : 1;
    int limit = gs->participant_count;
    if (limit < 0) limit = 0;
    if (limit > GAME_MAX_PARTICIPANTS) limit = GAME_MAX_PARTICIPANTS;

    if (!triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] &&
        ((day == 1 && phase == DAY_PHASE_AFTERNOON) ||
         (day > 7 && game_get_day_of_week() == 4 && phase == DAY_PHASE_MORNING))) {
        triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] = true;
        fire_event(DAYCYCLE_EVENT_LEADER_CHALLENGE);
    }

    if (!triggered[DAYCYCLE_EVENT_NOMINATION] &&
        game_get_day_of_week() == 6 && phase == DAY_PHASE_AFTERNOON) {
        triggered[DAYCYCLE_EVENT_NOMINATION] = true;
        fire_event(DAYCYCLE_EVENT_NOMINATION);
    }

    if (!triggered[DAYCYCLE_EVENT_PAREDAO] &&
        game_is_paredao_day() && phase == DAY_PHASE_AFTERNOON) {
        triggered[DAYCYCLE_EVENT_PAREDAO] = true;
        fire_event(DAYCYCLE_EVENT_PAREDAO);
    }

    if (!triggered[DAYCYCLE_EVENT_ELIMINATION] &&
        day > 1 && game_get_day_of_week() == 2 && phase == DAY_PHASE_NIGHT) {
        triggered[DAYCYCLE_EVENT_ELIMINATION] = true;
        fire_event(DAYCYCLE_EVENT_ELIMINATION);
    }

    /* INFERENCIA MARCADA (relatorios fidelidade-festa/bigfone/anjo):
     * as strings originais nao provam gatilho, duracao ou efeito destes
     * eventos. Os horarios abaixo sao apenas a grade semanal reconstruida;
     * nao ha texto novo nem numero de gameplay inventado aqui. */
    int dow = game_get_day_of_week();
    if (!triggered[DAYCYCLE_EVENT_FESTA] &&
        dow == 6 && phase == DAY_PHASE_NIGHT) {
        triggered[DAYCYCLE_EVENT_FESTA] = true;
        if (party_start(day, 0)) {
            for (int i = 0; i < limit; i++) {
                if (game_is_participant_active(i)) {
                    party_add_guest(i);
                }
            }
        }
        fire_event(DAYCYCLE_EVENT_FESTA);
    }

    if (!triggered[DAYCYCLE_EVENT_BIGFONE] &&
        dow == 3 && phase == DAY_PHASE_EVENING) {
        triggered[DAYCYCLE_EVENT_BIGFONE] = true;
        int hour = ((int)(day_time / 10.0f) + 6) % 24;
        bigfone_ring(day, hour, 0);
        fire_event(DAYCYCLE_EVENT_BIGFONE);
    }

    if (!triggered[DAYCYCLE_EVENT_ANGEL] &&
        dow == 6 && phase == DAY_PHASE_AFTERNOON) {
        triggered[DAYCYCLE_EVENT_ANGEL] = true;
        int alive[GAME_MAX_PARTICIPANTS];
        int count = 0;
        for (int i = 0; i < limit; i++) {
            if (game_is_participant_active(i)) {
                alive[count++] = i;
            }
        }
        if (count > 0) {
            angel_grant(alive[day % count], day);
        }
        fire_event(DAYCYCLE_EVENT_ANGEL);
    }
}

static DayPhase phase_for_boundary(float boundary)
{
    if (boundary <= 60.0f) {
        return DAY_PHASE_AFTERNOON;
    }
    if (boundary <= 120.0f) {
        return DAY_PHASE_EVENING;
    }
    if (boundary <= 180.0f) {
        return DAY_PHASE_NIGHT;
    }
    return DAY_PHASE_MORNING;
}

bool daycycle_init(void)
{
    memset(callbacks, 0, sizeof(callbacks));
    reset_triggered();
    day_time = 0.0f;
    party_shutdown();
    party_init();
    bigfone_shutdown();
    bigfone_init();
    angel_shutdown();
    angel_init();

    if (!game_get_state()) {
        game_init();
    }

    GameState *gs = game_get_state();
    if (gs) {
        if (gs->current_day <= 0) {
            gs->current_day = 1;
        }
        gs->current_phase = DAY_PHASE_MORNING;
        gs->day_tick = 0;
    }

    return true;
}

void daycycle_shutdown(void)
{
    memset(callbacks, 0, sizeof(callbacks));
    reset_triggered();
    day_time = 0.0f;
    party_shutdown();
    bigfone_shutdown();
    angel_shutdown();
}

void daycycle_reset(void)
{
    reset_triggered();
    day_time = 0;
    party_end();
    bigfone_clear();
    angel_clear();
    GameState *g = game_get_state();
    if (g) { g->day_tick = 0; g->current_phase = DAY_PHASE_MORNING; }
}

void daycycle_restore(void)
{
    reset_triggered();
    GameState *g = game_get_state();
    day_time = g ? (float)g->day_tick : 0;
    if (day_time < 0 || day_time >= DAY_SECONDS) day_time = 0;
    set_phase(day_time>=180?DAY_PHASE_NIGHT:day_time>=120?DAY_PHASE_EVENING:
              day_time>=60?DAY_PHASE_AFTERNOON:DAY_PHASE_MORNING);
}

void daycycle_update(float dt)
{
    if (!isfinite(dt)) return;
    if (dt <= 0.0f) {
        GameState *gs = game_get_state();
        if (gs) {
            gs->day_tick = (int)day_time;
        }
        return;
    }

    GameState *gs = game_get_state();
    if (!gs) {
        return;
    }

    float remaining = dt;

    while (remaining > 0.0f) {
        float boundary;

        if (day_time < 60.0f) {
            boundary = 60.0f;
        } else if (day_time < 120.0f) {
            boundary = 120.0f;
        } else if (day_time < 180.0f) {
            boundary = 180.0f;
        } else {
            boundary = DAY_SECONDS;
        }

        float step = boundary - day_time;
        if (step <= 0.0f) {
            step = PHASE_SECONDS;
        }
        if (step > remaining) {
            step = remaining;
        }

        day_time += step;
        remaining -= step;

        if (day_time >= boundary - 0.001f) {
            if (boundary < DAY_SECONDS) {
                day_time = boundary;
                DayPhase next_phase = phase_for_boundary(boundary);
                set_phase(next_phase);
                trigger_scheduled(next_phase);
            } else {
                game_advance_day();
                gs = game_get_state();
                if (gs && gs->current_day <= 0) {
                    gs->current_day = 1;
                }
                /* Inferencia marcada: festa e toque terminam na virada do dia. */
                party_end();
                bigfone_clear();
                day_time = 0.0f;
                reset_triggered();
                set_phase(DAY_PHASE_MORNING);
                trigger_scheduled(DAY_PHASE_MORNING);
            }
        }
    }

    gs = game_get_state();
    if (gs) {
        gs->day_tick = (int)day_time;
    }
}

int daycycle_register_callback(DaycycleEventCallback cb, void *user_data)
{
    if (cb == NULL) {
        return -1;
    }

    for (int i = 0; i < MAX_CALLBACKS; i++) {
        if (!callbacks[i].used) {
            callbacks[i].cb = cb;
            callbacks[i].user = user_data;
            callbacks[i].used = true;
            return i;
        }
    }

    return -1;
}

void daycycle_unregister_callback(DaycycleEventCallback cb, void *user_data)
{
    for (int i = 0; i < MAX_CALLBACKS; i++) {
        if (callbacks[i].used && callbacks[i].cb == cb && callbacks[i].user == user_data) {
            callbacks[i].used = false;
            callbacks[i].cb = NULL;
            callbacks[i].user = NULL;
        }
    }
}

void daycycle_set_callback(DaycycleEventCallback cb, void *user_data)
{
    for (int i = 0; i < MAX_CALLBACKS; i++) {
        callbacks[i].used = false;
        callbacks[i].cb = NULL;
        callbacks[i].user = NULL;
    }

    if (cb != NULL) {
        daycycle_register_callback(cb, user_data);
    }
}

void daycycle_set_event_callback(DaycycleEventCallback cb, void *user_data)
{
    daycycle_set_callback(cb, user_data);
}

void daycycle_emit(DaycycleEvent event)
{
    if (event >= 0 && event < DAYCYCLE_EVENT_COUNT) {
        fire_event(event);
    }
}

DayPhase daycycle_get_phase(void)
{
    GameState *gs = game_get_state();
    if (!gs) return DAY_PHASE_MORNING;
    DayPhase p = gs->current_phase;
    return (p >= DAY_PHASE_MORNING && p <= DAY_PHASE_NIGHT) ? p : DAY_PHASE_MORNING;
}

int daycycle_get_day(void)
{
    GameState *gs = game_get_state();
    return (gs && gs->current_day > 0) ? gs->current_day : 1;
}

float daycycle_get_time(void)
{
    return day_time;
}

float daycycle_get_day_time(void)
{
    return day_time;
}

const char *daycycle_get_event_name(DaycycleEvent event)
{
    switch (event) {
        case DAYCYCLE_EVENT_LEADER_CHALLENGE: return "prova_do_lider";
        case DAYCYCLE_EVENT_NOMINATION: return "indicacao";
        case DAYCYCLE_EVENT_PAREDAO: return "paredao";
        case DAYCYCLE_EVENT_ELIMINATION: return "eliminacao";
        case DAYCYCLE_EVENT_FESTA: return "festa";
        case DAYCYCLE_EVENT_BIGFONE: return "bigfone";
        case DAYCYCLE_EVENT_ANGEL: return "anjo";
        default: return "desconhecido";
    }
}
