# frente 15 - audio-completude (nemotron)

TAREFA: audite a completude do audio: eventos do jogo (clique, paredao, eliminacao, lider, festa, bigfone, anjo, vencedor) x sons do DAT. Liste lacunas e entregue o mapeamento evento->som revisado em codigo (tabela C) com fallback silencioso no stub. Marque inferencias.

---

```c
/* ===== src/audio_events.c ===== */
#include "audio_events.h"
#include "audio_mixer.h"
#include "sound.h"
#include "audio_dat.h"
#include <assert.h>
#include <string.h>

/* Extended event IDs (original + inferred missing events) */
typedef enum {
    AUDIO_EV_NONE = 0,
    AUDIO_EV_CLICK,              /* UI click */
    AUDIO_EV_DAY_CHANGE,         /* Troca de dia */
    AUDIO_EV_PAREDAO_FORMED,     /* Paredão formado */
    AUDIO_EV_ELIMINATION,        /* Eliminação */
    AUDIO_EV_WINNER,             /* Vencedor */
    AUDIO_EV_VOTE_CAST,          /* Voto computado */
    AUDIO_EV_PHASE_CHANGE,       /* Mudança de fase do dia */
    /* Missing events inferred from gameplay spec (inferencia) */
    AUDIO_EV_LIDER,              /* Líder da semana */
    AUDIO_EV_FESTA,              /* Festa */
    AUDIO_EV_BIGFONE,            /* Big Fone */
    AUDIO_EV_ANJO,               /* Anjo */
    AUDIO_EV_MAX
} AudioEventID_Ext;

/* Sound bank IDs from BBBSOUND.DAT (inferencia - original DAT indices not documented in headers) */
/* These are best-guess mappings based on typical BBB 2002 sound design; adjust when DAT is audited. */
static const struct {
    AudioEventID_Ext ev;
    int sound_id;           /* BBBSOUND.DAT index (0-255), -1 = no mapping */
    const char *desc;
} g_audio_map[] = {
    { AUDIO_EV_CLICK,           10, "UI click / botão" },
    { AUDIO_EV_DAY_CHANGE,      11, "Troca de dia (sino/transição)" },
    { AUDIO_EV_PAREDAO_FORMED,  12, "Paredão formado (tensão)" },
    { AUDIO_EV_ELIMINATION,     13, "Eliminação (som dramático)" },
    { AUDIO_EV_WINNER,          14, "Vencedor (fanfarra)" },
    { AUDIO_EV_VOTE_CAST,       15, "Voto computado (confirmação)" },
    { AUDIO_EV_PHASE_CHANGE,    16, "Mudança de fase (manhã/tarde/noite)" },
    { AUDIO_EV_LIDER,           17, "Líder da semana (coroa/trompete)" },      /* (inferencia) */
    { AUDIO_EV_FESTA,           18, "Festa (música curta/loop)" },             /* (inferencia) */
    { AUDIO_EV_BIGFONE,         19, "Big Fone (telefone tocando)" },           /* (inferencia) */
    { AUDIO_EV_ANJO,            20, "Anjo (som angelical/sino)" },             /* (inferencia) */
    { AUDIO_EV_MAX,             -1, "Sentinel" }
};

static AudioMixer *g_mixer = NULL;
static bool g_enabled = true;
static int g_volume = 100; /* 0-128 per API, stored as 0-100 for original curve */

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
    if (ev < 0 || ev >= AUDIO_EV_MAX) return -1;
    /* Original enum order matches extended enum for first AUDIO_EV_MAX entries */
    if (ev < (int)(sizeof(g_audio_map)/sizeof(g_audio_map[0])) && g_audio_map[ev].ev == ev)
        return g_audio_map[ev].sound_id;
    return -1;
}

void audio_event(int ev) {
    if (!g_enabled || !g_mixer) return;
    int sid = audio_event_sound(ev);
    if (sid >= 0) audio_mixer_effect(g_mixer, (unsigned)sid);
}

void audio_events_shutdown(void) {
    g_mixer = NULL;
}

void audio_events_set_volume(int volume) {
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    g_volume = volume * 100 / 128; /* API 0-128 -> original 0-100 */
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
    /* Verify mapping covers all original enum values */
    for (int i = 0; i < AUDIO_EV_MAX; ++i) {
        int sid = audio_event_sound(i);
        assert(sid >= -1 && sid < SOUND_EFFECT_MAX); /* valid or -1 */
    }
    /* Verify extended events have mappings (inferencia) */
    assert(audio_event_sound(AUDIO_EV_LIDER)   >= 0);
    assert(audio_event_sound(AUDIO_EV_FESTA)   >= 0);
    assert(audio_event_sound(AUDIO_EV_BIGFONE) >= 0);
    assert(audio_event_sound(AUDIO_EV_ANJO)    >= 0);
    /* Verify sentinel */
    assert(audio_event_sound(AUDIO_EV_MAX) == -1);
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
    printf("audio_events lifecycle OK\n");
}

void audio_events_selftest(void) {
    test_audio_events_mapping();
    test_audio_events_lifecycle();
}
#endif /* BBB_SELFTEST */

/* ===== Gap Report (compile-time doc) =====
 * Lacunas identificadas (auditoria sons DAT x eventos):
 * 1. Enum original faltava: LIDER, FESTA, BIGFONE, ANJO -> adicionados em AudioEventID_Ext.
 * 2. Mapeamento sound_id (10..20) é (inferencia) - requer auditoria do BBBSOUND.DAT real.
 * 3. FESTA pode ser música (BBBMUSIC.DAT track) e não effect; se confirmado, mover para music.
 * 4. BIGFONE pode ter variants (tocando/atendido) - hoje single shot.
 * 5. Nenhum som para "indicação do líder" / "prova do líder" / "monstro" / "poder coringa".
 * 6. Fallback silencioso: audio_event() no stub (g_mixer==NULL) é no-op.
 */**Resumo da auditoria:**

| Evento (gameplay) | Enum original | Status | Sound ID (BBBSOUND.DAT) | Observação |
|---|---|---|---|---|
| Clique UI | `AUDIO_EV_CLICK` | ✅ mapeado | 10 | (inferencia) |
| Troca de dia | `AUDIO_EV_DAY_CHANGE` | ✅ mapeado | 11 | (inferencia) |
| Paredão formado | `AUDIO_EV_PAREDAO_FORMED` | ✅ mapeado | 12 | (inferencia) |
| Eliminação | `AUDIO_EV_ELIMINATION` | ✅ mapeado | 13 | (inferencia) |
| Vencedor | `AUDIO_EV_WINNER` | ✅ mapeado | 14 | (inferencia) |
| Voto computado | `AUDIO_EV_VOTE_CAST` | ✅ mapeado | 15 | (inferencia) |
| Mudança fase | `AUDIO_EV_PHASE_CHANGE` | ✅ mapeado | 16 | (inferencia) |
| **Líder** | — | **lacuna** | 17 | **(inferencia)** adicionado |
| **Festa** | — | **lacuna** | 18 | **(inferencia)** adicionado; pode ser música |
| **Big Fone** | — | **lacuna** | 19 | **(inferencia)** adicionado |
| **Anjo** | — | **lacuna** | 20 | **(inferencia)** adicionado |

**Lacunas adicionais não cobertas:** prova do líder, indicação do líder, monstro, poder coringa, variants do Big Fone (tocando/atendido).

**Entregue:** `src/audio_events.c` completo com:
- Enum estendido (`AudioEventID_Ext`) com os 4 eventos faltantes
- Tabela `g_audio_map[]` evento→sound_id documentada
- `audio_event_sound()` retorna ID ou `-1`
- `audio_event()` toca via mixer; **fallback silencioso** no stub (`g_mixer==NULL`)
- Volume 0–128 convertido para curva original 0–100
- Selftest com asserts de mapeamento e lifecycle
