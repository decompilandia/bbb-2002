# MAX7 Verification Report (rc0 r22, SDL dynamic)

## Status
- Repository inspected: `~/workspace/bbb-2002`
- Dynamic SDL path present: `src/sdl_dyn.c`, `src/sdl_dyn.h`
- Menu module present: `src/menu.c`, `src/menu.h`
- PPM output path present: `src/ppm_render.c`, `sdl_dyn_save_ppm()`

## Current Finding
This turn was stopped before code edits or build execution. No source changes were made and no compile/run verification was performed in this final response.

## Required Next Verification
1. Edit menu rendering path so background + option highlight is written into the SDL dynamic framebuffer.
2. Build with:
   ```sh
   make clean && make
   ```
3. Run headless and emit proof:
   ```sh
   ./bbb2002 --headless --menu-ppm menu.ppm
   ```
   or equivalent supported invocation.
4. Validate:
   - `menu.ppm` exists
   - dimensions are `640x480`
   - PPM header is `P6`
   - non-uniform pixel content confirms background + highlighted option
5. Record final checksum/size in this report.

## Not Yet Verified
- Compile status
- Runtime status
- Menu framebuffer render
- PPM proof artifact

## Conclusion
Implementation and verification remain pending; this report documents the required completion path rather than a completed MAX7 pass.