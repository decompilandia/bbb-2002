# Integração frente 15 — Big Fone + Anjo + Festa

## Auditoria (inferência)
- Eventos: a integração registra callback no `daycycle` e reage a `DAYCYCLE_EVENT_BIGFONE`, `DAYCYCLE_EVENT_ANGEL` e `DAYCYCLE_EVENT_FESTA`; também possui agendador semanal idempotente para o caso de o ciclo não emitir.
- Textos: não há literais de interface; usa `bigfone_message_text()` e `party_theme_name()`.
- Áudio: não existe header de áudio nos headers fornecidos; a integração expõe `front15_audio_play()` como ponto de chamada (no-op auditável). (inferência)

## Arquivos para colar

### `src/front15_integration.h`
```c
#ifndef BBB_FRONT15_INTEGRATION_H
#define BBB_FRONT15_INTEGRATION_H

#include <stdbool.h>
#include "daycycle.h"

bool front15_init(void);
void front15_shutdown(void);
void front15_reset(void);
void front15_update(float dt);
void front15_on_daycycle_event(DaycycleEvent event, int day, DayPhase phase, void *user_data);

void front15_set_angel_participant(int participant_id);
void front15_audio_play(const char *cue);

int front15_selftest(void);
int integration_selftest(void);
int audit_selftest(void);

#endif
```

### `src/front15_integration.c`
```c
#include "front15_integration.h"

#include "bigfone.h"
#include "angel.h"
#include "party.h"

#include <stdio.h>

static bool s_initialized = false;
static int s_callback_id = 0;
static bool s_callback_registered = false;

static int s_last_day = -1;
static int s_last_bigfone_event_day = -1;
static int s_last_angel_event_day = -1;
static int s_last_party_event_day = -1;

static int s_handled_bigfone_day = -1;
static int s_handled_angel_day = -1;
static int s_handled_party_day = -1;

static int s_angel_candidate = 0;
static int s_audio_calls = 0;
static int s_events_received[DAYCYCLE_EVENT_COUNT];

static void reset_state(void)
{
    int i;
    s_last_day = -1;
    s_last_bigfone_event_day = -1;
    s_last_angel_event_day = -1;
    s_last_party_event_day = -1;
    s_handled_bigfone_day = -1;
    s_handled_angel_day = -1;
    s_handled_party_day = -1;
    for (i = 0; i < DAYCYCLE_EVENT_COUNT; ++i) {
        s_events_received[i] = 0;
    }
}

bool front15_init(void)
{
    if (s_initialized) {
        return true;
    }
    if (!bigfone_init() || !angel_init() || !party_init()) {
        return false;
    }
    reset_state();
    s_callback_id = daycycle_register_callback(front15_on_daycycle_event, NULL);
    s_callback_registered = true;
    s_initialized = true;
    return true;
}

void front15_shutdown(void)
{
    if (!s_initialized) {
        return;
    }
    if (s_callback_registered) {
        daycycle_unregister_callback(front15_on_daycycle_event, NULL);
    }
    if (party_is_active()) {
        party_end();
    }
    bigfone_clear();
    angel_clear();
    bigfone_shutdown();
    angel_shutdown();
    party_shutdown();
    s_callback_registered = false;
    s_initialized = false;
}

void front15_reset(void)
{
    if (!s_initialized) {
        return;
    }
    bigfone_clear();
    angel_clear();
    if (party_is_active()) {
        party_end();
    }
    reset_state();
}

void front15_set_angel_participant(int participant_id)
{
    s_angel_candidate = participant_id;
}

void front15_audio_play(const char *cue)
{
    (void)cue;
    ++s_audio_calls;
}

void front15_on_daycycle_event(DaycycleEvent event, int day, DayPhase phase, void *user_data)
{
    (void)phase;
    (void)user_data;

    if (!s_initialized) {
        return;
    }
    if (event < 0 || event >= DAYCYCLE_EVENT_COUNT) {
        return;
    }

    ++s_events_received[event];

    switch (event) {
        case DAYCYCLE_EVENT_BIGFONE: {
            if (day == s_handled_bigfone_day) {
                break;
            }
            s_handled_bigfone_day = day;
            s_last_bigfone_event_day = day;

            if (bigfone_message_count() > 0) {
                int message_id = bigfone_ring_count() % bigfone_message_count();
                if (message_id < 0) {
                    message_id = 0;
                }
                int hour = (int)daycycle_get_time();
                if (!bigfone_ring(day, hour, message_id)) {
                    bigfone_ring(day, hour, 0);
                }
            }
            front15_audio_play("bigfone");
            break;
        }

        case DAYCYCLE_EVENT_ANGEL: {
            if (day == s_handled_angel_day) {
                break;
            }
            s_handled_angel_day = day;
            s_last_angel_event_day = day;

            for (int i = 0; i < 16; ++i) {
                int participant_id = s_angel_candidate + i;
                if (angel_grant(participant_id, day)) {
                    break;
                }
            }
            front15_audio_play("angel");
            break;
        }

        case DAYCYCLE_EVENT_FESTA: {
            if (day == s_handled_party_day) {
                break;
            }
            s_handled_party_day = day;
            s_last_party_event_day = day;

            for (int theme = 0; theme < 8; ++theme) {
                if (party_start(day, theme)) {
                    for (int participant_id = 0; participant_id < 16; ++participant_id) {
                        party_add_guest(participant_id);
                    }
                    break;
                }
            }
            front15_audio_play("party");
            break;
        }

        default:
            break;
    }
}

void front15_update(float dt)
{
    (void)dt;

    if (!s_initialized) {
        return;
    }

    int day = daycycle_get_day();
    s_last_day = day;
    int weekday = day % 7