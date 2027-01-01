#include "ranking.h"
#include "game.h"

#include <stddef.h>
#include <stdlib.h>

typedef struct {
    int participant_id;
    int day;
} RankingElimination;

static RankingElimination *eliminations = NULL;
static size_t elimination_count = 0;
static size_t elimination_capacity = 0;
static int winner_id = -1;

static void reset_state(void) {
    free(eliminations);
    eliminations = NULL;
    elimination_count = 0;
    elimination_capacity = 0;
    winner_id = -1;
}

bool ranking_init(void) {
    reset_state();
    return true;
}

void ranking_shutdown(void) {
    reset_state();
}

void ranking_clear(void) {
    reset_state();
}

static bool is_eliminated(int participant_id) {
    size_t i;

    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            return true;
        }
    }
    return false;
}

bool ranking_record_elimination(int participant_id, int day) {
    RankingElimination *tmp;
    size_t new_capacity;

    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (day < 0) {
        return false;
    }
    if (winner_id == participant_id) {
        return false;
    }
    if (is_eliminated(participant_id)) {
        return false;
    }

    if (elimination_count == elimination_capacity) {
        if (elimination_capacity == 0) {
            new_capacity = 8;
        } else {
            new_capacity = elimination_capacity * 2;
            if (new_capacity < elimination_capacity) {
                return false;
            }
        }
        if (new_capacity > (size_t)-1 / sizeof(*tmp)) {
            return false;
        }
        tmp = realloc(eliminations, new_capacity * sizeof(*tmp));
        if (tmp == NULL) {
            return false;
        }
        eliminations = tmp;
        elimination_capacity = new_capacity;
    }

    eliminations[elimination_count].participant_id = participant_id;
    eliminations[elimination_count].day = day;
    ++elimination_count;
    return true;
}

bool ranking_set_winner(int participant_id) {
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (winner_id != -1 && winner_id != participant_id) {
        return false; /* vencedor ja definido nao e trocado */
    }
    if (is_eliminated(participant_id)) {
        return false;
    }
    winner_id = participant_id;
    return true;
}

int ranking_winner(void) {
    return winner_id;
}

int ranking_count(void) {
    size_t total = elimination_count + (winner_id != -1 ? 1U : 0U);

    return (int)total;
}

int ranking_get_position(int participant_id) {
    size_t i;
    size_t reverse_index;

    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }
    if (winner_id == participant_id) {
        return 1;
    }
    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            reverse_index = elimination_count - 1U - i;
            if (winner_id != -1) {
                return (int)(2U + reverse_index);
            }
            return (int)(1U + reverse_index);
        }
    }
    return -1;
}

int ranking_elimination_day(int participant_id) {
    size_t i;

    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }
    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            return eliminations[i].day;
        }
    }
    return -1;
}
