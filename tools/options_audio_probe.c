/* Test-only access to the actual audio backend used by the application.
 * Compiled IN PLACE OF src/audio_events.c by teste-jogavel.py. No replacement
 * mixer, setter or callback: include the production translation unit intact.
 * Inspect a locked snapshot, without exporting PCM or changing the device's
 * playback position. The SDL dummy device remains open. */
#include "../src/audio_events.c"

int options_audio_percent(void) {
    if (!initialized) return -1;
    sdl_dyn_audio_lock();
    int percent = mixer.volume * 100 / 128;
    sdl_dyn_audio_unlock();
    return percent;
}

uint64_t options_audio_energy(void) {
    if (!initialized) return 0;
    sdl_dyn_audio_lock();
    AudioMixer copy = mixer;
    sdl_dyn_audio_unlock();
    uint8_t pcm[8192];
    callback(&copy, pcm, sizeof pcm);
    uint64_t energy = 0;
    for (unsigned i = 0; i < sizeof pcm; i += 2) {
        int value = pcm[i] | (unsigned)pcm[i+1] << 8;
        if (value >= 32768) value -= 65536;
        energy += value < 0 ? -value : value;
    }
    return energy;
}
