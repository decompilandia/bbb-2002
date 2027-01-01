/* Original banks: see audio_evidence.h for the loader and extraction evidence. */
#ifndef BBB_AUDIO_DAT_H
#define BBB_AUDIO_DAT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AUDIO_BANK_MAX 256
typedef struct {
    uint32_t offset, size;
    uint32_t max_instances, group;
    uint8_t priority;
    bool loop;
} AudioClip;

typedef struct {
    uint8_t *bytes;
    size_t size, end;
    uint32_t rate, bits, channels, voices, voice_limit, retrigger_ticks, count;
    AudioClip clips[AUDIO_BANK_MAX];
} AudioBank;

/* Initialize AudioBank to zero before its first use. Decode/load replace a
 * populated bank only on success. Accepts original section directories and
 * the local extraction with the
 * leading directory count removed. Does not scan PCM for guessed signatures. */
bool audio_bank_decode(AudioBank *bank, const void *bytes, size_t size, bool music);
bool audio_bank_load(AudioBank *bank, const char *path, bool music);
void audio_bank_free(AudioBank *bank);
bool audio_bank_write_wav(const AudioBank *bank, unsigned id, const char *path);

#endif
