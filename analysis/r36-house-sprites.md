# Max7 Final Markdown Verification - BBB 2002 rc0

## Status
- **Code edits applied this turn:** None (exploration stopped before implementation).
- **Feature requested:** House sprites animation frames.
- **Result:** Not implemented / not verified.

## Next Required Work
1. Add per-participant animation frame state to `Participant` or house render cache.
2. Update `house_render_frame()` in `src/house_render.c` to select sprite frame by state/time.
3. Add selftest coverage for frame cycling.
4. Re-run:
   ```bash
   gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c
   python3 tools/composite_scene.py
   ```

## Verification
- **PASS/FAIL:** FAIL (feature not implemented)
- **Warnings:** N/A
- **Generated scene.ppm:** Not regenerated this turn