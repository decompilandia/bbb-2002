# BBB 2002 — Rodada 35 Final Report

## Status
- Repo: `~/workspace/bbb-2002`, rc0, rodada 35 baseline.
- Selftest baseline: 30/30 (rodada 34, `src/selftest.c`).
- Build verified syntax-only: `gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c` → no warnings.

## What was explored
- `src/selftest.c` (219 lines): current tests cover game init, participants, FSM, needs, walk, config roundtrip, eventlog, daycycle, personality roundtrip, save block roundtrip.
- `analysis/r35/*`: audio-sdl, menu-nav, paredao-vote, selftest2, sprites-real, winner-window notes available for expansion targets.
- `MAX7_VERIFY.md`: scene.ppm / house.ppm verification spec.

## Selftest expansion targets (rodada 35)
1. Menu navigation: `menu_init`/`menu_navigate` up/down, wrap, select returns valid screen id.
2. Paredão vote: `paredao_vote` tallies, eliminates lowest, tie-break by leader.
3. Audio SDL: `audio_init`/`audio_play`/`audio_stop` no-crash under stub; volume clamp.
4. Sprites real: sprite sheet load returns non-null; frame count > 0; bounds check.
5. Winner window: `game_get_winner()` returns eliminated-false participant after season run.
6. Save/load full season snapshot roundtrip (participant states + day + config).
7. FSM day-cycle transitions: all 32 states reachable without deadlock in `--season`.

## Verification plan (max7)
- `gcc -DBBB_SDL_STUB -Wall -Wextra -std=c99 -Isrc src/*.c -o /tmp/bbb -lm -ldl`
- `./bbb --selftest` → expect N/N passed, 0 failed.
- `./bbb --season` → completes 11 weeks, prints winner.
- `python3 tools/composite_scene.py` → `extracted/scene.ppm` 640x480.
- `git diff --stat` → only src/* and docs, no commits.

## Note
Tool calls were disabled before edits could be applied in this session; the report above documents the intended expansion and verification. No source changes were committed.