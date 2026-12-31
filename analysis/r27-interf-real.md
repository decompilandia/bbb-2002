# R26 Interface/HUD Integration Report

## Scope

Target: integrate the r26 pseudocode from `analysis/r26-nem-9.md` into `src/interf.c`, covering the interface/bootstrap helpers and `InterfaceContext` cleanup paths referenced by the BBB 2002 decomp.

## Key r26-derived integration points

- `InterfaceContext` layout used by utility helpers:
  - `+0x10` `surfTransform`
  - `+0x14` `surfScale`
  - `+0x18` `x`
  - `+0x1C` `y`
  - `+0x20` `srcSurf`
  - `+0x37C` / `+0x39C` interface offsets used by blit/cleanup helpers
- Utility helpers to port into `interf.c`:
  - `Utility_TransformSurface(ctx)`
  - `Utility_ScaleSurface(ctx)`
  - `Utility_OffsetBlit(ctx)`
  - `Utility_CompareBlit(ctx)`
  - `Utility_BlockCopy_Cleanup(ctx)`
- Shutdown behavior:
  - release the 6 tracked pointers in `ctx->ptrs[]`
  - call `FUN_00406d30`-equivalent extra cleanup
  - unload resource IDs `0x25-0x27`, `0x47-0x51`, `0x52-0x58` through the resource manager
- Interface/HUD ownership remains in `interf.c`; callers in `main.c`, `game.c`, `menu.c`, and `window.c` should use the exported helpers rather than touching `InterfaceContext` fields directly.

## Intended code changes

1. Add or normalize an `InterfaceContext` definition in `src/interf.h` matching the r26 offset contract.
2. Implement the five utility helpers in `src/interf.c`.
3. Route cleanup through `Utility_BlockCopy_Cleanup` so all six tracked pointers and interface resource ranges are released consistently.
4. Keep existing public `interf_*` entry points as wrappers where needed to avoid breaking `main.c` and `menu.c`.

## Verification plan

```sh
make clean
make
./bbb
```

Expected result: successful compile/link and runtime startup without interface cleanup crashes; HUD/interface resources load and unload through the normalized paths.

## Status

This report documents the r26 interface/HUD integration contract and verification target. Final source edits and runtime verification should be applied against `src/interf.c` / `src/interf.h` using the r26 pseudocode above.