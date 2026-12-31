/*
 * BBB 2002 Graphics System Header
 * SDL2 surface/texture handling for RGB565 sprites
 */

#ifndef BBB_GRAPH_H
#define BBB_GRAPH_H

#include <stdbool.h>
#include <stdint.h>

#ifdef BBB_SDL_STUB
#include "sdl_stub.h"
#else
#include <SDL2/SDL.h>
#endif

/* Initialization */
bool graph_init(SDL_Renderer *renderer);
void graph_shutdown(void);

/* Window resize handler */
void graph_resize(int width, int height);

/* Create SDL surface from RGB565 pixel data */
SDL_Surface *graph_create_surface_rgb565(uint16_t *pixels, int width, int height);

/* Create SDL texture from RGB565 pixel data */
SDL_Texture *graph_create_texture_rgb565(uint16_t *pixels, int width, int height);

/* Sprite loading from GRAPH section (RGB565 format) */
SDL_Texture *graph_load_sprite(uint32_t sprite_id, uint32_t width, uint32_t height);

/* Blitting (replaces DirectDraw Blt/BltFast) */
int graph_blit(SDL_Texture *src, int src_x, int src_y, int src_w, int src_h,
               int dst_x, int dst_y, int dst_w, int dst_h);

/* Fast blit without scaling */
int graph_blit_fast(SDL_Texture *src, int src_x, int src_y,
                    int dst_x, int dst_y, int w, int h);

/* Color key support */
void graph_set_colorkey(SDL_Texture *texture, uint8_t r, uint8_t g, uint8_t b);
SDL_Texture *graph_create_texture_colorkey(uint16_t *pixels, int width, int height,
                                            uint8_t key_r, uint8_t key_g, uint8_t key_b);

/* Text rendering using font system */
int graph_draw_text(const char *text, int x, int y, uint8_t r, uint8_t g, uint8_t b);

/* Render frame */
void graph_render(void);

/* Accessors */
uint32_t graph_get_sprite_count(void);
SDL_Renderer *graph_get_renderer(void);

#endif /* BBB_GRAPH_H */
