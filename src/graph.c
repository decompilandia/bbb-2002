/*
 * BBB 2002 Graphics System (SDL2)
 * Implements surface/texture creation from RGB565, blitting, and colorkey
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "graph.h"
#include "dat.h"

/* GRAPH section header structure from analysis */
typedef struct {
    uint32_t bank_count;      /* 0x00000001 */
    uint32_t table_count;     /* 0x00000030 (48) */
    uint32_t size_field;      /* 0x00000700 (1792) */
    uint32_t record_count;    /* 0x00003468 (13416) */
    uint32_t payload_size;    /* 0x00edd82b */
    uint32_t block_width;     /* 0x00000020 (32) */
    uint32_t block_height;    /* 0x00000020 (32) */
    uint32_t palette_param;   /* 0x00000014 (20) */
    uint32_t format_flag;     /* 0x0000000f (15) */
    uint32_t flags;           /* 0x00000001 */
} GraphHeader;

/* Sprite bank structure */
typedef struct {
    uint32_t id;
    SDL_Texture *texture;
    uint32_t width;
    uint32_t height;
} SpriteBank;

static struct {
    SDL_Renderer *renderer;
    GraphHeader header;
    SpriteBank *banks;
    uint32_t bank_count;
    int screen_width;
    int screen_height;
} g_graph;

/* Convert RGB565 pixel to SDL_Color */
static void rgb565_to_color(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b)
{
    *r = (pixel >> 11) & 0x1F;
    *g = (pixel >> 5) & 0x3F;
    *b = pixel & 0x1F;
    
    /* Scale to 8-bit */
    *r = (*r << 3) | (*r >> 2);
    *g = (*g << 2) | (*g >> 4);
    *b = (*b << 3) | (*b >> 2);
}

/* Convert SDL_Color to RGB565 */
static uint16_t color_to_rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

bool graph_init(SDL_Renderer *renderer)
{
    if (!renderer) {
        return false;
    }

    memset(&g_graph, 0, sizeof(g_graph));
    g_graph.renderer = renderer;

    /* Load GRAPH section from BBB.DAT */
    uint32_t offset, size;
    if (dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        /* Read header */
        if (dat_read(DAT_TYPE_PRIMARY, offset, &g_graph.header, sizeof(GraphHeader)) 
            == sizeof(GraphHeader)) {
            
            /* Validate header fields */
            if (g_graph.header.block_width != 32 || g_graph.header.block_height != 32) {
                fprintf(stderr, "Warning: unexpected block dimensions %dx%d\n",
                        g_graph.header.block_width, g_graph.header.block_height);
            }

            /* Allocate sprite banks */
            g_graph.bank_count = g_graph.header.table_count;
            if (g_graph.bank_count > 0) {
                g_graph.banks = calloc(g_graph.bank_count, sizeof(SpriteBank));
                if (!g_graph.banks) {
                    fprintf(stderr, "Failed to allocate sprite banks\n");
                }
            }
            
            fprintf(stderr, "GRAPH section loaded: %zu sprites possible\n", 
                    (size_t)g_graph.bank_count);
        }
    } else {
        fprintf(stderr, "Could not find [GRAPH] section - using defaults\n");
        g_graph.bank_count = 0;
    }

    return true;
}

void graph_shutdown(void)
{
    if (g_graph.banks) {
        for (uint32_t i = 0; i < g_graph.bank_count; i++) {
            if (g_graph.banks[i].texture) {
                SDL_DestroyTexture(g_graph.banks[i].texture);
            }
        }
        free(g_graph.banks);
        g_graph.banks = NULL;
    }

    memset(&g_graph, 0, sizeof(g_graph));
}

void graph_resize(int width, int height)
{
    g_graph.screen_width = width;
    g_graph.screen_height = height;
}

/* Create SDL surface from RGB565 pixels */
SDL_Surface *graph_create_surface_rgb565(uint16_t *pixels, int width, int height)
{
    if (!pixels || width <= 0 || height <= 0) {
        return NULL;
    }

    /* Create RGB565 surface */
    SDL_Surface *surface = SDL_CreateRGBSurface(0, width, height, 16,
                                                  0xF800, 0x07E0, 0x001F, 0x0000);
    if (!surface) {
        fprintf(stderr, "Failed to create surface: %s\n", SDL_GetError());
        return NULL;
    }

    /* Copy pixel data */
    if (SDL_MUSTLOCK(surface)) {
        SDL_LockSurface(surface);
    }
    
    memcpy(surface->pixels, pixels, width * height * sizeof(uint16_t));
    
    if (SDL_MUSTLOCK(surface)) {
        SDL_UnlockSurface(surface);
    }

    return surface;
}

/* Create texture from RGB565 pixels */
SDL_Texture *graph_create_texture_rgb565(uint16_t *pixels, int width, int height)
{
    if (!g_graph.renderer || !pixels || width <= 0 || height <= 0) {
        return NULL;
    }

    /* Create surface first */
    SDL_Surface *surface = graph_create_surface_rgb565(pixels, width, height);
    if (!surface) {
        return NULL;
    }

    /* Convert to texture */
    SDL_Texture *texture = SDL_CreateTextureFromSurface(g_graph.renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        fprintf(stderr, "Failed to create texture: %s\n", SDL_GetError());
        return NULL;
    }

    return texture;
}

