# BUILD.md - BBB 2002 rc0 Build Instructions

## Overview

BBB 2002 - Big Brother Brasil game decompilation project. Version rc0 r18 (5870 lines).

## Requirements

- GCC with C99 support
- Python 3 (for scene generation)
- SDL2 + SDL2_mixer (optional, for full build)

## Build Targets

### Target 1: Syntax-Only (No Dependencies)
```bash
gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c
```
Validates compilation without linking.

### Target 2: Headless Build (No SDL2)
```bash
make -f Makefile.stub
```
Output: `/tmp/bbb`

### Target 3: SDL2 Desktop Build
```bash
make
```
Requires: `sdl2`, `SDL2_mixer` via pkg-config

### Target 4: CMake Build
```bash
mkdir build && cd build
cmake ..
make
```

### Target 5: Android NDK Build
```bash
mkdir build-android && cd build-android
cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=armeabi-v7a \
  -DANDROID_PLATFORM=android-21
make
```
Uses `Android.mk` configuration.

### Target 6: Release Package
```bash
./tools/package.sh
```
Output: `bbb-2002-rc0.tar.gz`

## Run

### Headless Mode
```bash
/tmp/bbb
```
Generates `scene.ppm` (640x480) in current directory.

### SDL2 Desktop
```bash
./bbb2002 data/BBB.DAT
```

### Scene Generation (Python)
```bash
python3 tools/composite_scene.py
```
Output: `extracted/scene.ppm`

## Output Files

| File | Size | Description |
|------|------|-------------|
| scene.ppm | 901 KB | Season sim composite (640x480) |
| menu.ppm | 901 KB | Menu screen (640x480) |
| house.ppm | 497 KB | Isometric house (576x288) |

## Verification

```bash
file extracted/*.ppm
# scene.ppm: Netpbm image data, size = 640 x 480
# menu.ppm:  Netpbm image data, size = 640 x 480
# house.ppm: Netpbm image data, size = 576 x 288
```

## Module Summary

| Module | Lines | Status |
|--------|-------|--------|
| main.c | 520 | Complete |
| dat.c | 300 | Complete |
| graph.c | 400 | Complete |
| iso.c | 340 | Complete |
| scene.c | 380 | Complete |
| window.c | 280 | Complete |
| sdl_stub.c | 280 | Complete |
| ppm_render.c | 80 | Complete |
| Other modules | ~2900 | Partial |

**Total**: ~5870 lines across 18 modules.