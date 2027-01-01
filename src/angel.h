#ifndef BBB_ANGEL_H
#define BBB_ANGEL_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool angel_init(void);
void angel_shutdown(void);
void angel_clear(void);
bool angel_grant(int participant_id, int day);
int angel_get_holder(void);
int angel_get_day(void);
bool angel_has_immunity(int participant_id);
bool angel_use_immunity(int participant_id);
bool angel_is_used(void);

#ifdef __cplusplus
}
#endif

#endif /* BBB_ANGEL_H */
