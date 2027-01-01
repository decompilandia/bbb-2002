#include "audio_mixer.h"
#include <math.h>
#include <string.h>

void audio_mixer_init(AudioMixer *mix, const AudioBank *sound, const AudioBank *music)
{
    if (!mix) return; /* Frente 35: NULL dereferenciava no memset. */
    memset(mix, 0, sizeof *mix);
    mix->sound = sound;
    mix->music = music;
    mix->volume = 128;
    mix->enabled = true;
    /* 00434480, assembly 00434630..00434679: the decompiler loses the
     * x87 expression. Constants at 00442690/98/a0 are -1000, 2, 100.
     * DS hundredths of dB = trunc(-1000 * log2(100 / percent)).
     * SetVolume takes hundredths of dB, so amplitude is 10^(DS / 2000),
     * not percent/100. Build once, outside the device callback. Q24
     * keeps integer mixing accurate to less than one PCM sample unit. */
    for (unsigned p = 1; p <= 100; ++p) {
        int ds = (int)(-1000.0 * log2(100.0 / p));
        mix->gain[p] = (uint32_t)(pow(10.0, ds / 2000.0) * 16777216.0);
    }
}

bool audio_mixer_effect(AudioMixer *mix, unsigned id)
{
    if (!mix || !mix->enabled || !mix->sound || id >= mix->sound->count) return false;
    const AudioClip *clip = &mix->sound->clips[id];
    unsigned same = 0, active = 0;
    int slot = -1, victim = -1;
    /* 00435570: instance cap, exclusion group, 12 ms duplicate suppression,
     * active-voice limit and lower-priority/oldest replacement. Times in the
     * bank are 100 ns ticks (0042b660); use the PCM clock in the SDL mixer. */
    for (uint32_t i = 0; i < mix->sound->voices && i < AUDIO_BANK_MAX; ++i) {
        AudioVoice *voice = &mix->voices[i];
        if (!voice->active) {
            if (slot < 0) slot = (int)i;
            continue;
        }
        if (voice->id >= mix->sound->count) { voice->active = false; if (slot < 0) slot = (int)i; continue; }
        ++active;
        const AudioClip *other = &mix->sound->clips[voice->id];
        if (clip->group && clip->group == other->group) return false;
        if (voice->id == id) {
            ++same;
            if ((mix->frames - voice->started) * 10000000 <
                (uint64_t)mix->sound->retrigger_ticks * mix->sound->rate) return false;
        }
        if (other->priority < clip->priority &&
            (victim < 0 || other->priority < mix->sound->clips[mix->voices[victim].id].priority ||
             (other->priority == mix->sound->clips[mix->voices[victim].id].priority &&
              voice->started < mix->voices[victim].started))) victim = (int)i;
    }
    if (same >= clip->max_instances) return false;
    if (active >= mix->sound->voice_limit) slot = victim;
    if (slot < 0) return false;
    mix->voices[slot] = (AudioVoice){.id = id, .started = mix->frames, .active = true};
    return true;
}

static int sample(const AudioBank *bank, const AudioClip *clip, uint32_t pos)
{
    const uint8_t *p = bank->bytes + clip->offset + pos;
    unsigned n = p[0] | (unsigned)p[1] << 8;
    return n < 0x8000 ? (int)n : (int)n - 0x10000;
}

void audio_mixer_render(AudioMixer *mix, uint8_t *output, size_t bytes)
{
    if (!output) return; /* Frente 35: NULL dereferenciava no memset. */
    memset(output, 0, bytes);
    if (!mix || !mix->enabled) return;
    int master = mix->volume < 0 ? 0 : mix->volume > 128 ? 128 : mix->volume;
    unsigned percent = (unsigned)master * 100 / 128;
    uint32_t effect_gain = mix->gain[percent];
    /* 00403530 scales the volume INDEX before applying the DS curve. */
    uint32_t music_gain = mix->gain[percent * 75 / 100];
    for (size_t j = 0; j + 1 < bytes; j += 2) {
        ++mix->frames;
        int64_t music = 0;
        int effects = 0;
        if (mix->music && mix->music->count && mix->music->bytes) {
            /* Frente 35: track/pos fora do banco lia fora dos clips/PCM. */
            if (mix->track >= mix->music->count) { mix->track = 0; mix->music_pos = 0; }
            const AudioClip *clip = &mix->music->clips[mix->track];
            if (mix->music_pos + 2 > clip->size) mix->music_pos = 0;
            if (clip->size >= 2) {
                music = (int64_t)sample(mix->music, clip, mix->music_pos) * music_gain;
                mix->music_pos += 2;
            }
            if (mix->music_pos >= clip->size) {
                mix->music_pos = 0;
                /* 00403b60 returns (next_track == 0); the two original
                 * tracks alternate, starting with track 0 (0040f5b0). */
                mix->track = mix->track == 0 && mix->music->count > 1 ? 1 : 0;
            }
        }
        if (mix->sound && mix->sound->bytes) for (uint32_t i = 0;
                i < mix->sound->voices && i < AUDIO_BANK_MAX; ++i) {
            AudioVoice *voice = &mix->voices[i];
            if (!voice->active) continue;
            if (voice->id >= mix->sound->count) { voice->active = false; continue; }
            const AudioClip *clip = &mix->sound->clips[voice->id];
            if (clip->size < 2 || voice->pos + 2 > clip->size) { voice->pos = 0; voice->active = false; continue; }
            effects += sample(mix->sound, clip, voice->pos);
            voice->pos += 2;
            if (voice->pos == clip->size) {
                voice->pos = 0;
                voice->active = clip->loop;
            }
        }
        int sum = (int)((music + (int64_t)effects * effect_gain) / 16777216);
        if (sum > 32767) sum = 32767;
        if (sum < -32768) sum = -32768;
        unsigned n = (unsigned)sum & 0xffff;
        output[j] = (uint8_t)n;
        output[j + 1] = (uint8_t)(n >> 8);
    }
}
