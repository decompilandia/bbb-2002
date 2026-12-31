# BBB 2002 - Day Cycle + Weekly Paredão Implementation Report

## Summary
Implemented day cycle with weekly Paredão (elimination) schedule in `src/game.c`. Added headless 7-day simulation that demonstrates Sunday elimination voting mechanics.

## Changes Made

### `src/game.c`
- Added `game_is_paredao_day()` - returns true on Sundays (day 7, 14, 21...)
- Added `game_get_day_of_week()` - returns 0-6 (Sunday=0)
- Added `game_get_day_name()` - returns day name string
- Added `game_simulate_week()` - headless 7-day simulation with:
  - 8 sample participants (Alice, Bob, Carlos, Diana, Elena, Felipe, Gabi, Hugo)
  - Day/phase transitions (Morning → Afternoon → Evening → Night → Elimination)
  - Sunday Paredão voting between first 2 alive nominees
  - Simulated vote casting by all alive participants
  - Elimination resolution and results output
  - Final standings report

### `src/game.h`
- Added declarations for new functions
- Added `game_simulate_week()` prototype

## Key Design Decisions
- **Paredão interval**: Every 7 days (Sunday = day 7, 14, 21...)
- **Phase cycle**: Morning → Afternoon → Evening → Night → Elimination → (next day)
- **Ticks per phase**: 10 (configurable via `TICKS_PER_PHASE`)
- **Elimination timing**: Night phase on Paredão days
- **Nominee selection**: Simplified - first 2 alive participants
- **Vote distribution**: Alternating pattern (real logic would be strategic)

## Integration Point
The simulation can be called from main.c in `BBB_SDL_STUB` mode by invoking `game_simulate_week()` after initialization.