/*
 * BBB 2002 Sound System (SDL2 Audio)
 * Replaces DirectSound mixer from sound-code.md
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifdef BBB_SDL_STUB
#include "sdl_stub.h"
#else
#include <SDL2/SDL_audio.h>
#if __has_include(<SDL2/SDL_mixer.h>)
#include <SDL2/SDL_mixer.h>
#else
typedef struct Mix_Music Mix_Music; typedef struct Mix_Chunk Mix_Chunk;
#define MIX_MAX_VOLUME 128
#ifndef AUDIO_S16SYS
#define AUDIO_S16SYS 0x8010
#endif
static inline int Mix_OpenAudio(int f,int fmt,int c,int ch){(void)f;(void)fmt;(void)c;(void)ch;return 0;}
static inline const char* Mix_GetError(void){return "sem SDL_mixer";}
static inline int Mix_AllocateChannels(int n){return n;}
static inline int Mix_Volume(int c,int v){(void)c;return v;}
static inline void Mix_FreeChunk(Mix_Chunk*p){(void)p;}
static inline void Mix_FreeMusic(Mix_Music*p){(void)p;}
static inline void Mix_CloseAudio(void){}
static inline Mix_Chunk* Mix_LoadWAV_RW(void*r,int f){(void)r;(void)f;return 0;}
static inline int Mix_PlayChannel(int c,Mix_Chunk*p,int l){(void)c;(void)p;(void)l;return -1;}
static inline Mix_Music* Mix_LoadMUS(const char*p){(void)p;return 0;}
static inline int Mix_PlayMusic(Mix_Music*p,int l){(void)p;(void)l;return -1;}
static inline int Mix_HaltMusic(void){return 0;}
static inline int Mix_PauseMusic(void){return 0;}
static inline int Mix_ResumeMusic(void){return 0;}
static inline int Mix_VolumeMusic(int v){return v;}
static inline int Mix_HaltChannel(int c){(void)c;return 0;}
static inline int Mix_Playing(int c){(void)c;return 0;}
static inline int Mix_Pause(int c){(void)c;return 0;}
static inline int Mix_Resume(int c){(void)c;return 0;}

#endif
#endif

#include "sound.h"
#include "dat.h"

/* Sound engine state from decomp at 0x00435ea0 (SoundEngine_MixerThread) */
typedef struct {
    bool initialized;
    bool paused;
    int master_volume;
    Mix_Music *music;
    Mix_Chunk *sounds[256];
    int sound_count;
} SoundEngine;

static SoundEngine g_sound;

/* Sound format from analysis: 22050 Hz, 16-bit PCM */
#define SOUND_FREQUENCY 22050
#define SOUND_CHANNELS 2
#define SOUND_CHUNK_SIZE 4096

bool sound_init(void)
{
    memset(&g_sound, 0, sizeof(g_sound));

    /* Initialize SDL_mixer (replaces DirectSound at 0x00437520) */
    if (Mix_OpenAudio(SOUND_FREQUENCY, AUDIO_S16SYS, 
                      SOUND_CHANNELS, SOUND_CHUNK_SIZE) != 0) {
        fprintf(stderr, "Mix_OpenAudio failed: %s\n", Mix_GetError());
        return false;
    }

    Mix_AllocateChannels(32);
    g_sound.initialized = true;
    g_sound.master_volume = MIX_MAX_VOLUME;
    Mix_Volume(-1, g_sound.master_volume);

    return true;
}

void sound_shutdown(void)
{
    if (!g_sound.initialized) {
        return;
    }

    /* Stop all sounds (0x00436da0 equivalent) */
    sound_stop_all();

    /* Free loaded sounds */
    for (int i = 0; i < g_sound.sound_count && i < 256; i++) {
        if (g_sound.sounds[i]) {
            Mix_FreeChunk(g_sound.sounds[i]);
            g_sound.sounds[i] = NULL;
        }
    }

    /* Free music */
    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    Mix_CloseAudio();
    g_sound.initialized = false;
}

int sound_load_effect(int id, const void *data, size_t size)
{
    if (!g_sound.initialized || id < 0 || id >= 256 ||
        !data || size == 0 || size > 0x7fffffffu) {
        return -1;
    }

    /* Free existing */
    if (g_sound.sounds[id]) {
        Mix_FreeChunk(g_sound.sounds[id]);
        g_sound.sounds[id] = NULL; /* falha no reload nao deixa ponteiro pendente */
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

int sound_play_effect(int id, int volume)
{
    if (!g_sound.initialized || id < 0 || id >= 256) {
        return -1;
    }

    if (!g_sound.sounds[id]) {
        return -1;
    }

    int channel = Mix_PlayChannel(-1, g_sound.sounds[id], 0);
    if (channel >= 0 && volume >= 0) {
        if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;
        Mix_Volume(channel, volume);
    }

    return channel;
}

int sound_load_music(const char *path)
{
    if (!g_sound.initialized || !path) {
        return -1;
    }

    if (g_sound.music) {
        Mix_FreeMusic(g_sound.music);
        g_sound.music = NULL;
    }

    g_sound.music = Mix_LoadMUS(path);
    if (!g_sound.music) {
        fprintf(stderr, "Failed to load music: %s\n", Mix_GetError());
        return -1;
    }

    return 0;
}

int sound_play_music(bool loop)
{
    if (!g_sound.initialized || !g_sound.music) {
        return -1;
    }

    return Mix_PlayMusic(g_sound.music, loop ? -1 : 1);
}

void sound_stop_music(void)
{
    if (g_sound.initialized && g_sound.music) {
        Mix_HaltMusic();
    }
}

void sound_stop_all(void)
{
    if (g_sound.initialized) {
        Mix_HaltChannel(-1);
        sound_stop_music();
    }
}

void sound_pause_all(void)
{
    if (g_sound.initialized && !g_sound.paused) {
        Mix_Pause(-1);
        Mix_PauseMusic();
        g_sound.paused = true;
    }
}

void sound_resume_all(void)
{
    if (g_sound.initialized && g_sound.paused) {
        Mix_Resume(-1);
        Mix_ResumeMusic();
        g_sound.paused = false;
    }
}

void sound_set_master_volume(int volume)
{
    if (!g_sound.initialized) {
        return;
    }
    if (volume < 0) volume = 0;
    if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;

    g_sound.master_volume = volume;
    Mix_Volume(-1, volume);
    Mix_VolumeMusic(volume);
}

int sound_get_status(void)
{
    if (!g_sound.initialized) {
        return SOUND_STATUS_SHUTDOWN;
    }

    int status = SOUND_STATUS_INITIALIZED;
    
    if (g_sound.paused) {
        status |= SOUND_STATUS_PAUSED;
    }
    if (Mix_Playing(-1)) {
        status |= SOUND_STATUS_PLAYING;
    }

    return status;
}

/* Parse BBBMUSIC.DAT directory - track list function */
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
        read_size = dat_read(DAT_TYPE_MUSIC, 4 + (size_t)i * 40, entry, 40);
        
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

/* Print track list to stdout for debugging */
void sound_print_music_track_list(void)
{
    char tracks[100][32];
    int count = sound_get_music_track_list(tracks, 100);
    
    printf("BBBMUSIC.DAT Track List (%d tracks):\n", count);
    for (int i = 0; i < count; i++) {
        printf("  [%02d] %s\n", i, tracks[i]);
    }
}
