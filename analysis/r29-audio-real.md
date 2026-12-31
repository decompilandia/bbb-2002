# Sound wiring report

## Current state
- `src/sound.c` implements SDL2_mixer-backed init/shutdown, effect load/play, music load/play/stop, global pause/resume/stop, volume, and status.
- `src/sound.h` exposes those APIs.
- Usage is limited to `main.c` init/shutdown; no gameplay call sites wire effects or music to events/scenes/DAT resources.

## Key gaps identified
1. **No DAT-backed loading path**: `sound_load_effect` takes raw memory; callers must extract from `BBBSOUND.DAT` first. `sound_load_music` takes a filesystem path, not `BBBMUSIC.DAT` entries.
2. **No event mapping**: no enum/table maps game events (menu, interaction, alerts, etc.) to effect/music IDs.
3. **No lifecycle hooks**: scene/state transitions do not call play/stop music or effects.
4. **Incomplete DAT parsing**: sound/music directory formats only partially decoded; track/effect counts and offsets remain undetermined.

## Recommended next edits (not applied)
- Add `sound_load_effect_from_dat(int id, int dat_index)` and `sound_load_music_track(int track)` using `dat_read`.
- Add event→sound mapping table and helpers `sound_play_ui`, `sound_play_event`.
- Hook in `scene.c`, `game.c`, `interf.c`, `menu.c` at state transitions.
- Gate all calls behind `g_sound.initialized`.

## Verification
- `make` currently builds with stubbed SDL; full audio verification requires non-stub SDL2 + decoded DAT offsets.