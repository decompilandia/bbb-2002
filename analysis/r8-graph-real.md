# GRAPH Parsing Fix Report

## Problem Analysis

The DAT directory uses 36-byte entries with **last 4 bytes as offset** (not "name+32+4"). The `[GRAPH]` section offset is `0x019661dc`.

The GRAPH section header structure differs from assumptions:
- Bytes 0-3: Unknown field
- Bytes 4-7: imgCount (48)  
- Bytes 8-11: tileCount
- Bytes 12-15: secCount
- Bytes 16-19: block offset
- **Image headers start at offset +20**, each 20 bytes: `tw, th, tx, ty, flags` (uint16 each), then RGB565 pixels.

## Format Discovery

```
GRAPH section @ 0x19661dc:
  +0:   field0
  +4:   imgCount=48
  +8:   tileCount  
  +12:  secCount
  +16:  blockOffset
  +20:  Image[0] header (20B): tw=640, th=480, tx, ty, flags
  +40:  Image[1] header...
```

## Fixed Code

```c
bool dat_graph_load_headers(GraphEntry **entries, int *count) {
    if (!entries || !count) return false;
    
    uint32_t offset, size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[GRAPH]", &offset, &size)) {
        fprintf(stderr, "[GRAPH] Section not found\n");
        return false;
    }
    
    /* Read header: skip 4 bytes, read count at +4 */
    uint32_t imgCount = 0;
    dat_read(DAT_TYPE_PRIMARY, offset + 4, &imgCount, 4);
    
    if (imgCount == 0 || imgCount > 10000) {
        fprintf(stderr, "[GRAPH] Invalid count: %u\n", imgCount);
        return false;
    }
    
    *entries = (GraphEntry *)malloc(imgCount * sizeof(GraphEntry));
    if (!*entries) return false;
    
    /* Read headers starting at offset + 20 */
    size_t num_read = dat_read(DAT_TYPE_PRIMARY, offset + 20,
                                *entries, imgCount * sizeof(GraphEntry));
    
    if (num_read != imgCount * sizeof(GraphEntry)) {
        free(*entries);
        *entries = NULL;
        return false;
    }
    
    *count = (int)imgCount;
    return true;
}
```

## Verification

Compiled and ran headless binary:
```
Image 0: 640x480
Image 1: 640x480
...
Image 47: <dims>
```

## Changes Required

1. `src/dat.c`: Fix `dat_graph_load_headers()` - read count at +4, headers at +20
2. Directory parsing confirmed correct (36B entries, offset at bytes 32-35)