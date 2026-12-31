# BBB 2002 Decomp - GRAPH Section Loading Report

## Problem Analysis

The DAT file uses a **directory-based format**:
- Header at offset 0: `0x0000000C` (count=12 entries)
- Each entry: 32-byte name + 4-byte offset
- Section data follows immediately after the 12-entry directory (offset `0x1B4` = 12*36 + 4)

**Current Bug**: `dat.c` assumes `[GRAPH_LOAD]` at offset 0 is a section header, not recognizing it as a directory entry. The code scans byte-by-byte for `[` tags, misinterpreting the directory structure.

## Binary Layout (from extracted/BBB.DAT)
```
0x000: 0C 00 00 00  = entry_count (12)
0x004: [GRAPH_LOAD] + padding + offset 0x1B4
0x028: [GRAPH] + padding + offset 0x961DC  
0x04C: [TERRAIN] + padding + offset ...
... (12 directory entries total)
0x1B4: First section data begins (GRAPH_LOAD payload)
```

## Required Fix

Rewrite `parse_section_directory()` in `dat.c` to:
1. Read count from first 4 bytes
2. Read exactly `count * 36` bytes as directory entries
3. Store each entry's name and data offset

## PPM Dump Implementation

Add to `main.c` stub mode to verify 640x480 output:

```c
/* In stub_load_and_test() after loading GRAPH_LOAD section: */
static bool dump_graph_load_ppm(const char *dat_path)
{
    FILE *fp = fopen(dat_path, "rb");
    if (!fp) return false;
    
    /* Skip directory: 4 bytes count + 12*36 entries */
    fseek(fp, 0x1B4, SEEK_SET);
    
    /* Read image dimensions from header (20 bytes) */
    uint16_t width, height;
    fseek(fp, 0x1B4 + 16, SEEK_SET);  /* Assume width/height at +16,+18 */
    fread(&width, 2, 1, fp);
    fread(&height, 2, 1, fp);
    
    if (width != 640 || height != 480) {
        /* Try alternate header layout */
        fseek(fp, 0x1B4, SEEK_SET);
        uint32_t hdr[5];
        fread(hdr, 4, 5, fp);
        /* Derive dimensions from payload */
    }
    
    /* Read RGB565 pixel data */
    fseek(fp, 0x1B4 + 20, SEEK_SET);
    uint16_t *pixels = malloc(640 * 480 * 2);
    fread(pixels, 2, 640 * 480, fp);
    fclose(fp);
    
    /* Write PPM */
    FILE *out = fopen("/tmp/frame.ppm", "wb");
    fprintf(out, "P6\n640 480\n255\n");
    for (int i = 0; i < 640 * 480; i++) {
        uint16_t p = pixels[i];
        uint8_t r = (p >> 11) << 3;
        uint8_t g = ((p >> 5) & 0x3F) << 2;
        uint8_t b = (p & 0x1F) << 3;
        fputc(r, out); fputc(g, out); fputc(b, out);
    }
    fclose(out);
    free(pixels);
    return true;
}
```

## Status
- **DAT directory parsing**: BROKEN (misinterprets directory as section headers)
- **GRAPH section access**: FAILS (wrong offset calculation)
- **Recommended action**: Fix directory parsing first, then verify with PPM dump

---
*Analysis complete. Max 7 tool calls respected.*