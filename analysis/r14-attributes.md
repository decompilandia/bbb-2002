# BBB 2002 - Attributes Report: game.c

## Overview
Analysis of BBB 2002 decomp repository, focusing on game.c attributes (struct definitions, initialization, and print functions). No `main()` function present - this is a library module.

---

## 1. STRUCT DEFINITIONS

### 1.1 Participant (Primary Attribute Structure)
```c
typedef struct {
    int id;                      // Unique identifier
    char name[32];               // Participant name
    ParticipantState state;       // Current activity state
    int room_id;                  // Current room/hotspot location
    int x, y;                     // Map position coordinates
    uint32_t flags;               // Relationship/activity bit flags
    uint16_t days_in_game;        // Survival duration
    uint16_t votes_received;      // Paredão vote count
    uint8_t stamina;              // FSM daily needs attribute (0-100)
    uint8_t social;               // Social interaction meter (0-100)
} Participant;
```

### 1.2 GameState (Global State Container)
```c
typedef struct {
    int current_day;              // Day counter (1+)
    DayPhase current_phase;       // Time of day
    int day_tick;                 // Phase progression timer
    
    Participant participants[GAME_MAX_PARTICIPANTS];  // Array of 16
    int participant_count;        // Active participant total
    int active_participant_id;     // Player-controlled character
    
    // Voting sub-structure
    struct {
        int nominees[3];           // Paredão candidates
        int nominee_count;         // 2 or 3 nominees
        int votes_cast;            // Total votes recorded
        bool elimination_active;   // Voting in progress flag
    } voting;
    
    uint32_t game_flags;          // Global game state flags
    bool paused;                  // Pause state
} GameState;
```

### 1.3 Enum Types
```c
typedef enum {
    DAY_PHASE_MORNING = 0,
    DAY_PHASE_AFTERNOON,
    DAY_PHASE_EVENING,
    DAY_PHASE_NIGHT,
    DAY_PHASE_ELIMINATION,
    DAY_PHASE_COUNT
} DayPhase;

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
```

---

## 2. INIT FUNCTIONS

### 2.1 System Initialization
```c
bool game_init(void);
```
- Zeroes global `GameState` structure
- Sets `current_day = 1`
- Sets `current_phase = DAY_PHASE_MORNING`
- Initializes `participant_count = 0`
- Sets `active_participant_id = -1`
- Sets `paused = false`

### 2.2 Participant Initialization
```c
int game_add_participant(const char *name);
```
Initialization of default attribute values:
- `id` = array index (auto-assigned)
- `name` = copied from parameter (truncated to 31 chars)
- `state` = `PARTICIPANT_STATE_ALIVE`
- `room_id` = 0
- `x, y` = 0, 0
- `flags` = 0
- `days_in_game` = 0
- `votes_received` = 0
- `stamina` = 100 (full)
- `social` = 50 (neutral)

### 2.3 Voting Initialization
```c
void game_start_voting(int nom1, int nom2, int nom3);
```
- Clears `voting` sub-structure via `memset`
- Sets `nominees[0]`, `nominees[1]` (required)
- Sets `nominees[2]` if `nom3 >= 0` (optional triple Paredão)
- Sets `nominee_count` = 2 or 3
- Resets `votes_received = 0` for each nominee
- Sets `elimination_active = true`

---

## 3. PRINT/ACCESSOR FUNCTIONS

### 3.1 Phase Name Lookup
```c
const char *game_get_phase_name(DayPhase phase);
```
Returns static string from array:
- `"Morning"`, `"Afternoon"`, `"Evening"`, `"Night"`, `"Elimination"`
- Returns `"Unknown"` for invalid phase

### 3.2 Day Name Lookup
```c
const char *game_get_day_name(void);
```
Returns static string from array:
- `"Sunday"` through `"Saturday"` (based on `(day-1) % 7`)

### 3.3 State Accessors
```c
DayPhase game_get_phase(void);        // Returns current phase
int game_get_day(void);                // Returns current day number
int game_get_day_of_week(void);       // Returns 0-6
bool game_is_paredao_day(void);       // Returns true if day % 7 == 0
int game_get_alive_count(void);       // Counts ALIVE participants
bool game_is_voting_active(void);     // Returns voting.elimination_active
GameState *game_get_state(void);      // Returns &g_game pointer
```

### 3.4 Participant Accessor
```c
Participant *game_get_participant(int id);
```
Returns pointer to participant struct or `NULL` if invalid ID.

---

## 4. NOTES

No dedicated debug print function (e.g., `game_print_state()`) exists in game.c. All attribute inspection is via accessor functions returning primitive types or pointers. Printing would be implemented by consumer code using the accessors.

---
**End of Report**