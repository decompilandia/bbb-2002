#ifndef BBB_AUTONOMY_H
#define BBB_AUTONOMY_H
#include "needs.h"
/* Actor FSM: choose -> walk -> perform -> choose; all state is per actor. */
void autonomy_reset(void);
void autonomy_actor_update(int id, Needs *needs, float dt);
void autonomy_update(Needs *needs, float dt);
void autonomy_order(int id, int activity); /* 0 eat, 1 sleep, 2 bath, 3 talk, 4 pool */
void autonomy_walk(int id, int x, int y);
const char *autonomy_activity_name(int id);
#endif
