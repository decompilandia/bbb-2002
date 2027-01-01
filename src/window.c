/*
 * BBB 2002 Software Framebuffer Window Implementation
 * 640x480 RGB565 buffer, blit GRAPH images, present to PPM
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "window.h"

static WindowContext g_window;

/* Color conversion: RGB888 to RGB565 */
uint16_t window_rgb_to_rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

/* Color conversion: RGB565 to RGB888 */
void window_rgb565_to_rgb(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b)
{
    if (!r || !g || !b) return;
    *r = (pixel >> 11) & 0x1F;
    *g = (pixel >> 5) & 0x3F;
    *b = pixel & 0x1F;
    
    /* Scale to 8-bit */
    *r = (*r << 3) | (*r >> 2);
    *g = (*g << 2) | (*g >> 4);
    *b = (*b << 3) | (*b >> 2);
}

bool window_init(void)
{
    if (g_window.initialized) {
        return true;
    }
    
    memset(&g_window, 0, sizeof(g_window));
    
    g_window.width = WINDOW_WIDTH;
    g_window.height = WINDOW_HEIGHT;
    
    /* Allocate RGB565 framebuffer */
    size_t fb_size = (size_t)g_window.width * g_window.height * sizeof(uint16_t);
    g_window.framebuffer = (uint16_t *)malloc(fb_size);
    
    if (!g_window.framebuffer) {
        fprintf(stderr, "[WINDOW] Failed to allocate framebuffer (%zu bytes)\n", fb_size);
        memset(&g_window, 0, sizeof(g_window)); /* sem dimensoes residuais */
        return false;
    }
    
    /* Clear to black */
    memset(g_window.framebuffer, 0, fb_size);
    
    g_window.initialized = true;
    
    fprintf(stderr, "[WINDOW] Initialized %dx%d RGB565 framebuffer (%zu KB)\n",
            g_window.width, g_window.height, fb_size / 1024);
    
    return true;
}

void window_shutdown(void)
{
    if (g_window.framebuffer) {
        free(g_window.framebuffer);
        g_window.framebuffer = NULL;
    }
    
    memset(&g_window, 0, sizeof(g_window));
}

void window_clear(uint16_t rgb565_color)
{
    if (!g_window.initialized || !g_window.framebuffer) {
        return;
    }
    
    for (int i = 0; i < g_window.width * g_window.height; i++) {
        g_window.framebuffer[i] = rgb565_color;
    }
}

void window_clear_rgb(uint8_t r, uint8_t g, uint8_t b)
{
    window_clear(window_rgb_to_rgb565(r, g, b));
}

/* Direct blit: copy RGB565 pixels at (dst_x, dst_y) */
void window_blit(uint16_t *pixels, int src_w, int src_h, int dst_x, int dst_y)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels ||
        src_w <= 0 || src_h <= 0 || src_w > 8192 || src_h > 8192) {
        return;
    }
    /* totalmente fora (somas em 64 bits: dst extremo nao transborda) */
    if ((long long)dst_x + src_w <= 0 || (long long)dst_y + src_h <= 0 ||
        dst_x >= g_window.width || dst_y >= g_window.height) {
        return;
    }

    /* Clip to screen bounds */
    int start_sy = 0;
    int start_sx = 0;
    int start_dy = dst_y;
    int start_dx = dst_x;
    
    if (dst_y < 0) {
        start_sy = -dst_y;
        start_dy = 0;
    }
    if (dst_x < 0) {
        start_sx = -dst_x;
        start_dx = 0;
    }
    
    int max_sy = src_h;
    int max_sx = src_w;
    
    if (dst_y + src_h > g_window.height) {
        max_sy = g_window.height - dst_y;
    }
    if (dst_x + src_w > g_window.width) {
        max_sx = g_window.width - dst_x;
    }
    
    /* Copy rows */
    for (int sy = start_sy; sy < max_sy && start_dy + (sy - start_sy) < g_window.height; sy++) {
        int dy = start_dy + (sy - start_sy);
        int sx_offset = sy * src_w + start_sx;
        int dx_offset = dy * g_window.width + start_dx;
        int copy_count = max_sx - start_sx;
        
        if (copy_count > 0 && dy >= 0 && dy < g_window.height) {
            memcpy(&g_window.framebuffer[dx_offset], 
                   &pixels[sx_offset],
                   copy_count * sizeof(uint16_t));
        }
    }
}

/* Scaled blit: nearest-neighbor scaling */
void window_blit_scaled(uint16_t *pixels, int src_w, int src_h,
                        int dst_x, int dst_y, int dst_w, int dst_h)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels ||
        src_w <= 0 || src_h <= 0 || dst_w <= 0 || dst_h <= 0 ||
        src_w > 8192 || src_h > 8192 || dst_w > 8192 || dst_h > 8192 ||
        dst_x >= g_window.width || dst_y >= g_window.height ||
        (long long)dst_x + dst_w <= 0 || (long long)dst_y + dst_h <= 0) {
        return;
    }

    /* Scale factors (fixed-point) */
    int scale_x = (src_w << 16) / (dst_w > 0 ? dst_w : 1);
    int scale_y = (src_h << 16) / (dst_h > 0 ? dst_h : 1);
    
    for (int dy = 0; dy < dst_h; dy++) {
        int screen_y = dst_y + dy;
        if (screen_y < 0 || screen_y >= g_window.height) continue;
        
        int sy = (dy * scale_y) >> 16;
        if (sy < 0 || sy >= src_h) continue;
        
        for (int dx = 0; dx < dst_w; dx++) {
            int screen_x = dst_x + dx;
            if (screen_x < 0 || screen_x >= g_window.width) continue;
            
            int sx = (dx * scale_x) >> 16;
            if (sx < 0 || sx >= src_w) continue;
            
            g_window.framebuffer[screen_y * g_window.width + screen_x] = 
                pixels[sy * src_w + sx];
        }
    }
}

