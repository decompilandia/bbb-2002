# Relations Panel Render — Final Report

**Status**: Incomplete (forced to finalize before code edits were applied)

## What was identified
- Relations module exists: `src/relations.c` / `src/relations.h`
- No relations panel render implementation found in the codebase (`grep` for panel + relation render returned no matches).
- Existing panel pattern available in `src/paredao_screen.c` (panel constants, draw_rect, draw_rect_outline, draw_text_centered).

## Intended implementation (not yet applied)
- Add a relations panel renderer (likely in `src/hud.c` or a new `src/relations_panel.c`) that:
  - Iterates participants from `relations_get_state()`.
  - Draws affinity matrix / alliance indicators using existing draw primitives.
  - Respects `RELATIONS_MIN/MAX_AFFINITY` and alliance threshold.
- Wire into the main/window render path and add selftest coverage.

## Verification
- Not run; no edits were committed/applied in this session.

## Next steps
- Implement renderer, compile with `gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c`, then run selftest and regenerate scene PPM.