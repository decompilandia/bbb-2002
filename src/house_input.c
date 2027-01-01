/* ===== src/house_input.c ===== */
#include "house_input.h"
#include "game.h"
#include <string.h>

static Participant *g_selected = NULL;
static HouseInputLog g_log = {0};

static float dist2(int x1, int y1, int x2, int y2) {
    float dx = (float)x1 - x2;
    float dy = (float)y1 - y2;
    return dx*dx + dy*dy;
}

Participant *house_input_at(int x, int y) {
    GameState *gs = game_get_state();
    if (!gs) return NULL;
    Participant *front = NULL;
    float radius2 = (float)HOUSE_INPUT_SELECT_RADIUS * HOUSE_INPUT_SELECT_RADIUS;
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
        if ((dist2(p->x, p->y, x, y) <= radius2 ||
            (x >= p->x-20 && x <= p->x+20 && y >= p->y-72 && y <= p->y)) &&
            (!front || p->y >= front->y)) front = p;
    }
    return front;
}

void house_input_init(void) {
    g_selected = NULL;
    memset(&g_log, 0, sizeof(g_log));
}

void house_input_shutdown(void) {
    house_input_init();
}

void house_input_click(int x, int y) {
    GameState *gs = game_get_state();
    if (!gs) return;

    Participant *clicked = house_input_at(x, y);

    if (clicked) {
        g_selected = clicked;
        gs->active_participant_id = (int)(clicked-gs->participants);
    }
}

/* Compatibility entry point. Movement belongs exclusively to walk_update. */
void house_input_update(float dt) { (void)dt; }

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
