# BBB 2002 Reverse Engineering Report

## Status: PARTIAL - Sound.c wired, compilation blocked by missing dependencies

## Findings

### Sound System Architecture
- `src/sound.c`: SDL2_mixer implementation replacing DirectSound
- `extracted/BBBSOUND.DAT`: 23,654,868 bytes (sound archive)
- `extracted/audio/`: 6 WAV files extracted (sound_00.wav through sound_05.wav, sound_05.wav is 23MB - likely full audio dump)

### BBBSOUND.DAT Format (Initial Analysis)
- Offset 0x128: Entry table start
- Pattern at 0x140+: `C0 D4 01 00` (offset), `00 00 00 00` (padding)
- Entry structure (28 bytes each):
  - `08 00 00 00` - size/length
  - `0A 00 00 00` - type marker
  - `0C 00 00 00` - ID/format
  - `33 00 00 00` - offset
 
### Wiring Status
- `sound.c` includes proper `#ifdef BBB_SDL_STUB` guard
- Already linked to `dat.h` for BBBSOUND.DAT parsing
- `sound_load_effect()` uses `Mix_LoadWAV_RW()` for memory loading

### Compilation Blockers
```
src/main.c:21:10: fatal error: graph.h: No such file
src/sound.c:21:10: fatal error: dat.h: No such file
```
Files exist but GCC not invoked with `-Isrc/`.

### SDL_STUB Mode Analysis
- `src/sdl_stub.h` provides stub definitions
- `src/sdl_stub.c` has empty implementations
- Sound.c correctly gates SDL2 headers behind `BBB_SDL_STUB`

## Recommended Next Steps
1. Compile with: `gcc -DBBB_SDL_STUB -Isrc/ src/*.c -o /tmp/bbb -lm`
2. Implement BBBSOUND.DAT parser in `dat.c` using entry table at 0x128
3. Stub out `graph_init()`, `fsm_init()` for headless test
4. Add `sound_load_from_dat()` function to bridge BBBSOUND.DAT to sound effects

## Sound.c → BBBSOUND.DAT Integration Point
```c
// In dat.c, add:
bool dat_load_sound_entries(void *buffer, uint32_t *offsets, int *count);

// In sound.c, add:
int sound_load_all_from_dat(const char *dat_path);
```