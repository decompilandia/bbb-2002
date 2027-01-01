/*
 * BBB 2002 - Game State Management Implementation
 * Day cycle + weekly Paredão (elimination) schedule
 */

#include "game.h"
#include "roster.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#ifndef _WIN32
#include <unistd.h>
#endif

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

/* Day names for weekly schedule */
static const char *day_names[7] = {
    "Sunday",
    "Monday", 
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday"
};

/* Paredão occurs every Sunday (day 7, 14, 21, etc.) */
#define PAREDAO_DAY_INTERVAL 7

/* Ticks per phase (simulated time) */
#define TICKS_PER_PHASE 10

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
    g_game.active_participant_id = 0;
    static const int spawn[12][2] = {
        {267,145},{230,115},{345,134},{295,168},
        {165,115},{243,79},{200,103},{316,182},
        {372,203},{435,240},{200,205},{280,151}
    };
    for (int i = 0; i < 12; i++) {
        int id = game_add_participant(roster_get(i)->name);
        if (id >= 0) {
            g_game.participants[id].x = spawn[i][0];
            g_game.participants[id].y = spawn[i][1];
        }
    }
}

/*
 * Check if today is Paredão day (Sunday elimination)
 */
bool game_is_paredao_day(void)
{
    return game_get_day_of_week() == 0;
}

/*
 * Get day of week (0=Sunday, 6=Saturday)
 */
int game_get_day_of_week(void)
{
    return ((g_game.current_day + 1) % 7);
}

/*
 * Get day name
 */
const char *game_get_day_name(void)
{
    return day_names[game_get_day_of_week()];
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
    
    /* Advance day tick */
    g_game.day_tick++;
    
    /* Advance phase at regular intervals */
    if (g_game.day_tick >= TICKS_PER_PHASE) {
        game_advance_phase();
        g_game.day_tick = 0;
    }
}

/*
 * Advance to next day phase
 */
void game_advance_phase(void)
{
    DayPhase old_phase = g_game.current_phase;
    
    g_game.current_phase = (DayPhase)((g_game.current_phase + 1) % DAY_PHASE_COUNT);
    
    /* If wrapping back to Morning, advance day */
    if (g_game.current_phase == DAY_PHASE_MORNING && old_phase == DAY_PHASE_ELIMINATION) {
        game_advance_day();
    }
    
    /* Handle Elimination phase logic */
    if (g_game.current_phase == DAY_PHASE_ELIMINATION && game_is_paredao_day()) {
        /* Paredão elimination occurs on Sundays */
        /* Voting would be triggered by external logic calling game_start_voting() */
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
        if (g_game.participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
            g_game.participants[i].days_in_game++;
        }
    }
}

/*
 * Add new participant
 */
int game_add_participant(const char *name)
{
    if (!name || g_game.participant_count >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }
    
    Participant *p = &g_game.participants[g_game.participant_count];
    p->id = g_game.participant_count;
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->name[sizeof(p->name) - 1] = '\0';
    p->state = PARTICIPANT_STATE_ALIVE;
    p->room_id = 1; /* Sala, on the original house floor. */
    p->x = 244 + (p->id % 4) * 18;
    p->y = 135 + (p->id / 4) * 17;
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
    if (id < 0 || id >= g_game.participant_count || id >= GAME_MAX_PARTICIPANTS) {
        return;
    }
    
    g_game.participants[id].state = PARTICIPANT_STATE_ELIMINATED;
}

/*
 * Get participant by ID
 */
