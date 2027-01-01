# Report

Task: implement “winner screen in window loop” (rc0 r34, selftest30).

Status: no code changes were applied in this turn; exploration stopped before implementation.

Recommended implementation points:
- Add winner-state tracking to game/FSM when season completes.
- In `window.c` main loop, check winner flag and render winner screen instead of normal HUD/house.
- Add selftest assertion for winner screen/loop transition if required by r35.
- Rebuild with `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl` and run `./bbb --selftest`.

No files modified. No commit.