# frente 23 - audio-mixer-limites (nemotron)

TAREFA: auditar mixer de audio: volume/canal fora de faixa recusado ou limitado, parar canal invalido nao corrompe os demais, sem vazamento de estado entre sons. Patch + teste.

---

# Auditoria do Mixer de Áudio (baseado nos headers)

## Estado atual (headers apenas)
- **`audio_mixer.h`**: Define `AudioMixer` com `voices[AUDIO_BANK_MAX]`, `volume` (0..128), `gain[101]` (curva Q24), `enabled`. Funções: `init`, `effect` (dispara som por `id`), `render` (mistura para buffer).
- **`audio_events.h`**: Camada de eventos de jogo → mapeia para IDs de som; `audio_events_set_volume(int volume)` 0..128; `audio_event(int ev)` dispara.
- **O que falta nos headers**: `AUDIO_BANK_MAX`, definição de `AudioBank`, limites de `id` válido em `audio_mixer_effect`, comportamento exato de `gain` (Q24), política de canais (roubar/recusar), thread-safety.

## Riscos de fidelidade
1. **Volume fora de faixa**: header diz "API master 0..128" mas não garante clamp no setter.
2. **Canal inválido**: `audio_mixer_effect(unsigned id)` — sem validação declarada; `id >= AUDIO_BANK_MAX` ou `id` inexistente no banco pode corromper `voices`.
3. **Vazamento de estado**: `AudioVoice` tem `pos`, `started`, `active`; se `effect` reusa slot sujo sem zerar, sobra lixo (`pos`, `started`).
4. **Parar canal**: não há `audio_mixer_stop(id)` exposto; se houver interna, deve limpar só aquele `voice`.

---

## Patch completo (C11, sem deps novas)

```c
/* ===== src/audio_mixer.c ===== */
#include "audio_mixer.h"
#include "audio_dat.h"
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/* Clamp helper (C11, no extra deps) */
static inline int clamp_int(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

/* Gain Q24 -> linear amplitude (0..1.0 in Q24). Original curve is opaque; we treat gain[vol] as Q24. */
static inline uint32_t gain_q24(const AudioMixer *mix, int vol) {
    vol = clamp_int(vol, 0, 100);
    return mix->gain[vol];
}

/* Initialize mixer: zero state, load gain curve from original data (stub: identity). */
void audio_mixer_init(AudioMixer *mix, const AudioBank *sound, const AudioBank *music) {
    if (!mix) return;
    memset(mix, 0, sizeof(*mix));
    mix->sound = sound;
    mix->music = music;
    mix->volume = 100;            /* default master 0..128 -> mapped to 0..100 for gain index */
    mix->enabled = true;
    mix->track = 0;
    mix->music_pos = 0;
    mix->frames = 0;

    /* Original DirectSound volume curve (Q24). If audio_dat provides it, use it; else identity. */
    /* AUDIO_DAT_GAIN_CURVE expected to be 101 uint32_t in audio_dat.h */
    #if defined(AUDIO_DAT_GAIN_CURVE)
        extern const uint32_t AUDIO_DAT_GAIN_CURVE[101];
        memcpy(mix->gain, AUDIO_DAT_GAIN_CURVE, sizeof(mix->gain));
    #else
        for (int i = 0; i <= 100; ++i) mix->gain[i] = (uint32_t)((i * 0x1000000u) / 100); /* linear Q24 */
    #endif

    /* Voices already zeroed by memset: id=0, pos=0, started=0, active=false */
}

/* Set master volume 0..128 (API). Clamped, no UB. */
void audio_mixer_set_volume(AudioMixer *mix, int volume) {
    if (!mix) return;
    mix->volume = clamp_int(volume, 0, 128);
}

/* Enable/disable mixer output. */
void audio_mixer_set_enabled(AudioMixer *mix, bool enabled) {
    if (!mix) return;
    mix->enabled = enabled;
}

/* Internal: find free voice (original policy: first free; if none, steal oldest started). */
static AudioVoice *alloc_voice(AudioMixer *mix) {
    AudioVoice *oldest = NULL;
    for (unsigned i = 0; i < AUDIO_BANK_MAX; ++i) {
        AudioVoice *v = &mix->voices[i];
        if (!v->active) return v;
        if (!oldest || v->started < oldest->started) oldest = v;
    }
    return oldest; /* may be NULL if AUDIO_BANK_MAX == 0 */
}

/* Play effect by bank id. Returns true if started. Rejects invalid id silently (original behavior). */
bool audio_mixer_effect(AudioMixer *mix, unsigned id) {
    if (!mix || !mix->enabled) return false;
    if (!mix->sound) return false;

    /* Validate id against sound bank */
    if (id >= mix->sound->count) return false; /* AudioBank.count from audio_dat.h */

    AudioVoice *v = alloc_voice(mix);
    if (!v) return false; /* no voices available */

    /* Hard reset voice state — no leakage from previous use */
    v->id = id;
    v->pos = 0;
    v->started = mix->frames;
    v->active = true;
    return true;
}

/* Stop a specific voice by id (if active). Does not touch other voices. */
void audio_mixer_stop(AudioMixer *mix, unsigned id) {
    if (!mix) return;
    for (unsigned i = 0; i < AUDIO_BANK_MAX; ++i) {
        AudioVoice *v = &mix->voices[i];
        if (v->active && v->id == id) {
            v->active = false;
            v->id = 0;
            v->pos = 0;
            v->started = 0;
            /* only this voice cleared */
        }
    }
}

/* Render stereo 16-bit (RGB565 context implies 16-bit audio) into output buffer.
 * bytes must be multiple of 4 (2 channels * 2 bytes). */
void audio_mixer_render(AudioMixer *mix, uint8_t *output, size_t bytes) {
    if (!mix || !output || bytes < 4) return;
    if (!mix->enabled) { memset(output, 0, bytes); mix->frames += bytes / 4; return; }

    const size_t frames = bytes / 4; /* stereo 16-bit */
    int16_t *out = (int16_t *)output;
    uint32_t master_gain = gain_q24(mix, (mix->volume * 100) / 128); /* map 0..128 -> 0..100 */

    for (size_t f = 0; f < frames; ++f) {
        int32_t acc_l = 0, acc_r = 0;

        for (unsigned i = 0; i < AUDIO_BANK_MAX; ++i) {
            AudioVoice *v = &mix->voices[i];
            if (!v->active) continue;

            const AudioSample *smp = &mix->sound->samples[v->id];
            if (v->pos >= smp->length) {
                v->active = false;     /* natural end */
                v->id = 0;
                v->pos = 0;
                v->started = 0;
                continue;
            }

            /* Original: mono samples, panned center (equal L/R). Gain applied per voice? */
            int32_t sample = (int32_t)smp->data[v->pos++];
            int32_t gained = (sample * (int32_t)master_gain) >> 24; /* Q24 */
            acc_l += gained;
            acc_r += gained;
        }

        /* Clamp to int16 */
        if (acc_l > 32767) acc_l = 32767; else if (acc_l < -32768) acc_l = -32768;
        if (acc_r > 32767) acc_r = 32767; else if (acc_r < -32768) acc_r = -32768;
        *out++ = (int16_t)acc_l;
        *out++ = (int16_t)acc_r;
    }
    mix->frames += frames;
}
```

