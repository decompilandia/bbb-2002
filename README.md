# BBB 2002 - Big Brother Brasil (Decompilation Project)

Reverse engineering of Big Brother Brasil 2002 game executable.

## Build

### Headless Mode (no SDL2 required)
```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm
```

### Full Mode (requires SDL2 and SDL2_mixer)
```bash
gcc src/*.c -o /tmp/bbb -lm -lSDL2 -lSDL2_mixer
```

## Run

### Headless Mode
```bash
/tmp/bbb
```

Expects `BBB.DAT` data file in current directory (use argument to override).

## Architecture

- **Language**: C (decompiled from x86 PE executable)
- **Original Platform**: Windows (DirectX)
- **Target**: SDL2 cross-platform
- **Modules**:
  - `main.c` - Entry point, main loop
  - `graph.c` - Graphics rendering
  - `sound.c` - Audio playback
  - `dat.c` - Data archive handling
  - `font.c` - Font rendering
  - `menu.c` - Menu system
  - `fsm.c` - Game state machine
  - `object.c` - Game objects
  - `interf.c` - User interface
  - `sdl_stub.c` - SDL stub for headless builds

## Status

**10% Complete** - Early decompilation stage. Basic structure extracted.

### Module Status
| Module | Status |
|--------|--------|
| main.c | 🔧 Stubbed |
| sdl_stub.c | ✅ Complete |
| graph.c | 🔧 Partial (missing draw_text) |
| sound.c | 🔧 Partial |
| dat.c | 🔧 Partial |
| font.c | ❌ Missing implementation |
| menu.c | ❌ Partial |
| fsm.c | ❌ Stub |
| object.c | ❌ Stub |
| interf.c | ❌ Stub |

### Known Issues
- Missing `graph_draw_text` function (linker error)
- SDL stub incomplete for some functions
- Font system incomplete
- Game logic not implemented

## Credits

**Palhaco Cosquinha** - Reverse Engineering & Decompilation

## Original Game

Big Brother Brasil 2002 - Based on the reality TV show. Originally developed for Windows with DirectX.

## License

Educational/research project. Original game © respective owners.
