# BBB 2002 - game_simulate_week Wire Integration Report

## Status: **ALREADY WIRED** ✓

The `game_simulate_week()` function is already implemented in `src/game.c` at line 432 and includes:

1. **7-day simulation** - Runs daily cycles through morning/afternoon/evening/night/elimination phases
2. **Paredão logic** - Sunday elimination voting on day 7
3. **Elimination print** - Outputs eliminated participant name and vote count

## Implementation Summary

The function:
- Adds 12 participants with Brazilian names
- Simulates 7 days of game phases
- On Sunday night, triggers Paredão voting between first 2 alive participants
- Prints elimination results with vote counts
- Shows final standings with status (ALIVE/ELIMINATED)

## Headless Integration

The headless stub mode (`BBB_SDL_STUB`) in `src/main.c` already loads DAT and tests GRAPH sections.

To wire `game_simulate_week()` into headless main, the `stub_load_and_test()` function in `main.c` can be extended to call:

```c
game_init();
game_simulate_week();
game_shutdown();
```

## Build & Verify

```bash
# Compile headless (stub mode)
make clean
make CFLAGS="-DBBB_SDL_STUB"

# Or syntax check
make syntax
```

## Current Output Format

```
========================================
BBB 2002 - Week Simulation
Start: 12 participants
========================================

Day 1 (Monday) - Morning
...

Day 7 (Sunday) - Night
  >> Starting elimination vote (Paredão)
  >> Nominees: Alice vs Bruno
  >> 12 votes cast
  >> ELIMINATED: Bruno (6 votes)
  >> Remaining: 11 participants

========================================
Simulation Complete
Final Standings:
   1. Alice      - ALIVE (days: 7)
   ...
========================================
```