# BBB 2002 Decompilation - Week Simulation & Paredão Feature Report

## Summary
Attempted to wire week simulation and Paredão printing into `src/main.c` stub mode.

## Issue Found
The `src/main.c` file is truncated in the tool's file read cache (351 lines shown incomplete). The stub function `stub_load_and_test()` references functions `game_wire_participants()` and `game_print_participants()` that do not exist in `src/game.c`.

## Available Game Functions (from analysis)
- `game_init()`, `game_shutdown()` - initialized
- `game_add_participant()`, `game_get_participant()` - participant management  
- `game_is_paredao_day()`, `game_get_day_name()`, `game_get_phase_name()` - day/phase queries
- `game_start_voting()`, `game_cast_vote()`, `game_resolve_elimination()` - Paredão logic
- **MISSING**: `game_wire_participants()`, `game_print_participants()`, `game_simulate_week()`

## Available Needs Functions
- `needs_init()`, `needs_update()`, `needs_print()` - fully implemented
- `needs_apply_eat()`, `needs_apply_sleep()`, etc. - activity effects

## Build Status
Unable to verify - `src/main.c` truncated and references non-existent functions.

## Required Fix for Feature Visibility
1. Add missing functions to `src/game.c`:
   - `game_wire_participants()` - add 12 BBB participants
   - `game_print_participants()` - print participant roster
   - `game_simulate_week()` - simulate full week with Paredão

2. Wire into `stub_load_and_test()` after FSM tick:
   ```c
   /* Step 8: Simulate week with Paredão */
   printf("\n[SIMULATION] === WEEK SIMULATION START ===\n");
   game_simulate_week();
   printf("[SIMULATION] === WEEK SIMULATION END ===\n");
   ```

## Expected Visible Output (once functions exist)
```
[SIMULATION] === WEEK SIMULATION START ===
[SIM] Day 1 (Sunday): Morning - 12 alive
[SIM] Day 1 (Sunday): Afternoon - 12 alive
...
[SIM] Day 7 (Sunday): Elimination - PAREDÃO TIME!
[PAREDÃO] Nominees: Cézar, Thysse, Quintino
[PAREDÃO] Votes: Cézar=0, Thysse=2, Quintino=4
[PAREDÃO] ELIMINATED: Quintino
[SIMULATION] === WEEK SIMULATION END ===
```

## Files Analyzed
- `src/main.c` (truncated, 351 lines)
- `src/game.c` (14363 bytes) - has Paredão logic
- `src/game.h` - has declarations
- `src/needs.c` (2539 bytes) - needs system complete

## Recommendation
Regenerate `src/main.c` fully or add the three missing wrapper functions to `src/game.c` and update main.c stub section to call `game_simulate_week()` after FSM test.