# rodada 31 - audio-eventos (nemotron)

TAREFA: modulo src/audio_events.c/.h ligando eventos do jogo (paredao formado, eliminacao, vencedor, clique, troca de dia) as funcoes de sound.h, com fallback silencioso no stub e tabela evento->som. API audio_event(int ev).

---

```c
/* ===== src/audio_events.h ===== */
#ifndef BBB_AUDIO_EVENTS_H
#define BBB_AUDIO_EVENTS_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Game event IDs */
typedef enum {
    AUDIO_EV_NONE = 0,
    AUDIO_EV_CLICK,              /* UI click */
    AUDIO_EV_DAY_CHANGE,         /* Troca de dia */
    AUDIO_EV_PAREDAO_FORMED,     /* Paredão formado */
    AUDIO_EV_ELIMINATION,        /* Eliminação */
    AUDIO_EV_WINNER,             /* Vencedor */
    AUDIO_EV_VOTE_CAST,          /* Voto computado */
    AUDIO_EV_PHASE_CHANGE,       /* Mudança de fase do dia */
    AUDIO_EV_MAX
} AudioEventID;

/* Initialize audio event system (loads sound mapping) */
bool audio_events_init(void);

/* Shutdown audio event system */
void audio_events_shutdown(void);

/* Trigger a game event -> plays mapped sound */
void audio_event(int ev);

/* Set master volume for event sounds (0-128) */
void audio_events_set_volume(int volume);

/* Enable/disable event sounds */
void audio_events_set_enabled(bool enabled);

#ifdef __cplusplus
}
#endif

#endif /* BBB_AUDIO_EVENTS_H */
```

```c
/* ===== src/audio_events.c ===== */
#include "audio_events.h"
#include "sound.h"
#include <stdlib.h>

/* Sound effect IDs from BBBSOUND.DAT (max 256) */
#define SND_CLICK           1
#define SND_DAY_CHANGE      2
#define SND_PAREDAO         3
#define SND_ELIMINATION     4
#define SND_WINNER          5
#define SND_VOTE            6
#define SND_PHASE_CHANGE    7

/* Event -> Sound ID mapping table */
static const uint8_t event_sound_map[AUDIO_EV_MAX] = {
    [AUDIO_EV_NONE]            = 0,
    [AUDIO_EV_CLICK]           = SND_CLICK,
    [AUDIO_EV_DAY_CHANGE]      = SND_DAY_CHANGE,
    [AUDIO_EV_PAREDAO_FORMED]  = SND_PAREDAO,
    [AUDIO_EV_ELIMINATION]     = SND_ELIMINATION,
    [AUDIO_EV_WINNER]          = SND_WINNER,
    [AUDIO_EV_VOTE_CAST]       = SND_VOTE,
    [AUDIO_EV_PHASE_CHANGE]    = SND_PHASE_CHANGE,
};

static bool events_initialized = false;
static bool events_enabled = true;
static int events_volume = 100;  /* 0-128 */

bool audio_events_init(void)
{
    if (events_initialized) return true;
    
    /* sound_init() handles stub fallback internally */
    if (!sound_init()) {
        return false;
    }
    
    /* Pre-load event sound effects (IDs 1-7) */
    /* In stub mode (-DBBB_SDL_STUB), sound_load_effect returns 0 silently */
    for (int i = 1; i <= 7; i++) {
        sound_load_effect(i, NULL, 0);  /* Data loaded from BBBSOUND.DAT by sound.c */
    }
    
    sound_set_master_volume(events_volume);
    events_initialized = true;
    return true;
}

void audio_events_shutdown(void)
{
    if (!events_initialized) return;
    sound_shutdown();
    events_initialized = false;
}

void audio_event(int ev)
{
    if (!events_initialized || !events_enabled) return;
    if (ev < 0 || ev >= AUDIO_EV_MAX) return;
    
    uint8_t snd_id = event_sound_map[ev];
    if (snd_id == 0) return;
    
    /* Play effect at configured volume (sound.c clamps volume) */
    sound_play_effect(snd_id, events_volume);
}

void audio_events_set_volume(int volume)
{
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    events_volume = volume;
    if (events_initialized) {
        sound_set_master_volume(volume);
    }
}

void audio_events_set_enabled(bool enabled)
{
    events_enabled = enabled;
}
```

**Integração (≤10 linhas):**
1. Inclua `audio_events.h` nos módulos que disparam eventos (ex: `game.c`, `ui.c`).
2. Chame `audio_events_init()` em `main()` após `sound_init()`.
3. Em `game_advance_day()`: `audio_event(AUDIO_EV_DAY_CHANGE);`
4. Em `game_start_voting()`: `audio_event(AUDIO_EV_PAREDAO_FORMED);`
5. Em `game_resolve_elimination()`: `audio_event(AUDIO_EV_ELIMINATION);`
6. Em `game_simulate_week()` ao finalizar: `audio_event(AUDIO_EV_WINNER);`
7. Em cliques de UI: `audio_event(AUDIO_EV_CLICK);`
8. Em `game_advance_phase()`: `audio_event(AUDIO_EV_PHASE_CHANGE);`
9. Chame `audio_events_shutdown()` no encerramento.
10. Compile com `-DBBB_SDL_STUB` para modo headless sem áudio (fallback silencioso automático).
