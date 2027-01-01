# frente 23 - audio-events-validacao (beam)

TAREFA: auditar eventos de audio: evento invalido recusado, fila/estado nao corrompe apos evento invalido. Patch + teste.

---

## Auditoria curta (segundo os headers)

Os headers expõem um ciclo de vida (`init`, `start`, `available`, `shutdown`), consulta de mapeamento (`audio_event_sound`), disparo (`audio_event`), volume e habilitação. O mixer possui vozes, faixa musical, posição, frames, volume, curva de ganho e estado `enabled`. O que **não** está evidenciado nos headers fornecidos: definições de `AudioBank`/loader (`audio_dat.h`), declarações de `sound.h`, tabela real de mapeamento `AudioEventID -> bank ID`, integração com SDL/callback de áudio e qualquer API de fila. Portanto, o patch abaixo valida e recusa evento inválido sem tocar no mixer, mantém o mapeamento como `-1` (não comprovado) e não fabrica comportamento original.

```c
#include "audio_events.h"
#include "audio_mixer.h"

#include <string.h>

static bool g_initialized = false;
static bool g_started = false;
static bool g_available = false;

static int g_volume = 128;
static bool g_enabled = true;

static AudioBank g_sound_bank;
static AudioBank g_music_bank;
static AudioMixer g_mixer;

static int clamp_volume(int volume)
{
    if (volume < 0) return 0;
    if (volume > 128) return 128;
    return volume;
}

bool audio_events_init(void)
{
    if (g_initialized) return true;

    memset(&g_sound_bank, 0, sizeof(g_sound_bank));
    memset(&g_music_bank, 0, sizeof(g_music_bank));
    memset(&g_mixer, 0, sizeof(g_mixer));

    g_volume = 128;
    g_enabled = true;
    g_initialized = true;
    return true;
}

bool audio_events_start(void)
{
    if (!g_initialized && !audio_events_init()) return false;
    if (g_started) return g_available;

    audio_mixer_init(&g_mixer, &g_sound_bank, &g_music_bank);
    g_mixer.volume = g_volume;
    g_mixer.enabled = g_enabled;

    g_started = true;
    g_available = true;
    return true;
}

bool audio_events_available(void)
{
    return g_available;
}

int audio_event_sound(int ev)
{
    /* A tabela real de bank IDs nao esta evidenciada nos headers fornecidos. */
    if (ev <= AUDIO_EV_NONE || ev >= AUDIO_EV_MAX) return -1;
    return -1;
}

void audio_events_shutdown(void)
{
    g_available = false;
    g_started = false;
    g_initialized = false;
}

void audio_event(int ev)
{
    int sound_id;

    if (!g_started || !g_available || !g_enabled) return;
    if (ev <= AUDIO_EV_NONE || ev >= AUDIO_EV_MAX) return;

    sound_id = audio_event_sound(ev);
    if (sound_id < 0) return;

    audio_mixer_effect(&g_mixer, (unsigned)sound_id);
}

void audio_events_set_volume(int volume)
{
    g_volume = clamp_volume(volume);
    if (g_started) g_mixer.volume = g_volume;
}

void audio_events_set_enabled(bool enabled)
{
    g_enabled = enabled;
    if (g_started) g_mixer.enabled = enabled;
}

bool audio_events_selftest(void)
{
    bool ok = true;

    audio_events_shutdown();
    ok &= audio_events_init();
    ok &= audio_events_start();
    ok &= audio_events_available();

    audio_events_set_volume(1000);
    ok &= (g_mixer.volume == 128);

    audio_events_set_volume(64);
    ok &= (g_mixer.volume == 64);

    /* Eventos invalidos devem ser recusados sem corromper estado/disponibilidade. */
    audio_event(AUDIO_EV_NONE);
    audio_event(-1);
    audio_event(AUDIO_EV_MAX);
    audio_event(AUDIO_EV_MAX + 100);

    ok &= audio_events_available();
    ok &= (audio_event_sound(AUDIO_EV_NONE) == -1);
    ok &= (audio_event_sound(-999) == -1);
    ok &= (audio_event_sound(AUDIO_EV_MAX) == -1);

    /* Evento valido nao derruba a disponibilidade. */
    audio_event(AUDIO_EV_CLICK);
    ok &= audio_events_available();

    /* Desabilitado: o disparo nao deve alterar o mixer. */
    audio_events_set_enabled(false);
    audio_event(AUDIO_EV_CLICK);
    ok &= !g_mixer.enabled;
    audio_events_set_enabled(true);
    ok &= g_mixer.enabled;

    audio_events_shutdown();
    ok &= !audio_events_available();

    return ok;
}
```
