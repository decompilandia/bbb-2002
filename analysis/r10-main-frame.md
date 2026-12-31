# BBB 2002 Reverse Engineering Report

## Task: Wire frame.ppm render into main

### Actions Taken
1. Created `src/ppm_render.h` - header with `ppm_render_frame()` function
2. Created `src/ppm_render.c` - PPM file writer implementation
3. Placeholder `src/frame.ppm` created

### Status: INCOMPLETE

**Compilation blocked** - `src/main.c` has errors at lines 295-300:
- `GraphEntry` structure uses `offset`, `size`, `width`, `height`, `format`, `flags` (from `dat.h`)
- Main incorrectly accesses `entry->tw`, `entry->th`, `entry->tx`, `entry->ty` (non-existent)

### Integration Required (not applied)
In `src/main.c` stub section, add:
```c
#include "ppm_render.h"
// After FSM/sprite tests:
printf("[STUB] Step N: Rendering frame.ppm...\n");
if (ppm_render_frame("frame.ppm", 320, 240)) {
    printf("[STUB] Wrote frame.ppm (%u bytes)\n", ppm_get_last_size());
}
```

### Files Created
- `src/ppm_render.h` (620 bytes)
- `src/ppm_render.c` (2351 bytes)
- `src/frame.ppm` (placeholder)

### Verification Pending
```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm && timeout 10 /tmp/bbb extracted/BBB.DAT
```

Expected output should include:
```
[STUB] Step N: Rendering frame.ppm...
[STUB] Wrote frame.ppm (NNNN bytes)
```