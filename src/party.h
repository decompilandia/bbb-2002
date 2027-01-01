#ifndef BBB_PARTY_H
#define BBB_PARTY_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool party_init(void);
void party_shutdown(void);

bool party_start(int day, int theme);
void party_end(void);

bool party_is_active(void);
int party_get_day(void);
int party_get_theme(void);

const char *party_theme_name(int theme);

bool party_add_guest(int participant_id);
int party_guest_count(void);
bool party_has_guest(int participant_id);

float party_fun_bonus(int participant_id);

#ifdef __cplusplus
}
#endif

#endif /* BBB_PARTY_H */
