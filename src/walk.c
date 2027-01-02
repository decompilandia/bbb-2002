#include "walk.h"
#include "game.h"
#include "simulation.h"
#include "dat.h"

#include <math.h>
#include <string.h>

#define NAV_COLS 112
#define NAV_ROWS 160
#define NAV_CELLS (NAV_COLS*NAV_ROWS)
#define NAV_X(cell) (((cell)%NAV_COLS)*6+3.f)
#define NAV_Y(cell) (((cell)/NAV_COLS)*3+1.5f)

/* 4 map pixels/world unit; a 36px stride at 8 frames/s (4 frames/cycle). */
#define WALK_SPEED   18.0f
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
    float distance, stalled, route_timer;
    float requested_x, requested_y, progress_tx, progress_ty;
    float progress_distance, progress_timer;
} WalkState;

static WalkState ws[GAME_MAX_PARTICIPANTS];
static int last_count = 0;
static unsigned char map_flags[128*128];
static unsigned map_cols, map_rows;
static unsigned char nav_edges[NAV_CELLS], nav_known[NAV_CELLS];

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

void walk_reset(void) {
    memset(ws, 0, sizeof ws); last_count = 0; load_collision_map();
    memset(nav_known, 0, sizeof nav_known);
}
void walk_place_participants(void) {
    /* New games can place an anchor inside a prop or MAPS
     * solid. Resolve it once, before camera/input and the first path. */
    GameState *g=game_get_state();
    if(!g)return;
    for(int i=0;i<g->participant_count;i++) {
        Participant *p=&g->participants[i];
        if(p->state==PARTICIPANT_STATE_ELIMINATED || !walk_blocked(p->x,p->y))continue;
        float best=INFINITY; int bx=p->x,by=p->y;
        for(int cell=0;cell<NAV_CELLS;cell++) {
            int x=(int)lroundf(NAV_X(cell)),y=(int)lroundf(NAV_Y(cell));
            float d=((float)x-p->x)*((float)x-p->x)+((float)y-p->y)*((float)y-p->y);
            if(d<best && !walk_blocked(x,y)) { best=d; bx=x; by=y; }
        }
        p->x=bx; p->y=by;
    }
}
int walk_is_moving(int idx) { return idx >= 0 && idx < GAME_MAX_PARTICIPANTS && ws[idx].has_target; }
void walk_stop(int idx) {
    if (idx < 0 || idx >= GAME_MAX_PARTICIPANTS) return;
    ws[idx].has_target = false;
    ws[idx].dx = ws[idx].dy = 0;
    Participant *p = game_get_participant(idx);
    if (p && p->state == PARTICIPANT_STATE_WALKING) p->state = PARTICIPANT_STATE_ALIVE;
}
void walk_direction(int idx, float *dx, float *dy) {
    if (!dx || !dy) return;
    *dx = *dy = 0;
    if (idx >= 0 && idx < GAME_MAX_PARTICIPANTS) { *dx = ws[idx].dx; *dy = ws[idx].dy; }
}
float walk_animation_time(int idx) {
    return idx >= 0 && idx < GAME_MAX_PARTICIPANTS ? ws[idx].distance/WALK_SPEED : 0;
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

static int map_passable(int x,int y) {
    return x>=0 && y>=0 && (unsigned)x<map_cols && (unsigned)y<map_rows &&
           (map_flags[x*map_rows+y]&4);
}

int walk_blocked(float x, float y)
{
    if (!isfinite(x) || !isfinite(y)) return 1;
    if (map_cols) {
        if (x < 0 || y < 0 || x >= map_cols*12 || y >= map_rows*6) return 1;
        unsigned cx = (unsigned)(x/12), cy = (unsigned)(y/6);
        if (!map_passable(cx,cy)) {
            /* MAPS has diagonal door thresholds: eight-connected passable
             * cells meet at a raster corner. Keep a one-unit portal there
             * for continuous motion and integer participant coordinates.
             * Cell interiors and furniture remain solid. */
            int bx=(int)lroundf(x/12), by=(int)lroundf(y/6);
            int portal=fabsf(x-bx*12)<=1 && fabsf(y-by*6)<=1 &&
                ((map_passable(bx-1,by-1) && map_passable(bx,by)) ||
                 (map_passable(bx-1,by) && map_passable(bx,by-1)));
            if(!portal)return 1;
        }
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

/* Route on half-size MAPS cells (6x3 world units). The DAT passability
 * and furniture footprints supply static obstacles; people are dynamic.
 * A blocked furniture target resolves to a reachable approach point. */
/* A route must account for the people that the step collision will reject.
 * Otherwise a visible static shortcut can lead straight into a waiting NPC.
 * Permit escape from an existing overlap, never movement deeper into it. */
static int person_blocks(float x,float y,float tx,float ty,float ox,float oy) {
    float dx=tx-x,dy=ty-y,len2=dx*dx+dy*dy;
    float t=len2?((ox-x)*dx+(oy-y)*dy)/len2:0;
    t=fmaxf(0,fminf(1,t));
    float old=(x-ox)*(x-ox)+(y-oy)*(y-oy);
    float nx=x+t*dx-ox,ny=y+t*dy-oy,near=nx*nx+ny*ny;
    return near<WALK_SEP*WALK_SEP && near<old-.001f;
}
static int clear_people(const WalkState *w,float x,float y,float tx,float ty) {
    GameState *g=game_get_state();
    for(int i=0;i<g->participant_count;i++) {
        if(&ws[i]==w || g->participants[i].state==PARTICIPANT_STATE_ELIMINATED)continue;
        float ox=ws[i].initialized?ws[i].x:g->participants[i].x;
        float oy=ws[i].initialized?ws[i].y:g->participants[i].y;
        if(person_blocks(x,y,tx,ty,ox,oy))return 0;
    }
    return 1;
}

static int clear_route(const WalkState *w,float x,float y,float tx,float ty) {
    return clear_segment(x,y,tx,ty) && clear_people(w,x,y,tx,ty);
}

static void plan_path(WalkState *w) {
    w->path_count = w->path_next = 0;
    w->goal_x=w->tx; w->goal_y=w->ty;
    if (clear_route(w,w->x,w->y,w->tx,w->ty)) return;
    int start = -1;
    float closest = INFINITY;
    for (int cell = 0; cell < NAV_CELLS; cell++) {
        float x = NAV_X(cell), y = NAV_Y(cell);
        float d = (x-w->x)*(x-w->x)+(y-w->y)*(y-w->y);
        if (d < closest && !blocked_position(x,y) &&
            (blocked_position(w->x,w->y) || clear_route(w,w->x,w->y,x,y))) { closest = d; start = cell; }
    }
    if (start < 0) { w->has_target = false; return; }
    /* Snapshot dynamic edges once per plan; keep the static MAPS cache. */
    static const int dx[] = {-1,1,0,0,-1,-1,1,1}, dy[] = {0,0,-1,1,-1,1,-1,1};
    unsigned char people_edges[NAV_CELLS]={0};
    GameState *g=game_get_state();
    for(int i=0;i<g->participant_count;i++) {
        if(&ws[i]==w || g->participants[i].state==PARTICIPANT_STATE_ELIMINATED)continue;
        float ox=ws[i].initialized?ws[i].x:g->participants[i].x;
        float oy=ws[i].initialized?ws[i].y:g->participants[i].y;
        int cx=(int)(ox/6),cy=(int)(oy/3);
        for(int y=cy-6;y<=cy+6;y++)for(int x=cx-3;x<=cx+3;x++)
            if(x>=0 && x<NAV_COLS && y>=0 && y<NAV_ROWS) {
                int cell=y*NAV_COLS+x;
                for(int dir=0;dir<8;dir++) {
                    int nx=x+dx[dir],ny=y+dy[dir];
                    if(nx>=0 && nx<NAV_COLS && ny>=0 && ny<NAV_ROWS &&
                       person_blocks(NAV_X(cell),NAV_Y(cell),NAV_X(ny*NAV_COLS+nx),NAV_Y(ny*NAV_COLS+nx),ox,oy))
                        people_edges[cell]|=1u<<dir;
                }
            }
    }
    int parent[NAV_CELLS], queue[NAV_CELLS];
    for (int i = 0; i < NAV_CELLS; i++) parent[i] = -1;
    int head = 0, tail = 0, best = start;
    queue[tail++] = start; parent[start] = start; closest = INFINITY;
    while (head < tail) {
        int cell = queue[head++], cx = cell%NAV_COLS, cy = cell/NAV_COLS;
        float x = NAV_X(cell), y = NAV_Y(cell);
        float d = (x-w->tx)*(x-w->tx)+(y-w->ty)*(y-w->ty);
        if (d < closest) { closest = d; best = cell; }
        if(!nav_known[cell]) {
            nav_edges[cell]=0;
            for(int dir=0;dir<8;dir++) {
                int nx=cx+dx[dir],ny=cy+dy[dir];
                if(nx>=0 && nx<NAV_COLS && ny>=0 && ny<NAV_ROWS &&
                   clear_segment(x,y,NAV_X(ny*NAV_COLS+nx),NAV_Y(ny*NAV_COLS+nx)))
                    nav_edges[cell]|=1u<<dir;
            }
            nav_known[cell]=1;
        }
        for (int dir = 0; dir < 8; dir++) {
            if(!(nav_edges[cell]&(1u<<dir)) || (people_edges[cell]&(1u<<dir)))continue;
            int nx = cx+dx[dir], ny = cy+dy[dir];
            if (nx < 0 || nx >= NAV_COLS || ny < 0 || ny >= NAV_ROWS) continue;
            int next = ny*NAV_COLS+nx;
            if (parent[next] >= 0)continue;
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
    float bx = NAV_X(best), by = NAV_Y(best);
    if (!clear_route(w,bx,by,w->tx,w->ty)) { w->goal_x = bx; w->goal_y = by; }
    else { w->goal_x = w->tx; w->goal_y = w->ty; }
    w->tx = NAV_X(start); w->ty = NAV_Y(start);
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

int walk_finish_near(int idx,float radius) {
    GameState *g=game_get_state();
    int i=resolve_index(g,idx);
    if(i<0 || i>=GAME_MAX_PARTICIPANTS || !isfinite(radius) || radius<0)return 0;
    WalkState *w=&ws[i];
    if(!w->has_target)return hypotf(w->goal_x-w->x,w->goal_y-w->y)<=radius;
    if(hypotf(w->goal_x-w->x,w->goal_y-w->y)>radius ||
       !clear_segment(w->x,w->y,w->goal_x,w->goal_y))return 0;
    w->has_target=false; w->path_count=w->path_next=0;
    if(g->participants[i].state==PARTICIPANT_STATE_WALKING)
        g->participants[i].state=PARTICIPANT_STATE_ALIVE;
    return 1;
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
    ws[i].requested_x=ws[i].tx; ws[i].requested_y=ws[i].ty;
    ws[i].progress_distance=INFINITY; ws[i].progress_timer=0;
    ws[i].has_target = true;
    ws[i].stalled = ws[i].route_timer = 0;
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
            /* Intermediate grid points are not destinations. Skip visible
             * points so a person standing on one cannot deadlock the route. */
            ws[i].route_timer-=dt;
            if(ws[i].path_count && ws[i].route_timer<=0) {
                /* Visibility can change with NPC movement. Recheck at the FSM
                 * cadence, not on every collision integration substep. */
                ws[i].route_timer=.1f;
                if(clear_route(&ws[i],ws[i].x,ws[i].y,ws[i].goal_x,ws[i].goal_y)) {
                    ws[i].path_count=ws[i].path_next=0;
                    ws[i].tx=ws[i].goal_x; ws[i].ty=ws[i].goal_y;
                } else {
                    int end=ws[i].path_next+12;
                    if(end>=ws[i].path_count)end=ws[i].path_count-1;
                    for(int n=end;n>=ws[i].path_next;n--) {
                        int cell=ws[i].path[n];
                        if(clear_route(&ws[i],ws[i].x,ws[i].y,NAV_X(cell),NAV_Y(cell))) {
                            ws[i].tx=NAV_X(cell); ws[i].ty=NAV_Y(cell);
                            ws[i].path_next=n+1; break;
                        }
                    }
                }
            }
            float dx = ws[i].tx - ws[i].x;
            float dy = ws[i].ty - ws[i].y;
            float dist = sqrtf(dx * dx + dy * dy);
            /* Accepted sideways steps can oscillate without advancing along
             * the route. Replan the requested destination when a moving NPC
             * invalidates a waypoint, rather than waiting on "moved != 0". */
            if(ws[i].tx!=ws[i].progress_tx || ws[i].ty!=ws[i].progress_ty ||
               dist<ws[i].progress_distance-.5f) {
                ws[i].progress_tx=ws[i].tx; ws[i].progress_ty=ws[i].ty;
                ws[i].progress_distance=dist; ws[i].progress_timer=0;
            } else ws[i].progress_timer+=dt;
            if(ws[i].progress_timer>1) {
                ws[i].tx=ws[i].requested_x; ws[i].ty=ws[i].requested_y;
                ws[i].progress_distance=INFINITY; ws[i].progress_timer=0;
                ws[i].stalled=ws[i].route_timer=0;
                plan_path(&ws[i]);
                continue;
            }

            if (dist <= WALK_ARRIVE ||
                (WALK_SPEED * dt >= dist &&
                 (!blocked_position(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)))) {
                if (!blocked_position(ws[i].tx, ws[i].ty) || walk_blocked(ws[i].x, ws[i].y)) {
                    ws[i].distance += dist;
                    ws[i].x = ws[i].tx;
                    ws[i].y = ws[i].ty;
                }
                if (ws[i].path_next < ws[i].path_count) {
                    int cell = ws[i].path[ws[i].path_next++];
                    ws[i].tx = NAV_X(cell); ws[i].ty = NAV_Y(cell);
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
                    int occupied=0;
                    for(int j=0;j<g->participant_count;j++) {
                        if(j==i || g->participants[j].state==PARTICIPANT_STATE_ELIMINATED)continue;
                        float ox=g->participants[j].x,oy=g->participants[j].y;
                        float old=hypotf(ws[i].x-ox,ws[i].y-oy),next=hypotf(nx-ox,ny-oy);
                        if(next<WALK_SEP && next<old) { occupied=1; break; }
                    }
                    if(occupied)continue;
                    if (!blocked_position(nx, ny) || blocked_position(ws[i].x, ws[i].y)) {
                        ws[i].dx = nx-ws[i].x; ws[i].dy = ny-ws[i].y;
                        ws[i].distance += hypotf(ws[i].dx,ws[i].dy);
                        ws[i].x = nx; ws[i].y = ny; moved = 1; break;
                    }
                }
                if (!moved && dist < 26.0f) {
                    ws[i].has_target = false;
                    if (g->participants[i].state == PARTICIPANT_STATE_WALKING)
                        g->participants[i].state = PARTICIPANT_STATE_ALIVE;
                }
                ws[i].stalled = moved ? 0 : ws[i].stalled+dt;
                if (ws[i].stalled > 2.0f) {
                    /* A stationary occupant can close a narrow doorway.
                     * Release the route; autonomy can choose a different task. */
                    ws[i].has_target = false;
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
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) ws[i].dx = ws[i].dy = 0;
    /* Sweep in steps smaller than a MAPS cell; a long frame cannot tunnel. */
    while (dt > 0) {
        float step = fminf(dt, .01f);
        walk_step(step);
        dt -= step;
    }
}
