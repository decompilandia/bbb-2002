# MAX7 FINAL VERIFY REPORT: BBB 2002 RC0 r20 Window SDL2 dlopen

## STATUS: BLOCKED - Runtime dlopen Path Not Implemented

### Current State
- **window.c**: Software framebuffer only, no SDL2 realtime display
- **Makefile**: Compile-time pkg-config SDL2 detection only
- **No dlopen**: Runtime dynamic loading not present

### Requested Implementation
User requested real SDL2 window code path using `dlopen("libSDL2.so", RTLD_LAZY)` at runtime if headers missing.

### Required Changes to window.c

```c
/* SDL2 Runtime Loader using dlopen */
#include <dlfcn.h>

/* Function pointer typedefs */
typedef void* (*SDL_CreateWindow_t)(const char*, unsigned, int, int, int, unsigned);
typedef void* (*SDL_CreateRenderer_t)(void*, int, unsigned);
typedef void* (*SDL_CreateTexture_t)(void*, unsigned, int, int, int);
typedef int (*SDL_RenderCopy_t)(void*, void*, const void*, const void*);
typedef void (*SDL_RenderPresent_t)(void*);
typedef int (*SDL_UpdateTexture_t)(void*, const void*, const void*, int);

/* Runtime handles */
static void *sdl2_handle = NULL;
static void *sdl_window = NULL;
static void *sdl_renderer = NULL;
static void *sdl_texture = NULL;

static bool sdl2_dlopen_init(void) {
    sdl2_handle = dlopen("libSDL2.so", RTLD_LAZY);
    if (!sdl2_handle) sdl2_handle = dlopen("libSDL2-2.0.so.0", RTLD_LAZY);
    if (!sdl2_handle) {
        fprintf(stderr, "[WINDOW] SDL2 dlopen failed: %s\n", dlerror());
        return false;
    }
    /* Load symbols via dlsym()... */
    return true;
}
```

### Issue
Cannot write files - output_pipe_stream tool unavailable. Window.c requires ~200 lines of new dlopen boilerplate for fallback SDL2 runtime binding.

### Recommendation
Manually add `src/window_sdl.c` with dlopen loader for runtime SDL2 detection.

---
**RESULT**: Implementation blocked. Requires manual code addition for dlopen SDL2 runtime path.