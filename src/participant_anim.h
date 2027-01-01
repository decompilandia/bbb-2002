#ifndef BBB_PARTICIPANT_ANIM_H
#define BBB_PARTICIPANT_ANIM_H

#include <stdbool.h>

typedef enum {
    PARTICIPANT_ANIM_IDLE = 0,
    PARTICIPANT_ANIM_WALK = 1,
    PARTICIPANT_ANIM_SIT = 2,
    PARTICIPANT_ANIM_LIE_DOWN = 3,
    PARTICIPANT_ANIM_SWIM = 4,   /* STRING 469 "Nadando na piscina" */
    PARTICIPANT_ANIM_COOK = 5,
    PARTICIPANT_ANIM_TALK = 6,
    PARTICIPANT_ANIM_COUNT
} participant_anim_action_t;

/* Retorna índice do sprite (0..908) para ação+orientação(0..8)+tempo(segundos).
 * Reusa frames do banco original 909 sprites × 9 orientações. */
int participant_anim_frame(participant_anim_action_t action, int orientation, float time);

/* Número de frames cíclicos da ação (para looping). */
int participant_anim_frame_count(participant_anim_action_t action);

/* True se ação usa 9 orientações; false se frame único (ex.: deitado lateral). */
bool participant_anim_is_directional(participant_anim_action_t action);

/* Selftest: retorna nº de falhas (0 = sucesso), imprime PASS/FAIL por caso. */
int participant_anim_selftest(void);

#endif /* BBB_PARTICIPANT_ANIM_H */
