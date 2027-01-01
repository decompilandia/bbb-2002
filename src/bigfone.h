#ifndef BBB_BIGFONE_H
#define BBB_BIGFONE_H

#include <stdbool.h>
#include <stddef.h>

bool bigfone_init(void);
void bigfone_shutdown(void);
void bigfone_clear(void);
bool bigfone_ring(int day, int hour, int message_id);
bool bigfone_is_ringing(void);
int bigfone_answer(int participant_id);
int bigfone_last_answerer(void);
int bigfone_ring_count(void);
int bigfone_message_count(void);
const char *bigfone_message_text(int message_id);

#endif
