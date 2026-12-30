/*
 * BBB 2002 Sound System Header
 * SDL2_mixer replacement for DirectSound
 */

#ifndef BBB_SOUND_H
#define BBB_SOUND_H

#include <stdbool.h>
#include <stddef.h>

/* Sound status flags (equivalent to SoundEngine_GetStatus at 0x004374d0) */
#define SOUND_STATUS_SHUTDOWN     0
#define SOUND_STATUS_INITIALIZED (1 << 0)
#define SOUND_STATUS_PLAYING     (1 << 1)
#define SOUND_STATUS_PAUSED      (1 << 2)

/* Sound effect IDs (max 256 from BBBSOUND.DAT structure) */
#define SOUND_EFFECT_MAX 256

/* Sound engine functions from sound-code.md addresses */
bool sound_init(void);
void sound_shutdown(void);

/* Sound effect loading/playback (SoundEngine_LoadSoundResource at 0x00436df0) */
int sound_load_effect(int id, const void *data, size_t size);
int sound_play_effect(int id, int volume);

/* Music playback (BBBMUSIC.DAT with 40 tracks) */
int sound_load_music(const char *path);
int sound_play_music(bool loop);
void sound_stop_music(void);

/* Global controls */
void sound_stop_all(void);
void sound_pause_all(void);
void sound_resume_all(void);

/* Volume */
void sound_set_master_volume(int volume);

/* Status query */
int sound_get_status(void);

#endif /* BBB_SOUND_H */
