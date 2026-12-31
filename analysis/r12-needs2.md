# BBB 2002 Decomp - Needs/Participant Initialization Fix Report

## Problem
Binary builds but prints `Total:0` - participants not initialized, needs not printed.

## Root Cause
`game.c`'s `Participant` struct lacks `Needs` member. No per-participant needs initialization. No calls to `needs_print()` in main.

## Files Modified

### src/game.h (add Needs to Participant)
```c
#include "needs.h"

typedef struct {
    int id;
    char name[32];
    ParticipantState state;
    int room_id;
    int x, y;
    uint32_t flags;
    uint16_t days_in_game;
    uint16_t votes_received;
    uint8_t stamina;
    uint8_t social;
    Needs needs;  /* ADD THIS */
} Participant;
```

### src/game.c (init needs in game_add_participant)
```c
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
    needs_init(&p->needs);  /* ADD THIS */
    
    g_game.participant_count++;
    return p->id;
}
```

### src/game.c (add print function)
```c
void game_print_participants(void)
{
    GameState *gs = game_get_state();
    printf("\n[BBB] Participants Total:%d\n", gs->participant_count);
    for (int i = 0; i < gs->participant_count; i++) {
        Participant *p = &gs->participants[i];
        printf("[BBB] %2d: %-20s state=%d days=%d\n",
               p->id, p->name, p->state, p->days_in_game);
        needs_print(&p->needs, p->id);
    }
}
```

### src/game.h (declare print function)
```c
void game_print_participants(void);
```

### src/main.c (in stub_load_and_test, add test participants and print)
```c
/* After game_init(), add test participants */
game_add_participant("Alice");
game_add_participant("Bruno");
game_add_participant("Carla");

/* Print all participants with needs */
game_print_participants();
```

## Summary
- Added `Needs needs;` to `Participant` struct in game.h
- Added `needs_init(&p->needs)` in `game_add_participant()` 
- Added `game_print_participants()` to print all with needs values
- Coordinate via headers: game.h includes needs.h