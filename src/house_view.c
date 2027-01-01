/* The original continuous house: TERRAIN indexed 48x24 tiles + MAPS.
 * Verified against loaders 00427390 and blitter 00429340 in BBB.exe.
 * No replacement floors or room panels are drawn here. */
#include "house_view.h"
#include "dat.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

static uint16_t *house;
static int map_w, map_h;
static float camera_x, camera_y, scale = .85f;
static bool overview;

static uint32_t word(const unsigned char *p) { uint32_t v; memcpy(&v,p,4); return v; }
static uint16_t half(const unsigned char *p) { uint16_t v; memcpy(&v,p,2); return v; }
static unsigned char *section(const char *name, uint32_t *size) {
    uint32_t off;
    if (!dat_find_section(DAT_TYPE_PRIMARY,name,&off,size)) return NULL;
    unsigned char *p = malloc(*size);
    if (p && dat_read(DAT_TYPE_PRIMARY,off,p,*size) != *size) { free(p); p = NULL; }
    return p;
}
bool house_view_init(void) {
    if (house) return true;
    uint32_t ts = 0, ms = 0;
    unsigned char *t = section("[TERRAIN]",&ts), *m = section("[MAPS]",&ms);
    bool ok = false;
    if (!t || !m || ts < 12 || ms < 16) goto done;
    uint32_t count = word(t), palettes = word(t+4), bytes = word(t+8);
    if (!count || count > 10000 || palettes > 256 || count > (ts-12)/12) goto done;
    uint32_t pal = 12+count*12, data = pal+palettes*1024;
    if (data > ts || bytes > ts-data || word(m) != 1) goto done;
    uint32_t cols = word(m+8), rows = word(m+12);
    if (!cols || !rows || cols > 128 || rows > 128 || cols*rows > (ms-16)/3) goto done;
    map_w = cols*48; map_h = rows*24;
    house = calloc((size_t)map_w*map_h,sizeof *house);
    if (!house) goto done;
    for (uint32_t x = 0; x < cols; x++) for (uint32_t y = 0; y < rows; y++) {
        unsigned cell = half(m+16+(x*rows+y)*2), id = cell&0x7fff;
        if (id >= count) goto invalid;
        const unsigned char *r = t+12+id*12;
        uint32_t offset = word(r), bank = word(r+4);
        if (bytes < 1152 || offset > bytes-1152 || bank >= palettes) goto invalid;
        for (int yy = 0; yy < 24; yy++) for (int xx = 0; xx < 48; xx++) {
            int sx = cell&0x8000 ? 47-xx : xx;
            unsigned index = t[data+offset+yy*48+sx];
            house[(y*24+yy)*map_w+x*48+xx] = half(t+pal+bank*1024+index*2);
        }
    }
    house_view_follow(); ok = true; goto done;
invalid:
    free(house); house = NULL;
done:
    free(t); free(m); return ok;
}
void house_view_shutdown(void) { free(house); house = NULL; overview = false; }
void house_view_prepare(void) {
    if (!house || map_w <= 0 || map_h <= 0) return; /* sem mapa: escala nao vira inf/NaN */
    GameState *g = game_get_state();
    if (overview) {
        scale = fminf(640.f/map_w,330.f/map_h);
        camera_x = (map_w-640/scale)/2; camera_y = 0;
    } else {
        scale = .85f;
        if (g && g->active_participant_id >= 0 && g->active_participant_id < g->participant_count) {
            Participant *p = &g->participants[g->active_participant_id];
            camera_x = p->x*4-320/scale;
            camera_y = p->y*4-195/scale;
        }
        camera_x = fmaxf(0,fminf(camera_x,map_w-640/scale));
        camera_y = fmaxf(0,fminf(camera_y,map_h-330/scale));
    }
}
void house_view_background(void) {
    if (!house) return;
    for (int y = HOUSE_SCENE_TOP; y < HOUSE_SCENE_BOTTOM; y++) for (int x = 0; x < 640; x++) {
        int wx = (int)floorf(camera_x+x/scale), wy = (int)floorf(camera_y+(y-HOUSE_SCENE_TOP)/scale);
        uint16_t c = wx >= 0 && wx < map_w && wy >= 0 && wy < map_h ? house[wy*map_w+wx] : 0;
        window_set_pixel(x,y,c ? c : 0x0864);
    }
}
void house_view_project(int x, int y, int *sx, int *sy) {
    if (!sx || !sy) return;
    *sx = (int)lroundf((x*4-camera_x)*scale);
    *sy = HOUSE_SCENE_TOP+(int)lroundf((y*4-camera_y)*scale);
}
bool house_view_floor(int x, int y) {
    return house && x >= 0 && y >= 0 && x < map_w/4 && y < map_h/4 && house[(y*4)*map_w+x*4] != 0;
}
bool house_view_unproject(int sx, int sy, int *x, int *y) {
    if (!x || !y || !house || !isfinite(scale) || scale <= 0.0f) return false;
    if (sy < HOUSE_SCENE_TOP || sy >= HOUSE_SCENE_BOTTOM) return false;
    *x = (int)lroundf((camera_x+sx/scale)/4);
    *y = (int)lroundf((camera_y+(sy-HOUSE_SCENE_TOP)/scale)/4);
    return house_view_floor(*x,*y);
}
float house_view_scale(void) { return scale; }
bool house_view_overview(void) { return overview; }
void house_view_toggle(void) { overview = !overview; }
void house_view_follow(void) { overview = false; }
/* Arrow input must never latch the camera away from the player. */
void house_view_pan(int x, int y) { (void)x; (void)y; }
void house_view_text(const char *text, int x, int y, uint16_t color) {
    if (!text) return;
    /* A one-pixel halo preserves the art between letters, without a label box. */
    font_draw_text(text,x-1,y,0x0000,1); font_draw_text(text,x+1,y,0x0000,1);
    font_draw_text(text,x,y-1,0x0000,1); font_draw_text(text,x,y+1,0x0000,1);
    font_draw_text(text,x,y,color,1);
}
