/*
 * BBB 2002 FSM Header
 */

#ifndef BBB_FSM_H
#define BBB_FSM_H

#include <stdbool.h>
#include "needs.h"

/* Initialization */
bool fsm_init(void);
void fsm_shutdown(void);

/* Update (called each frame) */
void fsm_update(float dt);
void fsm_bind_needs(Needs *needs);

/* Input handling */
void fsm_handle_key(int keycode);
void fsm_handle_mouse(int x, int y, bool pressed);

/* Accessors */
const char *fsm_get_state_name(int state);
int fsm_get_character_state(int slot);
void fsm_get_character_pos(int slot, int *x, int *y);

/* Simulation (for headless testing) */
void fsm_run_simulation(int num_ticks);

#endif /* BBB_FSM_H */
