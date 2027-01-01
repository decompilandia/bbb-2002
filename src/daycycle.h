/* src/daycycle.h */
#ifndef BBB_DAYCYCLE_H
#define BBB_DAYCYCLE_H

#include <stdbool.h>
#include "game.h"

typedef enum {
    DAYCYCLE_EVENT_LEADER_CHALLENGE = 0,
    DAYCYCLE_EVENT_NOMINATION,
    DAYCYCLE_EVENT_PAREDAO,
    DAYCYCLE_EVENT_ELIMINATION,
    /* Inferencia marcada: nenhuma string original prova estes eventos.
     * Os nomes internos nao sao texto de interface. */
    DAYCYCLE_EVENT_FESTA,
    DAYCYCLE_EVENT_BIGFONE,
    DAYCYCLE_EVENT_ANGEL,
    DAYCYCLE_EVENT_COUNT
} DaycycleEvent;

/* Aliases internos usados pelos nomes dos modulos. */
#define DAYCYCLE_EVENT_PARTY DAYCYCLE_EVENT_FESTA
#define DAYCYCLE_EVENT_ANJO DAYCYCLE_EVENT_ANGEL

typedef void (*DaycycleEventCallback)(DaycycleEvent event, int day, DayPhase phase, void *user_data);

bool daycycle_init(void);
void daycycle_shutdown(void);
void daycycle_reset(void);
void daycycle_restore(void);
void daycycle_update(float dt);

int daycycle_register_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_unregister_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_set_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_set_event_callback(DaycycleEventCallback cb, void *user_data);
void daycycle_emit(DaycycleEvent event);

DayPhase daycycle_get_phase(void);
int daycycle_get_day(void);
float daycycle_get_time(void);
float daycycle_get_day_time(void);
const char *daycycle_get_event_name(DaycycleEvent event);

#endif /* BBB_DAYCYCLE_H */
