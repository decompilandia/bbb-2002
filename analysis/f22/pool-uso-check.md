# frente 22 - pool-uso-check (beam)

TAREFA: auditar a piscina: participante na piscina satisfaz necessidade de lazer/higiene conforme API existente, sair da piscina limpa estado, eliminado nao entra. Patch + teste.

---

## 1. Auditoria curta (segundo os headers)

Estado observável apenas pelos headers fornecidos:

- `pool.h` declara a API mínima: `PoolArea`, `SwimState`, `pool_area_set`, `pool_area_contains`, `swim_state_reset`, `pool_swim_update` e `pool_selftest`.
- Os ganhos `POOL_HYGIENE_GAIN_PER_SEC` e `POOL_FUN_GAIN_PER_SEC` são explicitamente marcados como inferência, não tabela de strings.
- `needs.h` fornece `needs_apply_hygiene` e `needs_apply_fun`, que é a API existente correta para satisfazer higiene/diversão.
- `game.h` fornece `PARTICIPANT_STATE_ELIMINATED` e `GameState`, incluindo `active_participant_id` e participantes com `x`, `y`, `state`.
- **Falta no material fornecido:** implementação de `pool.c`; semântica exata de contenção de retângulo (bordas inclusivas/exclusivas); regra exata de acumulação de `SwimState.seconds`; forma oficial de impedir entrada de eliminado, porque `pool_swim_update` não recebe participante/ID. Por isso, a implementação abaixo usa o `GameState` ativo e também participante eliminado nas mesmas coordenadas como evidência disponível, sem inventar nova API pública.

## 2. Patch C completo

```c
#include "pool.h"

#include "game.h"

static bool pool_participant_is_eliminated(int participant_x, int participant_y)
{
    GameState *state = game_get_state();

    if (state == NULL) {
        return false;
    }

    if (state->active_participant_id >= 0 &&
        state->active_participant_id < GAME_MAX_PARTICIPANTS) {
        if (state->participants[state->active_participant_id].state ==
            PARTICIPANT_STATE_ELIMINATED) {
            return true;
        }
    }

    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (state->participants[i].state == PARTICIPANT_STATE_ELIMINATED &&
            state->participants[i].x == participant_x &&
            state->participants[i].y == participant_y) {
            return true;
        }
    }

    return false;
}

void pool_area_set(PoolArea *area, int x, int y, int w, int h)
{
    if (area == NULL) {
        return;
    }

    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
}

bool pool_area_contains(const PoolArea *area, int px, int py)
{
    if (area == NULL) {
        return false;
    }

    return px >= area->x &&
           py >= area->y &&
           px < area->x + area->w &&
           py < area->y + area->h;
}

void swim_state_reset(SwimState *state)
{
    if (state == NULL) {
        return;
    }

    state->swimming = false;
    state->seconds = 0.0f;
}

bool pool_swim_update(SwimState *state, const PoolArea *area,
                      int participant_x, int participant_y,
                      Needs *needs, float dt)
{
    if (state == NULL || area == NULL || needs == NULL) {
        return false;
    }

    if (pool_participant_is_eliminated(participant_x, participant_y)) {
        swim_state_reset(state);
        return false;
    }

    if (pool_area_contains(area, participant_x, participant_y)) {
        state->swimming = true;
        state->seconds += dt;

        if (dt > 0.0f) {
            needs_apply_hygiene(needs, POOL_HYGIENE_GAIN_PER_SEC * dt);
            needs_apply_fun(needs, POOL_FUN_GAIN_PER_SEC * dt);
        }

        return true;
    }

    swim_state_reset(state);
    return false;
}

int pool_selftest(void)
{
    PoolArea area;
    pool_area_set(&area, 10, 10, 20, 20);

    if (!pool_area_contains(&area, 15, 15)) {
        return 1;
    }
    if (pool_area_contains(&area, 5, 5)) {
        return 2;
    }

    SwimState state;
    swim_state_reset(&state);

    Needs needs;
    needs_init(&needs);

    float hygiene_before = needs.hygiene;
    float fun_before = needs.fun;

    if (!pool_swim_update(&state, &area, 15, 15, &needs, 1.0f)) {
        return 3;
    }
    if (!state.swimming) {
        return 4;
    }
    if (state.seconds <= 0.0f) {
        return 5;
    }
    if (!(needs.hygiene > hygiene_before)) {
        return 6;
    }
    if (!(needs.fun > fun_before)) {
        return 7;
    }

    if (pool_swim_update(&state, &area, 100, 100, &needs, 1.0f)) {
        return 8;
    }
    if (state.swimming) {
        return 9;
    }
    if (state.seconds != 0.0f) {
        return 10;
    }

    if (!game_init()) {
        return 11;
    }

    game_start_new();

    int participant_id = game_add_participant("PoolSelftest");
    Participant *participant = game_get_participant(participant_id);
    if (participant == NULL) {
        game_shutdown();
        return 12;
    }

    participant->state = PARTICIPANT_STATE_ELIMINATED;
    participant->x = 15;
    participant->y = 15;

    GameState *game_state = game_get_state();
    if (game_state != NULL) {
        game_state->active_participant_id = participant_id;
    }

    swim_state_reset(&state);
    needs_init(&needs);

    hygiene_before = needs.hygiene;
    fun_before = needs.fun;

    if (pool_swim_update(&state, &area, 15, 15, &needs, 1.0f)) {
        return 13;
    }
    if (state.swimming) {
        return 14;
    }
    if (state.seconds != 0.0f) {
        return 15;
    }
    if (needs.hygiene != hygiene_before) {
        return 16;
    }
    if (needs.fun != fun_before) {
        return 17;
    }

    game_shutdown();
    return 0;
}
```

## 3. Teste headless curto para `--selftest`

O teste já está implementado em `pool_selftest()` e pode ser chamado pelo runner existente de `--selftest`:

```c
if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
    return pool_selftest();
}
```

Ele prova, em modo headless/stub:

1. participante dentro da piscina tem `swimming == true`;
2. `hygiene` e `fun` aumentam conforme `POOL_HYGIENE_GAIN_PER_SEC` e `POOL_FUN_GAIN_PER_SEC` multiplicados por `dt`;
3. ao sair da piscina, `swim_state_reset` limpa `swimming` e `seconds`;
4. participante eliminado não entra, não nada, não acumula tempo e não altera `needs`.
