#include "artwork.h"
#include "dat.h"
#include "window.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct { uint16_t *pixels, w, h; int ground; } Picture;
static Picture raw[48], actors[12][72];
static Picture props[96]; /* Original furniture, GRAPH 13320..13415. */
/* Participant roster -> original art order (six men, then six women). */
static const int art_order[12] = {0,1,2,3,4,5,6,7,8,9,10,11};

static Picture *load_image(int id) {
    if (id < 0 || id >= 48) return NULL;
    Picture *p = &raw[id];
    if (!p->pixels) p->pixels = dat_graph_load_image(id, &p->w, &p->h, NULL);
    return p->pixels ? p : NULL;
}

bool artwork_region(int id, int sx, int sy, int sw, int sh,
                    int x, int y, int w, int h) {
    Picture *p = load_image(id);
    uint16_t *fb = window_get_framebuffer();
    if (!p || !fb || w <= 0 || h <= 0 || sx < 0 || sy < 0 ||
        sw <= 0 || sh <= 0 || sw > p->w || sh > p->h ||
        sx > p->w - sw || sy > p->h - sh ||
        w > 8192 || h > 8192 || x < -8192 || y < -8192 ||
        x >= WINDOW_WIDTH || y >= WINDOW_HEIGHT) return false;
    int y0 = y < 0 ? 0 : y, x0 = x < 0 ? 0 : x;
    int y1 = y+h > WINDOW_HEIGHT ? WINDOW_HEIGHT : y+h;
    int x1 = x+w > WINDOW_WIDTH ? WINDOW_WIDTH : x+w;
    for (int dy = y0; dy < y1; dy++)
        for (int dx = x0; dx < x1; dx++) {
            uint16_t c = p->pixels[(sy+(dy-y)*sh/h)*p->w+sx+(dx-x)*sw/w];
            if (c != 0xf81f) fb[dy*WINDOW_WIDTH+dx] = c;
        }
    return true;
}

bool artwork_image(int id, int x, int y) {
    Picture *p = load_image(id);
    return p && artwork_region(id, 0, 0, p->w, p->h, x, y, p->w, p->h);
}

bool artwork_overlay(int id, int backdrop_id, int x, int y) {
    Picture *p = load_image(id), *bg = load_image(backdrop_id);
    if (!p || !bg || p->w != bg->w || p->h != bg->h) return false;
    for (int yy = 0; yy < p->h; yy++) {
        int first = p->w, last = -1;
        for (int xx = 0; xx < p->w; xx++) {
            unsigned c = p->pixels[yy*p->w+xx], b = bg->pixels[yy*bg->w+xx];
            /* GRAPH 2/3 backgrounds differ by quantization/dither. Ignore
             * differences up to 24/255; retain original pixels between the
             * detected edges of each solid panel row, including its borders. */
            int dr = abs((int)(c>>11)-(int)(b>>11));
            int dg = abs((int)((c>>5)&63)-(int)((b>>5)&63));
            int db = abs((int)(c&31)-(int)(b&31));
            if (dr > 3 || dg > 6 || db > 3) {
                if (first == p->w) first = xx;
                last = xx;
            }
        }
        for (int xx = first; xx <= last; xx++) {
            uint16_t c = p->pixels[yy*p->w+xx];
            if (c != 0xf81f) window_set_pixel(x+xx,y+yy,c);
        }
    }
    return true;
}

static void draw_scaled(Picture *p, int x, int y, int ax, int ay, bool flip, float scale) {
    if (!p || !p->pixels || !p->w || !p->h ||
        !isfinite(scale) || scale <= 0.0f || scale > 16.0f) return;
    int w = (int)(p->w*scale), h = (int)(p->h*scale);
    if (w <= 0 || h <= 0) return;
    for (int yy = 0; yy < h; yy++) for (int xx = 0; xx < w; xx++) {
        int sx = xx*p->w/w, sy = yy*p->h/h;
        uint16_t c = p->pixels[sy*p->w+(flip ? p->w-1-sx : sx)];
        if (c != 0xf81f) window_set_pixel(x-(int)(ax*scale)+xx, y-(int)(ay*scale)+yy, c);
    }
}

