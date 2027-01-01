/* Original GRAPH garden and indexed participant animation frames. */
#include "house_render.h"
#include "artwork.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "house_input.h"
#include <math.h>
#include <string.h>

static bool initialized;
static float animation_time;
static int previous_x[GAME_MAX_PARTICIPANTS], previous_y[GAME_MAX_PARTICIPANTS];
static int facing[GAME_MAX_PARTICIPANTS];
static bool flipped[GAME_MAX_PARTICIPANTS];

bool house_render_init(void) {
    if (initialized) return true;
    initialized = font_load();
    GameState *gs = game_get_state();
    if (gs) for (int i = 0; i < gs->participant_count; i++) {
        previous_x[i] = gs->participants[i].x;
        previous_y[i] = gs->participants[i].y;
        facing[i] = 6;
        flipped[i] = false;
    }
    return initialized;
}
void house_render_shutdown(void) { initialized = false; animation_time = 0; }
void house_render_update(float dt) { animation_time += dt; }

static void shadow(int x, int y, bool selected) {
    for (int yy = -5; yy <= 5; yy++)
        for (int xx = -17; xx <= 17; xx++) {
            int e = xx*xx*25+yy*yy*289;
            if (e > 7225) continue;
            int px = x+xx, py = y+yy;
            if (selected && e > 4000) window_set_pixel(px, py, 0xff6a);
            else {
                uint16_t c = window_get_pixel(px, py);
                window_set_pixel(px, py, (c>>1)&0x7bef);
            }
        }
}

void house_render_frame(void) {
    if (!initialized) return;
    GameState *gs = game_get_state();
    if (!gs) return;
    window_clear(0x18c5);
    artwork_image(4, 0, 0);
    /* Back-to-front painter's order; participant coordinates are screen pixels. */
    int order[GAME_MAX_PARTICIPANTS], n = 0;
    for (int i = 0; i < gs->participant_count; i++) {
        if (!game_is_participant_active(i)) continue;
        int k = n++;
        while (k > 0 && gs->participants[order[k-1]].y > gs->participants[i].y) {
            order[k] = order[k-1]; k--;
        }
        order[k] = i;
    }
    Participant *picked = house_input_selected();
    for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = picked ? picked == p : i == gs->active_participant_id;
        shadow(p->x, p->y, selected);
        int dx = p->x-previous_x[i], dy = p->y-previous_y[i];
        int frame = 6;
        if (p->state == PARTICIPANT_STATE_WALKING) {
            if (dx || dy) {
                facing[i] = dy < 0 ? (dx ? 1 : 0) : dy > 0 ? (dx ? 5 : 6) : 3;
                flipped[i] = dx < 0;
            }
            frame = 36+((int)(animation_time*8)%4)*9+facing[i];
        }
        artwork_actor(i%12, frame, p->x, p->y,
                      p->state == PARTICIPANT_STATE_WALKING && flipped[i]);
        previous_x[i] = p->x; previous_y[i] = p->y;
    }
    /* Labels after sprites so every name remains readable. */
    for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = picked ? picked == p : i == gs->active_participant_id;
        int w = font_measure_text(p->name)+8;
        int x = p->x-w/2, y = p->y-83;
        if (x < 2) x = 2;
        if (x+w > 638) x = 638-w;
        if (y < 42) y = 42;
        window_draw_rect(x, y, w, 15, selected ? 0x6b2a : 0x10c7);
        font_draw_text(p->name, x+4, y+2, selected ? 0xff6a : 0xffff, 1);
    }
    window_draw_rect(10, 341, 122, 20, 0x10c7);
    font_draw_text("JARDIM / PISCINA", 19, 346, 0xffff, 1);
}
