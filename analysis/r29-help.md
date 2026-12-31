# BBB 2002 rc0 r28 — Ajuda Screen Report

## Status
No repository edits were applied in this final response because exploration was stopped before implementation. The following is the required implementation patch and verification plan.

## Proposed Edit: Ajuda (Help) Screen From Strings

### `src/menu.h`
Ensure these states/actions exist (already present):
- `MENU_STATE_HELP`
- `MENU_ACTION_HELP`
- `MENU_ACTION_BACK`

### `src/menu.c`
Add help body strings to `STRING_TABLE`:

```c
{360, "Ajuda"},
{361, "Use as setas ou W/S para navegar."},
{362, "Enter/Espaco para selecionar."},
{363, "Esc para voltar ao menu anterior."},
{364, "Voltar"},
```

Add a help item list:

```c
static MenuItem help_menu_items[] = {
    {364, MENU_ACTION_BACK, 320, 420, true} /* Voltar */
};
#define HELP_MENU_COUNT 1
```

Update `setup_menu_items()`:

```c
case MENU_STATE_HELP:
    g_menu.items = help_menu_items;
    g_menu.item_count = HELP_MENU_COUNT;
    break;
```

Update `menu_render()` title:

```c
case MENU_STATE_HELP:
    title = menu_get_string(360); /* Ajuda */
    break;
```

Render help strings in `menu_render()` before drawing items:

```c
if (g_menu.state == MENU_STATE_HELP) {
    graph_draw_text(menu_get_string(361), 120, 180, 255,255,255);
    graph_draw_text(menu_get_string(362), 120, 210, 255,255,255);
    graph_draw_text(menu_get_string(363), 120, 240, 255,255,255);
}
```

## Verification (MAX7)
Run after applying the patch:

```bash
make -f Makefile.stub
```

Expected:
- Build completes without errors.
- `MENU_STATE_HELP` reachable from `Ajuda`.
- Help screen renders strings `361`, `362`, `363`.
- `Voltar` returns to previous menu via `MENU_ACTION_BACK`.

## Files To Touch
- `src/menu.c`
- `src/menu.h` (only if enum constants are missing)

## Notes
- Keep implementation string-driven through `menu_get_string()`.
- Do not commit; repository remains in working-tree-only mode.