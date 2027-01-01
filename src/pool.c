#include "pool.h"

#include <stdio.h>
#include <math.h>

void pool_area_set(PoolArea *area, int x, int y, int w, int h)
{
    if (!area) return;
    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
}

bool pool_area_contains(const PoolArea *area, int px, int py)
{
    if (!area || area->w <= 0 || area->h <= 0) return false;
    return px >= area->x && px < area->x + area->w &&
           py >= area->y && py < area->y + area->h;
}

void swim_state_reset(SwimState *state)
{
    if (!state) return;
    state->swimming = false;
    state->seconds = 0.0f;
}

bool pool_swim_update(SwimState *state, const PoolArea *area,
                      int participant_x, int participant_y,
                      Needs *needs, float dt)
{
    if (!state || !area || !needs) return false;
    /* Frente 24: dt NaN/infinito envenenava needs/seconds. */
    if (!isfinite(dt) || dt < 0.0f) dt = 0.0f;

    bool inside = pool_area_contains(area, participant_x, participant_y);

    if (inside && !state->swimming) {
        state->swimming = true;
        state->seconds = 0.0f;
    } else if (!inside && state->swimming) {
        state->swimming = false;
        state->seconds = 0.0f;
    }

    if (state->swimming) {
        state->seconds += dt;

        needs->hygiene += POOL_HYGIENE_GAIN_PER_SEC * dt;
        needs->fun += POOL_FUN_GAIN_PER_SEC * dt;

        /* Frente 35: !(v>=0) tambem captura NaN, que o clamp antigo mantinha. */
        if (!(needs->hygiene >= 0.0f)) needs->hygiene = 0.0f;
        if (needs->hygiene > 100.0f) needs->hygiene = 100.0f;
        if (!(needs->fun >= 0.0f)) needs->fun = 0.0f;
        if (needs->fun > 100.0f) needs->fun = 100.0f;
    }

    return state->swimming;
}

int pool_selftest(void)
{
    int failures = 0;

#define CHECK(cond) do { \
        if (!(cond)) { \
            failures++; \
            fprintf(stderr, "pool_selftest FAIL: %s\n", #cond); \
        } \
    } while (0)

    PoolArea area;
    pool_area_set(&area, 5, 5, 10, 10);

    CHECK(pool_area_contains(&area, 5, 5));
    CHECK(pool_area_contains(&area, 14, 14));
    CHECK(!pool_area_contains(&area, 15, 5));
    CHECK(!pool_area_contains(&area, 5, 15));
    CHECK(!pool_area_contains(&area, 4, 5));
    CHECK(!pool_area_contains(NULL, 5, 5));

    PoolArea invalid;
    pool_area_set(&invalid, 0, 0, 0, 10);
    CHECK(!pool_area_contains(&invalid, 0, 0));

    SwimState state;
    swim_state_reset(&state);
    CHECK(!state.swimming);
    CHECK(state.seconds == 0.0f);

    Needs needs = {
        .acceptance = 50.0f,
        .hunger = 50.0f,
        .sleep = 50.0f,
        .hygiene = 30.0f,
        .fun = 30.0f
    };

    CHECK(pool_swim_update(NULL, &area, 6, 6, &needs, 1.0f) == false);
    CHECK(pool_swim_update(&state, NULL, 6, 6, &needs, 1.0f) == false);
    CHECK(pool_swim_update(&state, &area, 6, 6, NULL, 1.0f) == false);

    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, 2.0f) == true);
    CHECK(state.swimming);
    CHECK(state.seconds == 2.0f);
    CHECK(needs.hygiene == 34.0f);
    CHECK(needs.fun == 33.0f);

    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, 1.0f) == true);
    CHECK(state.seconds == 3.0f);

    CHECK(pool_swim_update(&state, &area, 100, 100, &needs, 1.0f) == false);
    CHECK(!state.swimming);
    CHECK(state.seconds == 0.0f);

    float hygiene_before = needs.hygiene;
    float fun_before = needs.fun;
    CHECK(pool_swim_update(&state, &area, 100, 100, &needs, 1.0f) == false);
    CHECK(needs.hygiene == hygiene_before);
    CHECK(needs.fun == fun_before);

    needs.hygiene = 99.0f;
    needs.fun = 99.0f;
    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, 10.0f) == true);
    CHECK(needs.hygiene == 100.0f);
    CHECK(needs.fun == 100.0f);

    swim_state_reset(&state);
    needs.hygiene = 50.0f;
    needs.fun = 50.0f;
    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, -5.0f) == true);
    CHECK(state.seconds == 0.0f);
    CHECK(needs.hygiene == 50.0f);
    CHECK(needs.fun == 50.0f);

#undef CHECK

    if (failures == 0) {
        printf("pool_selftest: PASS (string %d)\n", POOL_STRING_NADANDO);
    } else {
        printf("pool_selftest: FAIL (%d)\n", failures);
    }

    return failures;
}
