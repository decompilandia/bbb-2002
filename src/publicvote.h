#ifndef BBB_PUBLICVOTE_H
#define BBB_PUBLICVOTE_H

#include <stdbool.h>
#include <stdint.h>

bool publicvote_init(void);
void publicvote_shutdown(void);
void publicvote_clear(void);
bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights);
int publicvote_count(void);
int publicvote_percent(int participant_id);
int publicvote_eliminated(void);

#endif
