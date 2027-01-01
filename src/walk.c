#include "walk.h"
#include "game.h"
#include "simulation.h"
#include "dat.h"

#include <math.h>
#include <string.h>

#define NAV_COLS 112
#define NAV_ROWS 80
#define NAV_CELLS (NAV_COLS*NAV_ROWS)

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
    unsigned short path[NAV_CELLS];
    int path_count, path_next;
    float goal_x, goal_y;
    float dx, dy; /* Accepted movement before integer position quantization. */
} WalkState;

static WalkState ws[GAME_MAX_PARTICIPANTS];
static int last_count = 0;
static unsigned char map_flags[128*128];
static unsigned map_cols, map_rows;

/* MAPS loader 00422d60: x-major uint16 terrain, then x-major flags.
 * 00422e20 sets passability bit 4; 00422bbf initializes that bit. World units = 4px,
 * original map cells = 48x24px, hence 12x6 simulation units. */
static void load_collision_map(void) {
    uint32_t off, size;
    unsigned char h[16];
    map_cols = map_rows = 0;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[MAPS]", &off, &size) ||
        dat_read(DAT_TYPE_PRIMARY, off, h, sizeof h) != sizeof h) return;
    uint32_t count, cols, rows;
    memcpy(&count, h, 4); memcpy(&cols, h+8, 4); memcpy(&rows, h+12, 4);
    if (count != 1 || !cols || !rows || cols > 128 || rows > 128 ||
        size < 16 || cols*rows > (size-16)/3) return;
    if (dat_read(DAT_TYPE_PRIMARY, off+16+cols*rows*2, map_flags, cols*rows) != cols*rows) return;
    map_cols = cols; map_rows = rows;
}

void walk_reset(void) { memset(ws, 0, sizeof ws); last_count = 0; load_collision_map(); }
int walk_is_moving(int idx) { return idx >= 0 && idx < GAME_MAX_PARTICIPANTS && ws[idx].has_target; }
void walk_direction(int idx, float *dx, float *dy) {
    if (!dx || !dy) return;
    *dx = *dy = 0;
    if (idx >= 0 && idx < GAME_MAX_PARTICIPANTS) { *dx = ws[idx].dx; *dy = ws[idx].dy; }
}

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
    if (!isfinite(x) || !isfinite(y)) return 1;
    if (map_cols) {
        if (x < 0 || y < 0 || x >= map_cols*12 || y >= map_rows*6) return 1;
        unsigned cx = (unsigned)(x/12), cy = (unsigned)(y/6);
        if (!(map_flags[cx*map_rows+cy] & 4)) return 1;
    }
    for (size_t i = 0; i < sizeof obstacles / sizeof obstacles[0]; ++i) {
        float dx = (x - obstacles[i].x) / obstacles[i].rx;
        float dy = (y - obstacles[i].y) / obstacles[i].ry;
        if (dx * dx + dy * dy < 1.0f)
            return 1;
    }
    return 0;
}

static int blocked_position(float x, float y) {
    return walk_blocked(x,y) || walk_blocked(roundf(x),roundf(y));
}

static int clear_segment(float x, float y, float tx, float ty) {
    float distance = hypotf(tx-x,ty-y);
    int steps = (int)ceilf(distance);
    for (int i = 1; i <= steps; i++)
        if (blocked_position(x+(tx-x)*i/steps,y+(ty-y)*i/steps)) return 0;
    return 1;
}

/* Route on half-width MAPS cells (6x6 world units). The DAT passability
 * and the furniture footprints are the only obstacle sources. A blocked
 * furniture target resolves to the nearest reachable approach point. */
