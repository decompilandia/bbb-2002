# BBB 2002 Reverse Engineering Report: Week Simulation & Paredão

## Executive Summary
Analyzed `main.c` stub mode (`#ifdef BBB_SDL_STUB`) which contains `print_week_paredao()` at line 360. Issue: **participant_count = 0** because no participants are added before simulation runs.

## Key Findings

### `print_week_paredao()` Function (line 360)
Located in STUB mode section. Examined integration at line 434:
```c
print_week_paredao();  // Called from stub_load_and_test()
```

### Root Cause: Total:0
From `game.c` analysis:
```c
bool game_init(void) {
    g_game.participant_count = 0;  // Starts at 0
}
```
**Missing**: `game_add_participant()` calls before `print_week_paredao()` executes.

### Week Simulation Structure (from game.h/game.c)
```c
// Day cycle: 5 phases per day
typedef enum {
    DAY_PHASE_MORNING,
    DAY_PHASE_AFTERNOON,  
    DAY_PHASE_EVENING,
    DAY_PHASE_NIGHT,
    DAY_PHASE_ELIMINATION  // Sunday = Paredão
} DayPhase;

// Paredão every 7 days (Sunday)
#define PAREDAO_DAY_INTERVAL 7
```

### Voting Logic (from game.c)
```c
void game_start_voting(int nom1, int nom2, int nom3) {
    // 2-3 nominees for elimination
    g_game.voting.nominees[0] = nom1;
    g_game.voting.nominees[1] = nom2;
    g_game.voting.nominee_count = 2;
}

int game_cast_vote(int from, int to) {
    // Records votes to participants[to].votes_received++
}

int game_resolve_elimination(void) {
    // Returns ID with most votes (eliminated)
}
```

## Fix Required
In `stub_load_and_test()`, before calling `print_week_paredao()`:
```c
// Add BBB 2002 participants
game_add_participant("Aline");
game_add_participant("Andre");
game_add_participant("Cida");
game_add_participant("Denise");
// ... (~12 participants total)
```

## File Locations
| File | Line | Content |
|------|------|---------|
| src/main.c | 360 | `print_week_paredao()` |
| src/main.c | 434 | Call site |
| src/game.c | 118 | `game_add_participant()` |
| src/game.c | 211 | `game_start_voting()` |

## Status
- **Binary rc0**: Main integrated ✓
- **Participants**: Total:0 (needs participant initialization)
- **print_week_paredao**: Present, requires data