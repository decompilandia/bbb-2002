/*
 * BBB 2002 Font Rendering Implementation
 * 1bpp 9x11 glyph rendering from FONT section
 */

#include "font.h"
#include "dat.h"
#include <stdlib.h>
#include <string.h>

/* Font section header structure */
typedef struct {
    uint32_t unknown_count;
    uint32_t unknown1;
    uint32_t glyph_width;
    uint32_t glyph_height;
    uint32_t bpp;
    uint32_t unknown2;
} FontHeader;

/* Global font context */
static FontContext g_font = {0};

/* Font header size */
#define FONT_HEADER_SIZE 32

bool font_init(void) {
    g_font.data = NULL;
    g_font.size = 0;
    g_font.width_table = NULL;
    g_font.glyph_data = NULL;
    g_font.loaded = false;
    return true;
}

void font_shutdown(void) {
    if (g_font.data) {
        free((void*)g_font.data);
    }
    g_font.data = NULL;
    g_font.width_table = NULL;
    g_font.glyph_data = NULL;
    g_font.loaded = false;
}

bool font_load(void) {
    uint32_t offset, size;
    
    /* Find FONT section */
    if (!dat_find_section(DAT_TYPE_PRIMARY, "FONT", &offset, &size)) {
        return false;
    }
    
    /* Allocate and load font data */
    g_font.data = malloc(size);
    if (!g_font.data) {
        return false;
    }
    
    g_font.size = size;
    if (dat_read(DAT_TYPE_PRIMARY, offset, (void*)g_font.data, size) != size) {
        free((void*)g_font.data);
        g_font.data = NULL;
        return false;
    }
    
    /* Parse header */
    const FontHeader *header = (const FontHeader*)g_font.data;
    
    /* Validate metrics */
    if (header->glyph_width != FONT_GLYPH_WIDTH ||
        header->glyph_height != FONT_GLYPH_HEIGHT ||
        header->bpp != FONT_BPP) {
        free((void*)g_font.data);
        g_font.data = NULL;
        return false;
    }
    
    /* Set width table and glyph data pointers */
    g_font.width_table = g_font.data + FONT_HEADER_SIZE;
    g_font.glyph_data = g_font.width_table + FONT_GLYPH_COUNT;
    
    g_font.loaded = true;
    return true;
}

uint8_t font_get_glyph_width(int glyph_index) {
    if (!g_font.loaded || glyph_index < 0 || glyph_index >= FONT_GLYPH_COUNT) {
        return 0;
    }
    return g_font.width_table[glyph_index];
}

int font_render_glyph(int glyph_index, uint8_t *buffer, int buf_width, int buf_height,
                      int x, int y, uint8_t color) {
    if (!g_font.loaded || !buffer) {
        return -1;
    }
    
    if (glyph_index < 0 || glyph_index >= FONT_GLYPH_COUNT) {
        return -1;
    }
    
    /* Get glyph data pointer */
    const uint8_t *glyph = g_font.glyph_data + glyph_index * FONT_BYTES_PER_GLYPH;
    
    /* Render glyph - 1bpp packed MSB first */
    for (int gy = 0; gy < FONT_GLYPH_HEIGHT; gy++) {
        int py = y + gy;
        if (py < 0 || py >= buf_height) {
            continue;
        }
        
        for (int gx = 0; gx < FONT_GLYPH_WIDTH; gx++) {
            int px = x + gx;
            if (px < 0 || px >= buf_width) {
                continue;
            }
            
            /* Calculate bit index - scanline major order */
            int bit_index = gy * FONT_GLYPH_WIDTH + gx;
            int byte_index = bit_index / 8;
            int bit_offset = 7 - (bit_index % 8);
            
            /* Extract bit */
            uint8_t bit = (glyph[byte_index] >> bit_offset) & 1;
            
            /* Write to buffer if pixel is set */
            if (bit) {
                buffer[py * buf_width + px] = color;
            }
        }
    }
    
    return g_font.width_table[glyph_index];
}

int font_render_text(const char *text, uint8_t *buffer, int buf_width, int buf_height,
                     int x, int y, uint8_t color) {
    if (!g_font.loaded || !text || !buffer) {
        return -1;
    }
    
    int cur_x = x;
    
    for (const char *p = text; *p; p++) {
        /* Map ASCII to glyph index (assumes ASCII offset mapping) */
        int glyph_index = (unsigned char)*p - 32;  /* Space = glyph 0 */
        
        if (glyph_index >= 0 && glyph_index < FONT_GLYPH_COUNT) {
            int advance = font_render_glyph(glyph_index, buffer, buf_width, buf_height,
                                            cur_x, y, color);
            if (advance < 0) {
                return -1;
            }
            cur_x += advance;
        } else {
            /* Skip unknown characters, advance by default width */
            cur_x += FONT_GLYPH_WIDTH;
        }
    }
    
    return cur_x - x;
}

FontContext *font_get_context(void) {
    return &g_font;
}

bool font_is_valid_glyph(int glyph_index) {
    return glyph_index >= 0 && glyph_index < FONT_GLYPH_COUNT;
}

int font_get_glyph_count(void) {
    return FONT_GLYPH_COUNT;
}