static Picture *actor_picture(int index, int frame) {
    if (index < 0 || index >= 12 || frame < 0 || frame >= 72) return NULL;
    Picture *p = &actors[art_order[index]][frame];
    if (!p->pixels) {
        p->pixels = dat_graph_load_packed(art_order[index]*909+frame, &p->w, &p->h);
        /* The transparent canvas extends below the feet, differently in each
         * frame and actor. Anchor the actual lowest shoe pixel to the floor. */
        if (p->pixels) for (int yy = 0; yy < p->h; yy++)
            for (int xx = 0; xx < p->w; xx++)
                if (p->pixels[yy*p->w+xx] != 0xf81f) p->ground = yy;
    }
    return p;
}
void artwork_actor_scaled(int index, int frame, int x, int y, bool flip, float scale) {
    Picture *p = actor_picture(index, frame);
    if (!p) return;
    if (!p->pixels) return;
    draw_scaled(p, x, y, p->w/2, p->ground, flip, scale);
}
bool artwork_actor_hit(int index, int frame, int x, int y, bool flip, float scale,
                       int mx, int my) {
    Picture *p = actor_picture(index, frame);
    if (!p || !p->pixels || !isfinite(scale) || scale <= 0 || scale > 16) return false;
    int w = (int)(p->w*scale), h = (int)(p->h*scale);
    int dx = mx-x+(int)((p->w/2)*scale), dy = my-y+(int)(p->ground*scale);
    if (dx < 0 || dy < 0 || dx >= w || dy >= h) return false;
    int sx = dx*p->w/w, sy = dy*p->h/h;
    return p->pixels[sy*p->w+(flip ? p->w-1-sx : sx)] != 0xf81f;
}
void artwork_actor(int index, int frame, int x, int y, bool flip) {
    artwork_actor_scaled(index, frame, x, y, flip, 1.f);
}
void artwork_prop(int sprite, int x, int y, float scale) {
    if (sprite < 13320 || sprite > 13415) return;
    Picture *p = &props[sprite-13320];
    if (!p->pixels) p->pixels = dat_graph_load_packed(sprite, &p->w, &p->h);
    if (p->pixels) draw_scaled(p, x, y, p->w/2, p->h-12, false, scale);
}
bool artwork_prop_hit(int sprite,int x,int y,float scale,int mouse_x,int mouse_y) {
    if(sprite<13320 || sprite>13415 || !isfinite(scale) || scale<=0 || scale>16)return false;
    Picture *p=&props[sprite-13320];
    if(!p->pixels)p->pixels=dat_graph_load_packed(sprite,&p->w,&p->h);
    if(!p->pixels)return false;
    int w=(int)(p->w*scale),h=(int)(p->h*scale);
    int dx=mouse_x-x+(int)((p->w/2)*scale),dy=mouse_y-y+(int)((p->h-12)*scale);
    return dx>=0 && dy>=0 && dx<w && dy<h &&
        p->pixels[(dy*p->h/h)*p->w+dx*p->w/w]!=0xf81f;
}

void artwork_portrait(int index, int x, int y, int w, int h) {
    if (index < 0 || index >= 12) return;
    int a = art_order[index];
    artwork_region(31, (a%3)*80+1, (a/3)*80+1, 78, 78, x, y, w, h);
}

void artwork_shutdown(void) {
    for (int i = 0; i < 48; i++) free(raw[i].pixels);
    for (int i = 0; i < 96; i++) free(props[i].pixels);
    for (int i = 0; i < 12; i++)
        for (int j = 0; j < 72; j++) free(actors[i][j].pixels);
    memset(raw, 0, sizeof raw); memset(actors, 0, sizeof actors);
    memset(props, 0, sizeof props);
}
