#ifndef BBB_AUDIO_MIXER_H
#define BBB_AUDIO_MIXER_H
#include "audio_dat.h"

typedef struct {
    unsigned id;
    uint32_t pos;
    uint64_t started;
    bool active;
} AudioVoice;

typedef struct {
    const AudioBank *sound, *music;
    AudioVoice voices[AUDIO_BANK_MAX];
    unsigned track;
    uint32_t music_pos;
    uint64_t frames;
    int volume; /* API master 0..128, converted to original integer percent */
    uint32_t gain[101]; /* Original DirectSound volume curve, Q24 amplitude. */
    bool enabled;
} AudioMixer;

void audio_mixer_init(AudioMixer *mix, const AudioBank *sound, const AudioBank *music);
bool audio_mixer_effect(AudioMixer *mix, unsigned id);
void audio_mixer_render(AudioMixer *mix, uint8_t *output, size_t bytes);
#endif
