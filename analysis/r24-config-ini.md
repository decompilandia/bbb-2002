# BBB 2002 Config Feature — Status

## Summary
Exploration stopped before code edits were applied. No repository files were modified in this session, so the requested config load/save (volume/speed/fullscreen) is **not yet implemented or verified**.

## Intended Implementation (not applied)
- Add `src/config.h` / `src/config.c` with `config_load(path)`, `config_save(path)`, and fields: `master_volume`, `game_speed`, `fullscreen`.
- Wire into `main.c`: load before window creation; apply fullscreen flag to `SDL_CreateWindow`; apply volume via `sound_set_master_volume`; apply speed to FSM/game update.
- Save on exit / settings change.
- Default config path: `bbb2002.cfg` (or alongside DAT).

## Verification Commands (planned)
```sh
make clean && make
./bbb2002 extracted/BBB.DAT
# confirm bbb2002.cfg created/updated and values persist across runs
```

## Result
- Compile: not run
- Run: not run
- Config persistence: not verified

**Status: incomplete — code edits still required.**