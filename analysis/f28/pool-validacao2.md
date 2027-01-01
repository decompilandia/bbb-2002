# frente 28 - pool-validacao2 (nemotron)

TAREFA: auditar pool (2a passagem): participante fora dos slots, dt invalido, entrar/sair repetido.

---

### Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **`dt` grande (positivo finito) não limitado** | Jogo retoma de pausa/breakpoint; `dt` = 10.0f ou 1000.0f. `state->seconds` salta para valor irreal; `hygiene`/`fun` saturam 100 num frame; sessão de nado conta tempo falso. | Em `pool_swim_update`, após sanear NaN/negativo: `if (dt > 0.1f) dt = 0.1f;` |
| **`needs->hygiene`/`fun` NaN/Inf não saneados** | `Needs` corrompido (memória não inicializada ou bug anterior). `NaN` propaga-se; comparações de clamp falham (`NaN > 100` é falso); estado persiste corrompido. | No início de `pool_swim_update`: `if (!isfinite(needs->hygiene)) needs->hygiene = 0.0f; if (!isfinite(needs->fun)) needs->fun = 0.0f;` |

---

### Correções em `src/pool.c` (prontas para colar)

**1. Limite superior de `dt` + saneamento de `needs`**
```c
bool pool_swim_update(SwimState *state, const PoolArea *area,
                      int participant_x, int participant_y,
                      Needs *needs, float dt)
{
    if (!state || !area || !needs) return false;
    /* Frente 24: dt NaN/infinito envenenava needs/seconds. */
    if (!isfinite(dt) || dt < 0.0f) dt = 0.0f;
    if (dt > 0.1f) dt = 0.1f;                    /* NOVO: teto anti-spiral-of-death */

    /* NOVO: saneia entrada corrompida antes de usar */
    if (!isfinite(needs->hygiene)) needs->hygiene = 0.0f;
    if (!isfinite(needs->fun))     needs->fun     = 0.0f;

    bool inside = pool_area_contains(area, participant_x, participant_y);
    /* ... resto inalterado ... */
```

---

### Teste Headless para `--selftest` (substitui `pool_selftest` em `src/pool.c`)

```c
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
        .acceptance = 50.0f, .hunger = 50.0f, .sleep = 50.0f,
        .hygiene = 30.0f, .fun = 30.0f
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

    /* === NOVOS TESTES PARA BUGS CORRIGIDOS === */

    /* 1. dt grande clampado para 0.1f */
    swim_state_reset(&state);
    needs.hygiene = 50.0f;
    needs.fun = 50.0f;
    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, 1000.0f) == true);
    CHECK(state.seconds == 0.1f);                       /* dt clampado */
    CHECK(needs.hygiene == 50.0f + 2.0f * 0.1f);        /* 50.2 */
    CHECK(needs.fun == 50.0f + 1.5f * 0.1f);            /* 50.15 */

    /* 2. needs NaN saneado para 0.0f antes de acumular */
    swim_state_reset(&state);
    needs.hygiene = NAN;
    needs.fun = INFINITY;
    CHECK(pool_swim_update(&state, &area, 6, 6, &needs, 1.0f) == true);
    CHECK(needs.hygiene == 2.0f);   /* 0 + 2.0*1.0 */
    CHECK(needs.fun == 1.5f);       /* 0 + 1.5*1.0 */
    CHECK(isfinite(needs.hygiene));
    CHECK(isfinite(needs.fun));

#undef CHECK

    if (failures == 0) {
        printf("pool_selftest: PASS (string %d)\n", POOL_STRING_NADANDO);
    } else {
        printf("pool_selftest: FAIL (%d)\n", failures);
    }

    return failures;
}
```
