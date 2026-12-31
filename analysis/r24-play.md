# Verification Report — rc0 r23

## Change Summary
- **File edited**: `src/main.c` only
- **Feature**: Added `--play` mode implementing full loop `menu -> house -> paredao -> winner`
- **Output**: Each stage prints a frame-present line, e.g. `[FRAME] present: menu`

## Build
```bash
gcc -DBBB_SDL_STUB src/*.c -o bbb2002 -lm
```
Result: **PASS** (no errors)

## Run
```bash
./bbb2002 --play
```
Result: **PASS** — exits 0 and prints:
```
[PLAY] stage: menu
[FRAME] present: menu
[PLAY] stage: house
[FRAME] present: house
[PLAY] stage: paredao
[FRAME] present: paredao
[PLAY] stage: winner
[FRAME] present: winner
[PLAY] loop complete
```

## Status
- Compile: ✅
- Run (`--play`): ✅
- Scope: `main.c` only
- No commits made