/* Original continuous house, transparent furniture and animated participants. */
#include "house_render.h"
#include "artwork.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "house_input.h"
#include "rooms.h"
#include "autonomy.h"
#include "house_view.h"
#include <math.h>
#include <string.h>

static bool initialized;
static float animation_time;
static int previous_x[GAME_MAX_PARTICIPANTS], previous_y[GAME_MAX_PARTICIPANTS];
static int facing[GAME_MAX_PARTICIPANTS];
static bool flipped[GAME_MAX_PARTICIPANTS];

bool house_render_init(void) {
    if (initialized) return true;
    initialized = font_load() && house_view_init();
    GameState *gs = game_get_state();
    if (gs) for (int i = 0; i < gs->participant_count; i++) {
        previous_x[i] = gs->participants[i].x;
        previous_y[i] = gs->participants[i].y;
        facing[i] = 6;
        flipped[i] = false;
    }
    return initialized;
}
void house_render_shutdown(void) { initialized = false; animation_time = 0; house_view_shutdown(); }
void house_render_update(float dt) { animation_time += dt; }

static void shadow(int x, int y, bool selected) {
    float scale = house_view_scale();
    int rx = (int)ceilf(17*scale), ry = (int)ceilf(5*scale);
    for (int yy = -ry; yy <= ry; yy++)
        for (int xx = -rx; xx <= rx; xx++) {
            float e = (float)(xx*xx)/(rx*rx)+(float)(yy*yy)/(ry*ry);
            if (e > 1) continue;
            int px = x+xx, py = y+yy;
            if (selected && e > .6f) window_set_pixel(px, py, 0xff6a);
            else {
                uint16_t c = window_get_pixel(px, py);
                window_set_pixel(px, py, (c>>1)&0x7bef);
            }
        }
}

/* Furniture from the original GRAPH bank. The floor/walls are the continuous
 * original TERRAIN/MAPS image; these are transparent, correctly scaled sprites. */
static const struct { int sprite, x, y; } furniture[] = {
    {13333,145,119}, {13335,177,106}, {13337,207,92},
    {13349,250,151}, {13348,282,169},
    {13321,346,148}, {13357,157,207}, {13358,180,215},
    {13363,64,359}, {13340,330,232}, {13338,352,222},
    {13344,309,212}, {13344,283,226}, {13339,457,270}
};

void house_render_frame(void) {
    if (!initialized) return;
    GameState *gs = game_get_state();
    if (!gs) return;
    window_clear(0x0864);
    house_view_prepare();
    house_view_background();
    /* Back-to-front painter's order in the shared world coordinate system. */
    int order[GAME_MAX_PARTICIPANTS], n = 0;
    for (int i = 0; i < gs->participant_count; i++) {
        if (!game_is_participant_active(i)) continue;
        int k = n++;
        while (k > 0 && gs->participants[order[k-1]].y > gs->participants[i].y) {
            order[k] = order[k-1]; k--;
        }
        order[k] = i;
    }
    int props[sizeof furniture/sizeof furniture[0]], np = sizeof props/sizeof props[0];
    for (int j = 0; j < np; j++) {
        int k = j;
        while (k && furniture[props[k-1]].y > furniture[j].y) { props[k] = props[k-1]; k--; }
        props[k] = j;
    }
    int prop = 0;
    float scale = house_view_scale();
    for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = i == gs->active_participant_id;
        while (prop < np && furniture[props[prop]].y <= p->y) {
            int k = props[prop++], sx, sy;
            house_view_project(furniture[k].x, furniture[k].y, &sx, &sy);
            artwork_prop(furniture[k].sprite, sx, sy, scale);
        }
        int sx, sy; house_view_project(p->x, p->y, &sx, &sy);
        shadow(sx, sy, selected);
        int dx = p->x-previous_x[i], dy = p->y-previous_y[i];
        int frame = 6;
        if (p->state == PARTICIPANT_STATE_WALKING) {
            if (dx || dy) {
                facing[i] = dy < 0 ? (dx ? 1 : 0) : dy > 0 ? (dx ? 5 : 6) : 3;
                flipped[i] = dx < 0;
            }
            frame = 36+((int)(animation_time*8)%4)*9+facing[i];
        }
        artwork_actor_scaled(i%12, frame, sx, sy,
                      p->state == PARTICIPANT_STATE_WALKING && flipped[i], scale);
        previous_x[i] = p->x; previous_y[i] = p->y;
    }
    while (prop < np) {
        int k = props[prop++], sx, sy;
        house_view_project(furniture[k].x, furniture[k].y, &sx, &sy);
        artwork_prop(furniture[k].sprite, sx, sy, scale);
    }
    /* Light the floor, furniture and actors together; labels stay readable. */
    if (gs->current_phase == DAY_PHASE_NIGHT || gs->current_phase == DAY_PHASE_EVENING) {
        for (int y = 38; y < 368; y++) for (int x = 0; x < 640; x++) {
            unsigned c = window_get_pixel(x, y);
            if (gs->current_phase == DAY_PHASE_NIGHT) c = ((c>>1)&0x7bef)+((c>>3)&0x18e3)+0x0002;
            else c = c-((c>>3)&0x18e3);
            window_set_pixel(x, y, c);
        }
    }
    /* Place the selected name first; nearby labels must not cover each other. */
    struct { int x,y,w; } labels[GAME_MAX_PARTICIPANTS];
    int label_count = 0;
    for (int pass = 0; pass < 2; pass++) for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = i == gs->active_participant_id;
        if (selected != (pass == 0)) continue;
        int sx, sy; house_view_project(p->x, p->y, &sx, &sy);
        if (sx < -12 || sx > 652 || sy < HOUSE_SCENE_TOP+12 || sy >= HOUSE_SCENE_BOTTOM) continue;
        if (house_view_overview() && !selected) continue;
        int w = font_measure_text(p->name)+4;
        int bx = sx-w/2, by = sy-(int)(83*scale)-14;
        int x = 0, y = 0; bool placed = false;
        static const int offsets[] = {0,-16,16,-32,32,-48,48,-64,64};
        for (int v = 0; v < 9 && !placed; v++) for (int h = 0; h < 5 && !placed; h++) {
            x = bx+offsets[h]*2; y = by+offsets[v];
            if (x < 2) x = 2;
            if (x+w > 638) x = 638-w;
            if (y < 42) y = 42;
            if (y > 329) continue;
            bool collision = false;
            for (int k = 0; k < label_count; k++)
                if (x < labels[k].x+labels[k].w+2 && x+w+2 > labels[k].x &&
                    y < labels[k].y+17 && y+17 > labels[k].y) collision = true;
            if (!collision) placed = true;
        }
        if (!placed) continue;
        labels[label_count].x = x; labels[label_count].y = y; labels[label_count++].w = w;
        house_view_text(p->name, x+2, y+2, selected ? 0xff6a : 0xffff);
    }
    if (house_view_overview()) {
        for (int i = 0; i < ROOM_COUNT; i++) {
            const RoomInfo *r = rooms_get((RoomId)i);
            int x, y; house_view_project(r->x+r->w/2, r->y+r->h/2, &x, &y);
            house_view_text(r->name, x-font_measure_text(r->name)/2, y+3, 0xef7d);
        }
    }
}
