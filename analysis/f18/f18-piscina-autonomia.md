# Relatório — ITEM: piscina-autonomia

## 1. Verificação contra o código atual

Não encontrei bug concreto demonstrável nos headers fornecidos. A única divergência aparente é documental:

- `pool.h:12` define `POOL_FUN_GAIN_PER_SEC 1.5f`, enquanto a análise cita `1.0f`.
- Porém a tabela de selftest da análise exige `fun == 33.0f` após 2s com base 30.0f, o que é consistente com `1.5f` (inferência). Portanto a análise está desatualizada, não o header.

Não há patch de código necessário além de regressão.

## 2. Selftest de regressão (`pool_selftest`)

```c
#include <stdio.h>

#include "pool.h"

int pool_selftest(void)
{
    int failures = 0;
    PoolArea area;
    PoolArea invalid;
    SwimState state;
    Needs needs;

#define CHECK(cond, name) do { \
        if (!(cond)) { \
            failures++; \
            fprintf(stderr, "FAIL %s\n", (name)); \
        } \
    } while (0)

    pool_area_set(&area, 5, 5, 10, 10);

    CHECK(pool_area_contains(&area, 5, 5) == true, "POOL_AREA_CONTAINS_INSIDE");
    CHECK(pool_area_contains(&area, 14, 14) == true, "POOL_AREA_CONTAINS_EDGE");
    CHECK(pool_area_contains(&area, 15, 5) == false, "POOL_AREA_CONTAINS_OUTSIDE_X");
    CHECK(pool_area_contains(&area, 5, 15) == false, "POOL_AREA_CONTAINS_OUTSIDE_Y");
    CHECK(pool_area_contains(&area, 4, 5) == false, "POOL_AREA_CONTAINS_NEGATIVE");
    CHECK(pool_area_contains(NULL, 5, 5) == false, "POOL_AREA_CONTAINS_NULL");

    pool_area_set(&invalid, 0, 0, 0, 0);
    CHECK(pool_area_contains(&invalid, 0, 0) == false, "POOL_AREA_INVALID_ZERO_W");

    swim_state_reset(&state);
    CHECK(state.swimming == false && state.seconds == 0.0f, "SWIM_STATE_RESET_ZERO");

    needs.acceptance = 0.0f;
    needs.hunger = 0.0f;
    needs.sleep = 0.0f;
    needs.hygiene = 30.0f;
    needs.fun = 30.0f;

    CHECK(pool_swim_update(NULL, &area, 5, 5, &needs, 1.0f) == false,
          "SWIM_UPDATE_NULL_STATE");
    CHECK(pool_swim_update(&state, NULL, 5, 5, &needs, 1.0f) == false,
          "SWIM_UPDATE_NULL_AREA");
    CHECK(pool_swim_update(&state, &area, 5, 5, NULL, 1.0f) == false,
          "SWIM_UPDATE_NULL_NEEDS");

    swim_state_reset(&state);
    needs.hygiene = 30.0f;
    needs.fun = 30.0f;
    CHECK(pool_swim_update(&state, &area, 5, 5, &needs, 2.0f) == true &&
          state.swimming == true &&
          state.seconds == 2.0f &&
          needs.hygiene == 34.0f &&
          needs.fun == 33.0f,
          "SWIM_UPDATE_ENTER_GAIN");

    CHECK(pool_swim_update(&state, &area, 5, 5, &needs, 1.0f) == true &&
          state.seconds == 3.0f,
          "SWIM_UPDATE_ACCUMULATE");

    CHECK(pool_swim_update(&state, &area, 100, 100, &needs, 1.0f) == false &&
          state.swimming == false &&
          state.seconds == 0.0f,
          "SWIM_UPDATE_EXIT_RESET");

    needs.hygiene = 40.0f;
    needs.fun = 40.0f;
    swim_state_reset(&state);
    CHECK(pool_swim_update(&state, &area, 100, 100, &needs, 2.0f) == false &&
          needs.hygiene == 40.0f &&
          needs.fun == 40.0f,
          "SWIM_UPDATE_NO_GAIN_OUTSIDE");

    needs.hygiene = 99.0f;
    needs.fun = 99.0f;
    swim_state_reset(&state);
    CHECK(pool_swim_update(&state, &area, 5, 5, &needs, 10.0f) == true &&
          needs.hygiene == 100.0f &&
          needs.fun == 100.0f,
          "SWIM_UPDATE_CLAMP_100");

    needs.hygiene = 50.0f;
    needs.fun = 50.0f;
    state.swimming = true;
    state.seconds = 2.0f;
    CHECK(pool_swim_update(&state, &area, 5, 5, &needs, -1.0f) == true &&
          state.swimming == true &&
          state.seconds == 2.0f &&
          needs.hygiene == 50.0f &&
          needs.fun == 50.0f,
          "SWIM_UPDATE_NEGATIVE_DT_ZERO");

#undef CHECK

    printf("pool_selftest: %s (string %d)\n",
           failures == 0 ? "PASS" : "FAIL",
           POOL_STRING_NADANDO);
    return failures;
}
```