/*
 * BBB 2002 DAT File Loader
 * Handles BBB.DAT, BBBSOUND.DAT, BBBMUSIC.DAT
 * Binary section format: 4-byte count + entries (32B each: name32 + uint32 offset + uint32 size)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "dat.h"

/* Directory entry: 32-byte name (null-terminated) + 4-byte offset + 4-byte size */
#define DIR_ENTRY_SIZE 40
#define MAX_DIR_ENTRIES 64

typedef struct {
    char name[32];
    uint32_t offset;
    uint32_t size;
} DirEntry;

typedef struct {
    const char *path;
    FILE *fp;
    uint32_t size;
    DirEntry entries[MAX_DIR_ENTRIES];
    int entry_count;
} DatFile;

static DatFile g_dat_files[DAT_TYPE_COUNT];

/* Parse 40-byte directory entries: 32-byte name + 4-byte offset + 4-byte size */
static bool parse_directory(DatType type)
{
    FILE *fp = g_dat_files[type].fp;
    if (!fp) return false;
    
    fseek(fp, 0, SEEK_SET);
    
    /* First 4 bytes = number of entries */
    uint32_t count;
    if (fread(&count, 4, 1, fp) != 1) return false;
    if (count > MAX_DIR_ENTRIES) count = MAX_DIR_ENTRIES;
    
    g_dat_files[type].entry_count = (int)count;
    
    /* Read each entry: name[32] + offset[4] + size[4] */
    for (uint32_t i = 0; i < count; i++) {
        uint8_t buffer[DIR_ENTRY_SIZE];
        if (fread(buffer, 1, 36, fp) != 36) return false;
        
        /* Extract name (first 32 bytes, null-terminated) */
        memcpy(g_dat_files[type].entries[i].name, buffer, 32);
        g_dat_files[type].entries[i].name[31] = '\0';
        
        /* Extract offset and size (after 32-byte name) */
        memcpy(&g_dat_files[type].entries[i].offset, buffer + 32, 4);
        g_dat_files[type].entries[i].size = 0; /* size = next offset, filled later */
    }
    
    return true;
}

bool dat_init(const char *primary_path)
{
    memset(g_dat_files, 0, sizeof(g_dat_files));
    
    g_dat_files[DAT_TYPE_PRIMARY].path = primary_path;
    g_dat_files[DAT_TYPE_PRIMARY].fp = fopen(primary_path, "rb");
    if (!g_dat_files[DAT_TYPE_PRIMARY].fp) {
        fprintf(stderr, "Cannot open %s\n", primary_path);
        return false;
    }
    
    fseek(g_dat_files[DAT_TYPE_PRIMARY].fp, 0, SEEK_END);
    g_dat_files[DAT_TYPE_PRIMARY].size = ftell(g_dat_files[DAT_TYPE_PRIMARY].fp);
    fseek(g_dat_files[DAT_TYPE_PRIMARY].fp, 0, SEEK_SET);
    
    parse_directory(DAT_TYPE_PRIMARY);
    
    /* Try to open BBBSOUND.DAT */
    g_dat_files[DAT_TYPE_SOUND].path = "BBBSOUND.DAT";
    g_dat_files[DAT_TYPE_SOUND].fp = fopen("BBBSOUND.DAT", "rb");
    if (g_dat_files[DAT_TYPE_SOUND].fp) {
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_SOUND].size = ftell(g_dat_files[DAT_TYPE_SOUND].fp);
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_SET);
        parse_directory(DAT_TYPE_SOUND);
    }
    
    /* Try to open BBBMUSIC.DAT */
    g_dat_files[DAT_TYPE_MUSIC].path = "BBBMUSIC.DAT";
    g_dat_files[DAT_TYPE_MUSIC].fp = fopen("BBBMUSIC.DAT", "rb");
    if (g_dat_files[DAT_TYPE_MUSIC].fp) {
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_MUSIC].size = ftell(g_dat_files[DAT_TYPE_MUSIC].fp);
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_SET);
        parse_directory(DAT_TYPE_MUSIC);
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
    
    for (int i = 0; i < g_dat_files[type].entry_count; i++) {
        if (strcmp(g_dat_files[type].entries[i].name, section_tag) == 0) {
            if (out_offset) *out_offset = g_dat_files[type].entries[i].offset;
            if (out_size) *out_size = g_dat_files[type].entries[i].size;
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

int dat_graph_get_count(void)
{
    uint32_t offset, size;
    
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        return 0;
    }
    
    /* First 4 bytes contain image count */
    uint32_t count = 0;
    dat_read(DAT_TYPE_PRIMARY, offset+4, &count, 4);
    return (int)count;
}

bool dat_graph_load_headers(GraphEntry **entries, int *count)
{
    if (!entries || !count) {
        return false;
    }
    
    uint32_t offset, size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        fprintf(stderr, "[GRAPH] Section not found\n");
        return false;
    }
    
    /* Read image count (first 4 bytes) */
    uint32_t image_count = 0;
    dat_read(DAT_TYPE_PRIMARY, offset+4, &image_count, 4);
    
    if (image_count == 0 || image_count > 10000) {
        fprintf(stderr, "[GRAPH] Invalid count: %u\n", image_count);
        return false;
    }
    
    /* Allocate entry array (20 bytes per image header) */
    *entries = (GraphEntry *)malloc(image_count * sizeof(GraphEntry));
    if (!*entries) {
        return false;
    }
    
    /* Sequential: 20B section header, then per image 20B rec + RGB565 pixels */
    uint32_t p = offset + 20;
    for (uint32_t i = 0; i < image_count; i++) {
        uint32_t rec[5];
        if (dat_read(DAT_TYPE_PRIMARY, p, rec, 20) != 20) { free(*entries); *entries=NULL; return false; }
        (*entries)[i].width = rec[0]*rec[2];
        (*entries)[i].height = rec[1]*rec[3];
        (*entries)[i].offset = p + 20 - offset;
        (*entries)[i].size = (*entries)[i].width * (*entries)[i].height * 2;
        (*entries)[i].format = 2;
        (*entries)[i].flags = rec[4];
        p += 20 + (*entries)[i].size;
    }
    
    *count = (int)image_count;
    return true;
}

