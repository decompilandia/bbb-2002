# BBB 2002 — Decompilation Plan

Goal: produce a clean, buildable, portable C/C++ reconstruction of `BBB.exe`
(MSVC 6.0, ~853 functions, 262 KB `.text`) and its data formats, validated
against the original binary running under Wine.

## 1. Source of truth and oracle

- Original binary: `BBB.exe` (PE32 GUI, timestamp 2002-06-24, MSVC 6.0,
  static CRT, no packer/DRM).
- Runtime oracle: the installed game under Wine (`wine BBB.exe`), using the
  three data files `BBB.DAT`, `BBBMUSIC.DAT`, `BBBSOUND.DAT`, `BBBINTRO.PAF`,
  and `SPRITE\SANA.BMP`.
- Behavioral comparison: launch original and reconstruction with identical
  assets; compare `error.log`, `Savegame.sav`, `Shot%04d.bmp`, registry
  (`HKCU\Software\Continuum Entertainment\BBB`), window title/state, and
  deterministic in-game scenarios (fixed seed where possible, scripted input).
- Wine is the only execution environment for the original; the reconstruction
  must build natively on Linux/macOS/Windows without Wine.

## 2. Scope

In scope:
- Full engine + game logic decompilation into the module tree below.
- PAF and `.DAT` container parsers.
- SDL2-based replacement for DirectDraw/DirectSound/WinAPI host layer.
- Save/config/registry compatibility.

Out of scope (initially):
- Re-authoring assets; binary asset redistribution.
- Perfect cycle-accurate timing; only observable behavior parity.

## 3. Module tree (mirrors original `E:\WORK\VSS\...`)

```
src/
  app/bbb/
    main.cpp        # WinMainCRTStartup handoff, window creation, main loop
    game.cpp        # game session, day/tick, high-level flow
    Class.cpp       # character/object classes
    interf.cpp      # UI/HUD/menus glue
    menu.cpp        # menu screens
    object.cpp      # world objects
  api/directx/
    graph2dhi.hpp   # 2D graphics interface
    graph2dhi.cpp   # DirectDraw surfaces, blits, palettes
    font2dhi.cpp    # 2D fonts
    Paf.cpp         # PAF asset decoder
    Sound.cpp       # DirectSound buffers/mixer
  api/winapi/
    winkeyboard.cpp # keyboard input
    winmouse.cpp    # mouse input
  api/base/
    General.cpp     # utilities, math, strings
    hotspot.cpp     # interaction hotspots
    strctrl.cpp     # string/config control
  game/
    fsm.cpp         # 32-state social FSM
    move.cpp        # movement/pathfinding
    videopix.cpp    # video/pixel effects
  platform/         # NEW: SDL2 shim (not original)
  data/             # NEW: BBB.DAT / music / sound / PAF parsers (not original)
```

## 4. Phases and exit criteria

Phase 0 — Tooling and extraction (done/partial)
- Parse `Setup.dat`, extract `BBB.exe`, `Cuninst.exe`, installed payload.
- Extract game data to `extracted/` (gitignored).
- Exit: reproducible extraction script + documented offsets/sizes.

Phase 1 — Static inventory (done)
- Function inventory (853 functions), imports, strings, Rich header/MSVC 6.0.
- Exit: `analysis/functions.md`, `analysis-beam/strings-imports.md`.

Phase 2 — Data formats
- Reverse PAF (`Paf.cpp`) and `.DAT` containers; document magic, records, offsets.
- Exit: parsers in `src/data/` round-trip all assets; asset listing matches game.

Phase 3 — Platform and CRT shim
- SDL2 window, timing, input, audio device; MSVC 6 CRT helpers needed by game.
- Exit: empty app window + audio device + input events under Linux.

Phase 4 — Engine base (`api/base`, `api/winapi`)
- `General.cpp`, `hotspot.cpp`, `strctrl.cpp`, keyboard/mouse.
- Exit: config tags parse; hotspots load; input flows to game.

Phase 5 — Graphics and fonts (`api/directx`)
- `graph2dhi`, `font2dhi`, palette/surface/blit parity with DirectDraw.
- Exit: original screenshots reproduce (menus/UI) under Wine comparison.

Phase 6 — Audio (`Sound.cpp`, `Paf.cpp`)
- DirectSound buffers, music/sound playback from `.DAT`.
- Exit: audio plays in sync; no crashes in mixer thread.

Phase 7 — Game components (`game/`)
- `move.cpp`, `videopix.cpp`, then `fsm.cpp` (32 states + `_INIT`).
- Exit: characters move, needs/chores/social scenes execute.

Phase 8 — Application layer (`app/bbb/`)
- `Class.cpp`, `object.cpp`, `interf.cpp`, `menu.cpp`, `game.cpp`, `main.cpp`.
- Exit: full scenario playable to day end and save/load.

Phase 9 — Oracle validation and hardening
- Automated Wine-vs-native comparison harness; fix divergences.
- Exit: defined scenario suite passes (screenshots, saves, logs).

Phase 10 — Portability
- CMake build on Linux/macOS/Windows; CI smoke.
- Exit: clean build + smoke run.

## 5. Decompilation conventions

- Keep original address in comments: `// 0x40xxxx`.
- Preserve MSVC 6.0 calling conventions (`__cdecl`/`__stdcall`/`__thiscall`).
- One function per unit where practical; split by original file.
- No invented behavior: mark unknowns `TODO(0x...)` and resolve via oracle.
- Validate each function against Wine traces before marking done.

## 6. Oracle protocol

1. Install game in a dedicated Wine prefix; record version and installed files.
2. Run original: `WINEPREFIX=... wine BBB.exe`; capture `error.log`, screenshots.
3. For each scenario, record inputs (mouse/keyboard sequence + timing).
4. Run reconstruction with same inputs/assets; diff outputs.
5. Acceptance: no crash, matching screenshots (within agreed tolerance), matching
   save/config semantics, matching log messages.

## 7. Risks

- PAF/`.DAT` formats undocumented; may require iterative RE.
- DirectDraw vtable reconstruction can be error-prone; keep shim thin.
- Static CRT + mixed Rich-header builds may imply multiple optimization levels.
- Timing/UI differences may require tolerance-based comparison.

## 8. Progress tracking

- `analysis/` and `analysis-beam/` hold RE notes.
- `src/README.md` holds tree and build notes.
- This file is the master plan; update phase status as work lands.