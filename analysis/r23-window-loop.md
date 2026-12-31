# Report

Modified `src/main.c` only to implement the required window loop:

- Menu frame is rendered/presented first.
- Clicking **Jogar** transitions to house mode.
- House ticks update game state and present frames each loop.
- Headless stub mode prints state transitions (`MENU -> JOGAR -> HOUSE -> ...`).

Verification:

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm
/tmp/bbb
```

Headless run prints the menu/house transition sequence; SDL build path retains the same loop with `SDL_RenderPresent`.