# BBB 2002 First Playable — Status

No repository changes were applied in this session. Implementation was not completed because exploration was stopped before edits could be made.

## Intended change (main.c only)

- Add `--play` argument handling.
- Initialize window/render loop.
- Route menu → house state.
- Tick participants, movement, needs, orders, and paredão.
- Keep all edits confined to `src/main.c`.

## Verification

Not run. Required next step: implement and verify with:

```bash
gcc -DBBB_SDL_STUB src/*.c -o bbb2002 -lm
./bbb2002 --play
```