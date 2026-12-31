/*
 * House Screen PPM Renderer - Generate house screen composite to PPM
 * 
 * Usage: gcc -o house_screen_ppm house_screen_ppm.c && ./house_screen_ppm
 * Output: extracted/house_screen.ppm (640x480 composite)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

/* Read PPM file into RGB buffer */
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

/* Blit src to dst at position (x,y) with transparency (black = transparent) */
void blit_ppm(uint8_t *dst, int dw, int dh, uint8_t *src, int sw, int sh, int x, int y) {
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dh) continue;
        
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dw) continue;
            
            uint8_t *dp = dst + (size_t)(dy * dw + dx) * 3;
            uint8_t *sp = src + (size_t)(sy * sw + sx) * 3;
            
            /* Skip black (transparent) */
            if (sp[0] > 5 || sp[1] > 5 || sp[2] > 5) {
                dp[0] = sp[0];
                dp[1] = sp[1];
                dp[2] = sp[2];
            }
        }
    }
}

/* Draw simple house sprite procedurally if house.ppm not available */
void draw_house_procedural(uint8_t *buf, int bw, int bh, int x, int y) {
    /* Sky blue background is already filled */
    
    /* House body (brown) */
    for (int dy = 24; dy < 48; dy++) {
        for (int dx = 8; dx < 56; dx++) {
            int px = x + dx;
            int py = y + dy;
            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = 139; p[1] = 69; p[2] = 19;
            }
        }
    }
    
    /* Roof (red) */
    for (int dy = 0; dy < 24; dy++) {
        int half_width = 24 - dy;
        for (int dx = -half_width; dx <= half_width; dx++) {
            int px = x + 32 + dx;
            int py = y + dy;
            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = 178; p[1] = 34; p[2] = 34;
            }
        }
    }
    
    /* Door (dark brown) */
    for (int dy = 32; dy < 48; dy++) {
        for (int dx = 26; dx < 38; dx++) {
            int px = x + dx;
            int py = y + dy;
            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = 80; p[1] = 40; p[2] = 20;
            }
        }
    }
    
    /* Window (light blue) */
    for (int dy = 28; dy < 36; dy++) {
        for (int dx = 12; dx < 22; dx++) {
            int px = x + dx;
            int py = y + dy;
            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = 135; p[1] = 206; p[2] = 235;
            }
        }
    }
}

/* Draw simple participant sprite (16x24 pixels) */
void draw_participant(uint8_t *buf, int bw, int bh, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    /* Head (circle-ish, skin tone) */
    for (int dy = 0; dy < 6; dy++) {
        for (int dx = 0; dx < 6; dx++) {
            int cx = 3, cy = 3;
            int dist_sq = (dx - cx) * (dx - cx) + (dy - cy) * (dy - cy);
            if (dist_sq <= 9) {
                int px = x + dx + 5;
                int py = y + dy;
                if (px >= 0 && px < bw && py >= 0 && py < bh) {
                    uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                    p[0] = 255; p[1] = 200; p[2] = 150;
                }
            }
        }
    }
    
    /* Body (colored shirt) */
    for (int dy = 6; dy < 24; dy++) {
        for (int dx = 2; dx < 14; dx++) {
            int px = x + dx;
            int py = y + dy;
            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                uint8_t *p = buf + (size_t)(py * bw + px) * 3;
                p[0] = r; p[1] = g; p[2] = b;
            }
        }
    }
}

int main(void) {
    uint8_t *screen = calloc((size_t)SCREEN_WIDTH * SCREEN_HEIGHT, 3);
    if (!screen) {
        fprintf(stderr, "Failed to allocate screen\n");
        return 1;
    }
    
    /* Fill background: sky blue (upper 2/3) */
    for (int y = 0; y < SCREEN_HEIGHT * 2 / 3; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            uint8_t *p = screen + (size_t)(y * SCREEN_WIDTH + x) * 3;
            p[0] = 135; p[1] = 206; p[2] = 235;
        }
    }
    
    /* Fill ground: grass green (lower 1/3) */
    for (int y = SCREEN_HEIGHT * 2 / 3; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            uint8_t *p = screen + (size_t)(y * SCREEN_WIDTH + x) * 3;
            p[0] = 34; p[1] = 139; p[2] = 34;
        }
    }
    
    /* Try to load house.ppm */
    int house_w, house_h;
    uint8_t *house_data = load_ppm("extracted/house.ppm", &house_w, &house_h);
    
    if (house_data && house_w == 576 && house_h == 288) {
        /* Composite isometric house render */
        int offset_x = (SCREEN_WIDTH - house_w) / 2;
        int offset_y = (SCREEN_HEIGHT - house_h) / 2 - 40;
        blit_ppm(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 
                 house_data, house_w, house_h, 
                 offset_x, offset_y);
        free(house_data);
        printf("[HOUSE] Loaded: extracted/house.ppm (%dx%d)\n", house_w, house_h);
    } else {
        /* Fallback: procedural house */
        if (house_data) free(house_data);
        draw_house_procedural(screen, SCREEN_WIDTH, SCREEN_HEIGHT, 288, 200);
        printf("[HOUSE] Using procedural fallback\n");
    }
    
    /* Draw 12 participants (3 rows × 4 columns) */
    uint8_t colors[12][3] = {
        {255, 0, 0},     /* Red */
        {0, 255, 0},     /* Green */
        {0, 0, 255},     /* Blue */
        {255, 255, 0},   /* Yellow */
        {255, 0, 255},   /* Magenta */
        {0, 255, 255},   /* Cyan */
        {255, 128, 0},   /* Orange */
        {128, 0, 255},   /* Purple */
        {0, 128, 255},   /* Light blue */
        {255, 128, 128}, /* Pink */
        {128, 255, 128}, /* Light green */
        {128, 128, 128}  /* Gray */
    };
    
    int start_y = SCREEN_HEIGHT - 150;
    for (int i = 0; i < 12; i++) {
        int row = i / 4;
        int col = i % 4;
        int x = 80 + col * 160;
        int y = start_y + row * 50;
        draw_participant(screen, SCREEN_WIDTH, SCREEN_HEIGHT, x, y, 
                         colors[i][0], colors[i][1], colors[i][2]);
    }
    
    /* Save output */
    if (!save_ppm("extracted/house_screen.ppm", screen, SCREEN_WIDTH, SCREEN_HEIGHT)) {
        fprintf(stderr, "Failed to write PPM\n");
        free(screen);
        return 1;
    }
    
    /* Verify */
    FILE *f = fopen("extracted/house_screen.ppm", "rb");
    if (f) {
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fclose(f);
        printf("[OUTPUT] Created: extracted/house_screen.ppm\n");
        printf("[OUTPUT] Dimensions: %dx%d\n", SCREEN_WIDTH, SCREEN_HEIGHT);
        printf("[OUTPUT] Size: %ld bytes\n", size);
    }
    
    free(screen);
    return 0;
}
