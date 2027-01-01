# frente 15 - piscina-nadar (beam)

TAREFA: STRING 469 'Nadando na piscina'. Entregue logica pura C: detectar participante na area da piscina (retangulo configuravel), estado nadando, efeito em necessidades (higiene/diversao) por segundo, + selftest. Marque inferencias de numeros.

---

```c
/* pool.h - logica pura para STRING 469 "Nadando na piscina" */
#ifndef BBB_POOL_H
#define BBB_POOL_H

#include <stdbool.h>
#include <stdint.h>
#include "needs.h"

#define POOL_STRING_NADANDO 469

/* Ganhos por segundo enquanto o participante esta nadando.
   Fonte: inferencia de gameplay; valores nao estao na tabela de strings. */
#define POOL_HYGIENE_GAIN_PER_SEC 2.0f  /* (inferencia) */
#define POOL_FUN_GAIN_PER_SEC     1.5f  /* (inferencia) */

typedef struct {
    int x, y, w, h;
} PoolArea;

typedef struct {
    bool swimming;
    float seconds;
} SwimState;

static inline void pool_area_set(PoolArea *area, int x, int y, int w, int h)
{
    if (!area) return;
    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
}

static inline bool pool_area_contains(const PoolArea *area, int px, int py)
{
    if (!area || area->w <= 0 || area->h <= 0) return false;
    return px >= area->x && px < area->x + area->w &&
           py >= area->y && py < area->y + area->h;
}

static inline void swim_state_reset(SwimState *state)
{
    if (!state) return;
    state->swimming = false;
    state->seconds = 0.0f;
}

/* Atualiza estado "nadando" e aplica efeito por segundo em higiene/diversao.
   Retorna true se o participante esta nadando apos a atualizacao. */
static inline bool pool_swim_update(SwimState *state, const PoolArea *area,
                                    int participant_x, int participant_y,
                                    Needs *needs, float dt)
{
    if (!state || !area || !needs) return false;
    if (dt < 0.0f) dt = 0.0f;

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

        if (needs->hygiene < 0.0f) needs->hygiene = 0.0f;
        if (needs->hygiene > 100.0f) needs->hygiene = 100.0f;
        if (needs->fun < 0.0f) needs->fun = 0.0f;
        if (needs->fun > 100.0f) needs->fun = 100.0f;
    }

    return state->swimming;
}

#ifdef BBB_POOL_SELFTEST
#include <assert.h>
#include <stdio.h>

static void pool_selftest(void)
{
    PoolArea area;
    pool_area_set(&area, 5, 5, 10, 10);

    assert(pool_area_contains(&area, 5, 5));
    assert(pool_area_contains(&area, 14, 14));
    assert(!pool_area_contains(&area, 15, 5));
    assert(!pool_area_contains(&area, 5, 15));

    SwimState state;
    swim_state_reset(&state);

    Needs needs = {
        .acceptance = 50.0f,
        .hunger = 50.0f,
        .sleep = 50.0f,
        .hygiene = 30.0f,
        .fun = 30.0f
    };

    assert(pool_swim_update(&state, &area, 6, 6, &needs, 2.0f));
    assert(state.swimming);
    assert(state.seconds == 2.0f);
    assert(needs.hygiene == 34.0f);
    assert(needs.fun == 33.0f);

    assert(!pool_swim_update(&state, &area, 100, 100, &needs, 1.0f));
    assert(!state.swimming);

    float hygiene_before = needs.hygiene;
    float fun_before = needs.fun;
    assert(!pool_swim_update(&state, &area, 100, 100, &needs, 1.0f));
    assert(needs.hygiene == hygiene_before);
    assert(needs.fun == fun_before);

    needs.hygiene = 99.0f;
    needs.fun = 99.0f;
    assert(pool_swim_update(&state, &area, 6, 6, &needs, 10.0f));
    assert(needs.hygiene == 100.0f);
    assert(needs.fun == 100.0f);

    printf("pool selftest: OK (string %d)\n", POOL_STRING_NADANDO);
}

int main(void)
{
    pool_selftest();
    return 0;
}
#endif

#endif /* BBB_POOL_H */
```
