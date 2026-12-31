/*
 * BBB 2002 SDL Dynamic Window Implementation
 * Headless default, --window flag enables SDL2
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "sdl_dyn.h"

#ifdef BBB_SDL_STUB
/* Headless stub mode: no SDL2 available */
#define SDL_DYN_HEADLESS_ONLY 1
#else
/* Try to use SDL2 if available */
#define SDL_DYN_HEADLESS_ONLY 0
#include <SDL2/SDL.h>
#endif

/* Context */
static struct {
    bool initialized;
    bool window_mode;
    uint16_t *framebuffer;  /* RGB565 back buffer (640x480) */
    int width;
    int height;
    
#if !SDL_DYN_HEADLESS_ONLY
    SDL_Window *sdl_window;
    SDL_Renderer *sdl_renderer;
    SDL_Texture *sdl_texture;  /* RGB565 texture for framebuffer */
#endif
} g_dyn = {0};

/* Color conversion: RGB888 to RGB565 */
uint16_t sdl_dyn_rgb_to_rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

/* Color conversion: RGB565 to RGB888 */
void sdl_dyn_rgb565_to_rgb(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b)
{
    *r = (pixel >> 11) & 0x1F;
    *g = (pixel >> 5) & 0x3F;
    *b = pixel & 0x1F;
    
    /* Scale to 8-bit */
    *r = (*r << 3) | (*r >> 2);
    *g = (*g << 2) | (*g >> 4);
    *b = (*b << 3) | (*b >> 2);
}

bool sdl_dyn_init(bool window_mode)
{
    size_t fb_size;
    
    if (g_dyn.initialized) {
        return true;
    }
    
    memset(&g_dyn, 0, sizeof(g_dyn));
    
    g_dyn.width = SDL_DYN_WIDTH;
    g_dyn.height = SDL_DYN_HEIGHT;
    g_dyn.window_mode = window_mode;
    
    /* Allocate RGB565 framebuffer */
    fb_size = (size_t)g_dyn.width * g_dyn.height * sizeof(uint16_t);
    g_dyn.framebuffer = (uint16_t *)malloc(fb_size);
    if (!g_dyn.framebuffer) {
        fprintf(stderr, "[SDL_DYN] Failed to allocate framebuffer (%zu bytes)\n", fb_size);
        return false;
    }
    memset(g_dyn.framebuffer, 0, fb_size);
    
    /* Headless mode: just use software framebuffer */
    if (!window_mode || SDL_DYN_HEADLESS_ONLY) {
        fprintf(stderr, "[SDL_DYN] Initialized headless mode (%dx%d RGB565, %zu KB)\n",
                g_dyn.width, g_dyn.height, fb_size / 1024);
        g_dyn.initialized = true;
        return true;
    }
    
#if !SDL_DYN_HEADLESS_ONLY
    /* Window mode: initialize SDL2 */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "[SDL_DYN] SDL_Init failed: %s\n", SDL_GetError());
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    g_dyn.sdl_window = SDL_CreateWindow("BBB 2002",
                                         SDL_WINDOWPOS_CENTERED,
                                         SDL_WINDOWPOS_CENTERED,
                                         g_dyn.width, g_dyn.height,
                                         SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!g_dyn.sdl_window) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    g_dyn.sdl_renderer = SDL_CreateRenderer(g_dyn.sdl_window, -1,
                                              SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_dyn.sdl_renderer) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_dyn.sdl_window);
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    /* Create RGB565 texture (streaming for software framebuffer) */
    g_dyn.sdl_texture = SDL_CreateTexture(g_dyn.sdl_renderer,
                                            SDL_PIXELFORMAT_RGB565,
                                            SDL_TEXTUREACCESS_STREAMING,
                                            g_dyn.width, g_dyn.height);
    if (!g_dyn.sdl_texture) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateTexture failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(g_dyn.sdl_renderer);
        SDL_DestroyWindow(g_dyn.sdl_window);
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    fprintf(stderr, "[SDL_DYN] Initialized window mode (%dx%d RGB565, %zu KB)\n",
            g_dyn.width, g_dyn.height, fb_size / 1024);
    g_dyn.initialized = true;
    return true;
