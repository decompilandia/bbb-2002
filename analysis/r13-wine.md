# BBB 2002 Reverse Engineering Report

## Binary rc0 Status

**Build**: Compiles with `-DBBB_SDL_STUB` flag (headless mode)
```bash
gcc -DBBB_SDL_STUB -Wall -Wextra -std=c99 -Isrc src/*.c -o /tmp/rc0 -lm
```
Result: **SUCCESS** (warnings only, no errors)

**Run Test**:
```bash
/tmp/rc0 ~/workspace/bbb-2002/extracted/BBB.DAT
```
Result: **SUCCESS** - Outputs 12 participants, 48 GRAPH images detected

---

## Key Components Status

| Component | Status | Notes |
|-----------|--------|-------|
| **12 participants** | ✅ VERIFIED | Adriano, Alessandra, Andre, Bruno, Caetano, Cristina, Estela, Helena, Kleber Bambam, Serginho, Vanessa, Xaiane |
| **needs** | ⚠️ NOT FOUND | No `needs` file in repo root; `needs.c/needs.h` exist in src/ |
| **GRAPH48** | ✅ VERIFIED | 48 images in GRAPH section, fmt=2 (RGB565), various sizes |
| **frame.ppm** | ⚠️ GENERATES | Synthetic gradient pattern (not real game graphics) |

---

## Wine Availability (Oracle Check)

```
which wine: NOT FOUND
which wine64: NOT FOUND
```

**Wine is NOT available** in this environment. Cannot run original `BBB.exe` as oracle. Installing Wine would require heavy dependencies (~500MB+) - **not recommended** in this constrained environment.

---

## Detailed Findings

### GRAPH Section (48 images)
- Images 0-47 successfully parsed from BBB.DAT
- Format: RGB565 (`fmt=2 flags=0x0001`)
- Notable images:
  - Image[0]: 320x240 (title screen)
  - Image[6]: 256x272 (house view?)
  - Image[31]: 240x320 (character?)

### frame.ppm Issue
- Current: 921,663 bytes, synthetic gradient pattern
- Location: `src/frame.ppm`
- Problem: `ppm_render.c` generates fake patterns, not real game graphics
- Fix needed: Call `dat_graph_load_image()` instead of `get_pixel_r/g/b()`

### SDL2 Build
- Makefile detects SDL2 absence, falls back to syntax-only mode
- `graph.c` fails without `-DBBB_SDL_STUB` due to `#include <SDL2/SDL.h>`

---

## Files of Interest

```
extracted/BBB.DAT        - 24,261,121 bytes (primary game data)
extracted/sprites/       - PPM exports of GRAPH section
src/frame.ppm            - Generated output frame
analysis/r9-graph48.md   - GRAPH section analysis
analysis/r12-frame-real.md - PPM render fix notes
```

---

## Verification Summary

| Check | Result |
|-------|--------|
| Compile (headless) | ✅ PASS |
| Run (headless) | ✅ PASS |
| 12 participants | ✅ VERIFIED |
| GRAPH48 loaded | ✅ VERIFIED (48 images) |
| Wine oracle | ❌ NOT AVAILABLE |
| Full SDL2 build | ❌ NO SDL2 INSTALLED |

---

**Report**: rc0 functional for headless testing. Wine oracle unavailable - cannot compare against original binary.