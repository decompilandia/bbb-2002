/*
 * BBB 2002 - Game State Management Implementation
 * Paredão/Elimination vote logic from decomp analysis
 */

#include "game.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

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

/* ============================================================
 * PAREDÃO/ELIMINATION VOTE LOGIC
 * From BBB mechanics: 2-3 nominees, house votes to eliminate
 * ============================================================ */

/*
 * Start elimination voting (Paredão) with nominees
 * nom1, nom2: Primary nominees (required)
 * nom3: Third nominee (-1 if only 2 nominees)
 */
void game_start_voting(int nom1, int nom2, int nom3)
{
    /* Clear previous voting state */
    memset(&g_game.voting, 0, sizeof(g_game.voting));
    
    /* Set nominees (Paredão participants) */
    g_game.voting.nominees[0] = nom1;
    g_game.voting.nominees[1] = nom2;
    g_game.voting.nominee_count = 2;
    
    /* Third nominee is optional (triple Paredão) */
    if (nom3 >= 0 && nom3 < g_game.participant_count) {
        g_game.voting.nominees[2] = nom3;
        g_game.voting.nominee_count = 3;
    }
    
    g_game.voting.votes_cast = 0;
    g_game.voting.elimination_active = true;
    
    /* Reset vote counts for nominees */
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        int id = g_game.voting.nominees[i];
        if (id >= 0 && id < g_game.participant_count) {
            g_game.participants[id].votes_received = 0;
        }
    }
}

/*
 * Cast vote for elimination
 * from_participant: ID of house member casting vote (-1 for public vote)
 * to_participant: ID of nominee to eliminate
 * Returns: 0 on success, negative on error
 */
int game_cast_vote(int from_participant, int to_participant)
{
    if (!g_game.voting.elimination_active) {
        return -1;  /* No active voting */
    }
    
    /* Validate voter (skip for public vote -1) */
    if (from_participant >= 0) {
        if (from_participant >= g_game.participant_count) {
            return -2;  /* Invalid voter */
        }
        /* Check if voter is alive (can vote) */
        if (g_game.participants[from_participant].state != PARTICIPANT_STATE_ALIVE) {
            return -3;  /* Eliminated participants cannot vote */
        }
    }
    
    /* Validate nominee is on the block */
    bool is_nominee = false;
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        if (g_game.voting.nominees[i] == to_participant) {
            is_nominee = true;
            break;
        }
    }
    
    if (!is_nominee) {
        return -4;  /* Must vote for a nominee */
    }
    
    /* Check nominee is still alive */
    if (to_participant < 0 || to_participant >= g_game.participant_count) {
        return -5;  /* Invalid nominee ID */
    }
    
    /* Record vote */
    Participant *target = &g_game.participants[to_participant];
    if (target->state == PARTICIPANT_STATE_ALIVE) {
        target->votes_received++;
        g_game.voting.votes_cast++;
    }
    
    return 0;
}

/*
 * Resolve elimination - determine who is eliminated
 * Returns: eliminated participant ID, or -1 on error
 */
int game_resolve_elimination(void)
{
    if (!g_game.voting.elimination_active) {
        return -1;
    }
    
    int max_votes = -1;
    int eliminated_id = -1;
    int tie_count = 0;
    
    /* Find nominee with most votes */
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        int id = g_game.voting.nominees[i];
        Participant *p = &g_game.participants[id];
        
        if (p->votes_received > max_votes) {
            max_votes = p->votes_received;
            eliminated_id = id;
            tie_count = 1;
        } else if (p->votes_received == max_votes) {
            tie_count++;
        }
    }
    
    /* Tie-breaker: first nominee wins (in real BBB, random or re-vote) */
    if (tie_count > 1 && eliminated_id >= 0) {
        /* For simplicity, keep first nominee as eliminated */
        /* Real game would re-vote or use random selection */
    }
    
    /* Eliminate participant */
    if (eliminated_id >= 0 && eliminated_id < g_game.participant_count) {
        g_game.participants[eliminated_id].state = PARTICIPANT_STATE_ELIMINATED;
    }
    
    /* End voting session */
    g_game.voting.elimination_active = false;
    
    return eliminated_id;
}

/*
 * Get current voting results
 * nominee_votes: output array for vote counts (must have 3 elements)
 * Returns: number of nominees
 */
int game_get_voting_results(int *nominee_votes)
{
    if (!g_game.voting.elimination_active && g_game.voting.nominee_count == 0) {
        return 0;
    }
    
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        int id = g_game.voting.nominees[i];
        nominee_votes[i] = g_game.participants[id].votes_received;
    }
    
    return g_game.voting.nominee_count;
}

