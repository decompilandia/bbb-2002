# frente 27 - daycycle-validacao (beam)

TAREFA: auditar daycycle: dt negativo/NaN, hora fora de 0-23, fase invalida.

---

| Bug | Cenário | Correção mínima (C) |
|---|---|---|
| `dt` não finito (`NaN`/`±inf`) | `daycycle_update(NAN)` não entrava em `dt <= 0`, mas `+inf` causava loop infinito e `(int)day_time` virava UB | sanear `day_time` no início e rejeitar `!isfinite(dt)` antes de qualquer avanço |
| `dt` negativo | já retornava, mas sincronizava `day_tick` com entrada inválida | manter ramo `dt <= 0.0f` apenas após `isfinite(dt)` |
| hora fora de `0..23` | `day_time` corrompido tornava `(int)(day_time/10)+6` negativo/overflow | calcular hora com `t` saneada e corrigir `hour < 0` |
| fase inválida | `gs->current_phase = 999` propagava para callback e `daycycle_get_phase()` | `dayphase_valid()` + saneamento em `fire_event`, `get_phase`, `set_phase` |
| `participant_count > 12` | FESTA/ANJO gravavam `alive[GAME_MAX_PARTICIPANTS]` fora do limite | clamp de `limit` para `[0, GAME_MAX_PARTICIPANTS]` |

```c
/* src/daycycle.c */
#include <math.h>

static bool dayphase_valid(DayPhase phase)
{
    return phase == DAY_PHASE_MORNING || phase == DAY_PHASE_AFTERNOON ||
           phase == DAY_PHASE_EVENING || phase == DAY_PHASE_NIGHT;
}

static void fire_event(DaycycleEvent event)
{
    GameState *gs = game_get_state();
    int day = (gs && gs->current_day > 0) ? gs->current_day : 1;
    DayPhase phase = DAY_PHASE_MORNING;
    if (gs) {
        phase = gs->current_phase;
        if (!dayphase_valid(phase)) phase = DAY_PHASE_MORNING;
    }
    /* restante inalterado */
}

static void set_phase(DayPhase phase)
{
    if (!dayphase_valid(phase)) return;
    GameState *gs = game_get_state();
    if (gs) gs->current_phase = phase;
}

static void trigger_scheduled(DayPhase phase)
{
    GameState *gs = game_get_state();
    if (!gs || !dayphase_valid(phase)) return;

    /* FESTA / ANJO: limitar participantes */
    int limit = gs->participant_count;
    if (limit < 0) limit = 0;
    if (limit > GAME_MAX_PARTICIPANTS) limit = GAME_MAX_PARTICIPANTS;

    /* BIGFONE */
    float t = day_time;
    if (!isfinite(t) || t < 0.0f || t >= DAY_SECONDS) t = 0.0f;
    int hour = ((int)(t / 10.0f) + 6) % 24;
    if (hour < 0) hour += 24;
    /* usar hour em bigfone_ring(day, hour, 0) */
}

void daycycle_restore(void)
{
    reset_triggered();
    GameState *g = game_get_state();
    day_time = g ? (float)g->day_tick : 0.0f;
    if (!isfinite(day_time) || day_time < 0.0f || day_time >= DAY_SECONDS) day_time = 0.0f;
    set_phase(day_time >= 180.0f ? DAY_PHASE_NIGHT :
              day_time >= 120.0f ? DAY_PHASE_EVENING :
              day_time >= 60.0f ? DAY_PHASE_AFTERNOON : DAY_PHASE_MORNING);
}

void daycycle_update(float dt)
{
    if (!isfinite(day_time) || day_time < 0.0f || day_time >= DAY_SECONDS) day_time = 0.0f;
    if (!isfinite(dt)) return;
    if (dt <= 0.0f) {
        GameState *gs = game_get_state();
        if (gs) gs->day_tick = (int)day_time;
        return;
    }
    /* restante inalterado */
}

DayPhase daycycle_get_phase(void)
{
    GameState *gs = game_get_state();
    if (!gs) return DAY_PHASE_MORNING;
    return dayphase_valid(gs->current_phase) ? gs->current_phase : DAY_PHASE_MORNING;
}
```

```c
/* src/daycycle.h */
int daycycle_selftest(void);
```

```c
/* teste headless para --selftest */
static void daycycle_selftest_phase_cb(DaycycleEvent event, int day, DayPhase phase, void *user_data)
{
    (void)event; (void)day;
    int *ok = user_data;
    if (ok) *ok = dayphase_valid(phase);
}

int daycycle_selftest(void)
{
    daycycle_init();

    float t0 = daycycle_get_time();
    daycycle_update(NAN);
    daycycle_update(INFINITY);
    daycycle_update(-1.0f);
    if (daycycle_get_time() != t0) return 1;

    GameState *gs = game_get_state();
    if (gs) gs->current_phase = (DayPhase)12345;
    if (daycycle_get_phase() != DAY_PHASE_MORNING) return 2;

    int phase_ok = 0;
    daycycle_register_callback(daycycle_selftest_phase_cb, &phase_ok);
    daycycle_emit(DAYCYCLE_EVENT_NOMINATION);
    daycycle_unregister_callback(daycycle_selftest_phase_cb, &phase_ok);
    if (!phase_ok) return 3;

    if (gs) gs->day_tick = 1000000;
    daycycle_restore();
    if (daycycle_get_time() < 0.0f || daycycle_get_time() >= DAY_SECONDS) return 4;
    int hour = ((int)(daycycle_get_time() / 10.0f) + 6) % 24;
    if (hour < 0 || hour > 23) return 5;

    daycycle_init();
    gs = game_get_state();
    if (gs) {
        int found = 0;
        for (int d = 1; d <= 365 && !found; d++) {
            gs->current_day = d;
            if (game_get_day_of_week() == 6) found = 1;
        }
        if (found) {
            gs->participant_count = GAME_MAX_PARTICIPANTS + 7;
            gs->day_tick = 120;
            daycycle_restore();
            daycycle_update(61.0f);
        }
    }
    return 0;
}
```
