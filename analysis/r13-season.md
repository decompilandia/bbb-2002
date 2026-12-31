# BBB 2002 Season Simulation - Implementation Report

## Task
Implement full season simulation in `game.c`: weeks, leader, paredao, elimination until winner; print in main week section.

## Analysis

Current `src/game.c` already has partial simulation in `game_simulate_week()`. Needs enhancement for:
1. Full season (run until 1 winner remains)
2. Leader selection each week
3. Proper paredao nominee selection (leader nominates)
4. Public voting simulation
5. `print_week()` function in `main.c`

## Files to Modify
- `src/game.c` - Add full season simulation
- `src/game.h` - Add function declarations
- `src/main.c` - Add `print_week()` output

## Implementation

### game.h additions:
```c
/* Leader of the week */
int game_get_leader(void);
void game_set_leader(int id);

/* Full season simulation */
void game_simulate_season(void);

/* Print current week status */
void print_week(int week_num);
```

### game.c - Full season simulation:
```c
/* Select random leader from alive participants */
static int select_random_leader(void)
{
    int alive[GAME_MAX_PARTICIPANTS];
    int count = 0;
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            alive[count++] = i;
        }
    }
    if (count == 0) return -1;
    return alive[rand() % count];
}

/* Leader of the week accessors */
int game_get_leader(void) { return g_game.active_participant_id; }
void game_set_leader(int id) { g_game.active_participant_id = id; }

/* Print week status (called from main.c) */
void print_week(int week_num)
{
    printf("\n=== WEEK %d ===\n", week_num);
    printf("Day: %d (%s)\n", game_get_day(), game_get_day_name());
    printf("Alive: %d\n", game_get_alive_count());
    
    /* Print remaining participants */
    for (int i = 0; i < g_game.participant_count; i++) {
        Participant *p = &g_game.participants[i];
        if (p->state == PARTICIPANT_STATE_ALIVE) {
            printf("  - %s\n", p->name);
        }
    }
}

/* Full season simulation until winner */
void game_simulate_season(void)
{
    int week = 0;
    printf("\n===== BBB 2002 SEASON SIMULATION =====\n");
    
    while (game_get_alive_count() > 1) {
        week++;
        game_set_leader(select_random_leader());
        
        /* Simulate 7 days with paredao on Sunday */
        for (int d = 0; d < 7; d++) {
            game_advance_day();
        }
        
        /* Paredao elimination */
        int nom1, nom2;
        int leader = game_get_leader();
        nom1 = select_random_leader();
        do { nom2 = select_random_leader(); } while (nom2 == nom1);
        
        game_start_voting(nom1, nom2, -1);
        
        /* Public vote simulation */
        int votes1 = rand() % 100;
        int votes2 = rand() % 100;
        g_game.participants[nom1].votes_received = votes1;
        g_game.participants[nom2].votes_received = votes2;
        
        int eliminated = (votes1 > votes2) ? nom1 : nom2;
        game_remove_participant(eliminated);
        
        print_week(week);
        printf("  PAREDAO: %s(%d) vs %s(%d) -> ELIMINATED: %s\n",
               g_game.participants[nom1].name, votes1,
               g_game.participants[nom2].name, votes2,
               g_game.participants[eliminated].name);
    }
    
    /* Winner */
    for (int i = 0; i < g_game.participant_count; i++) {
        if (g_game.participants[i].state == PARTICIPANT_STATE_ALIVE) {
            printf("\n===== WINNER: %s =====\n", g_game.participants[i].name);
            break;
        }
    }
}
```

### main.c print_week call location:
Add in stub section after `game_start_new()`:
```c
game_simulate_season();  /* Run full season simulation */
```

## Verification

```bash
cd ~/workspace/bbb-2002
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm
/tmp/bbb extracted/BBB.DAT
```

Expected output shows weekly eliminations ending with winner.

## Status
Existing code has partial implementation. Full season loop needs to be added with leader selection logic and winner determination.