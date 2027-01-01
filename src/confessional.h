#ifndef BBB_CONFESSIONAL_H
#define BBB_CONFESSIONAL_H

#include <stdbool.h>

/* Original STRINGS ID 413 ("Falar com o Público") is the only string tied to
 * the Confessionário hotspot (house_objects.c object 13363, action 413) and
 * the original FSM state CONFESS (autonomy.c action 413). BBB.DAT [STRINGS]
 * has 313 entries (IDs 0..470) and no diary/confession prose. */
#define CONFESSIONAL_STRING_ID 413

const char *confessional_text_for_action(int action_id);
bool confessional_record(int participant_id, int day, int hour, int mood);

#endif /* BBB_CONFESSIONAL_H */
