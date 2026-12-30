/*
 * BBB 2002 Graphics System (SDL2)
 * Replaces DirectDraw surfaces from GRAPH section at 0xe9be9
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

bool graph_init(SDL_Renderer *renderer)
{
    if (!renderer) {
        return false;
    }

    memset(&g_graph, 0, sizeof(g_graph));
    g_graph.renderer = renderer;

    /* Load GRAPH section from BBB.DAT */
    uint32_t offset, size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        fprintf(stderr, "Could not find [GRAPH] section\n");
        return false;
    }

    /* Read header */
    if (dat_read(DAT_TYPE_PRIMARY, offset, &g_graph.header, sizeof(GraphHeader)) 
        != sizeof(GraphHeader)) {
        fprintf(stderr, "Failed to read GRAPH header\n");
        return false;
    }

    /* Validate header fields from analysis */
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
            return false;
        }
    }

    /* Note: Actual sprite loading requires pixel format decoding */
    /* RGB565 decoding from GRAPH section still pending */
    fprintf(stderr, "GRAPH section loaded: %zu sprites possible\n", 
            (size_t)g_graph.bank_count);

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

SDL_Texture *graph_load_sprite(uint32_t sprite_id, uint32_t width, uint32_t height)
{
    /* Placeholder for sprite loading from GRAPH section */
    if (!g_graph.renderer) {
        return NULL;
    }

    /* Create placeholder texture (actual decoding pending) */
    SDL_Texture *tex = SDL_CreateTexture(g_graph.renderer,
                                          SDL_PIXELFORMAT_RGB565,
                                          SDL_TEXTUREACCESS_STATIC,
                                          width, height);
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

void graph_render(void)
{
    /* Render queued sprites / UI */
    /* TODO: Implement render queue from decompiled render loop */
}

uint32_t graph_get_sprite_count(void)
{
    return g_graph.header.record_count;
}
