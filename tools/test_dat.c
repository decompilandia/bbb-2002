/*
 * Test tool for BBB.DAT section parsing
 * Lists sections and GRAPH image entries
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* Minimal definitions from dat.h */
typedef enum {
    DAT_TYPE_PRIMARY = 0,
    DAT_TYPE_SOUND,
    DAT_TYPE_MUSIC,
    DAT_TYPE_COUNT
} DatType;

typedef struct __attribute__((packed)) {
    uint32_t offset;
    uint32_t size;
    uint16_t width;
    uint16_t height;
    uint16_t format;
    uint16_t flags;
} GraphEntry;

/* Section header structure from dat.c */
typedef struct __attribute__((packed)) {
    char tag[32];
    uint32_t payload_size;
    uint32_t entry_count;
    uint32_t data_offset;
    uint32_t reserved[5];
} SectionHeader;

#define MAX_SECTIONS 64

typedef struct {
    char tag[32];
    uint32_t offset;
    uint32_t size;
    uint32_t entry_count;
} SectionCache;

static SectionCache g_sections[MAX_SECTIONS];
static int g_section_count = 0;

/* Parse section directory */
static int parse_sections(FILE *fp)
{
    fseek(fp, 0, SEEK_SET);
    g_section_count = 0;
    
    while (!feof(fp) && g_section_count < MAX_SECTIONS) {
        SectionHeader header;
        long pos = ftell(fp);
        
        if (fread(&header, 1, sizeof(SectionHeader), fp) != sizeof(SectionHeader)) {
            break;
        }
        
        if (header.tag[0] == '[' && header.payload_size > 0) {
            SectionCache *sec = &g_sections[g_section_count];
            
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
            
            g_section_count++;
            
            fseek(fp, pos + sizeof(SectionHeader) + header.payload_size, SEEK_SET);
        } else {
            fseek(fp, pos + 1, SEEK_SET);
        }
    }
    
    return g_section_count;
}

/* Find section by tag */
static bool find_section(const char *tag, uint32_t *offset, uint32_t *size)
{
    for (int i = 0; i < g_section_count; i++) {
        if (strcmp(g_sections[i].tag, tag) == 0) {
            if (offset) *offset = g_sections[i].offset;
            if (size) *size = g_sections[i].size;
            return true;
        }
    }
    return false;
}

int main(int argc, char *argv[])
{
    const char *path = "extracted/BBB.DAT";
    if (argc > 1) {
        path = argv[1];
    }
    
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open %s\n", path);
        return 1;
    }
    
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    printf("=== BBB.DAT Analysis ===\n");
    printf("File: %s\n", path);
    printf("Size: %ld bytes\n\n", file_size);
    
    int count = parse_sections(fp);
    printf("Found %d sections:\n\n", count);
    
    for (int i = 0; i < count; i++) {
        printf("  [%2d] %-24s offset=%08X size=%8u entries=%u\n",
               i, g_sections[i].tag,
               g_sections[i].offset,
               g_sections[i].size,
               g_sections[i].entry_count);
    }
    
    /* List GRAPH images */
    printf("\n=== GRAPH Images ===\n");
    
    uint32_t graph_offset, graph_size;
    if (find_section("[GRAPH]", &graph_offset, &graph_size)) {
        printf("GRAPH section: offset=%08X size=%u\n\n", graph_offset, graph_size);
        
        /* First 4 bytes: count */
        uint32_t image_count = 0;
        fseek(fp, graph_offset, SEEK_SET);
        fread(&image_count, 4, 1, fp);
        
        printf("Image count: %u\n", image_count);
        
        if (image_count > 0 && image_count < 10000) {
            printf("\nImage headers:\n");
            
            for (uint32_t i = 0; i < image_count && i < 50; i++) {
                GraphEntry entry;
                fread(&entry, sizeof(GraphEntry), 1, fp);
                
                printf("  [%3u] offset=%08X size=%6u %4ux%-4u fmt=%d flags=%04X\n",
                       i, entry.offset, entry.size,
                       entry.width, entry.height,
                       entry.format, entry.flags);
            }
            
            if (image_count > 50) {
                printf("  ... (%u more images)\n", image_count - 50);
            }
        }
    } else {
        printf("GRAPH section not found\n");
    }
    
    fclose(fp);
    return 0;
}
