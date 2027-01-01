/* Original FONT metrics and GRAPH RLE glyphs (font2dhi.cpp / 0042b730).
 * FONT contains a count and 280-byte font records, not embedded bitmaps. */
#include "font.h"
#include "dat.h"
#include "window.h"
#include <stdlib.h>
#include <string.h>

static FontContext g_font;

bool font_init(void) { return true; }
void font_shutdown(void) {
    free((void *)g_font.glyph_data);
    free((void *)g_font.data);
    memset(&g_font, 0, sizeof g_font);
}

bool font_load(void) {
    uint32_t off, size, record[5];
    if (g_font.loaded) return true;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[FONT]", &off, &size) || size < 284)
        return false;
    uint8_t *data = malloc(size);
    uint8_t *glyphs = calloc(FONT_GLYPH_COUNT, FONT_GLYPH_WIDTH*FONT_GLYPH_HEIGHT);
    if (!data || !glyphs || dat_read(DAT_TYPE_PRIMARY, off, data, size) != size) {
        free(data); free(glyphs); return false;
    }
    memcpy(record, data+4, sizeof record);
    if (record[1] != FONT_GLYPH_WIDTH || record[2] != FONT_GLYPH_HEIGHT) {
        free(data); free(glyphs); return false;
    }
    for (int i = 0; i < FONT_GLYPH_COUNT; i++) {
        uint16_t w, h;
        uint16_t *pixels = dat_graph_load_packed(record[0]+i, &w, &h);
        if (!pixels || w != FONT_GLYPH_WIDTH || h != FONT_GLYPH_HEIGHT) {
            free(pixels); free(data); free(glyphs); return false;
        }
        for (int k = 0; k < w*h; k++)
            glyphs[i*w*h+k] = pixels[k] == 0xf81f ? 0 :
                (uint8_t)(((pixels[k] >> 11) & 31)*255/31);
        free(pixels);
    }
    g_font.data = data; g_font.size = size;
    g_font.width_table = data+24; /* 256 advances indexed by character code */
    g_font.glyph_data = glyphs; g_font.loaded = true;
    return true;
}

uint8_t font_get_glyph_width(int gi) {
    return font_is_valid_glyph(gi) && g_font.loaded ? g_font.width_table[gi+32]+1 : 0;
}

int font_render_glyph(int gi, uint8_t *buffer, int bw, int bh,
                      int x, int y, uint8_t color) {
    if (!g_font.loaded || !buffer || !font_is_valid_glyph(gi)) return -1;
    /* Space has a diagnostic sprite in GRAPH; the original blitter skips it. */
    if (gi == 0) return font_get_glyph_width(gi);
    const uint8_t *glyph = g_font.glyph_data + gi*FONT_GLYPH_WIDTH*FONT_GLYPH_HEIGHT;
    for (int gy = 0; gy < FONT_GLYPH_HEIGHT; gy++) {
        if (y+gy < 0 || y+gy >= bh) continue;
        for (int gx = 0; gx < FONT_GLYPH_WIDTH; gx++) {
            if (x+gx < 0 || x+gx >= bw) continue;
            uint8_t a = glyph[gy*FONT_GLYPH_WIDTH+gx];
            if (a) buffer[(y+gy)*bw+x+gx] = a*color/255;
        }
    }
    return font_get_glyph_width(gi);
}

/* The game uses Latin-1 character codes; accept UTF-8 UI strings too. */
static int next_char(const unsigned char **p) {
    int ch = *(*p)++;
    if ((ch == 0xc2 || ch == 0xc3) && (**p & 0xc0) == 0x80) {
        ch = ((ch & 31) << 6) | (*(*p)++ & 63);
    }
    return ch;
}

int font_measure_text(const char *text) {
    if (!text || (!g_font.loaded && !font_load())) return 0;
    int width = 0;
    const unsigned char *p = (const unsigned char *)text;
    while (*p) {
        int gi = next_char(&p)-32;
        width += font_is_valid_glyph(gi) ? font_get_glyph_width(gi) : 5;
    }
    return width;
}

int font_render_text(const char *text, uint8_t *buffer, int bw, int bh,
                     int x, int y, uint8_t color) {
    if (!text || !buffer || (!g_font.loaded && !font_load())) return -1;
    int cx = x;
    const unsigned char *p = (const unsigned char *)text;
    while (*p) {
        int gi = next_char(&p)-32;
        cx += font_is_valid_glyph(gi) ?
            font_render_glyph(gi, buffer, bw, bh, cx, y, color) : 5;
    }
    return cx-x;
}

void font_draw_text(const char *text, int x, int y, uint16_t color, int scale) {
    uint8_t buf[WINDOW_WIDTH*FONT_GLYPH_HEIGHT] = {0};
    uint16_t *fb = window_get_framebuffer();
    if (!text || !fb || scale < 1 || scale > 4) return;
    font_render_text(text, buf, WINDOW_WIDTH, FONT_GLYPH_HEIGHT, 0, 0, 255);
    int len = font_measure_text(text);
    if (len > WINDOW_WIDTH) len = WINDOW_WIDTH;
    for (int gy = 0; gy < FONT_GLYPH_HEIGHT; gy++)
        for (int gx = 0; gx < len; gx++) {
            int a = buf[gy*WINDOW_WIDTH+gx];
            if (!a) continue;
            for (int sy = 0; sy < scale; sy++)
                for (int sx = 0; sx < scale; sx++) {
                    int px = x+gx*scale+sx, py = y+gy*scale+sy;
                    if (px < 0 || px >= WINDOW_WIDTH || py < 0 || py >= WINDOW_HEIGHT) continue;
                    uint16_t bg = fb[py*WINDOW_WIDTH+px];
                    int r = (((color>>11)&31)*a+((bg>>11)&31)*(255-a))/255;
                    int g = (((color>>5)&63)*a+((bg>>5)&63)*(255-a))/255;
                    int b = ((color&31)*a+(bg&31)*(255-a))/255;
                    fb[py*WINDOW_WIDTH+px] = (r<<11)|(g<<5)|b;
                }
        }
}

FontContext *font_get_context(void) { return &g_font; }
bool font_is_valid_glyph(int gi) { return gi >= 0 && gi < FONT_GLYPH_COUNT; }
int font_get_glyph_count(void) { return FONT_GLYPH_COUNT; }
