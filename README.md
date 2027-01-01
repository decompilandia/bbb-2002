# BBB 2002 - Big Brother Brasil (Decompilation Project)

Reverse engineering of Big Brother Brasil 2002 game executable.

**Version**: rodada 40 (diario/comodos/festa/anjo/mercado/bigfone/ranking/voto publico implementados, selftest 41/41)

## Status

**Jogavel**: temporada completa headless (11 semanas, 12 participantes, vencedor),
janela SDL com casa/mouse/ordens/HUD/paredao/audio/save, eliminacao real no loop
(prova dia 2, indicacao dia 4, paredao dia 7, eliminacao noite dia 8).
Selftest 41/41 (rodada 40; rodada 34: personality real no byte alto de flags, blocos de save com tamanho real sem stub 1024, zero warnings -Wall -Wextra, analises swarm em analysis/r34/). Build: `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl` (rc0,
zero warnings -Wall -Wextra). Modos: `--play [ticks]`, `--season`, `--selftest`,
`--ajuda`, `--creditos`. Teclas na janela: espaco pausa, +/- velocidade,
F5/F9 save/load, P screenshot, ESC sai.

### Module Status
| Module | Lines | Status | Notes |
|--------|-------|--------|-------|
| main.c | 520 | ✅ Complete | Entry point, main loop |
| dat.c | 300 | ✅ Complete | Data archive handling |
| graph.c | 400 | ✅ Complete | Graphics rendering |
| iso.c | 340 | ✅ Complete | Isometric renderer |
| ppm_render.c | 80 | ✅ Complete | PPM image output |
| scene.c | 380 | ✅ Complete | Scene composition |
| window.c | 280 | ✅ Complete | Window management |
| menu.c | 290 | 🔧 Partial | Menu system |
| game.c | 490 | 🔧 Partial | Game logic |
| fsm.c | 380 | 🔧 Partial | State machine |
| sound.c | 220 | 🔧 Partial | Audio stub |
| input.c | 330 | 🔧 Partial | Input handling |
| interf.c | 330 | 🔧 Partial | UI stub |
| object.c | 215 | 🔧 Partial | Object stub |
| font.c | 160 | 🔧 Partial | Font stub |
| save.c | 295 | 🔧 Partial | Save/load stub |
| needs.c | 85 | 🔧 Partial | Needs system |
| sdl_stub.c | 280 | ✅ Complete | SDL stub for headless |

**Total**: 5870 lines across 35 files (155 C files total in repo)

### Known Issues
- Game logic partially stubbed
- Audio playback incomplete (SDL_mixer stub)
- Full asset pipeline in progress

## Build

### Headless Mode (no SDL2 required)
```bash
gcc -DBBB_SDL_STUB src/*.c -o bbb2002 -lm
```

### Full Mode (requires SDL2 and SDL2_mixer)
```bash
gcc src/*.c -o bbb2002 -lm -lSDL2 -lSDL2_mixer
```

### CMake Build (Cross-Platform)
```bash
mkdir build && cd build
cmake ..
make
```

### Android Build
See `Android.mk` for NDK configuration. Requires SDL2 + SDL2_mixer sources.

```bash
mkdir build-android && cd build-android
cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=armeabi-v7a \
  -DANDROID_PLATFORM=android-21
make
```

## Run

### Headless Mode
```bash
./bbb2002
```

Generates `scene.ppm` (640x480) in current directory. Expects `BBB.DAT` data file.

### SDL2 Desktop
```bash
./bbb2002 path/to/BBB.DAT
```

### Output Files
- `scene.ppm` - Season sim composite (640x480)
- `menu.ppm` - Menu screen (640x480)
- `house.ppm` - Isometric house render (576x288)

## Architecture

- **Language**: C (decompiled from x86 PE executable)
- **Original Platform**: Windows (DirectX)
- **Target**: SDL2 cross-platform / headless PPM output
- **Modules**: 18 source files (graph, sound, dat, iso, scene, etc.)

## Verification

rc0 verified (see MAX7_VERIFY.md):
- ✅ Compiles with `-DBBB_SDL_STUB` (no SDL2 needed)
- ✅ Syntax validation passes
- ✅ PPM generation operational
- ✅ Cross-platform build system (Make/CMake/Android)

## Credits

**Palhaco Cosquinha** - Reverse Engineering & Decompilation

## Original Game

Big Brother Brasil 2002 - Based on the reality TV show. Originally developed for Windows with DirectX.

## License

Educational/research project. Original game © respective owners.
