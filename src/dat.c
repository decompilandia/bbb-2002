/*
 * BBB 2002 DAT File Loader
 * Handles BBB.DAT, BBBSOUND.DAT, BBBMUSIC.DAT
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "dat.h"

/* Section header structures from analysis */
typedef struct {
    char tag[32];
    uint32_t payload_size;
    uint32_t entry_count;
    uint32_t reserved[6];
} SectionHeader;

typedef struct {
    const char *path;
    FILE *fp;
    uint32_t size;
} DatFile;

static DatFile g_dat_files[DAT_TYPE_COUNT];

/* Section tags from config parsing */
static const char *SECTION_TAGS[] = {
    "[CONST]",
    "[FONT]",
    "[GRAPH]",
    "[HOTSPOT]",
    "[MAPS]",
    "[MOVE]",
    "[MUSIC]",
    "[SOUND]",
    "[STRINGS]",
    "[TALK]",
    "[TERRAIN]",
    "[TYPES]",
};

bool dat_init(const char *primary_path)
{
    memset(g_dat_files, 0, sizeof(g_dat_files));

    /* Open BBB.DAT (primary data file) */
    g_dat_files[DAT_TYPE_PRIMARY].path = primary_path;
    g_dat_files[DAT_TYPE_PRIMARY].fp = fopen(primary_path, "rb");
    if (!g_dat_files[DAT_TYPE_PRIMARY].fp) {
        fprintf(stderr, "Cannot open %s\n", primary_path);
        return false;
    }

    fseek(g_dat_files[DAT_TYPE_PRIMARY].fp, 0, SEEK_END);
    g_dat_files[DAT_TYPE_PRIMARY].size = ftell(g_dat_files[DAT_TYPE_PRIMARY].fp);
    fseek(g_dat_files[DAT_TYPE_PRIMARY].fp, 0, SEEK_SET);

    /* Try to open BBBSOUND.DAT (23,654,868 bytes) */
    g_dat_files[DAT_TYPE_SOUND].path = "BBBSOUND.DAT";
    g_dat_files[DAT_TYPE_SOUND].fp = fopen("BBBSOUND.DAT", "rb");
    if (g_dat_files[DAT_TYPE_SOUND].fp) {
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_SOUND].size = ftell(g_dat_files[DAT_TYPE_SOUND].fp);
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_SET);
    }

    /* Try to open BBBMUSIC.DAT (9,270,460 bytes) */
    g_dat_files[DAT_TYPE_MUSIC].path = "BBBMUSIC.DAT";
    g_dat_files[DAT_TYPE_MUSIC].fp = fopen("BBBMUSIC.DAT", "rb");
    if (g_dat_files[DAT_TYPE_MUSIC].fp) {
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_MUSIC].size = ftell(g_dat_files[DAT_TYPE_MUSIC].fp);
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_SET);
    }

    return true;
}

void dat_shutdown(void)
{
    for (int i = 0; i < DAT_TYPE_COUNT; i++) {
        if (g_dat_files[i].fp) {
            fclose(g_dat_files[i].fp);
            g_dat_files[i].fp = NULL;
        }
    }
}

bool dat_find_section(DatType type, const char *section_tag, 
                       uint32_t *out_offset, uint32_t *out_size)
{
    if (type >= DAT_TYPE_COUNT || !g_dat_files[type].fp) {
        return false;
    }

    FILE *fp = g_dat_files[type].fp;
    char buffer[256];
    
    fseek(fp, 0, SEEK_SET);

    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strncmp(buffer, section_tag, strlen(section_tag)) == 0) {
            /* Found section tag */
            *out_offset = ftell(fp);
            
            /* Parse payload size if available */
            SectionHeader header;
            size_t read = fread(&header, 1, sizeof(SectionHeader), fp);
            
            if (read >= 36) {
                *out_size = header.payload_size;
            } else {
                *out_size = 0;
            }
            
            return true;
        }
    }

    return false;
}

size_t dat_read(DatType type, uint32_t offset, void *buffer, size_t size)
{
    if (type >= DAT_TYPE_COUNT || !g_dat_files[type].fp) {
        return 0;
    }

    fseek(g_dat_files[type].fp, offset, SEEK_SET);
    return fread(buffer, 1, size, g_dat_files[type].fp);
}

size_t dat_read_section(DatType type, const char *section_tag,
                          void *buffer, size_t buffer_size)
{
    uint32_t offset, size;
    
    if (!dat_find_section(type, section_tag, &offset, &size)) {
        return 0;
    }

    if (size > buffer_size) {
        size = buffer_size;
    }

    return dat_read(type, offset, buffer, size);
}

const char *dat_get_path(DatType type)
{
    if (type >= DAT_TYPE_COUNT) {
        return NULL;
    }
    return g_dat_files[type].path;
}

uint32_t dat_get_size(DatType type)
{
    if (type >= DAT_TYPE_COUNT) {
        return 0;
    }
    return g_dat_files[type].size;
}