void *dat_graph_load_image(int image_id, uint16_t *width, uint16_t *height, uint32_t *size)
{
    GraphEntry *entries = NULL;
    int count = 0;
    
    if (!dat_graph_load_headers(&entries, &count)) {
        return NULL;
    }
    
    if (image_id < 0 || image_id >= count) {
        free(entries);
        return NULL;
    }
    
    GraphEntry *e = &entries[image_id];
    
    /* Get GRAPH section offset */
    uint32_t section_offset, section_size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &section_offset, &section_size)) {
        free(entries);
        return NULL;
    }
    
    /* Allocate and read image data */
    void *data = malloc(e->size);
    if (!data) {
        free(entries);
        return NULL;
    }
    
    /* Image data starts at section_offset + e->offset */
    dat_read(DAT_TYPE_PRIMARY, section_offset + e->offset, data, e->size);
    
    if (width) *width = e->width;
    if (height) *height = e->height;
    if (size) *size = e->size;
    
    free(entries);
    return data;
}

void *dat_graph_rgb565_to_rgba(void *rgb565_data, int width, int height)
{
    if (!rgb565_data) return NULL;
    
    uint32_t *rgba = (uint32_t *)malloc(width * height * 4);
    if (!rgba) return NULL;
    
    uint16_t *src = (uint16_t *)rgb565_data;
    
    for (int i = 0; i < width * height; i++) {
        uint16_t pixel = src[i];
        uint8_t r = ((pixel >> 11) & 0x1F) << 3;
        uint8_t g = ((pixel >> 5) & 0x3F) << 2;
        uint8_t b = (pixel & 0x1F) << 3;
        uint8_t a = 255;
        rgba[i] = (a << 24) | (b << 16) | (g << 8) | r;
    }
    
    return rgba;
}

void dat_dump_sections(DatType type)
{
    if (type >= DAT_TYPE_COUNT) return;
    
    printf("Sections in %s:\n", g_dat_files[type].path);
    for (int i = 0; i < g_dat_files[type].entry_count; i++) {
        printf("  [%s] offset=0x%x size=%u\n",
               g_dat_files[type].entries[i].name,
               g_dat_files[type].entries[i].offset,
               g_dat_files[type].entries[i].size);
    }
}
