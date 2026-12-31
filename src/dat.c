/*
 * BBB 2002 DAT File Loader
 * Handles BBB.DAT, BBBSOUND.DAT, BBBMUSIC.DAT
 * Binary section format with directory parsing
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "dat.h"

/* Binary section header - matches original game format */
typedef struct __attribute__((packed)) {
    char tag[32];           /* Section tag like "[GRAPH]" */
    uint32_t payload_size;  /* Size of section data */
    uint32_t entry_count;   /* Number of entries if applicable */
    uint32_t data_offset;   /* Offset to actual data */
    uint32_t reserved[5];   /* Reserved fields */
} SectionHeader;

typedef struct {
    const char *path;
    FILE *fp;
    uint32_t size;
    bool is_binary;        /* True if binary format, false if text config */
} DatFile;

static DatFile g_dat_files[DAT_TYPE_COUNT];

/* Section directory cache */
#define MAX_SECTIONS 64
typedef struct {
    char tag[32];
    uint32_t offset;
    uint32_t size;
    uint32_t entry_count;
} SectionCache;

static SectionCache g_sections[DAT_TYPE_COUNT][MAX_SECTIONS];
static int g_section_counts[DAT_TYPE_COUNT];

/* Detect if file is binary DAT or text config */
static bool detect_binary_format(FILE *fp)
{
    uint8_t magic[4];
    size_t pos = ftell(fp);
    
    fseek(fp, 0, SEEK_SET);
    if (fread(magic, 1, 4, fp) != 4) {
        fseek(fp, pos, SEEK_SET);
        return false;
    }
    
    fseek(fp, pos, SEEK_SET);
    
    /* BBB.DAT starts with section tag in binary format */
    /* Check for '[' character indicating section tag */
    return (magic[0] == '[');
}

/* Parse section directory from binary DAT */
static bool parse_section_directory(DatType type)
{
    if (!g_dat_files[type].fp || !g_dat_files[type].is_binary) {
        return false;
    }
    
    FILE *fp = g_dat_files[type].fp;
    fseek(fp, 0, SEEK_SET);
    
    g_section_counts[type] = 0;
    
    /* Scan through file looking for section headers */
    while (!feof(fp) && g_section_counts[type] < MAX_SECTIONS) {
        SectionHeader header;
        long pos = ftell(fp);
        
        /* Read potential section header */
        if (fread(&header, 1, sizeof(SectionHeader), fp) != sizeof(SectionHeader)) {
            break;
        }
        
        /* Check if this looks like a section header */
        if (header.tag[0] == '[' && header.payload_size > 0) {
            /* Found a valid section */
            SectionCache *sec = &g_sections[type][g_section_counts[type]];
            
            /* Extract tag (null-terminate) */
            int tag_len = 32;
            for (int i = 0; i < 32; i++) {
                if (header.tag[i] == ']' || header.tag[i] == '\0') {
                    tag_len = i + 1;
                    break;
                }
            }
            memcpy(sec->tag, header.tag, tag_len);
            sec->tag[tag_len] = '\0';
            
            sec->offset = pos + sizeof(SectionHeader);
            sec->size = header.payload_size;
            sec->entry_count = header.entry_count;
            
            g_section_counts[type]++;
            
            /* Skip to next section */
            fseek(fp, pos + sizeof(SectionHeader) + header.payload_size, SEEK_SET);
        } else {
            /* Not a section header, move forward */
            fseek(fp, pos + 1, SEEK_SET);
        }
    }
    
    return g_section_counts[type] > 0;
}

bool dat_init(const char *primary_path)
{
    memset(g_dat_files, 0, sizeof(g_dat_files));
    memset(g_section_counts, 0, sizeof(g_section_counts));
    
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
    
    g_dat_files[DAT_TYPE_PRIMARY].is_binary = 
        detect_binary_format(g_dat_files[DAT_TYPE_PRIMARY].fp);
    
    /* Parse section directory if binary format */
    if (g_dat_files[DAT_TYPE_PRIMARY].is_binary) {
        parse_section_directory(DAT_TYPE_PRIMARY);
        printf("Loaded %d sections from %s\n", g_section_counts[DAT_TYPE_PRIMARY], primary_path);
    }
    
    /* Try to open BBBSOUND.DAT (23,654,868 bytes) */
    g_dat_files[DAT_TYPE_SOUND].path = "BBBSOUND.DAT";
    g_dat_files[DAT_TYPE_SOUND].fp = fopen("BBBSOUND.DAT", "rb");
    if (g_dat_files[DAT_TYPE_SOUND].fp) {
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_SOUND].size = ftell(g_dat_files[DAT_TYPE_SOUND].fp);
        fseek(g_dat_files[DAT_TYPE_SOUND].fp, 0, SEEK_SET);
        g_dat_files[DAT_TYPE_SOUND].is_binary = true;
        parse_section_directory(DAT_TYPE_SOUND);
    }
    
    /* Try to open BBBMUSIC.DAT (9,270,460 bytes) */
    g_dat_files[DAT_TYPE_MUSIC].path = "BBBMUSIC.DAT";
    g_dat_files[DAT_TYPE_MUSIC].fp = fopen("BBBMUSIC.DAT", "rb");
    if (g_dat_files[DAT_TYPE_MUSIC].fp) {
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_END);
        g_dat_files[DAT_TYPE_MUSIC].size = ftell(g_dat_files[DAT_TYPE_MUSIC].fp);
        fseek(g_dat_files[DAT_TYPE_MUSIC].fp, 0, SEEK_SET);
        g_dat_files[DAT_TYPE_MUSIC].is_binary = true;
        parse_section_directory(DAT_TYPE_MUSIC);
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
    memset(g_section_counts, 0, sizeof(g_section_counts));
}

