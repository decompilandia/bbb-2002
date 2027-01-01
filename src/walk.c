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

/* Moveis solidos nas coordenadas MAPS (ancoras de house_objects.c).
 * Elipses: rx largo, ry curto (perspectiva isometrica). Piscina,
 * confessionario, vassoura e banheiro sao alvos de interacao, nao solidos:
 * o participante precisa chegar neles. Cama/sofa/mesa/frigobar/academia
 * bloqueiam a passagem, mas nao o clique de acao (house_input usa distancia). */
typedef struct { float x, y, rx, ry; } Obstacle;
static const Obstacle obstacles[] = {
    {145,119,20,9},{177,106,20,9},{207,92,20,9},      /* camas */
    {250,151,22,10},{282,169,22,10},                  /* sofas */
    {346,148,24,11},                                  /* mesa/cozinha */
    {157,207,18,9},{180,215,18,9},                    /* academia */
    {378,125,12,8},                                   /* frigobar */
    {330,232,16,7},{352,222,14,7},{309,212,14,7},{283,226,14,7} /* bancos/espreguicadeira */
};

int walk_blocked(float x, float y)
{
    for (size_t i = 0; i < sizeof obstacles / sizeof obstacles[0]; ++i) {
        float dx = (x - obstacles[i].x) / obstacles[i].rx;
        float dy = (y - obstacles[i].y) / obstacles[i].ry;
        if (dx * dx + dy * dy < 1.0f)
            return 1;
    }
    return 0;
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

            if (dist <= WALK_ARRIVE ||
                (WALK_SPEED * dt >= dist &&
                 (!walk_blocked(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)))) {
                if (!walk_blocked(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)) {
                    ws[i].x = ws[i].tx;
                    ws[i].y = ws[i].ty;
                }
                ws[i].has_target = false;
                if (g->participants[i].state == PARTICIPANT_STATE_WALKING)
                    g->participants[i].state = PARTICIPANT_STATE_ALIVE;
            } else {
                float step = WALK_SPEED * dt;
                float ux = dx / dist, uy = dy / dist;
                /* Desvia de movel solido girando a direcao ate achar
                 * passagem; se o alvo esta dentro do movel, para na borda. */
                static const float turns[] = {0, 0.6f, -0.6f, 1.2f, -1.2f, 1.8f, -1.8f};
                int moved = 0;
                for (size_t t = 0; t < sizeof turns / sizeof turns[0]; ++t) {
                    float c = cosf(turns[t]), s = sinf(turns[t]);
                    float nx = ws[i].x + (ux * c - uy * s) * step;
                    float ny = ws[i].y + (ux * s + uy * c) * step;
                    if (!walk_blocked(nx, ny) || walk_blocked(ws[i].x, ws[i].y)) {
                        ws[i].x = nx; ws[i].y = ny; moved = 1; break;
                    }
                }
                if (!moved && dist < 26.0f) {
                    ws[i].has_target = false;
                    if (g->participants[i].state == PARTICIPANT_STATE_WALKING)
                        g->participants[i].state = PARTICIPANT_STATE_ALIVE;
                }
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
            float ox_i = ws[i].x, oy_i = ws[i].y, ox_j = ws[j].x, oy_j = ws[j].y;
            ws[i].x += dx * move_i;
            ws[i].y += dy * move_i;
            ws[j].x -= dx * move_j;
            ws[j].y -= dy * move_j;
            if (walk_blocked(ws[i].x, ws[i].y) && !walk_blocked(ox_i, oy_i)) {
                ws[i].x = ox_i; ws[i].y = oy_i;
            }
            if (walk_blocked(ws[j].x, ws[j].y) && !walk_blocked(ox_j, oy_j)) {
                ws[j].x = ox_j; ws[j].y = oy_j;
            }

            ws[i].x = clampf(ws[i].x, 0.0f, WALK_MAX_X);
            ws[i].y = clampf(ws[i].y, 0.0f, WALK_MAX_Y);
            ws[j].x = clampf(ws[j].x, 0.0f, WALK_MAX_X);
            ws[j].y = clampf(ws[j].y, 0.0f, WALK_MAX_Y);

            sync_participant(g, i);
            sync_participant(g, j);
        }
    }
}
