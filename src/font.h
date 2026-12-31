/*
 * BBB 2002 Font Rendering Header
 * 1bpp 9x11 glyph rendering from FONT section
 */

#ifndef BBB_FONT_H
#define BBB_FONT_H

#include <stdbool.h>
#include <stdint.h>

/* Font metrics */
#define FONT_GLYPH_WIDTH 9
#define FONT_GLYPH_HEIGHT 11
#define FONT_GLYPH_COUNT 178
#define FONT_BPP 1
#define FONT_BYTES_PER_GLYPH 13

/* Font context */
typedef struct {
    const uint8_t *data;        /* Pointer to FONT section data */
    uint32_t size;              /* Section size */
    const uint8_t *width_table; /* Width table (178 entries) */
    const uint8_t *glyph_data;  /* Glyph bitmap data */
    bool loaded;                /* Font loaded flag */
} FontContext;

/* Initialization */
bool font_init(void);
void font_shutdown(void);

/* Load font from FONT section */
bool font_load(void);

/* Get glyph width by index */
uint8_t font_get_glyph_width(int glyph_index);

/* Render single glyph to buffer (1bpp to 8bpp grayscale) */
int font_render_glyph(int glyph_index, uint8_t *buffer, int buf_width, int buf_height,
                      int x, int y, uint8_t color);

/* Render text string (ASCII range) */
int font_render_text(const char *text, uint8_t *buffer, int buf_width, int buf_height,
                     int x, int y, uint8_t color);

/* Get font context */
FontContext *font_get_context(void);

/* Check if glyph index is valid */
bool font_is_valid_glyph(int glyph_index);

/* Get total glyph count */
int font_get_glyph_count(void);

#endif /* BBB_FONT_H */
