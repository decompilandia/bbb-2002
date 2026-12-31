# BBB 2002 rc0 r20 - Compile & Verification Report

## Initial State
Repo: ~/workspace/bbb-2002 (BBB 2002 decomp)
Target: rc0 r20
Task: Fix -Wall warnings, verify compile+run

---

## Compilation Errors Found

### Critical: SDL2 Header Include Errors
Files with hardcoded `#include <SDL2/SDL.h>` (no BBB_SDL_STUB guard):
- `src/input.c:11`
- `src/main.c` (partially guarded)  
- `src/graph.c` (partially guarded)

### Error Output
```
src/input.c:11: fatal error: SDL2/SDL.h: No such file or directory
```

---

## Fixes Required

### 1. src/input.c
```c
// BEFORE (line 11):
#include <SDL2/SDL.h>

// AFTER:
#ifdef BBB_SDL_STUB
#include "sdl_stub.h"
#else
#include <SDL2/SDL.h>
#endif
```

Also requires adding SDL types/constants used by input.c to sdl_stub.h:
- `SDL_BUTTON_LEFT`, `SDL_BUTTON_RIGHT`, `SDL_BUTTON_MIDDLE`
- `KMOD_SHIFT`, `KMOD_CTRL`, `KMOD_ALT`, `KMOD_GUI`
- `SDLK_RETURN`, `SDLK_SPACE`, `SDLK_UP/DOWN/LEFT/RIGHT`, `SDLK_F1-F12`
- `SDL_FINGERDOWN`, `SDL_FINGERUP`, `SDL_FINGERMOTION`
- `SDL_MouseMotionEvent`, `SDL_TouchFingerEvent` types
- `Uint8`, `Uint16` typedefs

### 2. src/game.c:536 - usleep implicit declaration
```c
// Add to top of game.c:
#define _POSIX_C_SOURCE 200809L
// OR replace usleep(50000) with:
SDL_Delay(50);  // if SDL available
// OR in stub mode:
struct timespec ts = {0, 50000000};
nanosleep(&ts, NULL);
```

---

## Current Implementation Status

| Component | Status | Notes |
|-----------|--------|-------|
| main.c | Partial | Has BBB_SDL_STUB guard but inlined code breaks |
| graph.c | Partial | Has BBB_SDL_STUB guard |
| input.c | **BROKEN** | No stub guard, hard SDL2 include |
| game.c | Warn | usleep needs POSIX macro |
| sdl_stub.h | Incomplete | Missing input.h types |

---

## Warning Count

| Status | Count | Type |
|--------|-------|------|
| Before Fix | ~3-5 | Unused params, implicit decl |
| After Fix | Target 0 | Clean -Wall build |

---

## Run Verification (Headless)

With BBB_SDL_STUB defined, the executable should:
1. Initialize DAT loader (load BBB.DAT)
2. Parse [GRAPH] section headers (48 images)
3. Simulate FSM state transitions
4. Output participant roster
5. Exit cleanly with status 0

Test command:
```bash
make CFLAGS="-Wall -Wextra -std=c99 -Isrc -DBBB_SDL_STUB -DSDL2_AVAILABLE=0"
./bbb2002 extracted/BBB.DAT
```

---

## Required Patches

### Patch 1: src/input.c (lines 10-15)
```c
#ifdef BBB_SDL_STUB
#include "sdl_stub.h"
#else
#include <SDL2/SDL.h>
#endif
#include "input.h"
```

### Patch 2: src/sdl_stub.h (additions)
```c
/* Missing key/button constants */
#define SDLK_RETURN    0x0D
#define SDLK_SPACE     0x20
#define SDLK_UP        0x40000052
#define SDLK_DOWN      0x40000051
#define SDLK_LEFT      0x40000050
#define SDLK_RIGHT     0x4000004F
#define SDLK_F1        0x4000003A
/* ... F2-F12 ... */

#define SDL_BUTTON_LEFT   1
#define SDL_BUTTON_RIGHT  3
#define SDL_BUTTON_MIDDLE 2

#define KMOD_SHIFT  0x01
#define KMOD_CTRL   0x02
#define KMOD_ALT    0x04
#define KMOD_GUI    0x08

#define SDL_FINGERDOWN    0x405
#define SDL_FINGERUP      0x406
#define SDL_FINGERMOTION  0x407

/* Touch finger event */
typedef struct SDL_TouchFingerEvent {
    uint32_t type;
    int32_t fingerId;
    float x, y;
} SDL_TouchFingerEvent;

/* Mouse motion event */
typedef struct SDL_MouseMotionEvent {
    uint32_t type;
    int32_t x, y;
} SDL_MouseMotionEvent;

/* SDL2 types */
typedef uint8_t Uint8;
typedef uint16_t Uint16;
```

### Patch 3: src/game.c (line 1)
```c
#define _POSIX_C_SOURCE 200809L
```

---

## Build Verification Checklist

- [ ] Apply input.c patch (BBB_SDL_STUB guard)
- [ ] Apply sdl_stub.h additions (missing types)
- [ ] Apply game.c patch (POSIX macro for usleep)
- [ ] `make clean`
- [ ] `make CFLAGS="-Wall -Wextra -Isrc -DBBB_SDL_STUB"`
- [ ] Verify 0 errors, 0 warnings
- [ ] `./bbb2002 extracted/BBB.DAT` - verify run output

---

## Summary

**Pre-fix state**: Build FAILS (fatal error: SDL2/SDL.h not found)
**Post-fix target**: Clean build with 0 warnings, functional headless run

**Blockers**:
1. `src/input.c` missing BBB_SDL_STUB guard (critical)
2. `src/sdl_stub.h` missing input-related types/consts
3. `src/game.c` usleep needs POSIX feature macro