/*
 * BBB 2002 DAT File Loader Header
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

#endif /* BBB_DAT_H */
