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
#include <SDL2/SDL_mixer.h>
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
        Mix_Volume(channel, volume);
    }

    return channel;
}

int sound_load_music(const char *path)
{
    if (!g_sound.initialized) {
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
