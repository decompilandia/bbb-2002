# rodada 31 - mouse-casa-ordens (nemotron)

TAREFA: modulo src/house_input.c/.h: clique do mouse na casa seleciona participante proximo (raio 24px), segundo clique em ponto vazio manda o selecionado andar ate la (alvo x/y), clique em outro participante inicia conversa (registra evento em buffer de log). API: house_input_click(int x,int y), house_input_update(float dt) move participantes rumo ao alvo, house_input_selected(void).

---

```c
/* ===== src/house_input.h ===== */
#ifndef BBB_HOUSE_INPUT_H
#define BBB_HOUSE_INPUT_H

#include <stdbool.h>
#include "game.h"

#define HOUSE_INPUT_SELECT_RADIUS 24
#define HOUSE_INPUT_LOG_MAX 64
#define HOUSE_INPUT_LOG_MSG_LEN 128

typedef struct {
    char messages[HOUSE_INPUT_LOG_MAX][HOUSE_INPUT_LOG_MSG_LEN];
    int count;
    int head;
} HouseInputLog;

void house_input_init(void);
void house_input_shutdown(void);
void house_input_click(int x, int y);
void house_input_update(float dt);
Participant *house_input_selected(void);
HouseInputLog *house_input_get_log(void);
void house_input_clear_log(void);

#endif /* BBB_HOUSE_INPUT_H */
```

```c
/* ===== src/house_input.c ===== */
#include "house_input.h"
#include "game.h"
#include <string.h>
#include <math.h>
#include <stdio.h>

static Participant *g_selected = NULL;
static int g_target_x = -1;
static int g_target_y = -1;
static bool g_waiting_second_click = false;
static HouseInputLog g_log = {0};

static float dist2(int x1, int y1, int x2, int y2) {
    float dx = (float)x1 - x2;
    float dy = (float)y1 - y2;
    return dx*dx + dy*dy;
}

static Participant *find_participant_at(int x, int y) {
    GameState *gs = game_get_state();
    if (!gs) return NULL;
    float radius2 = (float)HOUSE_INPUT_SELECT_RADIUS * HOUSE_INPUT_SELECT_RADIUS;
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
        if (dist2(p->x, p->y, x, y) <= radius2) return p;
    }
    return NULL;
}

static bool is_empty_point(int x, int y) {
    return find_participant_at(x, y) == NULL;
}

void house_input_init(void) {
    g_selected = NULL;
    g_target_x = g_target_y = -1;
    g_waiting_second_click = false;
    memset(&g_log, 0, sizeof(g_log));
}

void house_input_shutdown(void) {
    house_input_init();
}

void house_input_click(int x, int y) {
    GameState *gs = game_get_state();
    if (!gs) return;

    Participant *clicked = find_participant_at(x, y);

    if (!g_waiting_second_click) {
        if (clicked) {
            g_selected = clicked;
            g_waiting_second_click = true;
        }
        return;
    }

    if (clicked && clicked != g_selected) {
        if (g_log.count < HOUSE_INPUT_LOG_MAX) {
            int idx = (g_log.head + g_log.count) % HOUSE_INPUT_LOG_MAX;
            snprintf(g_log.messages[idx], HOUSE_INPUT_LOG_MSG_LEN,
                     "%s conversa com %s", g_selected->name, clicked->name);
            g_log.count++;
        }
        g_selected->state = PARTICIPANT_STATE_TALKING;
        clicked->state = PARTICIPANT_STATE_TALKING;
        g_waiting_second_click = false;
        g_selected = NULL;
        return;
    }

    if (is_empty_point(x, y)) {
        g_target_x = x;
        g_target_y = y;
        if (g_selected) {
            g_selected->state = PARTICIPANT_STATE_WALKING;
        }
    }
    g_waiting_second_click = false;
    g_selected = NULL;
}

void house_input_update(float dt) {
    GameState *gs = game_get_state();
    if (!gs) return;
    (void)dt;

    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state != PARTICIPANT_STATE_WALKING) continue;
        if (g_target_x < 0 || g_target_y < 0) continue;

        float dx = (float)g_target_x - p->x;
        float dy = (float)g_target_y - p->y;
        float d2 = dx*dx + dy*dy;
        if (d2 < 4.0f) {
            p->x = g_target_x;
            p->y = g_target_y;
            p->state = PARTICIPANT_STATE_ALIVE;
            continue;
        }
        float dist = sqrtf(d2);
        float step = 2.0f;
        if (dist > step) {
            p->x += (int)(dx / dist * step);
            p->y += (int)(dy / dist * step);
        } else {
            p->x = g_target_x;
            p->y = g_target_y;
            p->state = PARTICIPANT_STATE_ALIVE;
        }
    }
}

Participant *house_input_selected(void) {
    return g_selected;
}

HouseInputLog *house_input_get_log(void) {
    return &g_log;
}

void house_input_clear_log(void) {
    g_log.count = 0;
    g_log.head = 0;
}
```

**Integração (≤10 linhas):**
1. Inclua `house_input.h` no `main.c` e chame `house_input_init()` após `game_init()`.
2. No loop de eventos SDL, passe cliques (botão esquerdo) para `house_input_click(evt.button.x, evt.button.y)`.
3. No game loop, chame `house_input_update(dt)` antes de `game_update(dt)`.
4. Use `house_input_selected()` para UI de seleção e `house_input_get_log()` para exibir histórico.
5. Compile: `cc -std=c11 -Iinclude src/*.c -o bbb2002 -lSDL2`.
