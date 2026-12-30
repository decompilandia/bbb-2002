/*
 * BBB 2002 FSM Header
 * Finite State Machine for AI and social simulation
 */

#ifndef BBB_FSM_H
#define BBB_FSM_H

#include <stdbool.h>

/* Initialization and shutdown */
bool fsm_init(void);
void fsm_shutdown(void);

/* Main update loop (called from frame loop, equivalent to dispatch) */
void fsm_update(float dt);

/* Input handlers */
void fsm_handle_key(int keycode);
void fsm_handle_mouse(int x, int y, bool pressed);

/* State accessor */
const char *fsm_get_state_name(int state);

/* Character accessors (12 slots from decomp) */
int fsm_get_character_state(int slot);
void fsm_get_character_pos(int slot, int *x, int *y);

#endif /* BBB_FSM_H */
