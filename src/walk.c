#include "walk.h"
#include "game.h"
#include "simulation.h"

#include <math.h>
#include <string.h>

#define WALK_SPEED   65.0f
#define WALK_ARRIVE  1.0f
#define WALK_SEP     9.0f
#define WALK_MAX_X   671.0f
#define WALK_MAX_Y   479.0f

typedef struct {
    int participant_id;
    bool initialized;
    bool has_target;
    float x, y;
    float tx, ty;
} WalkState;

static WalkState ws[GAME_MAX_PARTICIPANTS];
static int last_count = 0;

void walk_reset(void) { memset(ws, 0, sizeof ws); last_count = 0; }
int walk_is_moving(int idx) { return idx >= 0 && idx < GAME_MAX_PARTICIPANTS && ws[idx].has_target; }

static int resolve_index(GameState *g, int idx)
{
    if (!g || idx < 0)
        return -1;
    if (idx < g->participant_count)
        return idx;
    for (int i = 0; i < g->participant_count; ++i) {
        if (g->participants[i].id == idx)
            return i;
    }
    return -1;
}

static float clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void sync_participant(GameState *g, int i)
{
    g->participants[i].x = (int)lroundf(ws[i].x);
    g->participants[i].y = (int)lroundf(ws[i].y);
}

static void reset_slot(int i, GameState *g)
{
    memset(&ws[i], 0, sizeof(ws[i]));
    ws[i].participant_id = g->participants[i].id;
}

void walk_order(int idx, int x, int y)
{
    GameState *g = game_get_state();
    if (!g)
        return;

    int i = resolve_index(g, idx);
    if (i < 0 || i >= g->participant_count)
        return;
    if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED)
        return;

    if (last_count != g->participant_count) {
        memset(ws, 0, sizeof(ws));
        last_count = g->participant_count;
    }
    if (ws[i].participant_id != g->participants[i].id)
        reset_slot(i, g);

    if (!ws[i].initialized) {
        ws[i].x = (float)g->participants[i].x;
        ws[i].y = (float)g->participants[i].y;
        ws[i].initialized = true;
    }

    ws[i].tx = clampf((float)x, 0.0f, WALK_MAX_X);
    ws[i].ty = clampf((float)y, 0.0f, WALK_MAX_Y);
    ws[i].has_target = true;
    g->participants[i].state = PARTICIPANT_STATE_WALKING;
}

void walk_update(float dt)
{
    GameState *g = game_get_state();
    if (!g)
        return;
    if (dt < 0.0f)
        return;
    if (g->paused)
        return;

    if (last_count != g->participant_count) {
        memset(ws, 0, sizeof(ws));
        last_count = g->participant_count;
    }

    for (int i = 0; i < g->participant_count; ++i) {
        if (ws[i].participant_id != g->participants[i].id)
            reset_slot(i, g);

        if (!ws[i].initialized) {
            ws[i].x = (float)g->participants[i].x;
            ws[i].y = (float)g->participants[i].y;
            ws[i].initialized = true;
        }

        if (ws[i].has_target &&
            g->participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
            float dx = ws[i].tx - ws[i].x;
            float dy = ws[i].ty - ws[i].y;
            float dist = sqrtf(dx * dx + dy * dy);

            if (dist <= WALK_ARRIVE || WALK_SPEED * dt >= dist) {
                ws[i].x = ws[i].tx;
                ws[i].y = ws[i].ty;
                ws[i].has_target = false;
                if (g->participants[i].state == PARTICIPANT_STATE_WALKING)
                    g->participants[i].state = PARTICIPANT_STATE_ALIVE;
            } else {
                float step = WALK_SPEED * dt;
                ws[i].x += dx / dist * step;
                ws[i].y += dy / dist * step;
            }
        }

        ws[i].x = clampf(ws[i].x, 0.0f, WALK_MAX_X);
        ws[i].y = clampf(ws[i].y, 0.0f, WALK_MAX_Y);
        sync_participant(g, i);
    }

    for (int i = 0; i < g->participant_count; ++i) {
        if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED)
            continue;
        for (int j = i + 1; j < g->participant_count; ++j) {
            if (g->participants[j].state == PARTICIPANT_STATE_ELIMINATED)
                continue;

            float dx = ws[i].x - ws[j].x;
            float dy = ws[i].y - ws[j].y;
            float dist2 = dx * dx + dy * dy;
            if (dist2 >= WALK_SEP * WALK_SEP)
                continue;

            float dist = sqrtf(dist2);
            if (dist < 0.001f) {
                dx = 1.0f;
                dy = 0.0f;
                dist = 1.0f;
            } else {
                dx /= dist;
                dy /= dist;
            }

            float overlap = WALK_SEP - dist;
            float push = overlap * 0.5f;
            bool human_i=i==simulation_player() && !ws[i].has_target;
            bool human_j=j==simulation_player() && !ws[j].has_target;
            float move_i=human_i?0:human_j?overlap:push;
            float move_j=human_j?0:human_i?overlap:push;
            ws[i].x += dx * move_i;
            ws[i].y += dy * move_i;
            ws[j].x -= dx * move_j;
            ws[j].y -= dy * move_j;

            ws[i].x = clampf(ws[i].x, 0.0f, WALK_MAX_X);
            ws[i].y = clampf(ws[i].y, 0.0f, WALK_MAX_Y);
            ws[j].x = clampf(ws[j].x, 0.0f, WALK_MAX_X);
            ws[j].y = clampf(ws[j].y, 0.0f, WALK_MAX_Y);

            sync_participant(g, i);
            sync_participant(g, j);
        }
    }
}
