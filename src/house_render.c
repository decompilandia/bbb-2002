/* Original GRAPH garden and indexed participant animation frames. */
#include "house_render.h"
#include "artwork.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "house_input.h"
#include "rooms.h"
#include "autonomy.h"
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

/* Interiors are drawn in code; original DAT garden and actor art are retained. */
static void interiors(void) {
    for (int i = 0; i < 4; i++) {
        RoomId ids[] = {ROOM_QUARTO, ROOM_SALA, ROOM_COZINHA, ROOM_BANHO};
        const RoomInfo *r = rooms_get(ids[i]);
        unsigned floor[] = {0x9bce, 0x7bf0, 0xad73, 0x9d78};
        window_draw_rect(r->x, r->y, r->w, r->h, floor[i]);
        for (int y = r->y+30; y < r->y+r->h; y += 18)
            window_draw_rect(r->x, y, r->w, 1, floor[i]-0x1082);
        for (int x = r->x; x < r->x+r->w; x += 30)
            window_draw_rect(x, r->y+30, 1, r->h-30, floor[i]-0x1082);
        window_draw_rect(r->x, r->y, r->w, 25, 0x294b);
        font_draw_text(r->name, r->x+7, r->y+6, 0xffff, 1);
        /* Low walls leave open passages to the original garden. */
        window_draw_rect(r->x, r->y+25, 3, r->h-25, 0x318a);
        int x = r->x+12, y = r->y+34;
        if (ids[i] == ROOM_QUARTO) {
            for (int b = 0; b < 3; b++) {
                window_draw_rect(x+b*43, y, 34, 48, 0x51e8);
                window_draw_rect(x+2+b*43, y+3, 30, 41, 0x63f8);
                window_draw_rect(x+4+b*43, y+4, 26, 11, 0xef7c);
            }
        } else if (ids[i] == ROOM_COZINHA) {
            window_draw_rect(x, y, 122, 28, 0xded9);
            window_draw_rect(x, y+22, 122, 6, 0x738e);
            for (int b = 0; b < 3; b++) window_draw_rect(x+9+b*18, y+5, 10, 10, 0x2104);
            window_draw_rect(x+83, y+4, 30, 15, 0x8492);
        } else if (ids[i] == ROOM_SALA) {
            window_draw_rect(x+6, y, 110, 35, 0x2890);
            window_draw_rect(x+13, y+4, 96, 22, 0x637c);
            window_draw_rect(x+6, y+28, 110, 7, 0x18ac);
        } else {
            window_draw_rect(x, y, 46, 33, 0xe75c);
            window_draw_rect(x+5, y+5, 36, 23, 0x6d9c);
            window_draw_rect(x+75, y, 40, 24, 0xe75c);
            window_draw_rect(x+83, y+3, 24, 14, 0x84b4);
        }
    }
    window_draw_rect(6, 180, 628, 5, 0x318a);
}

void house_render_frame(void) {
    if (!initialized) return;
    GameState *gs = game_get_state();
    if (!gs) return;
    window_clear(0x18c5);
    artwork_image(4, 0, 0);
    interiors();
    /* Water destination in the playable lower garden, with a tiled rim. */
    for (int y = -65; y <= 65; y++) for (int x = -73; x <= 73; x++) {
        if (x*x*65*65+y*y*73*73 > 73*73*65*65) continue;
        bool water = x*x*57*57+y*y*65*65 < 65*65*57*57;
        window_set_pixel(558+x, 272+y, water ? (((y+x/3)%13 == 0) ? 0x6e9f : 0x353b) : 0xbdba);
    }
    /* A gentle blue dusk/night tint leaves actors readable. */
    if (gs->current_phase == DAY_PHASE_NIGHT || gs->current_phase == DAY_PHASE_EVENING) {
        for (int y = 38; y < 368; y++) for (int x = 0; x < 640; x++) {
            unsigned c = window_get_pixel(x, y);
            if (gs->current_phase == DAY_PHASE_NIGHT) c = ((c>>1)&0x7bef)+0x0002;
            else c = c-((c>>3)&0x18e3);
            window_set_pixel(x, y, c);
        }
    }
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
    /* Place the selected name first; nearby labels must not cover each other. */
    struct { int x,y,w; } labels[GAME_MAX_PARTICIPANTS];
    int label_count = 0;
    for (int pass = 0; pass < 2; pass++) for (int j = 0; j < n; j++) {
        int i = order[j];
        Participant *p = &gs->participants[i];
        bool selected = picked ? picked == p : i == gs->active_participant_id;
        if (selected != (pass == 0)) continue;
        int w = font_measure_text(p->name)+8;
        int bx = p->x-w/2, by = p->y-83;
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
        window_draw_rect(x, y, w, 15, selected ? 0x6b2a : 0x10c7);
        font_draw_text(p->name, x+4, y+2, selected ? 0xff6a : 0xffff, 1);
    }
    static const char *areas[] = {"JARDIM", "ACADEMIA", "CONFESSIONARIO", "PISCINA"};
    for (int i = 0; i < 4; i++) {
        window_draw_rect(8+i*159, 347, 144, 15, 0x10c7);
        font_draw_text(areas[i], 14+i*159, 350, 0xffff, 1);
    }
}