#else
    return false;
#endif
}

void sdl_dyn_shutdown(void)
{
    if (!g_dyn.initialized) {
        return;
    }
    
#if !SDL_DYN_HEADLESS_ONLY
    if (g_dyn.sdl_texture) {
        SDL_DestroyTexture(g_dyn.sdl_texture);
        g_dyn.sdl_texture = NULL;
    }
    if (g_dyn.sdl_renderer) {
        SDL_DestroyRenderer(g_dyn.sdl_renderer);
        g_dyn.sdl_renderer = NULL;
    }
    if (g_dyn.sdl_window) {
        SDL_DestroyWindow(g_dyn.sdl_window);
        g_dyn.sdl_window = NULL;
    }
    if (g_dyn.window_mode) {
        SDL_Quit();
    }
#endif
    
    if (g_dyn.framebuffer) {
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
    }
    
    memset(&g_dyn, 0, sizeof(g_dyn));
}

bool sdl_dyn_is_window_mode(void)
{
    return g_dyn.window_mode && !SDL_DYN_HEADLESS_ONLY;
}

bool sdl_dyn_process_events(void)
{
#if !SDL_DYN_HEADLESS_ONLY
    SDL_Event event;
    
    if (!g_dyn.window_mode) {
        /* Headless: no events to process */
        return true;
    }
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            return false;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                return false;
            }
            break;
        }
    }
#else
    (void)0;  /* Headless-stub mode: no events */
#endif
    
    return true;
}

uint16_t *sdl_dyn_get_framebuffer(void)
{
    return g_dyn.framebuffer;
}

int sdl_dyn_get_width(void)
{
    return g_dyn.width;
}

int sdl_dyn_get_height(void)
{
    return g_dyn.height;
}

void sdl_dyn_present(void)
{
#if !SDL_DYN_HEADLESS_ONLY
    if (!g_dyn.window_mode || !g_dyn.sdl_renderer || !g_dyn.sdl_texture) {
        /* Headless: no-op */
        return;
    }
    
    /* Upload framebuffer to texture */
    SDL_UpdateTexture(g_dyn.sdl_texture, NULL, 
                       g_dyn.framebuffer, 
                       g_dyn.width * sizeof(uint16_t));
    
    /* Render */
    SDL_RenderClear(g_dyn.sdl_renderer);
    SDL_RenderCopy(g_dyn.sdl_renderer, g_dyn.sdl_texture, NULL, NULL);
    SDL_RenderPresent(g_dyn.sdl_renderer);
#endif
}

bool sdl_dyn_save_ppm(const char *path)
{
    FILE *fp;
    int x, y;
    uint16_t pixel;
    uint8_t r, g, b;
    
    if (!g_dyn.initialized || !g_dyn.framebuffer || !path) {
        return false;
    }
    
    fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "[SDL_DYN] Failed to open %s for writing\n", path);
        return false;
    }
    
    /* Write PPM header (P6 binary) */
    fprintf(fp, "P6\n%d %d\n255\n", g_dyn.width, g_dyn.height);
    
    /* Write pixels (RGB565 to RGB888) */
    for (y = 0; y < g_dyn.height; y++) {
        for (x = 0; x < g_dyn.width; x++) {
            pixel = g_dyn.framebuffer[y * g_dyn.width + x];
            sdl_dyn_rgb565_to_rgb(pixel, &r, &g, &b);
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    
    fclose(fp);
    
    fprintf(stderr, "[SDL_DYN] Wrote %s (%dx%d)\n", path, g_dyn.width, g_dyn.height);
    return true;
}

void sdl_dyn_set_title(const char *title)
{
#if !SDL_DYN_HEADLESS_ONLY
    if (g_dyn.sdl_window && title) {
        SDL_SetWindowTitle(g_dyn.sdl_window, title);
    }
#else
    (void)title;
#endif
}

void sdl_dyn_clear(uint16_t rgb565_color)
{
    int i;
    
    if (!g_dyn.initialized || !g_dyn.framebuffer) {
        return;
    }
    
    for (i = 0; i < g_dyn.width * g_dyn.height; i++) {
        g_dyn.framebuffer[i] = rgb565_color;
    }
}