/* Create texture with colorkey from RGB565 pixels */
SDL_Texture *graph_create_texture_colorkey(uint16_t *pixels, int width, int height,
                                            uint8_t key_r, uint8_t key_g, uint8_t key_b)
{
    if (!g_graph.renderer || !pixels || width <= 0 || height <= 0) {
        return NULL;
    }

    /* Create 32-bit ARGB surface for colorkey support */
    SDL_Surface *surface = SDL_CreateRGBSurface(0, width, height, 32,
                                                  0x00FF0000, 0x0000FF00, 
                                                  0x000000FF, 0xFF000000);
    if (!surface) {
        fprintf(stderr, "Failed to create surface: %s\n", SDL_GetError());
        return NULL;
    }

    if (SDL_MUSTLOCK(surface)) {
        SDL_LockSurface(surface);
    }

    /* Convert RGB565 to ARGB with colorkey */
    uint32_t *dst = (uint32_t *)surface->pixels;
    uint16_t colorkey = color_to_rgb565(key_r, key_g, key_b);
    
    for (int i = 0; i < width * height; i++) {
        uint16_t pixel = pixels[i];
        
        if (pixel == colorkey) {
            /* Transparent */
            dst[i] = 0x00000000;
        } else {
            /* Convert RGB565 to ARGB */
            uint8_t r, g, b;
            rgb565_to_color(pixel, &r, &g, &b);
            dst[i] = 0xFF000000 | (r << 16) | (g << 8) | b;
        }
    }

    if (SDL_MUSTLOCK(surface)) {
        SDL_UnlockSurface(surface);
    }

    /* Create texture with blend mode */
    SDL_Texture *texture = SDL_CreateTextureFromSurface(g_graph.renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        fprintf(stderr, "Failed to create texture: %s\n", SDL_GetError());
        return NULL;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    return texture;
}

/* Set colorkey on existing texture (requires recreation) */
void graph_set_colorkey(SDL_Texture *texture, uint8_t r, uint8_t g, uint8_t b)
{
    if (!texture) {
        return;
    }

    /* SDL2: Set color modulation as approximation 
     * For true colorkey, texture must be recreated
     * This is a compatibility shim */
    SDL_SetTextureColorMod(texture, r, g, b);
}

SDL_Texture *graph_load_sprite(uint32_t sprite_id, uint32_t width, uint32_t height)
{
    if (!g_graph.renderer) {
        return NULL;
    }

    /* Bounds check sprite bank */
    if (sprite_id >= g_graph.bank_count) {
        /* Create placeholder texture */
        SDL_Texture *tex = SDL_CreateTexture(g_graph.renderer,
                                              SDL_PIXELFORMAT_RGB565,
                                              SDL_TEXTUREACCESS_STATIC,
                                              width, height);
        return tex;
    }

    /* Return cached texture if available */
    if (g_graph.banks[sprite_id].texture) {
        return g_graph.banks[sprite_id].texture;
    }

    /* Create texture (actual decoding from DAT pending) */
    SDL_Texture *tex = SDL_CreateTexture(g_graph.renderer,
                                          SDL_PIXELFORMAT_RGB565,
                                          SDL_TEXTUREACCESS_STATIC,
                                          width, height);
    
    if (tex) {
        g_graph.banks[sprite_id].texture = tex;
        g_graph.banks[sprite_id].width = width;
        g_graph.banks[sprite_id].height = height;
    }

    return tex;
}

int graph_blit(SDL_Texture *src, int src_x, int src_y, int src_w, int src_h,
               int dst_x, int dst_y, int dst_w, int dst_h)
{
    if (!g_graph.renderer || !src) {
        return -1;
    }

    SDL_Rect src_rect = {src_x, src_y, src_w, src_h};
    SDL_Rect dst_rect = {dst_x, dst_y, dst_w, dst_h};

    return SDL_RenderCopy(g_graph.renderer, src, &src_rect, &dst_rect);
}

int graph_blit_fast(SDL_Texture *src, int src_x, int src_y,
                    int dst_x, int dst_y, int w, int h)
{
    if (!g_graph.renderer || !src) {
        return -1;
    }

    SDL_Rect src_rect = {src_x, src_y, w, h};
    SDL_Rect dst_rect = {dst_x, dst_y, w, h};

    return SDL_RenderCopy(g_graph.renderer, src, &src_rect, &dst_rect);
}

void graph_render(void)
{
    /* Present renderer */
    if (g_graph.renderer) {
        SDL_RenderPresent(g_graph.renderer);
    }
}

uint32_t graph_get_sprite_count(void)
{
    return g_graph.header.record_count;
}

SDL_Renderer *graph_get_renderer(void)
{
    return g_graph.renderer;
}
