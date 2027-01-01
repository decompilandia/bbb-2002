/*
 * BBB 2002 DAT File Loader Header
 * Binary DAT format with section directory parsing
 */

#ifndef BBB_DAT_H
#define BBB_DAT_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/* DAT file types */
typedef enum {
    DAT_TYPE_PRIMARY = 0,  /* BBB.DAT */
    DAT_TYPE_SOUND,        /* BBBSOUND.DAT (23,654,868 bytes) */
    DAT_TYPE_MUSIC,        /* BBBMUSIC.DAT (9,270,460 bytes) */
    DAT_TYPE_COUNT
} DatType;

/* Section types from config */
typedef enum {
    SECTION_CONST = 0,
    SECTION_FONT,
    SECTION_GRAPH,
    SECTION_HOTSPOT,
    SECTION_MAPS,
    SECTION_MOVE,
    SECTION_MUSIC,
    SECTION_SOUND,
    SECTION_STRINGS,
    SECTION_TALK,
    SECTION_TERRAIN,
    SECTION_TYPES,
    SECTION_COUNT
} SectionType;

/* GRAPH entry header structure */
typedef struct __attribute__((packed)) {
    uint32_t offset;        /* Offset from section start */
    uint32_t size;          /* Size of image data */
    uint16_t width;         /* Image width */
    uint16_t height;        /* Image height */
    uint16_t format;        /* Format: 0=RAW, 1=RLE, 2=RGB565 */
    uint16_t flags;         /* Additional flags */
} GraphEntry;

/* Initialization and shutdown */
bool dat_init(const char *primary_path);
void dat_shutdown(void);

/* Section lookup (validates BBB.DAT path at 0x423fe0 equivalent) */
bool dat_find_section(DatType type, const char *section_tag,
                       uint32_t *out_offset, uint32_t *out_size);

/* Raw read operations */
size_t dat_read(DatType type, uint32_t offset, void *buffer, size_t size);
size_t dat_read_section(DatType type, const char *section_tag,
                          void *buffer, size_t buffer_size);

/* Accessors */
const char *dat_get_path(DatType type);
uint32_t dat_get_size(DatType type);

/* GRAPH-specific functions */

/* Get number of images in GRAPH section */
int dat_graph_get_count(void);

/* Load GRAPH section header (entry table) */
bool dat_graph_load_headers(GraphEntry **entries, int *count);

/* Load raw image data in RGB565 format (caller must free) */
void *dat_graph_load_image(int image_id, uint16_t *width, uint16_t *height, uint32_t *size);

/* Indexed RLE sprites after the raw images. Transparent pixels = RGB565 magenta.
 * Caller owns the returned RGB565 buffer. */
uint16_t *dat_graph_load_packed(int sprite_id, uint16_t *width, uint16_t *height);

/* Convert RGB565 to RGBA8888 (caller must free) */
void *dat_graph_rgb565_to_rgba(void *rgb565_data, int width, int height);

/* Debug: dump section info */
void dat_dump_sections(DatType type);

#endif /* BBB_DAT_H */