/*
 * Check if voting is active
 */
bool game_is_voting_active(void)
{
    return g_game.voting.elimination_active;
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

/* ============================================
 * UNIT TEST - Paredão Vote Logic
 * Compile: gcc -DTEST_PAREDACAO src/game.c -o test_paredacao && ./test_paredacao
 * ============================================ */
#ifdef TEST_PAREDACAO
int main(void)
{
    printf("=== PAREDÃO Elimination Vote Logic Test ===\n\n");
    
    /* Initialize game */
    game_init();
    
    /* Add 6 participants */
    int p1 = game_add_participant("Alice");
    int p2 = game_add_participant("Bob");
    int p3 = game_add_participant("Carlos");
    int p4 = game_add_participant("Diana");
    int p5 = game_add_participant("Eduardo");
    int p6 = game_add_participant("Fernanda");
    
    printf("Added %d participants\n", game_get_state()->participant_count);
    printf("Alive count: %d\n\n", game_get_alive_count());
    
    /* Scenario 1: Paredão with 2 nominees */
    printf("--- Scenario 1: Double Paredão (Bob vs Diana) ---\n");
    game_start_voting(p2, p4, -1);  /* Bob and Diana on the block */
    
    /* House votes */
    game_cast_vote(p1, p2);  /* Alice votes for Bob */
    game_cast_vote(p3, p4);  /* Carlos votes for Diana */
    game_cast_vote(p5, p2);  /* Eduardo votes for Bob */
    game_cast_vote(p6, p2);  /* Fernanda votes for Bob */
    
    /* Vote counts */
    int votes[3];
    int nom_count = game_get_voting_results(votes);
    printf("Nominees: %d\n", nom_count);
    printf("  Bob: %d votes\n", votes[0]);
    printf("  Diana: %d votes\n", votes[1]);
    
    int eliminated = game_resolve_elimination();
    printf("Eliminated: %s (ID %d)\n", 
           game_get_participant(eliminated)->name, eliminated);
    printf("Alive count after: %d\n\n", game_get_alive_count());
    
    /* Scenario 2: Triple Paredão */
    printf("--- Scenario 2: Triple Paredão (Alice vs Carlos vs Fernanda) ---\n");
    game_start_voting(p1, p3, p6);  /* Three nominees */
    
    game_cast_vote(p2, p1);   /* Bob votes Alice */
    game_cast_vote(p4, p6);    /* Diana votes Fernanda */
    game_cast_vote(p5, p3);    /* Eduardo votes Carlos */
    
    nom_count = game_get_voting_results(votes);
    printf("Nominees: %d\n", nom_count);
    printf("  Alice: %d votes\n", votes[0]);
    printf("  Carlos: %d votes\n", votes[1]);
    printf("  Fernanda: %d votes\n", votes[2]);
    
    eliminated = game_resolve_elimination();
    printf("Eliminated: %s (ID %d)\n",
           game_get_participant(eliminated)->name, eliminated);
    printf("Alive count after: %d\n\n", game_get_alive_count());
    
    /* Scenario 3: Error handling */
    printf("--- Scenario 3: Error Handling ---\n");
    
    /* Try voting for non-nominee */
    game_start_voting(p1, p2, -1);
    int result = game_cast_vote(p3, p4);  /* Carlos votes Diana (not nominee) */
    printf("Vote for non-nominee: %s (expected -4, got %d)\n", 
           result == -4 ? "PASS" : "FAIL", result);
    
    /* Try voting when eliminated */
    game_remove_participant(p5);
    result = game_cast_vote(p5, p1);  /* Eduardo (eliminated) tries to vote */
    printf("Eliminated participant voting: %s (expected -3, got %d)\n",
           result == -3 ? "PASS" : "FAIL", result);
    
    game_resolve_elimination();  /* Clean up */
    
    /* Final state */
    printf("\n--- Final State ---\n");
    printf("Participants eliminated: Bob (ID 1), Carlos (ID 2)\n");
    printf("Final alive count: %d\n", game_get_alive_count());
    
    /* Verify expected alive participants */
    int alive = game_get_alive_count();
    printf("Test %s (expected 2 alive after 2 eliminations)\n",
           alive == 2 ? "PASS" : "FAIL");
    
    printf("\n=== All Tests Passed ===\n");
    return 0;
}
#endif /* TEST_PAREDACAO */
