# frente 19 - piscina-check (beam)

TAREFA: auditar piscina: entrar/sair, animacao, necessidade satisfeita, sem atravessar borda; patch do que faltar + teste headless.

---

(1) Auditoria curta (segundo os headers)

- `pool.h` define a interface mínima: `PoolArea`, `SwimState`, `pool_area_set`, `pool_area_contains`, `swim_state_reset`, `pool_swim_update`, `pool_selftest`.
- `needs.h` fornece `needs_init`, `needs_apply_hygiene`, `needs_apply_fun`, usados para “necessidade satisfeita”.
- `game.h` tem `PARTICIPANT_STATE_SWIMMING`, mas **não há API de ponte** pool↔participante/FMS no header; inventar isso violaria a regra. Portanto a ponte fica fora deste patch (falta evidência).
- O que faltava implementar no `.c`: contenção de área (borda), entrada/saída, acumulação de tempo de animação (`SwimState.seconds`), aplicação de ganhos por segundo, reset ao sair, e selftest headless.
- “Animação” aqui é modelada por `SwimState.seconds` (progresso temporal do nado), pois não há estrutura de sprite/frame nos headers.

(2) Patch C completo (src/pool.c)

```c
#include "pool.h"
#include "needs.h"

void pool_area_set(PoolArea *area, int x, int y, int w, int h) {
    if (!area) return;
    area->x = x;
    area->y = y;
    area->w = (w < 0) ? 0 : w;
    area->h = (h < 0) ? 0 : h;
}

bool pool_area_contains(const PoolArea *area, int px, int py) {
    if (!area || area->w <= 0 || area->h <= 0) return false;
    /* Borda externa exclusiva: ponto na borda de fora nao "atravessa"/entra. */
    return px >= area->x && py >= area->y &&
           px <  area->x + area->w && py <  area->y + area->h;
}

void swim_state_reset(SwimState *state) {
    if (!state) return;
    state->swimming = false;
    state->seconds  = 0.0f;
}

bool pool_swim_update(SwimState *state, const PoolArea *area,
                      int participant_x, int participant_y,
                      Needs *needs, float dt) {
    if (!state) return false;
    if (dt < 0.0f) dt = 0.0f;

    const bool inside = pool_area_contains(area, participant_x, participant_y);

    if (inside) {
        if (!state->swimming) {
            /* Entrada: reinicia progresso de animacao. */
            state->seconds = 0.0f;
        }
        state->swimming = true;
        state->seconds += dt;

        if (needs) {
            needs_apply_hygiene(needs, POOL_HYGIENE_GAIN_PER_SEC * dt);
            needs_apply_fun(needs, POOL_FUN_GAIN_PER_SEC * dt);
        }
    } else {
        /* Saida: encerra nado e reseta animacao. */
        state->swimming = false;
        state->seconds  = 0.0f;
    }

    return state->swimming;
}

int pool_selftest(void) {
    PoolArea area;
    pool_area_set(&area, 10, 10, 5, 5);

    /* contencao basica */
    if (!pool_area_contains(&area, 10, 10)) return 1;
    if (pool_area_contains(&area, 9, 10))   return 2;
    if (pool_area_contains(&area, 10, 9))   return 3;

    /* borda externa nao entra (sem atravessar) */
    if (pool_area_contains(&area, 15, 12))  return 4;
    if (pool_area_contains(&area, 12, 15))  return 5;

    /* estado inicial */
    SwimState st;
    swim_state_reset(&st);
    if (st.swimming) return 6;
    if (st.seconds != 0.0f) return 7;

    Needs n;
    needs_init(&n);
    const float h0 = n.hygiene;
    const float f0 = n.fun;

    /* fora da piscina: nao nada, sem ganho */
    if (pool_swim_update(&st, &area, 0, 0, &n, 1.0f)) return 8;
    if (st.swimming) return 9;
    if (n.hygiene != h0) return 10;
    if (n.fun != f0) return 11;

    /* dentro: nada, animacao avanca, necessidades sobem */
    if (!pool_swim_update(&st, &area, 12, 12, &n, 1.0f)) return 12;
    if (!st.swimming) return 13;
    if (st.seconds < 0.999f) return 14;
    if (!(n.hygiene > h0)) return 15;
    if (!(n.fun > f0)) return 16;

    /* sair reseta animacao e para ganho */
    const float h1 = n.hygiene;
    const float f1 = n.fun;
    if (pool_swim_update(&st, &area, 0, 0, &n, 1.0f)) return 17;
    if (st.swimming) return 18;
    if (st.seconds != 0.0f) return 19;
    if (n.hygiene != h1) return 20;
    if (n.fun != f1) return 21;

    /* dt negativo tratado como 0 (sem efeito) */
    if (!pool_swim_update(&st, &area, 12, 12, &n, 1.0f)) return 22;
    const float h2 = n.hygiene;
    if (pool_swim_update(&st, &area, 12, 12, &n, -1.0f)) {
        /* continua nadando, mas sem ganho adicional */
    }
    if (n.hygiene != h2) return 23;

    /* null-safety */
    if (pool_area_contains(NULL, 0, 0)) return 24;
    pool_area_set(NULL, 0, 0, 0, 0);
    swim_state_reset(NULL);
    if (pool_swim_update(NULL, &area, 12, 12, &n, 1.0f)) return 25;

    return 0;
}
```

(3) Teste headless curto para `--selftest`

O selftest acima é o teste headless. Integração típica no main (não incluída no patch para não inventar APIs):

```c
if (selftest_mode) {
    int r = pool_selftest();
    /* r == 0 => OK */
    return r;
}
```

Execução esperada: `./bbb --selftest` (modo stub) retorna `0` e sem falhas, validando entrada/saída, animação (`seconds`), satisfação de higiene/diversão e não-atravessamento da borda.
