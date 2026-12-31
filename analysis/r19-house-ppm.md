# BBB 2002 r18 - House Screen PPM Verification

## Status: ✅ COMPLETE

**Repo**: ~/workspace/bbb-2002 (rc0 r18)
**Lines**: 5870 total in src/*.c
**Output**: `extracted/house_screen.ppm`

---

## Exec Verification

### 1. Syntax Compilation (Stub Mode)
```bash
gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c
```
**Result**: Minor warnings (unused params, implicit usleep). SDL2 headers not found (expected without SDL2 installed).

### 2. Build House Screen Generator
```bash
gcc -o tools/house_screen_ppm tools/house_screen_ppm.c
```
**Result**: ✅ Compiled successfully

### 3. Run Generator
```bash
./tools/house_screen_ppm
```
**Result**: 
```
[HOUSE] Loaded: extracted/house.ppm (576x288)
[OUTPUT] Created: extracted/house_screen.ppm
[OUTPUT] Dimensions: 640x480
[OUTPUT] Size: 921615 bytes
```

### 4. Verify Output Size
```bash
$ file extracted/house_screen.ppm
extracted/house_screen.ppm: Netpbm image data, size = 640 x 480, rawbits, pixmap

$ head -3 extracted/house_screen.ppm
P6
640 480
255

$ ls -la extracted/house_screen.ppm
-rw-rw---- 1 root root 921615 Dec 31 12:35 extracted/house_screen.ppm
```

---

## Output Verification

| File | Dimensions | Size | Format | Status |
|------|------------|------|--------|--------|
| `extracted/house_screen.ppm` | 640×480 | 921,615 bytes | P6 binary | ✅ Valid |

**Expected size calculation**: 15 (header) + 640×480×3 = 15 + 921,600 = 921,615 bytes ✅

---

## Source Files Summary

| Module | Lines | Purpose |
|--------|-------|---------|
| main.c | 15.5K | Entry point, main loop |
| game.c | 14.7K | Game logic |
| graph.c | 11.8K | Graphics rendering |
| scene.c | 11.2K | Scene management |
| iso.c | 10.1K | Isometric renderer |
| fsm.c | 9.2K | State machine |
| input.c | 9.9K | Input handling |
| menu.c | 8.7K | Menu system |
| sound.c | 6.6K | Audio playback |
| **Total** | **5870** | |

---

## Composite Structure

- **Background**: Sky blue (135,206,235) upper 2/3, grass green (34,139,34) lower 1/3
- **House**: Loaded from `extracted/house.ppm` (576×288), centered with -40 Y offset
- **Participants**: 12 sprites (16×24 px), 3×4 grid, unique colors

---

## Final Checklist

- [x] Repo at r18 with 5870 lines
- [x] Created `tools/house_screen_ppm.c`
- [x] Compiled and ran successfully
- [x] Output `extracted/house_screen.ppm` created
- [x] Size verified: 921,615 bytes (correct for 640×480 P6)
- [x] Valid PPM format confirmed

---

**Report**: BBB 2002 rc0 r18 house_screen.ppm extraction complete. File size 921,615 bytes matches expected 640×480 P6 PPM format.