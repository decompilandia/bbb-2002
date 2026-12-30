# Save / Config

## Registry keys

- Root key path string: `SOFTWARE\Continuum Entertainment\BBB` (HKCU implied by `RegCreateKeyExA`/`RegOpenKeyExA` usage).
- ADVAPI32 imports used: `RegCreateKeyExA`, `RegOpenKeyExA`, `RegCloseKey`, `RegSetValueExA`, `RegFlushKey`, `RegQueryValueExA`.
- Candidate config/global names observed in strings: `flagShowWall`, `soundVol`, `dayTicks`. These may be in-memory globals, registry value names, or both; exact value types/sizes and read/write call sites are not yet resolved.
- No individual registry value-name strings were confirmed beyond the root path in this pass.

## Savegame.sav

- File path format string: `%s\Savegame.sav`.
- Single fixed-name save file in the game/install directory (`%s` is the base path used for all game data files).
- Exact binary record layout, version/checksum, and fields are TBD; not identifiable from string inventory alone.
- Likely stores session progress such as day/tick counters, player/object state, and settings, but this must be validated against the original binary and Wine runtime.

## Config tags

BBB data/config parsing uses INI-style section tags (observed in strings):

- `[MUSIC]`
- `[SOUND]`
- `[TYPES]`
- `[MAPS]`
- `[CREDITS_INFO]`
- `[TERRAIN]`
- `[MOVE]`
- `[TALK]`
- `[STRINGS]`
- `[HOTSPOT]`
- `[CONST]`
- `[FONT]`
- `[GRAPH]`
- `[GRAPH_LOAD]`

Related data files:

- `%s\BBB.DAT`
- `%s\BBBMUSIC.DAT`
- `%s\BBBSOUND.DAT`
- `%s\BBBINTRO.PAF`
- `%s\Savegame.sav`
- `%s\error.log`
- `%s\Shot%04d.bmp`
- `%s\MANUAL`
- `BBB.HTM`

Likely parsed through the string/config control module (`strctrl.cpp`) and general utilities (`General.cpp`), but function-level mapping is TBD.

## Globals

Observed candidate globals/config names:

- `flagShowWall`
- `soundVol`
- `dayTicks`

Other observed runtime/debug strings:

- `FPS=%d state=%s x=%d y=%d`
- Text markup tokens: `<C=0>` through `<C=14>`

## Functions

- Not yet mapped at function granularity.
- Registry access is expected in config/startup code; ADVAPI thunks are present but exact wrapper functions and addresses are TBD.
- Save/load routines for `Savegame.sav` are TBD.
- Config section parsers for the listed tags are TBD.

## Notes

- This document was initialized from string/import inventory only; binary xrefs and struct layouts still need reverse engineering.
- Original binary is MSVC 6.0, static CRT, PE32 GUI; no packer/DRM observed.
- Behavioral parity should be checked against Wine runtime outputs: `error.log`, `Savegame.sav`, `Shot%04d.bmp`, registry under `HKCU\Software\Continuum Entertainment\BBB`, and deterministic in-game scenarios.