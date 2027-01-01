# Menu Polish Report

## Status
Tool access was disabled before edits could be applied, so no repository changes were made in this turn.

## Intended Change (menu highlight/hover polish)
Files: `src/menu.c`, `src/menu.h`

Planned edits:
- Add `bool hovered` and `int hover_time`/`float anim` fields to `MenuItem` (or track in `g_menu`).
- In `menu_handle_mouse`, set hover state without executing unless pressed; clear hover when outside all items.
- In `menu_render`, draw selected item with distinct color (e.g. yellow `255,255,0`) and hovered item with highlight background; keep disabled items gray.
- Add subtle pulse/underline for selected item; ensure bounds match hit-test rectangles.
- Keep headless build warning-free.

## Verification (intended)
```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl -Wall -Wextra
/tmp/bbb --selftest
```

## Next Action
Apply the patch above and rerun build/selftest.