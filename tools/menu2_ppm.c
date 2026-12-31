/*
 * Menu2 PPM Renderer - Render pause/options menu to PPM
 * 
 * Usage: gcc -o menu2_ppm menu2_ppm.c && ./menu2_ppm
 * Output: extracted/menu2.ppm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FONT_W 9
#define FONT_H 11

/* Pause/Options menu string IDs */
static const struct {
    int id;
    const char *text;
} STRING_TABLE[] = {
    {311, "Jogo Pausado"},
    {328, "Menu"},
    {329, "Opcoes"},
    {330, "Abandonar Jogo"},
    {331, "Sair do Jogo"},
    {332, "Continuar Jogo"},
    {337, "Opcoes"},
    {338, "Duracao do Dia"},
    {340, "Volume"},
    {342, "Voltar"},
    {-1, NULL}
};

/* Options menu items */
static const int options_ids[] = {338, 340, 342};
#define OPTIONS_COUNT 3

/* Simple 8-bit font glyphs */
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
    ['O'] = {0x7C,0x82,0x82,0x82,0x82,0x82,0x7C,0x00,0x00,0x00,0x00},
    ['s'] = {0x00,0x00,0x7C,0x02,0x02,0x7C,0x00,0x00,0x00,0x00,0x00},
    ['t'] = {0x00,0x02,0x3E,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['V'] = {0x82,0x82,0x82,0x44,0x44,0x28,0x00,0x00,0x00,0x00,0x00},
    ['D'] = {0xFC,0x02,0x02,0x02,0x02,0x02,0xFC,0x00,0x00,0x00,0x00},
    ['v'] = {0x00,0x00,0x82,0x82,0x7C,0x00,0x00,0x00,0x00,0x00,0x00},
    ['d'] = {0x00,0x02,0x7C,0x82,0x82,0x7C,0x00,0x00,0x00,0x00,0x00},
    ['A'] = {0x7C,0x82,0x82,0xFE,0x82,0x82,0x00,0x00,0x00,0x00,0x00},
    ['b'] = {0x00,0x80,0xFC,0x82,0x82,0x00,0x00,0x00,0x00,0x00,0x00},
    ['m'] = {0x00,0x00,0x92,0x92,0x92,0x00,0x00,0x00,0x00,0x00,0x00},
    ['B'] = {0xFC,0x82,0x82,0x82,0xFC,0x00,0x00,0x00,0x00,0x00,0x00},
    ['C'] = {0x7C,0x82,0x02,0x02,0x02,0x82,0x7C,0x00,0x00,0x00,0x00},
    ['k'] = {0x00,0x80,0x82,0x7C,0x02,0x00,0x00,0x00,0x00,0x00,0x00},
    ['F'] = {0xFE,0x02,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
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
    if (!f) return NULL;
    
    char magic[3];
    int maxval;
    if (fscanf(f, "%2s", magic) != 1 || strcmp(magic, "P6") != 0) {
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
    fgetc(f); /* Skip single whitespace */
    
    uint8_t *buf = malloc((size_t)(*w) * (*h) * 3);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    
    size_t read = fread(buf, 3, (size_t)(*w) * (*h), f);
    fclose(f);
    
    if (read != (size_t)(*w) * (*h)) {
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
    fwrite(buf, 3, (size_t)w * h, f);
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
            
            uint8_t *dp = dst + (size_t)(dy * dw + dx) * 3;
            uint8_t *sp = src + (size_t)(sy * sw + sx) * 3;
            
            if (sp[0] > 0 || sp[1] > 0 || sp[2] > 0) {
                dp[0] = sp[0];
                dp[1] = sp[1];
                dp[2] = sp[2];
            }
        }
    }
}

/* Draw single character */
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
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = r; p[1] = g; p[2] = b;
            }
        }
    }
}

/* Draw string centered */
void draw_text(uint8_t *buf, int bw, int bh, const char *text, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    int len = strlen(text);
    int start_x = x - (len * FONT_W) / 2;
    
    for (int i = 0; i < len; i++) {
        draw_char(buf, bw, bh, text[i], start_x + i * FONT_W, y, r, g, b);
    }
}