Participant *game_get_participant(int id)
{
    if (id < 0 || id >= g_game.participant_count || id >= GAME_MAX_PARTICIPANTS) {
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
        if (g_game.participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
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
 * Weekly elimination occurs on Sundays (day 7, 14, 21, ...)
 * ============================================================ */

/*
 * Start elimination voting (Paredão) with nominees
 * nom1, nom2: Primary nominees (required)
 * nom3: Third nominee (-1 if only 2 nominees)
 */
/* Quem ja votou nesta rodada (bit por participante); voto publico (-1)
 * nao entra na mascara. Zerada a cada game_start_voting valido. */
static uint32_t s_voted_mask;

static bool nominee_valid(int id)
{
    return id >= 0 && id < g_game.participant_count &&
           g_game.participants[id].state != PARTICIPANT_STATE_ELIMINATED;
}

void game_start_voting(int nom1, int nom2, int nom3)
{
    /* Clear previous voting state */
    memset(&g_game.voting, 0, sizeof(g_game.voting));
    s_voted_mask = 0;

    /* Indicados invalidos (fora da casa, eliminados ou repetidos) nao
     * ativam a votacao: resolve/results indexam participants[id]. */
    if (!nominee_valid(nom1) || !nominee_valid(nom2) || nom1 == nom2)
        return;
    if (nom3 >= 0 && (!nominee_valid(nom3) || nom3 == nom1 || nom3 == nom2))
        return;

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
        if (g_game.participants[from_participant].state == PARTICIPANT_STATE_ELIMINATED) {
            return -3;  /* Eliminated participants cannot vote */
        }
        /* Um voto por participante em cada rodada */
        if (s_voted_mask & (1u << from_participant)) {
            return -6;  /* Already voted this round */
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
    if (target->state != PARTICIPANT_STATE_ELIMINATED) {
        target->votes_received++;
        g_game.voting.votes_cast++;
        if (from_participant >= 0)
            s_voted_mask |= (1u << from_participant);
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
        if (id < 0 || id >= g_game.participant_count) continue;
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
        g_game.voting.elimination_active = false;
    }
    
    return eliminated_id;
}

/*
 * Get voting results array
 * nominee_votes: output array of votes for each nominee (must have space for 3 ints)
 * Returns: number of nominees
 */
int game_get_voting_results(int *nominee_votes)
{
    if (!nominee_votes) {
        return 0;
    }
    
    for (int i = 0; i < g_game.voting.nominee_count; i++) {
        int id = g_game.voting.nominees[i];
        nominee_votes[i] = (id >= 0 && id < g_game.participant_count)
                               ? g_game.participants[id].votes_received : 0;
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
 * Check if participant is active/alive
 */
bool game_is_participant_active(int id)
{
    if (id < 0 || id >= g_game.participant_count) {
        return false;
    }
    return g_game.participants[id].state != PARTICIPANT_STATE_ELIMINATED;
}

/* ============================================================
 * WEEKLY SIMULATION - Headless 7-day cycle
 * ============================================================ */

/*
 * Run headless simulation of 7 days with weekly Paredão
 * Prints day/phase transitions and elimination results
 */
void game_simulate_week(void)
{
    /* Sample participants for simulation */
    const char *names[] = {
        "Alice", "Bob", "Carlos", "Diana", 
        "Elena", "Felipe", "Gabi", "Hugo"
    };
    int name_count = 8;
    
    printf("\n========================================\n");
    printf("BBB 2002 - 7-Day Headless Simulation\n");
    printf("========================================\n\n");
    
    /* Initialize game */
    game_init();
    
    /* Add participants */
    printf("[DAY 1] Adding participants:\n");
    for (int i = 0; i < name_count; i++) {
        int id = game_add_participant(roster_get(i)->name);
        printf("  - %s (ID=%d)\n", names[i], id);
    }
    printf("\n");
    
    /* Simulate 7 days */
    int target_days = 7;
    
    while (game_get_day() <= target_days) {
        int day = game_get_day();
        int dow = game_get_day_of_week();
        DayPhase phase = game_get_phase();
        
        /* Print day/phase header */
        printf("[DAY %d - %s] Phase: %s", 
               day, day_names[dow], phase_names[phase]);
        
        /* Check for Paredão day */
        if (game_is_paredao_day()) {
            printf(" *** PAREDÃO DAY ***");
        }
        printf("\n");
        
        /* Handle Sunday elimination on Night phase */
        if (game_is_paredao_day() && phase == DAY_PHASE_NIGHT) {
            int alive = game_get_alive_count();
            if (alive > 2) {
                printf("  >> Starting elimination vote (Paredão)\n");
                
                /* Select 2 random nominees (simplified: first 2 alive) */
                int nom1 = -1, nom2 = -1;
                for (int i = 0; i < g_game.participant_count; i++) {
                    if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
                        if (nom1 < 0) {
                            nom1 = i;
                        } else {
                            nom2 = i;
                            break;
                        }
                    }
                }
                
                /* Start voting */
                game_start_voting(nom1, nom2, -1);
                printf("  >> Nominees: %s vs %s\n", 
                       g_game.participants[nom1].name,
                       g_game.participants[nom2].name);
                
                /* Simulate votes (each alive participant votes) */
                int vote_count = 0;
                for (int i = 0; i < g_game.participant_count; i++) {
                    if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
                        /* Simplified: alternate votes (real logic would be strategic) */
                        int target = (i % 2 == 0) ? nom1 : nom2;
                        game_cast_vote(i, target);
                        vote_count++;
                    }
                }
                printf("  >> %d votes cast\n", vote_count);
                
                /* Resolve elimination */
                int eliminated = game_resolve_elimination();
                if (eliminated >= 0) {
                    printf("  >> ELIMINATED: %s (%d votes)\n",
                           g_game.participants[eliminated].name,
                           g_game.participants[eliminated].votes_received);
                }
                printf("  >> Remaining: %d participants\n\n", game_get_alive_count());
            }
        }
        
        /* Advance simulation */
        game_advance_phase();
        
        /* Stop after day 7 elimination phase */
        if (game_get_day() > target_days) {
            break;
        }
        
        /* Small delay for readability */
        #ifdef _WIN32
        Sleep(50);
        #else
        usleep(50000);
        #endif
    }
    
    printf("\n========================================\n");
    printf("Simulation Complete\n");
    printf("Final Standings:\n");
    for (int i = 0; i < g_game.participant_count; i++) {
        Participant *p = &g_game.participants[i];
        const char *status = (p->state == PARTICIPANT_STATE_ALIVE) ? "ALIVE" : "ELIMINATED";
        printf("  %2d. %-10s - %s (days: %d)\n", 
               i+1, p->name, status, p->days_in_game);
    }
    printf("========================================\n\n");
}