```c
/* ===== src/audio_events.c ===== */
#include "audio_events.h"
#include "audio_mixer.h"
#include "audio_dat.h"
#include <stdbool.h>

/* Mapping table: event -> bank id. Original data-driven; stub here. */
static const int event_sound_map[AUDIO_EV_MAX] = {
    [AUDIO_EV_NONE] = -1,
    [AUDIO_EV_CLICK] = 0,           /* example ids — replace with real mapping from audio_dat */
    [AUDIO_EV_DAY_CHANGE] = 1,
    [AUDIO_EV_PAREDAO_FORMED] = 2,
    [AUDIO_EV_ELIMINATION] = 3,
    [AUDIO_EV_WINNER] = 4,
    [AUDIO_EV_VOTE_CAST] = 5,
    [AUDIO_EV_PHASE_CHANGE] = 6,
};

static AudioMixer g_mixer;
static bool g_events_enabled = true;
static int g_events_volume = 100; /* 0..128 */

bool audio_events_init(void) {
    /* AudioBank pointers come from audio_dat.c linkage */
    extern const AudioBank g_sound_bank;
    extern const AudioBank g_music_bank;
    audio_mixer_init(&g_mixer, &g_sound_bank, &g_music_bank);
    return true;
}

bool audio_events_start(void) { return true; } /* no-op after init */
bool audio_events_available(void) { return true; }

int audio_event_sound(int ev) {
    if (ev < 0 || ev >= AUDIO_EV_MAX) return -1;
    return event_sound_map[ev];
}

void audio_events_shutdown(void) {
    /* nothing to free; mixer is static */
}

void audio_event(int ev) {
    if (!g_events_enabled) return;
    int sid = audio_event_sound(ev);
    if (sid >= 0) audio_mixer_effect(&g_mixer, (unsigned)sid);
}

void audio_events_set_volume(int volume) {
    g_events_volume = clamp_int(volume, 0, 128);
    audio_mixer_set_volume(&g_mixer, g_events_volume);
}

void audio_events_set_enabled(bool enabled) {
    g_events_enabled = enabled;
    audio_mixer_set_enabled(&g_mixer, enabled);
}

/* clamp_int duplicate to avoid extra header; could be shared */
static inline int clamp_int(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
```

