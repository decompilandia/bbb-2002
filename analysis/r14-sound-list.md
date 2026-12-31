# BBB 2002 Sound System Analysis - Music & Sound Track Counts

**Function identification in src/sound.c (no main function)**

## Music Track Count Function

```c
int sound_get_music_track_list(char track_names[][32], int max_tracks)
{
    if (!track_names || max_tracks <= 0) {
        return 0;
    }
    
    /* Initialize DAT if not already */
    static bool dat_initialized = false;
    if (!dat_initialized) {
        if (!dat_init("BBB.DAT")) {
            fprintf(stderr, "Failed to initialize DAT system\n");
            return 0;
        }
        dat_initialized = true;
    }
    
    /* Check if BBBMUSIC.DAT is available */
    if (!dat_get_path(DAT_TYPE_MUSIC)) {
        fprintf(stderr, "BBBMUSIC.DAT not available\n");
        return 0;
    }
    
    /* Read directory header: 4-byte count */
    uint32_t count = 0;
    size_t read_size = dat_read(DAT_TYPE_MUSIC, 0, &count, 4);
    if (read_size != 4 || count == 0) {
        fprintf(stderr, "Failed to read BBBMUSIC.DAT directory count\n");
        return 0;
    }
    
    if (count > (uint32_t)max_tracks) {
        count = (uint32_t)max_tracks;
    }
    
    int track_count = 0;
    
    /* Parse directory entries: 32-byte name + 4-byte offset + 4-byte size */
    for (uint32_t i = 0; i < count; i++) {
        uint8_t entry[40];
        read_size = dat_read(DAT_TYPE_MUSIC, 4 + i * 40, entry, 40);
        
        if (read_size != 40) {
            fprintf(stderr, "Failed to read track entry %u\n", i);
            break;
        }
        
        /* Extract track name (32 bytes, null-terminated) */
        memcpy(track_names[track_count], entry, 32);
        track_names[track_count][31] = '\0';
        
        /* Skip empty entries */
        if (track_names[track_count][0] != '\0') {
            track_count++;
        }
    }
    
    return track_count;
}
```

## Sound Track Count Function

```c
int sound_load_effect(int id, const void *data, size_t size)
{
    if (!g_sound.initialized || id < 0 || id >= 256) {
        return -1;
    }

    /* Free existing */
    if (g_sound.sounds[id]) {
        Mix_FreeChunk(g_sound.sounds[id]);
    }

    /* Create chunk from memory (replaces DirectSound buffer creation) */
    SDL_RWops *rw = SDL_RWFromConstMem(data, (int)size);
    if (!rw) {
        return -1;
    }

    g_sound.sounds[id] = Mix_LoadWAV_RW(rw, 1);
    if (!g_sound.sounds[id]) {
        fprintf(stderr, "Failed to load sound %d: %s\n", id, Mix_GetError());
        return -1;
    }

    if (id >= g_sound.sound_count) {
        g_sound.sound_count = id + 1;
    }

    return 0;
}
```

## Summary

| Component | Source | Count Mechanism |
|-----------|--------|-----------------|
| **Music Tracks** | `BBBMUSIC.DAT` | 4-byte count at file offset 0 |
| **Sound Effects** | `BBBSOUND.DAT` | Max 256 (`g_sound.sounds[256]` array) |
| **Active Sound Count** | `g_sound.sound_count` | Updated via `sound_load_effect()` |

**Key structures:**
- `SoundEngine.g_sound.sound_count` - tracks loaded sound effect count
- `SoundEngine.g_sound.sounds[256]` - fixed array for sound effects
- Directory entry format: 32-byte name + 4-byte offset + 4-byte size (40 bytes total)