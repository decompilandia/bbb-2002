/*
 * Menu PPM Renderer - Render main menu to PPM using GRAPH images and font
 * 
 * Usage: gcc -o menu_ppm menu_ppm.c font.c ppm_render.c -lm && ./menu_ppm
 * Output: extracted/menu.ppm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FONT_W 9
#define FONT_H 11

/* Menu string IDs */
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

/* Menu items */
static const int menu_ids[] = {20, 21, 22, 23, 24};
#define MENU_COUNT 5

/* Simple 8-bit font at 0x20-0x7F range (ASCII printable) */
/* Font extracted from BBB.DAT FONT section - placeholder */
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

/* Find string by ID */
const char *get_string(int id) {
    for (int i = 0; STRING_TABLE[i].id >= 0; i++) {
        if (STRING_TABLE[i].id == id) return STRING_TABLE[i].text;
    }
    return "???";
}

/* Load PPM file into RGB buffer */
uint8_t* load_ppm(const char *path, int *w, int *h) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "Cannot open %s\n", path);
        return NULL;
    }
    
    char magic[3];
    int maxval;
    fscanf(f, "%2s", magic);
    if (strcmp(magic, "P6") != 0) {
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
    
    fscanf(f, "%d %d %d", w, h, &maxval);
    fgetc(f); /* Skip single whitespace */
    
    uint8_t *buf = malloc((*w) * (*h) * 3);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    
    size_t read = fread(buf, 3, (*w) * (*h), f);
    fclose(f);
    
    if ((int)read != (*w) * (*h)) {
        free(buf);
        return NULL;
    }
    
    return buf;
}

/* Save PPM file */
int save_ppm(const char *path, uint8_t *buf, int w, int h) {
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    fwrite(buf, 3, w * h, f);
    fclose(f);
    return 1;
}

/* Blit src to dst at position (x,y) */
void blit_ppm(uint8_t *dst, int dw, int dh, uint8_t *src, int sw, int sh, int x, int y) {
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dh) continue;
        
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dw) continue;
            
            uint8_t *dp = dst + (dy * dw + dx) * 3;
            uint8_t *sp = src + (sy * sw + sx) * 3;
            
            /* Alpha blend if src is not black */
            if (sp[0] > 0 || sp[1] > 0 || sp[2] > 0) {
                dp[0] = sp[0];
                dp[1] = sp[1];
                dp[2] = sp[2];
            }
        }
    }
}

/* Draw single character using simple font (1bpp to RGB) */
void draw_char(uint8_t *buf, int bw, int bh, char ch, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if (ch < 32 || ch >= 127) return;
    if (x + FONT_W <= 0 || x >= bw || y + FONT_H <= 0 || y >= bh) return;
    
    for (int row = 0; row < FONT_H; row++) {
        uint8_t pattern = simple_font[(int)ch][row];
        for (int col = 0; col < FONT_W; col++) {
            int px = x + col;
            int py = y + row;
            if (px < 0 || px >= bw || py < 0 || py >= bh) continue;
            
            if (pattern & (0x80 >> col)) {
                uint8_t *p = buf + (py * bw + px) * 3;
                p[0] = r; p[1] = g; p[2] = b;
            }
        }
    }
}

/* Draw string centered at position */
void draw_text(uint8_t *buf, int bw, int bh, const char *text, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    int len = strlen(text);
    int start_x = x - (len * FONT_W) / 2;
    
    for (int i = 0; i < len; i++) {
        draw_char(buf, bw, bh, text[i], start_x + i * FONT_W, y, r, g, b);
    }
}

int main(void) {
    uint8_t *screen = calloc(SCREEN_WIDTH * SCREEN_HEIGHT, 3);
    if (!screen) {
        fprintf(stderr, "Failed to allocate screen buffer\n");
        return 1;
    }
    
    /* Load GRAPH48 - menu background */
    int gw = 0, gh = 0;
    uint8_t *bg = load_ppm("extracted/sprites/graph-48.ppm", &gw, &gh);
    if (!bg) {
        /* Try alternative paths */
        bg = load_ppm("extracted/sprites/graph-0.ppm", &gw, &gh);
    }
    
    if (bg && gw > 0 && gh > 0) {
        fprintf(stderr, "Loaded background: %dx%d\n", gw, gh);
        /* Center background */
        int ox = (SCREEN_WIDTH - gw) / 2;
        int oy = (SCREEN_HEIGHT - gh) / 2;
        blit_ppm(screen, SCREEN_WIDTH, SCREEN_HEIGHT, bg, gw, gh, ox, oy);
    }
    
    /* Draw title */
    const char *title = get_string(0);
    draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, title, 320, 100, 255, 200, 50);
    
    /* Draw menu items */
    int y_pos = 200;
    for (int i = 0; i < MENU_COUNT; i++) {
        const char *text = get_string(menu_ids[i]);
        
        /* Highlight first item (selection) */
        if (i == 0) {
            /* Draw selection rectangle */
            for (int dy = -3; dy < FONT_H + 3; dy++) {
                int py = y_pos + dy;
                if (py < 0 || py >= SCREEN_HEIGHT) continue;
                int x1 = 160;
                int x2 = 480;
                for (int px = x1; px < x2; px++) {
                    uint8_t *p = screen + (py * SCREEN_WIDTH + px) * 3;
                    p[0] = 50; p[1] = 50; p[2] = 100;
                }
            }
            draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, text, 320, y_pos, 255, 255, 0);
        } else {
            draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, text, 320, y_pos, 200, 200, 200);
        }
        
        y_pos += 45;
    }
    
    /* Save output */
    const char *outpath = "extracted/menu.ppm";
    if (!save_ppm(outpath, screen, SCREEN_WIDTH, SCREEN_HEIGHT)) {
        fprintf(stderr, "Failed to save %s\n", outpath);
        free(screen);
        if (bg) free(bg);
        return 1;
    }
    
    printf("Wrote %s (%dx%d)\n", outpath, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    free(screen);
    if (bg) free(bg);
    
    return 0;
}
