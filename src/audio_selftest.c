/* Standalone verification/extractor, built only with -DBBB_AUDIO_SELFTEST.
 * Commands, offsets and limitations are recorded in audio_evidence.h. */
#ifdef BBB_AUDIO_SELFTEST
#include "audio_dat.h"
#include "audio_mixer.h"
#include "audio_events.h"
#include "sdl_dyn.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static unsigned checks;
#define CHECK(expr) do { \
    if (!(expr)) { fprintf(stderr, "FAIL audio:%d: %s\n", __LINE__, #expr); abort(); } \
    ++checks; \
} while (0)

static int pcm(const uint8_t *p)
{
    int n = p[0] | (unsigned)p[1] << 8;
    return n < 32768 ? n : n - 65536;
}

static void parser_tests(AudioBank *sound, AudioBank *music)
{
    CHECK(audio_bank_load(sound, "data/BBBSOUND.DAT", false));
    CHECK(audio_bank_load(music, "data/BBBMUSIC.DAT", true));
    CHECK(sound->count == 51 && sound->voices == 10 && sound->end == 0x8ea36c);
    CHECK(sound->voice_limit == 8 && sound->retrigger_ticks == 120000);
    CHECK(sound->rate == 22050 && sound->bits == 16 && sound->channels == 1);
    CHECK(sound->clips[19].offset == 0x15e0d8 && sound->clips[19].size == 5336);
    CHECK(sound->clips[35].offset == 0x2e79a6 && sound->clips[35].size == 48896);
    CHECK(sound->clips[25].loop && !sound->clips[19].loop);
    CHECK(music->count == 2 && music->clips[0].offset == 0x38 && music->end == 0x8d74b8);
    CHECK(music->clips[0].size == 0x56c000 && music->clips[1].size == 0x36b480);
    CHECK(music->clips[1].offset == 0x56c038);
    for (unsigned i = 0; i < sound->count; ++i) {
        CHECK(sound->clips[i].offset + sound->clips[i].size <= sound->end);
        CHECK(i == 0 || sound->clips[i].offset ==
              sound->clips[i-1].offset + sound->clips[i-1].size);
    }
    AudioBank bad = {0};
    CHECK(!audio_bank_decode(NULL, sound->bytes, sound->size, false));
    CHECK(!audio_bank_decode(&bad, NULL, sound->size, false));
    const size_t cuts[] = {0, 7, 35, 36, 0x147, 0x148, 0x93f, 0xdef, 0x8ea36b};
    for (unsigned i = 0; i < sizeof cuts / sizeof cuts[0]; ++i)
        CHECK(!audio_bank_decode(&bad, sound->bytes, cuts[i], false));
    CHECK(!audio_bank_decode(&bad, music->bytes, music->end - 1, true));
    CHECK(!audio_bank_decode(&bad, music->bytes, music->size, false));
    CHECK(!audio_bank_decode(&bad, sound->bytes, sound->size, true));
    uint8_t *copy = malloc(sound->size + 4);
    CHECK(copy != NULL);
    /* Restore the missing count to check the actual game's directory too. */
    memset(copy, 0, 4); copy[0] = 1;
    memcpy(copy + 4, sound->bytes, sound->size);
    CHECK(audio_bank_decode(&bad, copy, sound->size + 4, false));
    CHECK(bad.clips[19].offset == sound->clips[19].offset + 4 &&
          memcmp(bad.bytes + bad.clips[19].offset,
                 sound->bytes + sound->clips[19].offset, sound->clips[19].size) == 0);
    audio_bank_free(&bad);
    memcpy(copy, sound->bytes, sound->size);
    memset(copy + 0x134, 0xff, 4); /* absurd count */
    CHECK(!audio_bank_decode(&bad, copy, sound->size, false));
    memcpy(copy, sound->bytes, sound->size);
    copy[0x138] = 0; /* unsupported rate */
    CHECK(!audio_bank_decode(&bad, copy, sound->size, false));
    memcpy(copy, sound->bytes, sound->size);
    memset(copy + 0x148 + 14, 0xff, 4); /* overflowing/odd PCM length */
    CHECK(!audio_bank_decode(&bad, copy, sound->size, false));
    memcpy(copy, music->bytes, music->size);
    memset(copy + 0x28, 0xff, 4); /* overflowing relative music offset */
    CHECK(!audio_bank_decode(&bad, copy, music->size, true));
    memset(copy, 0, 36); copy[0] = 65; /* absurd directory size */
    CHECK(!audio_bank_decode(&bad, copy, music->size, true));
    free(copy);
    audio_bank_free(&bad); audio_bank_free(&bad);
}

static void mixer_tests(const AudioBank *sound, const AudioBank *music)
{
    AudioMixer m;
    uint8_t out[8192];
    audio_mixer_init(&m, sound, NULL);
    /* Independently evaluated original DS indices: 100 -> 0 dB,
     * 75 -> -415 hundredths, 50 -> -1000, 37 -> -1434. */
    CHECK(m.gain[0] == 0 && m.gain[100] == 16777216);
    CHECK(m.gain[75] == 10404468 && m.gain[50] == 5305421);
    CHECK(m.gain[37] == 3218991);
    CHECK(audio_mixer_effect(&m, 19));
    audio_mixer_render(&m, out, sizeof out);
    CHECK(memcmp(out, sound->bytes + sound->clips[19].offset, sound->clips[19].size) == 0);
    CHECK(!m.voices[0].active);
    for (unsigned i = sound->clips[19].size; i < sizeof out; ++i) CHECK(out[i] == 0);
    CHECK(!audio_mixer_effect(&m, sound->count));
    CHECK(audio_mixer_effect(&m, 19));
    CHECK(!audio_mixer_effect(&m, 19)); /* duplicate within original 12 ms */
    m.frames += 265;
    CHECK(audio_mixer_effect(&m, 19));
    m.frames += 265;
    CHECK(audio_mixer_effect(&m, 19));
    m.frames += 265;
    CHECK(!audio_mixer_effect(&m, 19));
    audio_mixer_init(&m, sound, NULL);
    for (unsigned i = 0; i < sound->voice_limit; ++i) CHECK(audio_mixer_effect(&m, i));
    CHECK(!audio_mixer_effect(&m, 8));
    audio_mixer_init(&m, sound, NULL);
    CHECK(audio_mixer_effect(&m, 25));
    m.voices[0].pos = sound->clips[25].size - 4;
    audio_mixer_render(&m, out, 9);
    CHECK(memcmp(out, sound->bytes + sound->clips[25].offset + sound->clips[25].size - 4, 4) == 0);
    CHECK(memcmp(out + 4, sound->bytes + sound->clips[25].offset, 4) == 0);
    CHECK(out[8] == 0 && m.voices[0].active && m.voices[0].pos == 4);
    audio_mixer_init(&m, sound, NULL);
    for (unsigned i = 0; i < sound->voice_limit; ++i) CHECK(audio_mixer_effect(&m, i));
    for (unsigned sign = 0; sign < 2; ++sign) {
        int sum = 0;
        for (unsigned v = 0; v < sound->voice_limit; ++v) {
            uint32_t peak = 0;
            int extreme = 0;
            for (uint32_t i = 0; i < sound->clips[v].size; i += 2) {
                int n = pcm(sound->bytes + sound->clips[v].offset + i);
                if ((!sign && n > extreme) || (sign && n < extreme)) { extreme = n; peak = i; }
            }
            sum += extreme;
            m.voices[v].pos = peak;
        }
        CHECK(sign ? sum < -32768 : sum > 32767);
        audio_mixer_render(&m, out, 2);
        CHECK(pcm(out) == (sign ? -32768 : 32767));
    }
    audio_mixer_init(&m, NULL, music);
    m.music_pos = music->clips[0].size - 2;
    audio_mixer_render(&m, out, 4);
    CHECK(m.track == 1 && m.music_pos == 2);
    CHECK(pcm(out) == (int64_t)pcm(music->bytes + music->clips[0].offset + music->clips[0].size - 2) * 10404468 / 16777216);
    CHECK(pcm(out + 2) == (int64_t)pcm(music->bytes + music->clips[1].offset) * 10404468 / 16777216);
    m.music_pos = music->clips[1].size - 2;
    audio_mixer_render(&m, out, 4);
    CHECK(m.track == 0 && m.music_pos == 2);
    m.volume = 64;
    audio_mixer_render(&m, out, sizeof out);
    for (unsigned i = 0; i < sizeof out; i += 2)
        CHECK(pcm(out + i) == (int64_t)pcm(music->bytes + music->clips[0].offset + 2 + i) * 3218991 / 16777216);
    m.volume = 0; audio_mixer_render(&m, out, sizeof out);
    for (unsigned i = 0; i < sizeof out; ++i) CHECK(out[i] == 0);
    m.enabled = false;
    uint32_t pos = m.music_pos;
    audio_mixer_render(&m, out, sizeof out);
    CHECK(m.music_pos == pos);
    CHECK(audio_event_sound(AUDIO_EV_CLICK) == 19);
    CHECK(audio_event_sound(AUDIO_EV_ELIMINATION) == 35);
    CHECK(audio_event_sound(AUDIO_EV_PAREDAO_FORMED) == 36);
    CHECK(audio_event_sound(AUDIO_EV_VOTE_CAST) == 23);
    const int silent[] = {-1, AUDIO_EV_MAX, AUDIO_EV_NONE, AUDIO_EV_DAY_CHANGE,
        AUDIO_EV_WINNER, AUDIO_EV_PHASE_CHANGE};
    for (unsigned i = 0; i < sizeof silent / sizeof silent[0]; ++i)
        CHECK(audio_event_sound(silent[i]) == -1);
}

typedef struct { AudioMixer mix; unsigned callbacks, nonzero; } DeviceProbe;
static void probe_callback(void *userdata, uint8_t *out, int bytes)
{
    DeviceProbe *p = userdata;
    audio_mixer_render(&p->mix, out, (size_t)bytes);
    ++p->callbacks;
    for (int i = 0; i < bytes; ++i) if (out[i]) { ++p->nonzero; break; }
}

static void device_tests(const AudioBank *sound, const AudioBank *music)
{
    DeviceProbe p = {0};
    audio_mixer_init(&p.mix, sound, music);
    CHECK(audio_mixer_effect(&p.mix, 35));
    CHECK(setenv("SDL_AUDIODRIVER", "dummy", 1) == 0);
    CHECK(sdl_dyn_audio_open(probe_callback, &p));
    sdl_dyn_audio_pause(false);
    struct timespec delay = {0, 300000000};
    nanosleep(&delay, NULL);
    sdl_dyn_audio_lock();
    CHECK(p.callbacks > 0 && p.nonzero > 0 && p.mix.music_pos > 0);
    sdl_dyn_audio_unlock();
    sdl_dyn_audio_close(); sdl_dyn_audio_close();
    CHECK(audio_events_init() && audio_events_available());
    CHECK(audio_events_init());
    for (int i = -1; i <= AUDIO_EV_MAX; ++i) audio_event(i);
    audio_events_set_volume(-20); audio_events_set_volume(500);
    audio_events_set_enabled(false); audio_event(AUDIO_EV_CLICK);
    audio_events_set_enabled(true); audio_events_shutdown();
    CHECK(!audio_events_available());
    CHECK(setenv("SDL_AUDIODRIVER", "bbb_missing_driver", 1) == 0);
    CHECK(!audio_events_init() && !audio_events_available());
    CHECK(audio_events_start()); /* failure must not prevent the window */
    audio_events_shutdown();
    CHECK(setenv("SDL_AUDIODRIVER", "dummy", 1) == 0);
    CHECK(audio_events_init()); /* failure/retry and close/reopen */
    audio_events_shutdown();
}

int main(int argc, char **argv)
{
    AudioBank sound = {0}, music = {0};
    parser_tests(&sound, &music);
    mixer_tests(&sound, &music);
    device_tests(&sound, &music);
    if (argc == 2) for (unsigned kind = 0; kind < 2; ++kind) {
        const AudioBank *b = kind ? &music : &sound;
        for (unsigned i = 0; i < b->count; ++i) {
            char path[4096];
            int n = snprintf(path, sizeof path, "%s/%s-%02u.wav", argv[1], kind ? "music" : "sound", i);
            CHECK(n > 0 && (size_t)n < sizeof path && audio_bank_write_wav(b, i, path));
            printf("%s %02u offset=0x%08x bytes=%u loop=%u seconds=%.6f\n",
                kind ? "MUSIC" : "SOUND", i, b->clips[i].offset, b->clips[i].size,
                b->clips[i].loop, b->clips[i].size / 44100.0);
        }
    }
    audio_bank_free(&sound); audio_bank_free(&music);
    printf("Audio selftest: %u checks passed\n", checks);
    return 0;
}
#endif
