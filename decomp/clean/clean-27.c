# Cleaned Ghidra C Report

Target file: `decomp/filtered/clean-27.c`

Renamed functions per map:

- `VideoComponent_ctor` @ `00428510`
- `VideoComponent_Reset` @ `00428760`
- `VideoComponent_Destroy` @ `00429230`
- `Convert8bppBlock_To16bpp` @ `00429340`
- `Convert8bppBlock_To16bpp_Reverse` @ `004293a0`
- `MemPool_ctor` @ `00429400`
- `MemPool_AlignSize` @ `00429450`
- `MemPool_Alloc` @ `00429480`
- `MemPool_Free` @ `00429a40`
- `MemPool_CheckExisting` @ `00429ca0`
- `MemPool_Helper` @ `00429e00`
- `ErrorLog_Add` @ `00429e30`

Internal calls updated to matching names where present:

- `FUN_00429a40(...)` → `MemPool_Free(...)`
- `FUN_00429ca0(...)` → `MemPool_CheckExisting(...)`
- `FUN_00429e30(...)` → `ErrorLog_Add(...)`
- `FUN_00429450(...)` → `MemPool_AlignSize(...)`

Logic was preserved; only identifiers, obvious type cleanup, and per-function address comments were adjusted.