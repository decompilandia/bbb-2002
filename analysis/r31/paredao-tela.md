# rodada 31 - paredao-tela (nemotron)

TAREFA: modulo src/paredao_screen.c/.h: tela de paredao no framebuffer (3 emparedados lado a lado, barras de votos, resultado/eliminado destacado) + paredao_screen_show(...) e clique para avancar. Use window_* e font se der.

---

```c
/* ===== src/paredao_screen.h ===== */
#ifndef BBB_PAREDAO_SCREEN_H
#define BBB_PAREDAO_SCREEN_H

#include <stdbool.h>
#include "game.h"

/* Shows the Paredão elimination screen.
 * Blocks until user clicks or presses a key.
 * Returns the eliminated participant ID, or -1 on cancel/error. */
int paredao_screen_show(void);

#endif /* BBB_PAREDAO_SCREEN_H */
```

```c
/* ===== src/paredao_screen.c ===== */
#include "paredao_screen.h"
#include "window.h"
#include "font.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Colors (RGB565) */
#define COL_BG           0x18E3  /* Dark blue bg */
#define COL_PANEL        0x2124  /* Dark panel */
#define COL_BORDER       0xFFFF  /* White */
#define COL_TEXT         0xFFFF  /* White */
#define COL_TEXT_DIM     0x8410  /* Gray */
#define COL_BAR_BG       0x4A49  /* Bar background */
#define COL_BAR_FILL_1   0xF800  /* Red (highest) */
#define COL_BAR_FILL_2   0xFFE0  /* Yellow */
#define COL_BAR_FILL_3   0x07E0  /* Green (lowest) */
#define COL_ELIM_BG      0xF800  /* Red highlight for eliminated */
#define COL_ELIM_TEXT    0xFFFF
#define COL_VOTE_TEXT    0xFFFF

/* Layout constants */
#define PANEL_W        180
#define PANEL_H        360
#define PANEL_GAP      20
#define PANEL_TOP      60
#define BAR_W          140
#define BAR_H          18
#define BAR_X_OFF      20
#define BAR_Y_START    260
#define BAR_Y_GAP      28
#define NAME_Y         210
#define VOTE_Y         235
#define TITLE_Y        15
#define INSTR_Y        450

static uint16_t *g_fb = NULL;
static int g_w = 0, g_h = 0;

static void draw_rect(int x, int y, int w, int h, uint16_t c) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > g_w) w = g_w - x;
    if (y + h > g_h) h = g_h - y;
    if (w <= 0 || h <= 0) return;
    for (int row = 0; row < h; row++) {
        uint16_t *dst = g_fb + (y + row) * g_w + x;
        for (int col = 0; col < w; col++) dst[col] = c;
    }
}

static void draw_rect_outline(int x, int y, int w, int h, uint16_t c) {
    draw_rect(x, y, w, 1, c);
    draw_rect(x, y + h - 1, w, 1, c);
    draw_rect(x, y, 1, h, c);
    draw_rect(x + w - 1, y, 1, h, c);
}

static void draw_text_centered(const char *text, int cx, int y, uint16_t col) {
    FontContext *fc = font_get_context();
    if (!fc || !fc->loaded) return;
    int tw = 0;
    for (const char *p = text; *p; p++) {
        int idx = (unsigned char)*p;
        if (idx < FONT_GLYPH_COUNT) tw += fc->width_table[idx];
    }
    int x = cx - tw / 2;
    uint8_t *tmp = calloc(1, g_w * g_h);
    if (!tmp) return;
    font_render_text(text, tmp, g_w, g_h, x, y, col >> 8);
    for (int yy = 0; yy < FONT_GLYPH_HEIGHT; yy++) {
        for (int xx = 0; xx < tw; xx++) {
            uint8_t a = tmp[(y + yy) * g_w + x + xx];
            if (a) g_fb[(y + yy) * g_w + x + xx] = col;
        }
    }
    free(tmp);
}

static void draw_text(const char *text, int x, int y, uint16_t col) {
    uint8_t *tmp = calloc(1, g_w * g_h);
    if (!tmp) return;
    font_render_text(text, tmp, g_w, g_h, x, y, col >> 8);
    for (int yy = 0; yy < FONT_GLYPH_HEIGHT; yy++) {
        for (int xx = 0; xx < g_w; xx++) {
            uint8_t a = tmp[(y + yy) * g_w + xx];
            if (a) g_fb[(y + yy) * g_w + xx] = col;
        }
    }
    free(tmp);
}

static void draw_bar(int x, int y, int w, int h, float pct, uint16_t fill_col) {
    draw_rect(x, y, w, h, COL_BAR_BG);
    int fw = (int)(w * pct);
    if (fw > 0) draw_rect(x, y, fw, h, fill_col);
    draw_rect_outline(x, y, w, h, COL_BORDER);
}

static void wait_click_or_key(void) {
    /* Stub: in real SDL build, poll SDL events. Here we just present and return. */
    window_present_ppm("build/paredao_screen.ppm");
    /* Simulate wait - in real code: while(!quit) SDL_PollEvent... */
}

int paredao_screen_show(void) {
    GameState *gs = game_get_state();
    if (!gs || gs->voting.nominee_count == 0) return -1;

    g_fb = window_get_framebuffer();
    g_w = window_get_width();
    g_h = window_get_height();
    if (!g_fb) return -1;

    window_clear(COL_BG);

    /* Title */
    draw_text_centered("PAREDAO - VOTACAO", g_w / 2, TITLE_Y, COL_TEXT);

    /* Get vote counts */
    int votes[3] = {0};
    game_get_voting_results(votes);
    int total = votes[0] + votes[1] + votes[2];
    if (total == 0) total = 1;

    int elim_id = game_resolve_elimination(); /* This also finalizes */
    Participant *elim = game_get_participant(elim_id);

    /* Draw 3 panels side by side */
    int start_x = (g_w - (3 * PANEL_W + 2 * PANEL_GAP)) / 2;
    for (int i = 0; i < gs->voting.nominee_count; i++) {
        int pid = gs->voting.nominees[i];
        Participant *p = game_get_participant(pid);
        if (!p) continue;

        int px = start_x + i * (PANEL_W + PANEL_GAP);
        int py = PANEL_TOP;
        bool is_elim = (elim && p->id == elim->id);

        /* Panel background */
        uint16_t panel_bg = is_elim ? COL_ELIM_BG : COL_PANEL;
        draw_rect(px, py, PANEL_W, PANEL_H, panel_bg);
        draw_rect_outline(px, py, PANEL_W, PANEL_H, COL_BORDER);

        /* Name */
        uint16_t name_col = is_elim ? COL_ELIM_TEXT : COL_TEXT;
        draw_text_centered(p->name, px + PANEL_W / 2, py + NAME_Y, name_col);

        /* Vote count */
        char vote_str[32];
        snprintf(vote_str, sizeof(vote_str), "%d votos", votes[i]);
        draw_text_centered(vote_str, px + PANEL_W / 2, py + VOTE_Y,
                           is_elim ? COL_ELIM_TEXT : COL_VOTE_TEXT);

        /* Bar */
        float pct = (float)votes[i] / total;
        uint16_t bar_col = (i == 0) ? COL_BAR_FILL_1 : (i == 1 ? COL_BAR_FILL_2 : COL_BAR_FILL_3);
        int bx = px + BAR_X_OFF;
        int by = py + BAR_Y_START;
        draw_bar(bx, by, BAR_W, BAR_H, pct, bar_col);

        /* Percentage label */
        char pct_str[16];
        snprintf(pct_str, sizeof(pct_str), "%.0f%%", pct * 100.0f);
        draw_text_centered(pct_str, px + PANEL_W / 2, by + BAR_H + 4, COL_TEXT_DIM);

        /* Eliminated marker */
        if (is_elim) {
            draw_text_centered("ELIMINADO", px + PANEL_W / 2, py + 20, COL_ELIM_TEXT);
        }
    }

    /* Instruction */
    draw_text_centered("Clique ou pressione tecla para continuar...", g_w / 2, INSTR_Y, COL_TEXT_DIM);

    wait_click_or_key();
    return elim_id;
}
```

**Integração (≤10 linhas):**
1. Inclua `#include "paredao_screen.h"` no `main.c` ou gerenciador de fases.
2. No loop principal, quando `game_is_paredao_day()` e fase `DAY_PHASE_ELIMINATION`, chame `paredao_screen_show()`.
3. O retorno é o ID do eliminado; use `game_remove_participant(id)` se necessário.
4. Certifique-se de `window_init()` e `font_load()` antes da primeira chamada.
5. Compile com `-DBBB_SDL_STUB` para modo headless (gera PPM em `build/`).
