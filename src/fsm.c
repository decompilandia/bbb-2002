/* The live actor FSM shares Participant positions, Needs and walk targets.
 * There is no second, invisible set of characters. */
#include "fsm.h"
#include "game.h"
#include "autonomy.h"
#include <stddef.h>
#include <math.h>
static bool initialized;
static Needs defaults[GAME_MAX_PARTICIPANTS];
static Needs *live_needs;
bool fsm_init(void) {
    initialized = true; live_needs = defaults;
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&defaults[i]);
    autonomy_reset(); return true;
}
void fsm_bind_needs(Needs *needs) { live_needs = needs ? needs : defaults; }
void fsm_shutdown(void) { initialized = false; live_needs = defaults; }
void fsm_update(float dt) {
    GameState *g = game_get_state();
    if (!initialized || !g || g->paused || !isfinite(dt) || dt < 0.0f) return;
    int n = g->participant_count < GAME_MAX_PARTICIPANTS ? g->participant_count : GAME_MAX_PARTICIPANTS;
    for (int i = 0; i < n; i++)
        if (game_is_participant_active(i)) autonomy_actor_update(i, &live_needs[i], dt);
}
void fsm_handle_key(int key) { (void)key; }
void fsm_handle_mouse(int x, int y, bool pressed) { (void)x; (void)y; (void)pressed; }
const char *fsm_get_state_name(int state) {
    static const char *names[] = {"DEFAULT", "ELIMINATED", "WALK", "TALKING", "EAT", "SLEEP", "BATH", "SWIM", "EXERCISE", "COOKING", "SWEEPING", "DYING"};
    return state >= 0 && state < PARTICIPANT_STATE_COUNT ? names[state] : "UNKNOWN";
}
int fsm_get_character_state(int slot) {
    GameState *g = game_get_state();
    return g && slot >= 0 && slot < GAME_MAX_PARTICIPANTS && slot < g->participant_count ? (int)g->participants[slot].state : -1;
}
void fsm_get_character_pos(int slot, int *x, int *y) {
    GameState *g = game_get_state();
    if (!g || slot < 0 || slot >= GAME_MAX_PARTICIPANTS || slot >= g->participant_count) return;
    if (x) *x = g->participants[slot].x;
    if (y) *y = g->participants[slot].y;
}
void fsm_run_simulation(int ticks) {
    if (ticks < 0) return;
    if (!initialized) fsm_init();
    for (int i = 0; i < ticks; i++) fsm_update(1.0f/60);
}
