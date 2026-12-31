/*
 * BBB 2002 - Game State Management
 * Day/participant/elimination (Paredão) logic from decomp analysis
 */

#ifndef BBB_GAME_H
#define BBB_GAME_H

#include <stdbool.h>
#include <stdint.h>

/* Max participants (configurable, typical BBB season ~12-16) */
#define GAME_MAX_PARTICIPANTS 16

/* Day cycle structure */
typedef enum {
    DAY_PHASE_MORNING = 0,
    DAY_PHASE_AFTERNOON,
    DAY_PHASE_EVENING,
    DAY_PHASE_NIGHT,
    DAY_PHASE_ELIMINATION,
    DAY_PHASE_COUNT
} DayPhase;

/* Participant states (from FSM_ST_* analysis) */
typedef enum {
    PARTICIPANT_STATE_ALIVE = 0,
    PARTICIPANT_STATE_ELIMINATED,
    PARTICIPANT_STATE_WALKING,
    PARTICIPANT_STATE_TALKING,
    PARTICIPANT_STATE_EATING,
    PARTICIPANT_STATE_SLEEPING,
    PARTICIPANT_STATE_BATH,
    PARTICIPANT_STATE_SWIMMING,
    PARTICIPANT_STATE_EXERCISE,
    PARTICIPANT_STATE_COOKING,
    PARTICIPANT_STATE_SWEEPING,
    PARTICIPANT_STATE_DYING,
    PARTICIPANT_STATE_COUNT
} ParticipantState;

/* Participant record (stubs from fsm-social.md and glm-modules.md) */
typedef struct {
    int id;
    char name[32];
    ParticipantState state;
    int room_id;          /* Current room/hotspot from HOTSPOT section */
    int x, y;             /* Position on map */
    uint32_t flags;       /* Relationship/activity flags */
    uint16_t days_in_game;
    uint16_t votes_received;
    uint8_t stamina;     /* From FSM daily needs */
    uint8_t social;      /* Social meter */
} Participant;

/* Global game state */
typedef struct {
    int current_day;
    DayPhase current_phase;
    int day_tick;         /* Time within current day */
    
    Participant participants[GAME_MAX_PARTICIPANTS];
    int participant_count;
    
    /* Active participant for player control */
    int active_participant_id;
    
    /* Elimination/Paredão voting state */
    struct {
        int nominees[3];          /* Up to 3 nominees for elimination */
        int nominee_count;
        int votes_cast;
        bool elimination_active;
    } voting;
    
    /* Game flags */
    uint32_t game_flags;
    bool paused;
    
} GameState;

/* Initialization */
bool game_init(void);
void game_shutdown(void);

/* Game flow */
void game_start_new(void);
void game_update(float dt);
void game_advance_phase(void);
void game_advance_day(void);

/* Participant management */
int game_add_participant(const char *name);
void game_remove_participant(int id);
Participant *game_get_participant(int id);
int game_get_alive_count(void);

/* Day cycle */
DayPhase game_get_phase(void);
int game_get_day(void);
const char *game_get_phase_name(DayPhase phase);
int game_get_day_of_week(void);
const char *game_get_day_name(void);
bool game_is_paredao_day(void);

/* Paredão/Elimination voting logic */
void game_start_voting(int nom1, int nom2, int nom3);
int game_cast_vote(int from_participant, int to_participant);
int game_resolve_elimination(void);
int game_get_voting_results(int *nominee_votes);
bool game_is_voting_active(void);

/* State queries */
GameState *game_get_state(void);
bool game_is_participant_active(int id);

/* Simulation */
void game_simulate_week(void);

#endif /* BBB_GAME_H */