/* Rect blit: copy portion of source */
void window_blit_rect(uint16_t *pixels, int src_w, int src_h,
                      int src_x, int src_y, int src_rect_w, int src_rect_h,
                      int dst_x, int dst_y)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels ||
        src_w <= 0 || src_h <= 0 || src_rect_w <= 0 || src_rect_h <= 0 ||
        src_w > 8192 || src_h > 8192 ||
        src_x > src_w || src_y > src_h || src_x < -8192 || src_y < -8192 ||
        dst_x >= g_window.width || dst_y >= g_window.height ||
        dst_x < -8192 || dst_y < -8192) {
        return;
    }
    if (src_rect_w > 8192) src_rect_w = 8192;
    if (src_rect_h > 8192) src_rect_h = 8192;

    for (int ry = 0; ry < src_rect_h; ry++) {
        int sy = src_y + ry;
        int dy = dst_y + ry;
        
        if (sy < 0 || sy >= src_h || dy < 0 || dy >= g_window.height) continue;
        
        for (int rx = 0; rx < src_rect_w; rx++) {
            int sx = src_x + rx;
            int dx = dst_x + rx;
            
            if (sx < 0 || sx >= src_w || dx < 0 || dx >= g_window.width) continue;
            
            g_window.framebuffer[dy * g_window.width + dx] = 
                pixels[sy * src_w + sx];
        }
    }
}

/* Write PPM (P3 ASCII format) */
bool window_present_ppm(const char *path)
{
    if (!g_window.initialized || !g_window.framebuffer || !path) {
        return false;
    }
    
    FILE *fp = fopen(path, "w");
    if (!fp) {
        fprintf(stderr, "[WINDOW] Failed to open %s for writing\n", path);
        return false;
    }
    
    /* Write PPM header */
    fprintf(fp, "P3\n");
    fprintf(fp, "# BBB 2002 Framebuffer\n");
    fprintf(fp, "%d %d\n", g_window.width, g_window.height);
    fprintf(fp, "255\n");
    
    /* Write pixels (RGB565 to RGB888) */
    for (int y = 0; y < g_window.height; y++) {
        for (int x = 0; x < g_window.width; x++) {
            uint16_t pixel = g_window.framebuffer[y * g_window.width + x];
            uint8_t r, g, b;
            window_rgb565_to_rgb(pixel, &r, &g, &b);
            fprintf(fp, "%3d %3d %3d\n", r, g, b);
        }
    }
    
    fclose(fp);
    
    fprintf(stderr, "[WINDOW] Wrote %s (%dx%d)\n", path, g_window.width, g_window.height);
    return true;
}

/* Write PPM (P6 binary format) */
bool window_present_ppm_binary(const char *path)
{
    if (!g_window.initialized || !g_window.framebuffer || !path) {
        return false;
    }
    
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "[WINDOW] Failed to open %s for writing\n", path);
        return false;
    }
    
    /* Write PPM header */
    fprintf(fp, "P6\n%d %d\n255\n", g_window.width, g_window.height);
    
    /* Write pixels (RGB565 to RGB888) */
    for (int y = 0; y < g_window.height; y++) {
        for (int x = 0; x < g_window.width; x++) {
            uint16_t pixel = g_window.framebuffer[y * g_window.width + x];
            uint8_t r, g, b;
            window_rgb565_to_rgb(pixel, &r, &g, &b);
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    
    fclose(fp);
    
    fprintf(stderr, "[WINDOW] Wrote %s (%dx%d binary)\n", path, g_window.width, g_window.height);
    return true;
}

/* Framebuffer access */
uint16_t *window_get_framebuffer(void)
{
    return g_window.framebuffer;
}

int window_get_width(void)
{
    return g_window.width;
}

int window_get_height(void)
{
    return g_window.height;
}

/* Pixel plotting */
void window_set_pixel(int x, int y, uint16_t rgb565)
{
    if (!g_window.initialized || !g_window.framebuffer) return;
    if (x < 0 || x >= g_window.width || y < 0 || y >= g_window.height) return;
    
    g_window.framebuffer[y * g_window.width + x] = rgb565;
}

uint16_t window_get_pixel(int x, int y)
{
    if (!g_window.initialized || !g_window.framebuffer) return 0;
    if (x < 0 || x >= g_window.width || y < 0 || y >= g_window.height) return 0;
    
    return g_window.framebuffer[y * g_window.width + x];
}

void window_draw_rect(int x, int y, int w, int h, uint16_t rgb565)
{
    if (w <= 0 || h <= 0) return;
    /* clip antes do loop: rect gigante nao vira hang nem overflow y+h */
    long long x1 = x, y1 = y, x2 = (long long)x + w, y2 = (long long)y + h;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 > g_window.width) x2 = g_window.width;
    if (y2 > g_window.height) y2 = g_window.height;
    for (long long dy = y1; dy < y2; dy++) {
        for (long long dx = x1; dx < x2; dx++) {
            window_set_pixel((int)dx, (int)dy, rgb565);
        }
    }
}
