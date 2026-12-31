# rodada 31 - necessidades-autonomas (beam)

TAREFA: modulo src/autonomy.c/.h: IA autonoma simples - participante com necessidade baixa procura o objeto/area correspondente (geladeira=cozinha, cama=quarto, chuveiro=banheiro, sofa=sala), anda ate la e satisfaz a necessidade. Areas fixas da casa 640x480 definidas no codigo. API autonomy_update(Needs*, float dt).

---

```c
/* src/autonomy.h */
#ifndef BBB_AUTONOMY_H
#define BBB_AUTONOMY_H

#include "needs.h"

void autonomy_update(Needs *needs, float dt);

#endif /* BBB_AUTONOMY_H */
```

```c
/* src/autonomy.c */
#include "autonomy.h"

#include "game.h"

#include <math.h>

#define AUTONOMY_SPEED   180.0f
#define AUTONOMY_ARRIVE  12.0f

/* Fixed house areas (640x480): kitchen, bedroom, bathroom, living room. */
static const float AUTONOMY_TARGETS[4][2] = {
    { 560.0f, 120.0f }, /* 0: hunger -> geladeira/cozinha */
    { 120.0f, 380.0f }, /* 1: sleep  -> cama/quarto */
    { 560.0f, 380.0f }, /* 2: hygiene-> chuveiro/banheiro */
    { 320.0f, 240.0f }  /* 3: fun    -> sofa/sala */
};

static float autonomy_need_value(const Needs *n, int type)
{
    switch (type) {
        case 0: return n->hunger;
        case 1: return n->sleep;
        case 2: return n->hygiene;
        default: return n->fun;
    }
}

static float ax = 320.0f;
static float ay = 240.0f;
static int target_need = -1;

void autonomy_update(Needs *needs, float dt)
{
    Participant *p = NULL;
    GameState *gs;
    int urgent;
    float value;
    float tx, ty, dx, dy, dist, step;

    if (!needs || dt <= 0.0f)
        return;

    urgent = needs_get_urgent(needs);
    value = autonomy_need_value(needs, urgent);

    /* No urgent need: stay idle. */
    if (value >= NEED_LOW) {
        target_need = -1;
        return;
    }

    if (target_need != urgent)
        target_need = urgent;

    tx = AUTONOMY_TARGETS[urgent][0];
    ty = AUTONOMY_TARGETS[urgent][1];

    gs = game_get_state();
    if (gs)
        p = game_get_participant(gs->active_participant_id);

    if (p && p->state != PARTICIPANT_STATE_ELIMINATED) {
        ax = (float)p->x;
        ay = (float)p->y;
    } else {
        p = NULL;
    }

    dx = tx - ax;
    dy = ty - ay;
    dist = sqrtf(dx * dx + dy * dy);

    if (dist > AUTONOMY_ARRIVE) {
        step = AUTONOMY_SPEED * dt;
        if (step > dist)
            step = dist;
        ax += (dx / dist) * step;
        ay += (dy / dist) * step;

        if (p) {
            p->x = (int)(ax + 0.5f);
            p->y = (int)(ay + 0.5f);
            p->state = PARTICIPANT_STATE_WALKING;
        }
    } else {
        switch (urgent) {
            case 0:
                needs_apply_eat(needs, 30.0f * dt);
                if (p) p->state = PARTICIPANT_STATE_EATING;
                break;
            case 1:
                needs_apply_sleep(needs, 24.0f * dt);
                if (p) p->state = PARTICIPANT_STATE_SLEEPING;
                break;
            case 2:
                needs_apply_hygiene(needs, 20.0f * dt);
                if (p) p->state = PARTICIPANT_STATE_BATH;
                break;
            default:
                needs_apply_fun(needs, 20.0f * dt);
                if (p) p->state = PARTICIPANT_STATE_TALKING;
                break;
        }

        ax = tx;
        ay = ty;
        if (p) {
            p->x = (int)(tx + 0.5f);
            p->y = (int)(ty + 0.5f);
        }
    }
}
```
