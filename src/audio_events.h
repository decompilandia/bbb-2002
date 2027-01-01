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
bool audio_events_start(void);
bool audio_events_available(void);
/* Original bank ID, or -1 where the original call site is unproven. */
int audio_event_sound(int ev);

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

/* Bridge the existing main's legacy mixer lifecycle in both build modes.
 * Include the old declarations first so these aliases cannot rewrite them. */
#include "sound.h"
#define sound_init() audio_events_start()
#define sound_shutdown() audio_events_shutdown()

#endif /* BBB_AUDIO_EVENTS_H */