bool dat_find_section(DatType type, const char *section_tag,
                       uint32_t *out_offset, uint32_t *out_size)
{
    if (type >= DAT_TYPE_COUNT || !g_dat_files[type].fp) {
        return false;
    }
    
    /* Search in cached section directory */
    for (int i = 0; i < g_section_counts[type]; i++) {
        SectionCache *sec = &g_sections[type][i];
        
        if (strcmp(sec->tag, section_tag) == 0) {
            if (out_offset) *out_offset = sec->offset;
            if (out_size) *out_size = sec->size;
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

/* GRAPH-specific functions */

/* Get number of images in GRAPH section */
int dat_graph_get_count(void)
{
    uint32_t offset, size;
    
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        return 0;
    }
    
    /* First 4 bytes typically contain count */
    uint32_t count = 0;
    dat_read(DAT_TYPE_PRIMARY, offset, &count, 4);
    return (int)count;
}

/* Load GRAPH section header entries */
bool dat_graph_load_headers(GraphEntry **entries, int *count)
{
    if (!entries || !count) {
        return false;
    }
    
    uint32_t offset, size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        return false;
    }
    
    /* Read entry count from start of section */
    uint32_t entry_count = 0;
    dat_read(DAT_TYPE_PRIMARY, offset, &entry_count, 4);
    
    if (entry_count == 0 || entry_count > 10000) {
        return false;
    }
    
    /* Allocate entry array */
    GraphEntry *entry_array = malloc(entry_count * sizeof(GraphEntry));
    if (!entry_array) {
        return false;
    }
    
    /* Read entries (skip first 4 bytes which is count) */
    size_t bytes_read = dat_read(DAT_TYPE_PRIMARY, offset + 4, 
                                  entry_array, entry_count * sizeof(GraphEntry));
    
    if (bytes_read != entry_count * sizeof(GraphEntry)) {
        free(entry_array);
        return false;
    }
    
    *entries = entry_array;
    *count = (int)entry_count;
    return true;
}

/* Load raw image data */
void *dat_graph_load_image(int image_id, uint16_t *width, uint16_t *height, uint32_t *size)
{
    GraphEntry *entries = NULL;
    int count = 0;
    
    if (!dat_graph_load_headers(&entries, &count)) {
        return NULL;
    }
    
    if (image_id < 0 || image_id >= count) {
        return NULL;
    }
    
    GraphEntry *entry = &entries[image_id];
    
    void *data = malloc(entry->size);
    if (!data) {
        free(entries);
        return NULL;
    }
    
    uint32_t offset, section_size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &section_size)) {
        free(data);
        free(entries);
        return NULL;
    }
    
    size_t bytes_read = dat_read(DAT_TYPE_PRIMARY, offset + entry->offset, 
                                  data, entry->size);
    
    if (bytes_read != entry->size) {
        free(data);
        free(entries);
        return NULL;
    }
    
    if (width) *width = entry->width;
    if (height) *height = entry->height;
    if (size) *size = entry->size;
    
    free(entries);
    return data;
}

/* Convert RGB565 to RGBA8888 */
void *dat_graph_rgb565_to_rgba(void *rgb565_data, int width, int height)
{
    if (!rgb565_data) {
        return NULL;
    }
    
    uint32_t *rgba = malloc(width * height * 4);
    if (!rgba) {
        return NULL;
    }
    
    uint16_t *rgb565 = (uint16_t *)rgb565_data;
    
    for (int i = 0; i < width * height; i++) {
        uint16_t pixel = rgb565[i];
        uint8_t r = (pixel >> 11) & 0x1F;
        uint8_t g = (pixel >> 5) & 0x3F;
        uint8_t b = pixel & 0x1F;
        
        /* Scale to 8-bit */
        r = (r << 3) | (r >> 2);
        g = (g << 2) | (g >> 4);
        b = (b << 3) | (b >> 2);
        
        rgba[i] = (0xFF << 24) | (b << 16) | (g << 8) | r;
    }
    
    return rgba;
}

/* Debug: dump section info */
void dat_dump_sections(DatType type)
{
    if (type >= DAT_TYPE_COUNT) {
        return;
    }
    
    printf("DAT file: %s (%u bytes)\n", g_dat_files[type].path, g_dat_files[type].size);
    printf("Sections: %d\n", g_section_counts[type]);
    
    for (int i = 0; i < g_section_counts[type]; i++) {
        SectionCache *sec = &g_sections[type][i];
        printf("  [%s] offset=%u size=%u entries=%u\n",
               sec->tag, sec->offset, sec->size, sec->entry_count);
    }
}