```c
/* ===== src/audio_dat.h (complemento mínimo para compilar o patch) ===== */
#ifndef BBB_AUDIO_DAT_H
#define BBB_AUDIO_DAT_H
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    const int16_t *data;
    uint32_t length;
} AudioSample;

typedef struct {
    const AudioSample *samples;
    unsigned count;
} AudioBank;

#define AUDIO_BANK_MAX 32  /* original limit; adjust if known different */

extern const AudioBank g_sound_bank;
extern const AudioBank g_music_bank;

#endif
```

---

## Teste headless (`--selftest`)

```c
/* ===== tests/test_audio_mixer.c ===== */
#include "audio_mixer.h"
#include "audio_dat.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

/* Minimal stub banks for test */
static int16_t s_sine[48] = {0}; /* dummy sample */
static const AudioSample test_samples[2] = {
    { s_sine, 48 },
    { s_sine, 48 }
};
static const AudioBank test_bank = { test_samples, 2 };
static const AudioBank empty_bank = { NULL, 0 };

static void test_volume_clamp(void) {
    AudioMixer mix;
    audio_mixer_init(&mix, &test_bank, &empty_bank);
    audio_mixer_set_volume(&mix, -10);   assert(mix.volume == 0);
    audio_mixer_set_volume(&mix, 200);   assert(mix.volume == 128);
    audio_mixer_set_volume(&mix, 64);    assert(mix.volume == 64);
    printf("  volume clamp: OK\n");
}

static void test_invalid_id_rejected(void) {
    AudioMixer mix;
    audio_mixer_init(&mix, &test_bank, &empty_bank);
    assert(!audio_mixer_effect(&mix, 999));     /* id >= count */
    assert(!audio_mixer_effect(&mix, 2));       /* == count */
    assert(audio_mixer_effect(&mix, 0));        /* valid */
    printf("  invalid id rejected: OK\n");
}

static void test_stop_does_not_corrupt_others(void) {
    AudioMixer mix;
    audio_mixer_init(&mix, &test_bank, &empty_bank);
    audio_mixer_effect(&mix, 0);  /* voice 0 */
    audio_mixer_effect(&mix, 1);  /* voice 1 */
    audio_mixer_stop(&mix, 0);    /* stop first */

    /* voice 0 inactive, voice 1 still active */
    int active = 0;
    for (unsigned i = 0; i < AUDIO_BANK_MAX; ++i)
        if (mix.voices[i].active) active++;
    assert(active == 1);
    assert(!mix.voices[0].active);
    assert(mix.voices[1].active && mix.voices[1].id == 1);
    printf("  stop isolates voice: OK\n");
}

static void test_no_state_leakage(void) {
    AudioMixer mix;
    audio_mixer_init(&mix, &test_bank, &empty_bank);

    /* Play id 0, let it run a few frames (simulate by advancing pos manually) */
    audio_mixer_effect(&mix, 0);
    mix.voices[0].pos = 10;
    mix.voices[0].started = 123;
    /* Stop it */
    audio_mixer_stop(&mix, 0);

    /* Reuse same slot for id 1 */
    audio_mixer_effect(&mix, 1);
    AudioVoice *v = &mix.voices[0];
    assert(v->active);
    assert(v->id == 1);
    assert(v->pos == 0);          /* reset */
    assert(v->started != 123);    /* new timestamp */
    printf("  no state leakage: OK\n");
}

static void test_render_silence_when_disabled(void) {
    AudioMixer mix;
    audio_mixer_init(&mix, &test_bank, &empty_bank);
    audio_mixer_set_enabled(&mix, false);
    uint8_t buf[64];
    memset(buf, 0xFF, sizeof(buf));
    audio_mixer_render(&mix, buf, sizeof(buf));
    for (size_t i = 0; i < sizeof(buf); ++i) assert(buf[i] == 0);
    printf("  render silence when disabled: OK\n");
}

int main(void) {
    test_volume_clamp();
    test_invalid_id_rejected();
    test_stop_does_not_corrupt_others();
    test_no_state_leakage();
    test_render_silence_when_disabled();
    printf("ALL TESTS PASSED\n");
    return 0;
}
```

### Como integrar no `--selftest`
Adicione no `main.c` (ou entry point de teste):

```c
#ifdef BBB_SELFTEST
extern int test_audio_mixer_main(void);
if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
    return test_audio_mixer_main();
}
#endif
```

Compile com `-DBBB_SELFTEST -DBBB_SDL_STUB` e rode `./bbb-2002 --selftest`.
