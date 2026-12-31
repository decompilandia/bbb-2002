# rodada 31 - ciclo-dia-fases (beam)

TAREFA: modulo src/daycycle.c/.h: relogio do jogo (hora do dia a partir de ticks), fases manha/tarde/noite/madrugada, eventos programados (prova do lider, indicacao, paredao domingo, eliminacao) disparando callbacks. API daycycle_update(float dt).

---

Integre compilando `src/daycycle.c` com `src/daycycle.h`, `src/game.h` e `src/fsm.h`; chame `daycycle_init()` após `game_init()` e `daycycle_update(dt)` dentro de `game_update(dt)` ou no loop principal. Os eventos disparam callbacks registrados; use `daycycle_register_callback()` para prova do líder, indicação, paredão e eliminação.

```c
/* src/daycycle.h */
#ifndef BBB_DAYCYCLE_H
#define BBB_DAYCYCLE_H

#include <stdbool.h>
#include "game.h"

typedef enum {
    DAYCYCLE_EVENT_LEADER_CHALLENGE = 0,
    DAYCYCLE_EVENT_NOMINATION,
    DAYCYCLE_EVENT_PAREDAO,
    DAYCYCLE_EVENT_ELIMINATION,
    DAYCYCLE_EVENT_COUNT
} DaycycleEvent;

typedef void (*DaycycleEventCallback)(DaycycleEvent event, int day, DayPhase phase, void *user_data);

bool daycycle_init(void);
void daycycle_shutdown(void);
void daycycle_reset(void);
void daycycle_update(float dt);

int daycycle_register_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_unregister_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_set_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_set_event_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_emit(DaycycleEvent event);

DayPhase daycycle_get_phase(void);
int daycycle_get_day(void);
float daycycle_get_time(void);
float daycycle_get_day_time(void);
const char *daycycle_get_event_name(DaycycleEvent event);

#endif /* BBB_DAYCYCLE_H */
```

```c
/* src/daycycle.c */
#include "daycycle.h"
#include "game.h"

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

    if (!triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] &&
        day % 7 == 2 && phase == DAY_PHASE_MORNING) {
        triggered[DAYCYCLE_EVENT_LEADER_CHALLENGE] = true;
        fire_event(DAYCYCLE_EVENT_LEADER_CHALLENGE);
    }

    if (!triggered[DAYCYCLE_EVENT_NOMINATION] &&
        day % 7 == 4 && phase == DAY_PHASE_AFTERNOON) {
        triggered[DAYCYCLE_EVENT_NOMINATION] = true;
        fire_event(DAYCYCLE_EVENT_NOMINATION);
    }

    if (!triggered[DAYCYCLE_EVENT_PAREDAO] &&
        game_is_paredao_day() && phase == DAY_PHASE_EVENING) {
        triggered[DAYCYCLE_EVENT_PAREDAO] = true;
        fire_event(DAYCYCLE_EVENT_PAREDAO);
    }

    if (!triggered[DAYCYCLE_EVENT_ELIMINATION] &&
        !game_is_paredao_day() && day % 7 == 1 && phase == DAY_PHASE_NIGHT) {
        triggered[DAYCYCLE_EVENT_ELIMINATION] = true;
        if (game_is_voting_active()) {
            game_resolve_elimination();
        }
        fire_event(DAYCYCLE_EVENT_ELIMINATION);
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
}

void daycycle_reset(void)
{
    daycycle_init();
}

void daycycle_update(float dt)
{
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
    return (gs) ? gs->current_phase : DAY_PHASE_MORNING;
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
        default: return "desconhecido";
    }
}
```
