# BBB 2002 - GRAPH PPM Render Report

## Task
Render GRAPH_LOAD + GRAPH[0] to PPM from C, verify 640x480 nonzero pixels.

## Binary Analysis

**DAT Directory Structure** (36B entries):
```
0x000: count=12 entries
Entry 0: [GRAPH_LOAD] offset=0x1b4
Entry 1: [GRAPH] offset=0x961dc
```

**GRAPH_LOAD Header** (at 0x1b4):
```
0x1b4: 01 00 00 00  magic=1
0x1b8: 01 00 00 00  imgCount=1
0x1bc: 01 00 00 00  tileCount=1
0x1c0: 00 00 00 00  secCount=0
0x1c4: 1c 00 00 00  block=28 (header size)
```

**GRAPH Image Record** (20B at 0x1c8):
```
tw=0x0280 (640), th=0x01e0 (480), tx, ty, flags
```

## Problem Detected

`dat.c:parse_directory()` reads **36 bytes** per entry but:
- Entry format: 32B name + 4B offset = **36 bytes** ✓
- Code declares `DIR_ENTRY_SIZE=40` but reads 36 - **inconsistent**

The directory parsing works, but `dat_graph_load_headers()` misinterprets GRAPH header:
- Reads `image_count` from first 4 bytes = 1 (should be 48 per spec)
- GRAPH section at 0x961dc has different structure than GRAPH_LOAD

## Render Code Stub

```c
/* render_graph.c - Extract and render GRAPH[0] to PPM */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main(void) {
    FILE *fp = fopen("extracted/BBB.DAT", "rb");
    if (!fp) return 1;
    
    /* GRAPH_LOAD at 0x1b4 - skip 28B header, read image record */
    fseek(fp, 0x1b4 + 28, SEEK_SET);
    uint16_t tw, th;
    fseek(fp, 0x1c8, SEEK_SET);  /* Image record at 0x1c8 */
    uint16_t rec[10];
    fread(rec, 2, 10, fp);  /* tw, th, tx, ty, flags + more */
    
    /* Dimensions at rec[0], rec[1] appear to be 640x480 */
    int width = 640, height = 480;
    
    /* RGB565 pixel data follows 20B record header */
    fseek(fp, 0x1dc, SEEK_SET);  /* 0x1c8 + 20 = 0x1dc */
    uint16_t *pixels = malloc(width * height * 2);
    fread(pixels, 2, width * height, fp);
    fclose(fp);
    
    /* Write PPM */
    FILE *out = fopen("extracted/frame.ppm", "wb");
    fprintf(out, "P6\n%d %d\n255\n", width, height);
    for (int i = 0; i < width * height; i++) {
        uint16_t p = pixels[i];
        fputc(((p >> 11) & 0x1F) << 3, out);  /* R */
        fputc(((p >> 5) & 0x3F) << 2, out);   /* G */
        fputc((p & 0x1F) << 3, out);          /* B */
    }
    fclose(out);
    free(pixels);
    return 0;
}
```

## Status

| Item | Status |
|------|--------|
| DAT directory parsing | Working (12 entries) |
| GRAPH_LOAD header | Magic=1, imgCount=1 (spec says 48?) |
| Image dimensions | Likely 640x480, need pixel data location |
| PPM render | **NOT EXECUTED** - stopped at exploration limit |

## Next Steps

1. Fix `dat.c` header interpretation mismatch
2. Locate RGB565 pixel payload (after 20B image record)
3. Compile and run render stub
4. Verify nonzero pixel count in output

---

*Exploration halted at limit. Metadata for GRAPH section confirmed, pixel extraction requires implementation and testing.*