/* Draw filled rectangle */
void draw_rect(uint8_t *buf, int bw, int bh, int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
    for (int py = y; py < y + h; py++) {
        if (py < 0 || py >= bh) continue;
        for (int px = x; px < x + w; px++) {
            if (px < 0 || px >= bw) continue;
            uint8_t *p = buf + (size_t)(py * bw + px) * 3;
            p[0] = r; p[1] = g; p[2] = b;
        }
    }
}

/* Draw progress bar */
void draw_bar(uint8_t *buf, int bw, int bh, int x, int y, int w, int h, float value, uint8_t r, uint8_t g, uint8_t b) {
    /* Background */
    draw_rect(buf, bw, bh, x, y, w, h, 60, 60, 60);
    /* Border */
    for (int px = x; px < x + w; px++) {
        uint8_t *p1 = buf + (size_t)(y * bw + px) * 3;
        uint8_t *p2 = buf + (size_t)((y + h - 1) * bw + px) * 3;
        p1[0] = 150; p1[1] = 150; p1[2] = 150;
        p2[0] = 150; p2[1] = 150; p2[2] = 150;
    }
    for (int py = y; py < y + h; py++) {
        uint8_t *p1 = buf + (size_t)(py * bw + x) * 3;
        uint8_t *p2 = buf + (size_t)(py * bw + x + w - 1) * 3;
        p1[0] = 150; p1[1] = 150; p1[2] = 150;
        p2[0] = 150; p2[1] = 150; p2[2] = 150;
    }
    /* Fill */
    int fw = (int)((w - 4) * value);
    draw_rect(buf, bw, bh, x + 2, y + 2, fw, h - 4, r, g, b);
}

int main(void) {
    uint8_t *screen = calloc((size_t)SCREEN_WIDTH * SCREEN_HEIGHT, 3);
    if (!screen) {
        fprintf(stderr, "Failed to allocate screen\n");
        return 1;
    }
    
    /* Dark overlay for pause menu */
    for (int py = 0; py < SCREEN_HEIGHT; py++) {
        for (int px = 0; px < SCREEN_WIDTH; px++) {
            uint8_t *p = screen + (size_t)(py * SCREEN_WIDTH + px) * 3;
            p[0] = 20; p[1] = 30; p[2] = 50;
        }
    }
    
    /* Options panel background */
    draw_rect(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 120, 80, 400, 320, 40, 50, 70);
    
    /* Panel border */
    for (int px = 120; px < 520; px++) {
        uint8_t *p = screen + (size_t)(80 * SCREEN_WIDTH + px) * 3;
        p[0] = 100; p[1] = 150; p[2] = 200;
    }
    
    /* Title: "Opcoes" */
    const char *title = get_string(337);
    draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, title, 320, 100, 255, 200, 50);
    
    /* Option items */
    int y_pos = 160;
    const char *label1 = get_string(338); /* Duracao do Dia */
    draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, label1, 320, y_pos, 200, 200, 255);
    
    /* Day duration slider */
    draw_bar(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 200, y_pos + 20, 240, 20, 0.75f, 80, 180, 80);
    
    y_pos += 70;
    const char *label2 = get_string(340); /* Volume */
    draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, label2, 320, y_pos, 200, 200, 255);
    
    /* Volume slider */
    draw_bar(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 200, y_pos + 20, 240, 20, 0.60f, 80, 80, 180);
    
    y_pos += 70;
    
    /* Voltar button */
    draw_rect(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 240, y_pos, 160, 35, 80, 80, 100);
    const char *back_text = get_string(342);
    draw_text(screen, SCREEN_WIDTH, SCREEN_HEIGHT, back_text, 320, y_pos + 10, 255, 255, 255);
    
    /* Decorative elements - BBB logo hint */
    draw_rect(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 310, 385, 20, 25, 200, 50, 50);
    draw_rect(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 335, 385, 20, 25, 50, 200, 50);
    draw_rect(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 360, 385, 20, 25, 50, 50, 200);
    
    /* Save output */
    const char *outpath = "extracted/menu2.ppm";
    if (!save_ppm(outpath, screen, SCREEN_WIDTH, SCREEN_HEIGHT)) {
        fprintf(stderr, "Failed to save %s\n", outpath);
        free(screen);
        return 1;
    }
    
    printf("Wrote %s (%dx%d)\n", outpath, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    free(screen);
    return 0;
}
