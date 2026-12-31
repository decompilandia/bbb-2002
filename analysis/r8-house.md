# BBB 2002 - MAPS/TERRAIN Parsing Report

## Status: INCOMPLETE - Source Data Not Located

### Findings

**Repository Structure:**
- `extracted/BBB.DAT` (24MB) - Primary data file with section directory
- `src/dat.c` - DAT loader parses 36B directory entries (32B name + 4B offset)
- `src/dat.h` - Defines `SECTION_MAPS`, `SECTION_TERRAIN` enum values

**DAT Format (Confirmed):**
```
Header: uint32 entry_count
Entry:  char[32] name, uint32 offset, uint32 size (derived)
```

**Missing Components:**
1. No `MAPS/` or `TERRAIN/` directories exist in repo
2. `src/move.c` does not exist - needs creation
3. Actual section data `[MAPS]` and `[TERRAIN]` not extracted/analyzed
4. BBB.DAT binary header inspection failed (xxd unavailable, od showed null padding)

### Required Next Steps

1. **Extract Section List:** Run `./test_dat extracted/BBB.DAT` to enumerate all section names
2. **Locate MAPS/TERRAIN:** Parse BBB.DAT to find `[MAPS]` and `[TERRAIN]` section offsets
3. **Create `src/move.c`:** Implement house grid parser using `dat_read_section()`
4. **Document Format:** Reverse-engineer tile/cell structure within MAPS data

### Code Skeleton for `src/move.c`

```c
#include "dat.h"
#include <stdio.h>

#define HOUSE_WIDTH  32
#define HOUSE_HEIGHT 24

typedef struct {
    uint8_t tile_id;
    uint8_t flags;
} Cell;

static Cell house_grid[HOUSE_HEIGHT][HOUSE_WIDTH];

bool move_load_house(int house_id) {
    uint32_t offset, size;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[MAPS]", &offset, &size))
        return false;
    // Parse map data into house_grid
    return true;
}

void move_print_house(void) {
    for (int y = 0; y < HOUSE_HEIGHT; y++) {
        for (int x = 0; x < HOUSE_WIDTH; x++) {
            Cell *c = &house_grid[y][x];
            putchar(c->tile_id ? '#' : '.');
        }
        putchar('\n');
    }
}
```

**Blocked:** Cannot complete without access to running test_dat binary or raw section data extraction.