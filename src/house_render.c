/* Original continuous house, transparent furniture and animated participants. */
#include "house_render.h"
#include "artwork.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "house_input.h"
#include "autonomy.h"
#include "house_view.h"
#include "house_objects.h"
#include "walk.h"
#include "participant_anim.h"
#include <math.h>
#include <string.h>

static bool initialized;
static int facing[GAME_MAX_PARTICIPANTS];
static bool flipped[GAME_MAX_PARTICIPANTS];

bool house_render_init(void) {
    if (initialized) return true;
    initialized = font_load() && house_view_init();
    GameState *gs = game_get_state();
    if (gs) for (int i = 0; i < gs->participant_count; i++) {
        facing[i] = 8;
        flipped[i] = false;
    }
    return initialized;
}
void house_render_shutdown(void) { initialized = false; house_view_shutdown(); }
void house_render_update(float dt) {
    if (!isfinite(dt) || dt <= 0) return;
    GameState *gs = game_get_state();
    if (!gs) return;
    for (int i = 0; i < gs->participant_count; i++) {
        float dx, dy;
        walk_direction(i, &dx, &dy);
        if (!walk_is_moving(i) || (!dx && !dy)) continue;
        /* GRAPH 0..71: nine headings per row, 0=back, 4=side, 8=front.
         * Use float movement, not differences of rounded screen positions. */
        facing[i] = (int)lroundf(atan2f(fabsf(dx), -dy)*8.f/(float)M_PI);
        if (dx) flipped[i] = dx < 0;
    }
}

static int actor_frame(int i) {
    Participant *p = &game_get_state()->participants[i];
    float dx,dy; walk_direction(i,&dx,&dy);
    participant_anim_action_t act = PARTICIPANT_ANIM_IDLE;
    if (walk_is_moving(i) && (dx || dy)) act = PARTICIPANT_ANIM_WALK;
    else if (p->state == PARTICIPANT_STATE_SWIMMING) act = PARTICIPANT_ANIM_SWIM;
    else if (p->state == PARTICIPANT_STATE_SLEEPING) act = PARTICIPANT_ANIM_LIE_DOWN;
    else if (p->state == PARTICIPANT_STATE_COOKING) act = PARTICIPANT_ANIM_COOK;
    else if (p->state == PARTICIPANT_STATE_TALKING) act = PARTICIPANT_ANIM_TALK;
    return participant_anim_frame(act, facing[i], walk_animation_time(i));
}
bool house_render_actor_hit(int i, int x, int y) {
    GameState *g = game_get_state();
    if (!initialized || !g || i < 0 || i >= g->participant_count) return false;
    int sx,sy; house_view_project(g->participants[i].x,g->participants[i].y,&sx,&sy);
    return artwork_actor_hit(i%12,actor_frame(i),sx,sy,flipped[i],house_view_scale(),x,y);
}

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
    int props[32], np = house_objects_count;
    if (np < 0) np = 0;
    if (np > 32) np = 32; /* props fixo: nao estourar se a tabela crescer */
    for (int j = 0; j < np; j++) {
        int k = j;
        while (k && house_objects[props[k-1]].y > house_objects[j].y) { props[k] = props[k-1]; k--; }
        props[k] = j;
    }
    int prop = 0;
    float scale = house_view_scale();
    for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = i == gs->active_participant_id;
        while (prop < np && house_objects[props[prop]].y <= p->y) {
            int k = props[prop++], sx, sy;
            house_view_project(house_objects[k].x, house_objects[k].y, &sx, &sy);
            artwork_prop(house_objects[k].sprite, sx, sy, scale);
        }
        int sx, sy; house_view_project(p->x, p->y, &sx, &sy);
        shadow(sx, sy, selected);
        /* Frente 17: frame pelo modulo participant_anim (walk/idle
         * identicos as formulas provadas; demais estados = idle ate
         * haver evidencia de sprite por acao no decomp). */
        int frame = actor_frame(i);
        artwork_actor_scaled(i%12, frame, sx, sy,
                      flipped[i], scale);
    }
    while (prop < np) {
        int k = props[prop++], sx, sy;
        house_view_project(house_objects[k].x, house_objects[k].y, &sx, &sy);
        artwork_prop(house_objects[k].sprite, sx, sy, scale);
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
    /* Overview is the original map only: room names lived only in the port,
     * not in the 313 original STRINGS, so no hardcoded labels are drawn. */
}
