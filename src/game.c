/*
 * BBB 2002 - Game State Management Implementation
 * Skeleton from decomp/analysis: fsm-social.md, glm-modules.md
 */

#include "game.h"
#include <string.h>
#include <stdlib.h>

/* Global game state instance (singleton) */
static GameState g_game = {0};

/* Phase name strings */
static const char *phase_names[DAY_PHASE_COUNT] = {
    "Morning",
    "Afternoon",
    "Evening",
    "Night",
    "Elimination"
};

/*
 * Initialize game state system
 */
bool game_init(void)
{
    memset(&g_game, 0, sizeof(GameState));
    g_game.current_day = 1;
    g_game.current_phase = DAY_PHASE_MORNING;
    g_game.participant_count = 0;
    g_game.active_participant_id = -1;
    g_game.paused = false;
    return true;
}

/*
 * Shutdown game state
 */
void game_shutdown(void)
{
    memset(&g_game, 0, sizeof(GameState));
}

/*
 * Start new game
 */
void game_start_new(void)
{
    game_init();
}

/*
 * Update game logic per frame (from FSM_ST_* state machine)
 */
void game_update(float dt)
{
    (void)dt;
    
    if (g_game.paused) {
        return;
    }
    
    /* Stub: advance day tick (would integrate with FSM states) */
    g_game.day_tick++;
    
    /* Example: advance phase every 1000 ticks */
    if (g_game.day_tick >= 1000) {
        game_advance_phase();
        g_game.day_tick = 0;
    }
    
    /* Update participants (would call FSM for each) */
    for (int i = 0; i < g_game.participant_count; i++) {
        Participant *p = &g_game.participants[i];
        if (p->state == PARTICIPANT_STATE_ALIVE) {
            /* Stub: FSM would handle state transitions here */
        }
    }
}

/*
 * Advance to next day phase
 */
void game_advance_phase(void)
{
    g_game.current_phase = (DayPhase)((g_game.current_phase + 1) % DAY_PHASE_COUNT);
    
    if (g_game.current_phase == DAY_PHASE_ELIMINATION) {
        /* Would trigger elimination vote UI */
    }
}

/*
 * Advance to next day
 */
void game_advance_day(void)
{
    g_game.current_day++;
    g_game.current_phase = DAY_PHASE_MORNING;
    g_game.day_tick = 0;
    
    /* Increment days_in_game for each alive participant */
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            g_game.participants[i].days_in_game++;
        }
    }
}

/*
 * Add new participant
 */
int game_add_participant(const char *name)
{
    if (g_game.participant_count >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }
    
    Participant *p = &g_game.participants[g_game.participant_count];
    p->id = g_game.participant_count;
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->name[sizeof(p->name) - 1] = '\0';
    p->state = PARTICIPANT_STATE_ALIVE;
    p->room_id = 0;
    p->x = 0;
    p->y = 0;
    p->flags = 0;
    p->days_in_game = 0;
    p->votes_received = 0;
    p->stamina = 100;
    p->social = 50;
    
    g_game.participant_count++;
    return p->id;
}

/*
 * Remove participant (mark as eliminated)
 */
void game_remove_participant(int id)
{
    if (id < 0 || id >= g_game.participant_count) {
        return;
    }
    
    g_game.participants[id].state = PARTICIPANT_STATE_ELIMINATED;
}

/*
 * Get participant by ID
 */
Participant *game_get_participant(int id)
{
    if (id < 0 || id >= g_game.participant_count) {
        return NULL;
    }
    
    return &g_game.participants[id];
}

/*
 * Get count of alive participants
 */
int game_get_alive_count(void)
{
    int count = 0;
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            count++;
        }
    }
    return count;
}

/*
 * Get current day phase
 */
DayPhase game_get_phase(void)
{
    return g_game.current_phase;
}

/*
 * Get current day number
 */
int game_get_day(void)
{
    return g_game.current_day;
}

/*
 * Get phase name string
 */
const char *game_get_phase_name(DayPhase phase)
{
    if (phase >= DAY_PHASE_COUNT) {
        return "Unknown";
    }
    return phase_names[phase];
}

/*
 * Start elimination voting (from Big Brother mechanics)
 */
void game_start_voting(int nom1, int nom2, int nom3)
{
    g_game.voting.nominees[0] = nom1;
    g_game.voting.nominees[1] = nom2;
    g_game.voting.nominees[2] = nom3;
    g_game.voting.nominee_count = 3;
    g_game.voting.votes_cast = 0;
    g_game.voting.elimination_active = true;
}

/*
 * Cast vote for elimination
 */
int game_cast_vote(int from_participant, int to_participant)
{
    if (!g_game.voting.elimination_active) {
        return -1;
    }
    
    /* Validate nominee */
    bool is_nominee = false;
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        if (g_game.voting.nominees[i] == to_participant) {
            is_nominee = true;
            break;
        }
    }
    
    if (!is_nominee) {
        return -2;  /* Invalid vote target */
    }
    
    /* Increment vote count */
    Participant *target = game_get_participant(to_participant);
    if (target && target->state == PARTICIPANT_STATE_ALIVE) {
        target->votes_received++;
        g_game.voting.votes_cast++;
    }
    
    return 0;
}

/*
 * Resolve elimination - return eliminated participant ID
 */
int game_resolve_elimination(void)
{
    if (!g_game.voting.elimination_active) {
        return -1;
    }
    
    int max_votes = -1;
    int eliminated_id = -1;
    
    /* Find nominee with most votes */
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        int id = g_game.voting.nominees[i];
        Participant *p = game_get_participant(id);
        if (p && p->votes_received > max_votes) {
            max_votes = p->votes_received;
            eliminated_id = id;
        }
    }
    
    /* Eliminate participant */
    if (eliminated_id >= 0) {
        game_remove_participant(eliminated_id);
    }
    
    /* Reset voting state */
    g_game.voting.elimination_active = false;
    g_game.voting.nominee_count = 0;
    g_game.voting.votes_cast = 0;
    
    /* Clear vote counts */
    for (int i = 0; i < g_game.participant_count; i++) {
        g_game.participants[i].votes_received = 0;
    }
    
    return eliminated_id;
}

/*
 * Get global game state
 */
GameState *game_get_state(void)
{
    return &g_game;
}

/*
 * Check if participant is active
 */
bool game_is_participant_active(int id)
{
    if (id < 0 || id >= g_game.participant_count) {
        return false;
    }
    return g_game.participants[id].state == PARTICIPANT_STATE_ALIVE;
}
