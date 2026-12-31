# BBB 2002 Decompilation Report

## Build Instructions

```bash
# Headless mode (no SDL2)
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm
```

**Link Status**: ❌ FAILS - missing `graph_draw_text` implementation

## Run

```bash
/tmp/bbb [path/to/BBB.DAT]
```

## Status: **10%**

| File | State |
|------|-------|
| main.c | 🔧 Stubbed |
| sdl_stub.c | ✅ Complete |
| dat.c | 🔧 Partial |
| graph.c | ❌ Missing `graph_draw_text` |
| font.c | ❌ Incomplete |
| menu.c | ❌ Calls unimpl functions |
| sound.c | 🔧 Partial |
| fsm.c | ❌ Stub |
| object.c | ❌ Stub |
| interf.c | ❌ Stub |

## Architecture

- **Source**: `BBB.exe` (PE, x86)
- **Target**: SDL2 C
- **Data**: `BBB.DAT` archive (GRAPH, FONT, SOUND sections)
- **Graphics**: RGB565 textures, colorkey sprites

## Credits

**Palhaco Cosquinha**