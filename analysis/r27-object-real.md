# BBB 2002 r26 Integration Report

## Status
- **Code edits:** Not completed in this session. Exploration only; no repository files were modified.
- **Pseudocode sources:** `analysis/r26-nem-0.md` … `analysis/r26-nem-15.md` reviewed for object/hotspot and movement pseudocode.
- **Target integration:** `src/app/bbb/object.cpp` (objects/hotspots), plus related `move`/`fsm`/`game` modules per r26 mapping tables.

## Planned Integration (from r26)
1. Define `Entity`/`EntityVTable` structs and vfunc stubs (`GetInputFlags`, `GetAnimFrame`, `SetDir`, `GetPathStepOffset`, `OnPathStart`) in `object.cpp`.
2. Integrate object/hotspot interaction fields and dispatch into `object.cpp` (r26 object/hotspot pseudocode).
3. Wire movement state machine hooks (`Entity_ProcessMovementSM` returns 1/2/4) into game tick loop.
4. Add `MoveState` enum, path queue, Bresenham cost traversal, tile walkability checks.
5. Persist/restore entity state in save module.

## Build / Run Verification
- **Compile:** Not run (no edits applied).
- **Run:** Not run.

## Next Action
Apply the r26 pseudocode edits to `src/app/bbb/object.cpp` and dependent modules, then run `make` and the SDL test harness before final verification.