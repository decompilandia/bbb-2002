/*
 * BBB 2002 Graphics System Header
 * SDL2 replacement for DirectDraw surfaces
 */

#ifndef BBB_GRAPH_H
#define BBB_GRAPH_H

#include <stdbool.h>
#include <stdint.h>
#include <SDL2/SDL.h>

/* Initialization */
bool graph_init(SDL_Renderer *renderer);
void graph_shutdown(void);

/* Window resize handler */
void graph_resize(int width, int height);

/* Sprite loading from GRAPH section (RGB565 format) */
SDL_Texture *graph_load_sprite(uint32_t sprite_id, uint32_t width, uint32_t height);

/* Blitting (replaces DirectDraw Blt/BltFast at offsets 24/16) */
int graph_blit(SDL_Texture *src, int src_x, int src_y, int src_w, int src_h,
               int dst_x, int dst_y, int dst_w, int dst_h);

/* Render frame */
void graph_render(void);

/* Accessors */
uint32_t graph_get_sprite_count(void);

#endif /* BBB_GRAPH_H */
