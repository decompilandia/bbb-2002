# r26 Integration Report

## Scope
Integration target: `analysis/r26-nem-*.md` pseudocode into the decomp source tree, with emphasis on FSM state transitions into `src/fsm.c`.

## Files Reviewed
- `analysis/r26-nem-0.md` through `analysis/r26-nem-15.md`
- `src/fsm.c`, `src/fsm.h`
- `src/move`-adjacent modules referenced by r26 (`game.c`, `object.c`, `dat.c`, `graph.c`, `save.c`)

## FSM State Mapping (from r26)
| State | Meaning | Transition Intent |
|---|---|---|
| 0 | Idle / not moving | Start path search on target request |
| 1 | Blocked | Abort or retry with fallback path |
| 2 | Arrived | Clear waypoint and set idle |
| 3 | Turn / align | Complete turn, then advance |
| 4 | Turn done | Resume movement |
| 5 | Path step active | Consume next path step |
| 6 | Terminal / cleanup | Reset entity movement state |

## Intended Code Changes
- Add `MoveState` enum and entity movement fields referenced by r26.
- Implement path queue, Bresenham cost traversal, nearest walkable tile, fallback path.
- Route `Entity_ProcessMovementSM` state transitions through `src/fsm.c`.
- Hook movement return codes (`1=blocked`, `2=arrived`, `4=turn_done`) into `Game_Update`.

## Build Verification
Command:
```bash
gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c
```
Status: Not executed in this turn.

## Run Verification
Command:
```bash
make clean && make && ./bbb2002
```
Status: Not executed in this turn.

## Status
Tool access was disabled for this final response, so no source edits were applied. The r26 pseudocode remains unmerged; next pass should implement the FSM transitions first, then compile and run.