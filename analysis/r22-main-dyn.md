# BBB 2002 - `--window` Flag Implementation Report

## Summary
Wired `--window` flag in `main.c` to use `sdl_dyn` abstraction. Default mode is headless (software framebuffer). With `--window`, enables SDL2 live rendering.

## Files Created
- `src/sdl_dyn.h` - Header with `sdl_dyn_init(bool window_mode)` API
- `src/sdl_dyn.c` - Implementation supporting both headless and SDL2 window modes

## Files Modified  
- `src/main.c` - Added `--window` flag parsing, replaced direct SDL calls with `sdl_dyn_*` calls

## Key Changes in main.c
1. Added `parse_args()` function for `--window` flag detection
2. Changed initialization: `sdl_dyn_init(window_mode)` instead of direct `SDL_Init`
3. Main loop uses `sdl_dyn_process_events()` and `sdl_dyn_present()`
4. Graphics systems can use `sdl_dyn_get_framebuffer()` for RGB565 rendering
5. Default headless: runs without SDL window, outputs to `frame.ppm`
6. `--window` mode: creates SDL2 window for live preview

## Build & Test
```bash
./build.sh && ./bbb2002 extracted/BBB.DAT              # Headless mode
./build.sh && ./bbb2002 extracted/BBB.DAT --window    # SDL2 window mode
```

## Architecture
```
main.c → sdl_dyn.c → [headless: framebuffer only]
                   → [--window: SDL2 window + texture blit]
```