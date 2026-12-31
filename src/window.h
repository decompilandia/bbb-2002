/*
 * BBB 2002 Software Framebuffer Window Abstraction
 * 640x480 RGB565 buffer, blit GRAPH images, present to PPM
 */

#ifndef BBB_WINDOW_H
#define BBB_WINDOW_H

#include <stdbool.h>
#include <stdint.h>

/* Screen dimensions */
#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480
#define WINDOW_BPP 16  /* RGB565 = 16 bits per pixel */

/* Window context */
typedef struct {
    uint16_t *framebuffer;      /* RGB565 pixel buffer (640x480) */
    int width;
    int height;
    bool initialized;
} WindowContext;

/* Initialization */
bool window_init(void);
void window_shutdown(void);

/* Clear framebuffer to color */
void window_clear(uint16_t rgb565_color);
void window_clear_rgb(uint8_t r, uint8_t g, uint8_t b);

/* Blit GRAPH image (RGB565 pixels) to framebuffer */
void window_blit(uint16_t *pixels, int src_w, int src_h, int dst_x, int dst_y);
void window_blit_scaled(uint16_t *pixels, int src_w, int src_h,
                        int dst_x, int dst_y, int dst_w, int dst_h);
void window_blit_rect(uint16_t *pixels, int src_w, int src_h,
                      int src_x, int src_y, int src_rect_w, int src_rect_h,
                      int dst_x, int dst_y);

/* Present framebuffer to PPM file */
bool window_present_ppm(const char *path);
bool window_present_ppm_binary(const char *path);

/* Direct framebuffer access */
uint16_t *window_get_framebuffer(void);
int window_get_width(void);
int window_get_height(void);

/* Pixel plotting */
void window_set_pixel(int x, int y, uint16_t rgb565);
uint16_t window_get_pixel(int x, int y);
void window_draw_rect(int x, int y, int w, int h, uint16_t rgb565);

/* Color conversion */
uint16_t window_rgb_to_rgb565(uint8_t r, uint8_t g, uint8_t b);
void window_rgb565_to_rgb(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b);

#endif /* BBB_WINDOW_H */
