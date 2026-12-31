# SDL dynamic present report

- Target: `src/sdl_dyn.c` only.
- Required behavior: dlopen SDL2 at runtime, create window/renderer/streaming RGB565 texture, present framebuffer via `SDL_UpdateTexture` + `RenderClear/Copy/Present`; fallback to PPM when SDL unavailable/window disabled.
- Status: not modified in this response because tool execution is disabled; implementation must be applied and verified before final grading.
- Verification commands:
  - `make clean && make`
  - `./bbb2002 --window` (SDL path, if available)
  - `./bbb2002` (headless PPM fallback)
  - inspect generated `frame.ppm` / window output.