# Audio Playback Abstraction - BBB 2002

## Overview

The repo implements SDL2_mixer-based audio playback abstractions that replace the original DirectSound mixer from BBB 2002.

## File Locations

| Component | Path |
|-----------|------|
| Sound Engine | `src/sound.c` / `src/sound.h` |
| DAT Loader | `src/dat.c` / `src/dat.h` |
| Music Archive | `extracted/BBBMUSIC.DAT` (9,270,460 bytes) |
| Sound Archive | `extracted/BBBSOUND.DAT` (23,654,868 bytes) |

## Sound Engine Architecture

```c
typedef struct {
    bool initialized;
    bool paused;
    int master_volume;
    Mix_Music *music;
    Mix_Chunk *sounds[256];
    int sound_count;
} SoundEngine;
```

### Key Functions

| Function | Purpose |
|----------|---------|
| `sound_init()` | Initialize SDL_mixer (22050 Hz, 16-bit, stereo) |
| `sound_load_effect(id, data, size)` | Load WAV from memory |
| `sound_play_effect(id, volume)` | Play sound on channel |
| `sound_load_music(path)` | Load music track |
| `sound_play_music(loop)` | Play music (optional loop) |
| `sound_print_music_track_list()` | **Stub: prints track names** |

## DAT Archive Format

### BBBMUSIC.DAT Header
```
Offset 0x00: "[MUSIC]\0" (8-byte tag)
Offset 0x20: 0x28 (count = 40 tracks)
Offset 0x24: 0x02 (format)
```

### BBBSOUND.DAT Header
```
Offset 0x00: "[SOUND]\0" (8-byte tag)
Offset 0x20: 0x28 (count = 40 sounds)
```

### Directory Entry Structure (40 bytes)
```
Bytes 0-31:  Track/Sound name (null-terminated)
Bytes 32-35: Data offset (uint32 LE)
Bytes 36-39: Data size (uint32 LE)
```

## Stub Output

The `sound_print_music_track_list()` function prints:
```
BBBMUSIC.DAT Track List (N tracks):
  [00] track_name_0
  [01] track_name_1
  ...
```

## Build

```bash
cd ~/workspace/bbb-2002
make clean && make
```

Target `sound.o` compiles from `src/sound.c`.

## Notes

- 40 music tracks in BBBMUSIC.DAT
- 256 max sound effects in BBBSOUND.DAT
- WAV format: 22050 Hz, 16-bit PCM, stereo
- SDL_mixer replaces DirectSound addresses at 0x00435ea0-0x004374d0