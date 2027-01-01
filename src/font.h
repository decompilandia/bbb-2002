/*
 * BBB 2002 Font Rendering Header
 * 9x11 antialiased glyphs from GRAPH; metrics from FONT
 */

#ifndef BBB_FONT_H
#define BBB_FONT_H

#include <stdbool.h>
#include <stdint.h>

/* Font metrics */
#define FONT_GLYPH_WIDTH 9
#define FONT_GLYPH_HEIGHT 11
#define FONT_GLYPH_COUNT 224
#define FONT_BPP 8
#define FONT_BYTES_PER_GLYPH (FONT_GLYPH_WIDTH * FONT_GLYPH_HEIGHT)

void font_draw_text(const char *text, int x, int y, uint16_t color, int scale);
int font_measure_text(const char *text);

/* Font context */
typedef struct {
    const uint8_t *data;        /* Pointer to FONT section data */
    uint32_t size;              /* Section size */
    const uint8_t *width_table; /* 256 advances, indexed by character code */
    const uint8_t *glyph_data;  /* Decoded antialiased glyph coverage */
    bool loaded;                /* Font loaded flag */
} FontContext;

/* Initialization */
bool font_init(void);
void font_shutdown(void);

/* Load font from FONT section */
bool font_load(void);

/* Get glyph width by index */
uint8_t font_get_glyph_width(int glyph_index);

/* Render a glyph to an 8bpp coverage buffer. */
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
