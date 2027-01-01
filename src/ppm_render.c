/*
 * BBB 2002 PPM Frame Renderer
 * Write simple PPM image files for headless testing
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "ppm_render.h"

static uint32_t g_last_size = 0;
static char g_last_path[512] = {0};

/* Simple pattern generator for test frame */
static uint8_t get_pixel_r(int x, int y, int width, int height)
{
    (void)y; (void)width;
    /* Gradient pattern */
    return (uint8_t)((x * 255) / (height > 0 ? height : 1));
}

static uint8_t get_pixel_g(int x, int y, int width, int height)
{
    (void)x; (void)width;
    /* Gradient pattern */
    return (uint8_t)((y * 255) / (height > 0 ? height : 1));
}

static uint8_t get_pixel_b(int x, int y, int width, int height)
{
    (void)x; (void)y; (void)width; (void)height;
    /* Diagonal pattern */
    return (uint8_t)(((x + y) * 255) / ((width + height) > 0 ? (width + height) : 1));
}

bool ppm_render_frame(const char *path, int width, int height)
{
    FILE *fp;
    int x, y;
    uint32_t size = 0;
    
    g_last_size = 0; /* falha nao deixa estado da renderizacao anterior */
    g_last_path[0] = '\0';
    /* Frente 35: dimensao gigante estourava x*255 e gerava loop sem fim. */
    if (!path || width <= 0 || height <= 0 || width > 8192 || height > 8192) {
        return false;
    }
    
    fp = fopen(path, "w");
    if (!fp) {
        fprintf(stderr, "[PPM] Failed to open %s for writing\n", path);
        return false;
    }
    
    /* Write PPM header (P3 = ASCII RGB) */
    fprintf(fp, "P3\n");
    fprintf(fp, "# BBB 2002 Frame Render\n");
    fprintf(fp, "# Generated: %u\n", (unsigned)time(NULL));
    fprintf(fp, "%d %d\n", width, height);
    fprintf(fp, "255\n");
    
    /* Write pixel data */
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            uint8_t r = get_pixel_r(x, y, width, height);
            uint8_t g = get_pixel_g(x, y, width, height);
            uint8_t b = get_pixel_b(x, y, width, height);
            fprintf(fp, "%3d %3d %3d\n", r, g, b);
        }
    }
    
    /* Get file size */
    fflush(fp);
    long pos = ftell(fp);
    if (pos > 0) {
        size = (uint32_t)pos;
    }
    
    fclose(fp);
    
    /* Update globals */
    g_last_size = size;
    strncpy(g_last_path, path, sizeof(g_last_path) - 1);
    g_last_path[sizeof(g_last_path) - 1] = '\0';
    
    return true;
}

uint32_t ppm_get_last_size(void)
{
    return g_last_size;
}

const char *ppm_get_last_path(void)
{
    return g_last_path[0] ? g_last_path : NULL;
}
