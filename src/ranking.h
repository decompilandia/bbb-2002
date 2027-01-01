#ifndef BBB_RANKING_H
#define BBB_RANKING_H

#include <stdbool.h>

/*
 * Final season ranking.
 *
 * Position semantics:
 * - If a winner has been set, the winner is position 1.
 * - Eliminated participants follow in reverse elimination order, starting at
 *   position 2 for the last eliminated participant.
 * - If no winner has been set, eliminated participants are numbered from 1 in
 *   reverse elimination order, so the last eliminated participant is position 1.
 * - Unknown participants return -1 from ranking_get_position.
 */

bool ranking_init(void);
void ranking_shutdown(void);
void ranking_clear(void);
bool ranking_record_elimination(int participant_id, int day);
bool ranking_set_winner(int participant_id);
int ranking_winner(void);
int ranking_count(void);
int ranking_get_position(int participant_id);
int ranking_elimination_day(int participant_id);

#endif
