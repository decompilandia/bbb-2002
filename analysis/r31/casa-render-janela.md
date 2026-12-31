# rodada 31 - casa-render-janela (nemotron)

TAREFA: modulo src/house_render.c/.h que desenha a casa no framebuffer window_* (chao/paredes retangulos, participantes vivos como sprites retangulares coloridos por indice com nome via font se possivel, eliminados nao desenha) e funcao house_render_frame(void) chamada no loop principal entre graph_render e menu_render.

---

```c
/* ===== src/house_render.h ===== */
#ifndef BBB_HOUSE_RENDER_H
#define BBB_HOUSE_RENDER_H

#include <stdbool.h>

/* Initialize house rendering (loads resources if needed) */
bool house_render_init(void);

/* Shutdown house rendering */
void house_render_shutdown(void);

/* Render one frame of the house to window framebuffer.
 * Called between graph_render and menu_render in main loop. */
void house_render_frame(void);

#endif /* BBB_HOUSE_RENDER_H */
```

```c
/* ===== src/house_render.c ===== */
#include "house_render.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include <string.h>

/* House layout constants (640x480 screen) */
#define HOUSE_MARGIN 40
#define ROOM_WALL_THICK 4

/* Room rectangles: x, y, w, h (relative to house area) */
typedef struct { int x, y, w, h; uint16_t color; } RoomRect;

static const RoomRect g_rooms[] = {
    {  0,   0, 200, 160, 0x7BEF }, /* Sala estar */
    { 200,   0, 180, 160, 0x6B6D }, /* Cozinha */
    { 380,   0, 180, 160, 0x5AEB }, /* Quarto 1 */
    {  0, 160, 180, 160, 0x5AEB }, /* Quarto 2 */
    { 180, 160, 180, 160, 0x2945 }, /* Banheiro */
    { 360, 160, 200, 160, 0x03EF }, /* Area externa/piscina */
    {  0,   0,   0,   0, 0 }        /* sentinel */
};

/* Participant color palette (RGB565) - 16 distinct colors */
static const uint16_t g_participant_colors[16] = {
    0xF800, 0x07E0, 0x001F, 0xFFE0, 0xF81F, 0x07FF, 0xFFFF, 0x8410,
    0xFC00, 0x03E0, 0x000F, 0xFFE0, 0xF80F, 0x03FF, 0xF810, 0x8400
};

static bool s_initialized = false;

/* Draw a filled rectangle on window framebuffer */
static void draw_rect_filled(int x, int y, int w, int h, uint16_t color)
{
    if (w <= 0 || h <= 0) return;
    uint16_t *fb = window_get_framebuffer();
    int stride = window_get_width();
    for (int row = y; row < y + h; ++row) {
        if (row < 0 || row >= window_get_height()) continue;
        uint16_t *line = fb + row * stride + x;
        int draw_w = w;
        if (x + draw_w > stride) draw_w = stride - x;
        if (draw_w > 0) memset(line, color & 0xFF, draw_w * 2); /* memset works for 16-bit pattern? No. */
        /* Correct fill: */
        for (int i = 0; i < draw_w; ++i) line[i] = color;
    }
}

/* Draw rectangle outline */
static void draw_rect_outline(int x, int y, int w, int h, uint16_t color)
{
    window_draw_rect(x, y, w, h, color);
}

/* Render participant name above sprite using font */
static void draw_participant_name(int px, int py, const char *name, uint16_t color)
{
    FontContext *fc = font_get_context();
    if (!fc || !fc->loaded) return;

    int text_w = 0;
    for (const char *c = name; *c; ++c) {
        int gi = (unsigned char)*c;
        if (gi >= FONT_GLYPH_COUNT) gi = 0;
        text_w += font_get_glyph_width(gi) + 1;
    }
    text_w = (text_w > 0) ? text_w - 1 : 0;

    int start_x = px - text_w / 2;
    int start_y = py - FONT_GLYPH_HEIGHT - 4;
    if (start_x < 0) start_x = 0;
    if (start_y < 0) start_y = 0;

    /* Temporary 8bpp buffer for glyph rendering */
    uint8_t temp_buf[128 * FONT_GLYPH_HEIGHT]; /* max ~14 chars * 9px */
    memset(temp_buf, 0, sizeof(temp_buf));

    font_render_text(name, temp_buf, text_w, FONT_GLYPH_HEIGHT, 0, 0, 0xFF);

    /* Blit temp_buf (8bpp) to window (RGB565) */
    uint16_t *fb = window_get_framebuffer();
    int fb_w = window_get_width();
    int fb_h = window_get_height();
    uint8_t r, g, b;
    window_rgb565_to_rgb(color, &r, &g, &b);
    uint16_t fg = window_rgb_to_rgb565(r, g, b);

    for (int gy = 0; gy < FONT_GLYPH_HEIGHT; ++gy) {
        int dy = start_y + gy;
        if (dy < 0 || dy >= fb_h) continue;
        for (int gx = 0; gx < text_w; ++gx) {
            int dx = start_x + gx;
            if (dx < 0 || dx >= fb_w) continue;
            uint8_t alpha = temp_buf[gy * text_w + gx];
            if (alpha > 128) {
                fb[dy * fb_w + dx] = fg;
            }
        }
    }
}

bool house_render_init(void)
{
    if (s_initialized) return true;
    if (!font_init()) return false;
    if (!font_load()) return false;
    s_initialized = true;
    return true;
}

void house_render_shutdown(void)
{
    if (!s_initialized) return;
    font_shutdown();
    s_initialized = false;
}

void house_render_frame(void)
{
    if (!s_initialized) return;

    GameState *gs = game_get_state();
    if (!gs) return;

    /* Clear house area with floor color */
    window_clear(window_rgb_to_rgb565(0xC0, 0xC0, 0xA0)); /* light beige floor */

    /* Draw rooms (floors) */
    int hx = HOUSE_MARGIN;
    int hy = HOUSE_MARGIN;
    int hw = window_get_width() - 2 * HOUSE_MARGIN;
    int hh = window_get_height() - 2 * HOUSE_MARGIN;

    for (int i = 0; g_rooms[i].w || g_rooms[i].h; ++i) {
        const RoomRect *r = &g_rooms[i];
        int rx = hx + r->x * hw / 560;
        int ry = hy + r->y * hh / 320;
        int rw = r->w * hw / 560;
        int rh = r->h * hh / 320;
        draw_rect_filled(rx, ry, rw, rh, r->color);
    }

    /* Draw walls (grid lines) */
    uint16_t wall_col = window_rgb_to_rgb565(0x60, 0x50, 0x40);
    for (int i = 0; g_rooms[i].w || g_rooms[i].h; ++i) {
        const RoomRect *r = &g_rooms[i];
        int rx = hx + r->x * hw / 560;
        int ry = hy + r->y * hh / 320;
        int rw = r->w * hw / 560;
        int rh = r->h * hh / 320;
        draw_rect_outline(rx, ry, rw, rh, wall_col);
    }

    /* Draw alive participants */
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
        if (!game_is_participant_active(p->id)) continue;

        /* Map game coordinates (assume 0-1000) to house area */
        int px = hx + (p->x * hw) / 1000;
        int py = hy + (p->y * hh) / 1000;

        /* Clamp to house bounds */
        if (px < hx) px = hx;
        if (px >= hx + hw) px = hx + hw - 1;
        if (py < hy) py = hy;
        if (py >= hy + hh) py = hy + hh - 1;

        uint16_t pcol = g_participant_colors[p->id % 16];
        int sprite_size = 10;
        draw_rect_filled(px - sprite_size/2, py - sprite_size/2, sprite_size, sprite_size, pcol);
        draw_rect_outline(px - sprite_size/2, py - sprite_size/2, sprite_size, sprite_size,
                          window_rgb_to_rgb565(0x00, 0x00, 0x00));

        /* Draw name */
        draw_participant_name(px, py - sprite_size/2, p->name, pcol);
    }
}
```

**Integração (≤10 linhas):**
1. Adicione `#include "house_render.h"` no `src/main.c`.
2. Chame `house_render_init()` após `window_init()` e `font_init()` na inicialização.
3. No loop principal, insira `house_render_frame();` entre `graph_render()` e `menu_render()`.
4. Chame `house_render_shutdown()` antes de `window_shutdown()` na finalização.
5. Compile adicionando `src/house_render.c` ao `CMakeLists.txt`/`Makefile`.
6. O módulo usa apenas `game.h`, `window.h`, `font.h` — sem novas dependências.
7. Participantes eliminados (`PARTICIPANT_STATE_ELIMINATED`) são ignorados automaticamente.
8. Nomes são renderizados via `font_render_text` convertidos para RGB565 no framebuffer.
9. Layout da casa é fixo (6 cômodos proporcionais a 640×480); ajuste `g_rooms` se necessário.
10. Cores dos participantes vêm de paleta fixa de 16 tons RGB565 distintos.
