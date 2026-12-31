<tool_call>write_file<arg_key>path</arg_key><arg_value>tools/menu_frame_test.c</arg_value><arg_key>content</arg_key><arg_value>/*
 * Menu Frame Test - Render main menu using software framebuffer
 * Usage: gcc -o menu_frame_test menu_frame_test.c ../src/window.c ../src/dat.c ../src/font.c -I../src && ./menu_frame_test
 * Output: frame.ppm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "window.h"
#include "dat.h"
#include "font.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

/* Menu string IDs extracted from strings */
static const struct {
    int id;
    const char *text;
} STRING_TABLE[] = {
    {0, "Menu Principal"},
    {20, "Jogar"},
    {21, "Continuar Jogo"},
    {22, "Ajuda"},
    {23, "Creditos"},
    {24, "Sair do Jogo"},
    {-1, NULL}
};

static const int menu_ids[] = {20, 21, 22, 23, 24};
#define MENU_COUNT 5

/* Simple 8-bit font for basic rendering (width 9, height 11) */
static uint8_t simple_font[128][11] = {
    ['M'] = {0x82,0x44,0x28,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['e'] = {0x00,0x00,0x7C,0x02,0x02,0x7C,0x00,0x00,0x00,0x00,0x00},
    ['n'] = {0x00,0x00,0xFC,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['u'] = {0x00,0x00,0x82,0x82,0x7C,0x00,0x00,0x00,0x00,0x00,0x00},
    ['P'] = {0xFE,0x02,0x02,0x02,0xFC,0x00,0x00,0x00,0x00,0x00,0x00},
    ['r'] = {0x00,0x00,0xBE,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['i'] = {0x00,0x02,0x02,0xFE,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['c'] = {0x00,0x00,0x7C,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['p'] = {0x00,0x80,0xFE,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['a'] = {0x00,0x00,0x7C,0x82,0x7C,0x00,0x00,0x00,0x00,0x00,0x00},
    ['l'] = {0x00,0x00,0xFE,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['J'] = {0x00,0x04,0x04,0xFC,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['o'] = {0x00,0x00,0x7C,0x82,0x7C,0x00,0x00,0x00,0x00,0x00,0x00},
    ['g'] = {0x00,0x00,0x7C,0x82,0x7C,0x02,0x00,0x00,0x00,0x00,0x00},
    ['C'] = {0x7C,0x82,0x02,0x02,0x02,0x82,0x7C,0x00,0x00,0x00,0x00},
    ['t'] = {0x00,0x02,0x3E,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['s'] = {0x00,0x00,0x7C,0x02,0x02,0x7C,0x00,0x00,0x00,0x00,0x00},
    ['A'] = {0x7C,0x82,0x82,0xFE,0x82,0x82,0x00,0x00,0x00,0x00,0x00},
    ['d'] = {0x00,0x02,0x7C,0x82,0x82,0x7C,0x00,0x00,0x00,0x00,0x00},
    ['S'] = {0x7C,0x82,0x02,0x04,0x08,0x82,0x7C,0x00,0x00,0x00,0x00},
    ['h'] = {0x00,0x80,0xFE,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
};

#define FONT_W 9
#define FONT_H 11

/* Find string by ID */
const char *get_string(int id) {
    for (int i = 0; STRING_TABLE[i].id >= 0; i++) {
        if (STRING_TABLE[i].id == id) return STRING_TABLE[i].text;
    }
    return "???";
}

/* Load PPM file into RGB565 buffer (caller must free) */
uint16_t *load_ppm_rgb565(const char *path, int *w, int *h) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    
    char magic[3];
    int maxval;
    if (fscanf(f, "%2s", magic) != 1 || (strcmp(magic, "P6") != 0 && strcmp(magic, "P3") != 0)) {
        fclose(f);
        return NULL;
    }
    
    /* Skip comments */
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(f)) != EOF && c != '\n');
        } else if (c > ' ') {
            ungetc(c, f);
            break;
        }
    }
    
    if (fscanf(f, "%d %d %d", w, h, &maxval) != 3) {
        fclose(f);
        return NULL;
    }
    
    /* Skip single whitespace after header */
    fgetc(f);
    
    uint16_t *buf = (uint16_t *)malloc((size_t)(*w) * (*h) * sizeof(uint16_t));
    if (!buf) {
        fclose(f);
        return NULL;
    }
    
    if (strcmp(magic, "P6") == 0) {
        /* Binary PPM */
        for (int i = 0; i < (*w) * (*h); i++) {
            uint8_t rgb[3];
            if (fread(rgb, 1, 3, f) != 3) {
                free(buf);
                fclose(f);
                return NULL;
            }
            buf[i] = window_rgb_to_rgb565(rgb[0], rgb[1], rgb[2]);
        }
    } else {
        /* ASCII PPM (P3) */
        for (int i = 0; i < (*w) * (*h); i++) {
            int r, g, b;
            if (fscanf(f, "%d %d %d", &r, &g, &b) != 3) {
                free(buf);
                fclose(f);
                return NULL;
            }
            buf[i] = window_rgb_to_rgb565((uint8_t)r, (uint8_t)g, (uint8_t)b);
        }
    }
    
    fclose(f);
    return buf;
}

/* Draw character using simple font */
void draw_char(uint16_t *fb, int bw, int bh, char ch, int x, int y, uint16_t color) {
    if (ch < 32 || ch >= 127) return;
    if (x + FONT_W <= 0 || x >= bw || y + FONT_H <= 0 || y >= bh) return;
    
    uint8_t *pattern = simple_font[(int)ch];
    
    for (int row = 0; row < FONT_H; row++) {
        for (int col = 0; col < 8; col++) {
            if (pattern[row] & (0x80 >> col)) {
                int px = x + col;
                int py = y + row;
                if (px >= 0 && px < bw && py >= 0 && py < bh) {
                    fb[py * bw + px] = color;
                }
            }
        }
    }
}

/* Draw text centered at position */
void draw_text_centered(uint16_t *fb, int bw, int bh, const char *text, int x, int y, uint16_t color) {
    int len = strlen(text);
    int start_x = x - (len * FONT_W) / 2;
    
    for (int i = 0; i < len; i++) {
        draw_char(fb, bw, bh, text[i], start_x + i * FONT_W, y, color);
    }
}

int main(void)
{
    /* Initialize window */
    if (!window_init()) {
        fprintf(stderr, "Failed to initialize window\n");
        return 1;
    }
    
    uint16_t *fb = window_get_framebuffer();
    int w = window_get_width();
    int h = window_get_height();
    
    /* Clear to dark blue */
    window_clear_rgb(20, 30, 60);
    
    /* Try to load graph-0.ppm as background */
    int gw = 0, gh = 0;
    uint16_t *bg = load_ppm_rgb565("extracted/sprites/graph-0.ppm", &gw, &gh);
    
    if (bg && gw > 0 && gh > 0) {
        fprintf(stderr, "Loaded background: %dx%d\n", gw, gh);
        /* Center background or scale to fit */
        if (gw == w && gh == h) {
            window_blit(bg, gw, gh, 0, 0);
        } else {
            window_blit_scaled(bg, gw, gh, 0, 0, w, h);
        }
        free(bg);
    } else {
        /* Generate a gradient background */
        fprintf(stderr, "No background found, generating gradient\n");
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                uint8_t r = (uint8_t)((x * 60) / w);
                uint8_t g = (uint8_t)((y * 80) / h + 20);
                uint8_t b = (uint8_t)(((x + y) * 100) / (w + h) + 40);
                fb[y * w + x] = window_rgb_to_rgb565(r, g, b);
            }
        }
    }
    
    /* Draw title */
    const char *title = get_string(0);
    uint16_t title_color = window_rgb_to_rgb565(255, 220, 100);
    draw_text_centered(fb, w, h, title, 320, 80, title_color);
    
    /* Draw menu items */
    int y_pos = 220;
    uint16_t sel_color = window_rgb_to_rgb565(255, 255, 0);
    uint16_t norm_color = window_rgb_to_rgb565(200, 200, 200);
    
    for (int i = 0; i < MENU_COUNT; i++) {
        const char *text = get_string(menu_ids[i]);
        
        /* Highlight first item (selected) */
        if (i == 0) {
            /* Draw selection bar */
            int bar_x = 150;
            int bar_w = 340;
            uint16_t bar_color = window_rgb_to_rgb565(60, 60, 120);
            window_draw_rect(bar_x, y_pos - 4, bar_w, FONT_H + 8, bar_color);
            
            /* Draw selection indicator */
            window_draw_rect(bar_x - 20, y_pos, FONT_H, FONT_H, 
                           window_rgb_to_rgb565(255, 200, 0));
            
            draw_text_centered(fb, w, h, text, 320, y_pos, sel_color);
        } else {
            draw_text_centered(fb, w, h, text, 320, y_pos, norm_color);
        }
        
        y_pos += 50;
    }
    
    /* Draw footer */
    draw_text_centered(fb, w, h, "BBB 2002 - Reverse Engineering", 320, 450,
                      window_rgb_to_rgb565(128, 128, 128));
    
    /* Output PPM */
    const char *outpath = "frame.ppm";
    if (!window_present_ppm_binary(outpath)) {
        /* Fallback to ASCII format */
        if (!window_present_ppm(outpath)) {
            fprintf(stderr, "Failed to write frame.ppm\n");
            window_shutdown();
            return 1;
        }
    }
    
    printf("Menu frame rendered: %s (%dx%d)\n", outpath, w, h);
    
    window_shutdown();
    return 0;
}
</arg_value></tool_call>