static void plan_path(WalkState *w) {
    w->path_count = w->path_next = 0;
    if (clear_segment(w->x,w->y,w->tx,w->ty)) return;
    int start = -1;
    float closest = INFINITY;
    for (int cell = 0; cell < NAV_CELLS; cell++) {
        float x = (cell%NAV_COLS)*6+3, y = (cell/NAV_COLS)*6+3;
        float d = (x-w->x)*(x-w->x)+(y-w->y)*(y-w->y);
        if (d < closest && !blocked_position(x,y)) { closest = d; start = cell; }
    }
    if (start < 0) { w->has_target = false; return; }
    int parent[NAV_CELLS], queue[NAV_CELLS];
    for (int i = 0; i < NAV_CELLS; i++) parent[i] = -1;
    int head = 0, tail = 0, best = start;
    queue[tail++] = start; parent[start] = start; closest = INFINITY;
    while (head < tail) {
        int cell = queue[head++], cx = cell%NAV_COLS, cy = cell/NAV_COLS;
        float x = cx*6+3, y = cy*6+3;
        float d = (x-w->tx)*(x-w->tx)+(y-w->ty)*(y-w->ty);
        if (d < closest) { closest = d; best = cell; }
        static const int dx[] = {-1,1,0,0}, dy[] = {0,0,-1,1};
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx+dx[dir], ny = cy+dy[dir];
            if (nx < 0 || nx >= NAV_COLS || ny < 0 || ny >= NAV_ROWS) continue;
            int next = ny*NAV_COLS+nx;
            if (parent[next] >= 0 || !clear_segment(x,y,nx*6+3,ny*6+3)) continue;
            parent[next] = cell; queue[tail++] = next;
        }
    }
    int cell = best;
    do { w->path[w->path_count++] = (unsigned short)cell; cell = parent[cell]; } while (cell != parent[cell]);
    if (w->path[w->path_count-1] != start) w->path[w->path_count++] = (unsigned short)start;
    for (int i = 0; i < w->path_count/2; i++) {
        unsigned short tmp = w->path[i];
        w->path[i] = w->path[w->path_count-1-i]; w->path[w->path_count-1-i] = tmp;
    }
    float bx = (best%NAV_COLS)*6+3, by = (best/NAV_COLS)*6+3;
    if (!clear_segment(bx,by,w->tx,w->ty)) { w->goal_x = bx; w->goal_y = by; }
    else { w->goal_x = w->tx; w->goal_y = w->ty; }
    w->tx = (start%NAV_COLS)*6+3; w->ty = (start/NAV_COLS)*6+3;
    w->path_next = 1;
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
    plan_path(&ws[i]);
    g->participants[i].state = PARTICIPANT_STATE_WALKING;
}

static void walk_step(float dt)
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
                 (!blocked_position(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)))) {
                if (!blocked_position(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)) {
                    ws[i].x = ws[i].tx;
                    ws[i].y = ws[i].ty;
                }
                if (ws[i].path_next < ws[i].path_count) {
                    int cell = ws[i].path[ws[i].path_next++];
                    ws[i].tx = (cell%NAV_COLS)*6+3; ws[i].ty = (cell/NAV_COLS)*6+3;
                    continue;
                }
                if (ws[i].path_count) {
                    ws[i].path_count = 0;
                    ws[i].tx = ws[i].goal_x; ws[i].ty = ws[i].goal_y;
                    continue;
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
                    if (!blocked_position(nx, ny) || blocked_position(ws[i].x, ws[i].y)) {
                        ws[i].dx = nx-ws[i].x; ws[i].dy = ny-ws[i].y;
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
            if (!blocked_position(ox_i, oy_i) && !clear_segment(ox_i,oy_i,ws[i].x,ws[i].y)) {
                ws[i].x = ox_i; ws[i].y = oy_i;
            }
            if (!blocked_position(ox_j, oy_j) && !clear_segment(ox_j,oy_j,ws[j].x,ws[j].y)) {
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

void walk_update(float dt) {
    if (!isfinite(dt) || dt <= 0) return;
    /* Sweep in steps smaller than a MAPS cell; a long frame cannot tunnel. */
    while (dt > 0) {
        float step = fminf(dt, .01f);
        walk_step(step);
        dt -= step;
    }
}
