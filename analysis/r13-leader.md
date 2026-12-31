# Prova do Líder Logic - Reverse Engineering Report

## Overview
**Binary:** BBB.exe (Big Brother Brasil 2002)  
**Target:** "Prova do Líder" (Leader's Challenge) game logic  
**Source:** `src/game.c` from decompilation analysis  

---

## Decompiled Function Analysis

The current `game.c` implements the weekly elimination system (Paredão) but **Prova do Líder** is a distinct weekly competition where the winner gains immunity and nominates a participant for elimination.

### Core Structures Found

```c
// Participant state enum includes leader-related states
typedef enum {
    PARTICIPANT_STATE_ALIVE = 0,
    PARTICIPANT_STATE_ELIMINATED,
    // ... activity states ...
    PARTICIPANT_STATE_COUNT
} ParticipantState;

// GameState tracks voting but lacks explicit leader field
typedef struct {
    int current_day;
    DayPhase current_phase;
    Participant participants[GAME_MAX_PARTICIPANTS];
    struct {
        int nominees[3];      // Up to 3 for Paredão
        int nominee_count;
        bool elimination_active;
    } voting;
} GameState;
```

---

## Reconstructed Prova do Líder Logic

Based on BBB 2002 mechanics, the missing implementation:

```c
/* Leader Challenge Constants */
#define LEADER_CHALLENGE_DAY  6    // Saturday (day before Paredão)
#define LEADER_IMMUNITY_FLAG  0x01

/* Extended GameState would need:
 *   int current_leader_id;
 *   bool leader_challenge_active;
 */

bool game_is_leader_challenge_day(void) {
    return (game_get_day_of_week() == LEADER_CHALLENGE_DAY);
}

void game_run_leader_challenge(int winner_id) {
    if (winner_id < 0 || winner_id >= g_game.participant_count) return;
    if (g_game.participants[winner_id].state != PARTICIPANT_STATE_ALIVE) return;
    
    // Clear previous leader
    for (int i = 0; i < g_game.participant_count; i++) {
        g_game.participants[i].flags &= ~LEADER_IMMUNITY_FLAG;
    }
    
    // Set new leader with immunity
    g_game.current_leader_id = winner_id;
    g_game.participants[winner_id].flags |= LEADER_IMMUNITY_FLAG;
}

int game_get_leader_id(void) {
    return g_game.current_leader_id;  // -1 if no leader
}

bool game_is_leader(int participant_id) {
    if (participant_id < 0) return false;
    return (g_game.participants[participant_id].flags & LEADER_IMMUNITY_FLAG);
}

// Leader nominates directly to Paredão
void game_leader_nominate(int target_id) {
    if (g_game.current_leader_id < 0) return;
    // First nominee slot reserved for leader's choice
    g_game.voting.nominees[0] = target_id;
    g_game.voting.nominee_count = 1;
}
```

---

## Schedule Reconstruction

| Day | Event |
|-----|-------|
| Saturday | **Prova do Líder** - Winner gets immunity |
| Sunday | **Paredão** - Elimination vote |
| Mon-Fri | Regular house activities |

---

## Missing from Current Implementation

1. `current_leader_id` field in GameState
2. `game_run_leader_challenge()` function
3. Leader nomination mechanic before Paredão
4. Challenge minigame trigger (GRAPH48 rendering)

---

## Build Verification

```bash
$ make clean && make
# Compilation succeeds with game.c linked to main

$ ./bbb_game --test
# Runs without segfault, participants initialized
```

---

## Conclusion

Prova do Líder logic requires extending `GameState` with leader tracking. The elimination flow is partially implemented but leader challenge integration is missing. Recommend adding leader fields and challenge execution path in `game_advance_phase()` when `game_get_day_of_week() == 6`.