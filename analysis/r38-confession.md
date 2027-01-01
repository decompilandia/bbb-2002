# r38 Confessionário — analysis and implementation plan

## Scope

Implement the missing **Confessionário screen/logic** for BBB 2002 decomp: a dedicated flow where participants vote/nominate in the confession booth, separate from the existing `Paredão` elimination screen and the generic `FSM_ST_CONFESS` activity state.

## Current state observed

- `src/fsm.c` defines `FSM_ST_CONFESS` and includes `"CONFESS"` in the state name table, but there is no confession-booth screen module analogous to `src/paredao_screen.c`.
- `src/paredao_screen.c`/`.h` provides the only comparable multi-panel voting UI: title, 3 nominee panels, vote counts, bars, eliminated marker, wait-for-input.
- Game voting logic is centered in `game.c` (`game_get_voting_results`, `game_resolve_elimination`, `game_get_participant`, `gs->voting.nominees`), so confession voting should reuse these primitives rather than duplicate participant/vote state.
- No `confessionario*` module exists in `src/`.

## Gap

The confessionário is currently only an FSM activity label. Missing pieces:

1. A screen module (`confessionario_screen.c/.h`) to present confession/vote tallies.
2. A game-level entry point to run confession voting before paredão resolution.
3. Scheduling/hook in day cycle / window loop so confession happens at the correct game moment.
4. Selftest coverage for the new screen/logic.

## Recommended implementation

### New module: `src/confessionario_screen.h`

```c
#ifndef BBB_CONFESSIONARIO_SCREEN_H
#define BBB_CONFESSIONARIO_SCREEN_H
int confessionario_screen_show(void);
#endif
```

### New module: `src/confessionario_screen.c`

Mirror `paredao_screen.c` structure but label it as confession voting:

- Get `GameState *gs = game_get_state()`.
- Require `gs->voting.nominee_count > 0`; otherwise return `-1`.
- Acquire framebuffer/size from `window_*`.
- Clear screen, title `"CONFESSIONARIO - VOTACAO"`.
- Read `game_get_voting_results(votes)`.
- Resolve/preview elimination via `game_resolve_elimination()` only if confession is the final vote stage; otherwise display current tallies without finalizing.
- Render one panel per nominee with name, vote count, bar, percentage.
- Wait for click/key via existing `window_present_ppm` stub pattern.
- Return eliminated id or `-1`.

### Game integration

- Add `int game_run_confession_voting(void)` in `game.c`/`game.h` that ensures nominees are set, calls `confessionario_screen_show()`, and records the result in `GameState`.
- Call it from the day-cycle transition that currently moves directly to paredão, so confession precedes elimination.
- Keep `FSM_ST_CONFESS` as the activity state used while a participant is "in the booth"; the screen is the aggregate presentation.

### Scheduling

- In `daycycle.c`, insert confession step between nomination and paredão resolution:
  1. nominations finalized
  2. `game_run_confession_voting()`
  3. `paredao_screen_show()` / elimination resolution
- Guard against double execution with a `confession_done` flag in `GameState` or day-cycle state.

### Tests

- Add selftest case verifying:
  - `confessionario_screen_show()` returns `-1` when no nominees.
  - With 3 nominees and seeded votes, returns a valid eliminated id.
  - Vote total matches seeded counts.
- Add build entries in `CMakeLists.txt`/`Makefile` if new files are not auto-globbed.

## Verification

```sh
make
./bbb_selftest  # or project selftest target
grep -n "confessionario" src/*.c src/*.h
```

Expected: new module compiles with zero warnings, selftest count increases, confession screen reachable in the day flow.

## Notes

- This report is the r38 confession scope. Code edits should be applied in the same change set as the corresponding `src/confessionario_screen.*` files and day-cycle hook; no commit should be made.