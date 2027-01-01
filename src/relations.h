/* src/relations.h */
#ifndef BBB_RELATIONS_H
#define BBB_RELATIONS_H

#include <stdbool.h>
#include <stdint.h>
#include "game.h"

#define RELATIONS_MAX_PARTICIPANTS GAME_MAX_PARTICIPANTS
#define RELATIONS_MIN_AFFINITY (-100)
#define RELATIONS_MAX_AFFINITY 100
#define RELATIONS_DEFAULT_AFFINITY 0
#define RELATIONS_ALLIANCE_THRESHOLD 50
#define RELATIONS_CONVERSATION_DELTA 5

typedef struct {
    int8_t affinity[RELATIONS_MAX_PARTICIPANTS][RELATIONS_MAX_PARTICIPANTS];
    bool allied[RELATIONS_MAX_PARTICIPANTS][RELATIONS_MAX_PARTICIPANTS];
    /* Zero means none; stored participant indices are offset by one. */
    uint8_t love[GAME_MAX_PARTICIPANTS];
    uint8_t conspiracy[GAME_MAX_PARTICIPANTS];
    uint8_t witnessed[GAME_MAX_PARTICIPANTS][GAME_MAX_PARTICIPANTS];
} Relations;

bool relations_init(void);
void relations_shutdown(void);
void relations_reset(void);

Relations *relations_get_state(void);

int relations_get_affinity(int a, int b);
void relations_set_affinity(int a, int b, int value);
void relations_add_affinity(int a, int b, int delta);
void relations_conversation(int a, int b, int amount);

int relations_vote_paredao(int voter, const int *nominees, int count);
int relations_choose_vote(int voter, const int *nominees, int count);
int relations_cast_vote(int voter, const int *nominees, int count);
int relations_cast_paredao_vote(int voter, const int *nominees, int count);

bool relations_form_alliance(int a, int b);
bool relations_are_allied(int a, int b);
void relations_break_alliance(int a, int b);

static inline void relations_talk(int a, int b) {
    relations_conversation(a, b, RELATIONS_CONVERSATION_DELTA);
}
static inline void relations_converse(int a, int b, int amount) {
    relations_conversation(a, b, amount);
}
static inline int relations_get(int a, int b) {
    return relations_get_affinity(a, b);
}
static inline void relations_increase_affinity(int a, int b, int delta) {
    relations_add_affinity(a, b, delta);
}
static inline int relations_vote(int voter, const int *nominees, int count) {
    return relations_vote_paredao(voter, nominees, count);
}

#endif /* BBB_RELATIONS_H */

