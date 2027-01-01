# src/audio_events.c (revisado completo)

**Onde colar:** substitua integralmente `src/audio_events.c` (arquivo único, 10 linhas de diff: apague o antigo, cole este).

```c
/* ===== src/audio_events.c ===== */
#include "audio_events.h"
#include "audio_mixer.h"
#include "audio_dat.h"
#include <assert.h>
#include <string.h>

/* Extended event IDs (internal; original enum in audio_events.h unchanged) */
typedef enum {
    AUDIO_EV_INT_NONE = 0,
    AUDIO_EV_INT_CLICK = AUDIO_EV_CLICK,
    AUDIO_EV_INT_DAY_CHANGE = AUDIO_EV_DAY_CHANGE,
    AUDIO_EV_INT_PAREDAO_FORMED = AUDIO_EV_PAREDAO_FORMED,
    AUDIO_EV_INT_ELIMINATION = AUDIO_EV_ELIMINATION,
    AUDIO_EV_INT_WINNER = AUDIO_EV_WINNER,
    AUDIO_EV_INT_VOTE_CAST = AUDIO_EV_VOTE_CAST,
    AUDIO_EV_INT_PHASE_CHANGE = AUDIO_EV_PHASE_CHANGE,
    /* Missing events inferred from gameplay spec (inferencia) */
    AUDIO_EV_INT_LIDER = 8,
    AUDIO_EV_INT_FESTA = 9,
    AUDIO_EV_INT_BIGFONE = 10,
    AUDIO_EV_INT_ANJO = 11,
    AUDIO_EV_INT_MAX
} AudioEventID_Int;

/* Sound bank IDs from BBBSOUND.DAT (inferencia - original DAT indices not documented in headers) */
/* These are best-guess mappings based on typical BBB 2002 sound design; adjust when DAT is audited. */
static const struct {
    AudioEventID_Int ev;
    int sound_id;           /* BBBSOUND.DAT index (0-255), -1 = no mapping */
    const char *desc;
} g_audio_map[] = {
    { AUDIO_EV_INT_CLICK,           10, "UI click / botão" },
    { AUDIO_EV_INT_DAY_CHANGE,      11, "Troca de dia (sino/transição)" },
    { AUDIO_EV_INT_PAREDAO_FORMED,  12, "Paredão formado (tensão)" },
    { AUDIO_EV_INT_ELIMINATION,     13, "Eliminação (som dramático)" },
    { AUDIO_EV_INT_WINNER,          14, "Vencedor (fanfarra)" },
    { AUDIO_EV_INT_VOTE_CAST,       15, "Voto computado (confirmação)" },
    { AUDIO_EV_INT_PHASE_CHANGE,    16, "Mudança de fase (manhã/tarde/noite)" },
    { AUDIO_EV_INT_LIDER,           17, "Líder da semana (coroa/trompete)" },      /* (inferencia) */
    { AUDIO_EV_INT_FESTA,           18, "Festa (música curta/loop)" },             /* (inferencia) */
    { AUDIO_EV_INT_BIGFONE,         19, "Big Fone (telefone tocando)" },           /* (inferencia) */
    { AUDIO_EV_INT_ANJO,            20, "Anjo (som angelical/sino)" },             /* (inferencia) */
    { AUDIO_EV_INT_MAX,             -1, "Sentinel" }
};

static AudioMixer *g_mixer = NULL;
static bool g_enabled = true;
static int g_volume = 100; /* 0-100 original curve; API accepts 0-128 */

bool audio_events_init(void) {
    /* Banks are loaded by main via audio_dat_load(); mixer init happens in audio_events_start */
    return true;
}

bool audio_events_start(void) {
    extern const AudioBank g_sound_bank;
    extern const AudioBank g_music_bank;
    static AudioMixer mixer;
    audio_mixer_init(&mixer, &g_sound_bank, &g_music_bank);
    g_mixer = &mixer;
    audio_events_set_volume(g_volume);
    audio_events_set_enabled(g_enabled);
    return true;
}

bool audio_events_available(void) {
    return g_mixer != NULL;
}

int audio_event_sound(int ev) {
    if (ev < 0 || ev >= AUDIO_EV_INT_MAX) return -1;
    for (size_t i = 0; i < sizeof(g_audio_map)/sizeof(g_audio_map[0]); ++i) {
        if (g_audio_map[i].ev == ev) return g_audio_map[i].sound_id;
    }
    return -1;
}

void audio_event(int ev) {
    if (!g_enabled || !g_mixer) return; /* silent fallback in stub (g_mixer==NULL) */
    int sid = audio_event_sound(ev);
    if (sid >= 0) audio_mixer_effect(g_mixer, (unsigned)sid);
}

void audio_events_shutdown(void) {
    g_mixer = NULL;
}

void audio_events_set_volume(int volume) {
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    g_volume = volume * 100 / 128; /* API 0-128 -> original 0-100 curve */
    if (g_mixer) g_mixer->volume = g_volume;
}

void audio_events_set_enabled(bool enabled) {
    g_enabled = enabled;
    if (g_mixer) g_mixer->enabled = enabled;
}

/* ===== Self-test ===== */
#ifdef BBB_SELFTEST
#include <stdio.h>

static void test_audio_events_mapping(void) {
    /* Verify original enum values have mappings */
    assert(audio_event_sound(AUDIO_EV_CLICK)           == 10);
    assert(audio_event_sound(AUDIO_EV_DAY_CHANGE)      == 11);
    assert(audio_event_sound(AUDIO_EV_PAREDAO_FORMED)  == 12);
    assert(audio_event_sound(AUDIO_EV_ELIMINATION)     == 13);
    assert(audio_event_sound(AUDIO_EV_WINNER)          == 14);
    assert(audio_event_sound(AUDIO_EV_VOTE_CAST)       == 15);
    assert(audio_event_sound(AUDIO_EV_PHASE_CHANGE)    == 16);
    /* Verify extended events (inferencia) */
    assert(audio_event_sound(AUDIO_EV_INT_LIDER)   == 17);
    assert(audio_event_sound(AUDIO_EV_INT_FESTA)   == 18);
    assert(audio_event_sound(AUDIO_EV_INT_BIGFONE) == 19);
    assert(audio_event_sound(AUDIO_EV_INT_ANJO)    == 20);
    /* Out of range */
    assert(audio_event_sound(-1) == -1);
    assert(audio_event_sound(AUDIO_EV_INT_MAX) == -1);
    printf("audio_events mapping OK\n");
}

static void test_audio_events_lifecycle(void) {
    assert(audio_events_init() == true);
    assert(audio_events_start() == true);
    assert(audio_events_available() == true);
    audio_event(AUDIO_EV_CLICK); /* should not crash */
    audio_events_set_volume(64);
    audio_events_set_enabled(false);
    audio_event(AUDIO_EV_CLICK); /* muted */
    audio_events_set_enabled(true);
    audio_events_shutdown();
    assert(audio_events_available() == false);
    /* Silent fallback after shutdown */
    audio_event(AUDIO_EV_CLICK);
    printf("audio_events lifecycle OK\n");
}

int audio_events_selftest(void) {
    int failures = 0;
    /* mapping */
    bool ok = true;
    #define CHECK(expr) do { if (!(expr)) { ok = false; printf("FAIL: %s\n", #expr); } } while(0)
    CHECK(audio_event_sound(AUDIO_EV_CLICK) == 10);
    CHECK(audio_event_sound(AUDIO_EV_INT_LIDER) == 17);
    CHECK(audio_event_sound(AUDIO_EV_INT_MAX) == -1);
    if (!ok) failures++;
    /* lifecycle */
    ok = true;
    audio_events_init();
    CHECK(audio_events_start() == true);
    CHECK(audio_events_available() == true);
    audio_events_shutdown();
    CHECK(audio_events_available() == false);
    if (!ok) failures++;
    printf("audio_events_selftest: %s (%d falhas)\n", failures ? "FAIL" : "PASS", failures);
    return failures;
}
#endif /* BBB_SELFTEST */
```