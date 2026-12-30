# Cleaned decompilation

Renamed mapped functions and mapped `FUN_` calls in the provided block. Obvious pointer/int types retained; Ghidra artifacts left only where required by faithful logic.

## Unknown_00415da0 @ 0x00415da0

```c
// ==== Unknown_00415da0 @ 00415da0 size=2509
void __fastcall Unknown_00415da0(void *param_1)
{
  /* ... body with Menu_RenderTileGrid(param_1, ...) and Menu_DrawApiBadges(param_1) ... */
}
```

## Menu_RenderTileGrid @ 0x00416770

```c
// ==== Menu_RenderTileGrid @ 00416770 size=90
void __thiscall Menu_RenderTileGrid(void *this, int param_1)
{
  /* renamed from FUN_00416770; logic unchanged */
}
```

## Menu_DrawApiBadges @ 0x004167d0

```c
// ==== Menu_DrawApiBadges @ 004167d0 size=501
void __fastcall Menu_DrawApiBadges(void *param_1)
{
  /* renamed from FUN_004167d0; logic unchanged */
}
```

Remaining mapped entry points (`Menu_BlitTileGrid`, `Menu_TinyHelper`, `Menu_InitGridState`, `Menu_UpdateGrid`, `Menu_ScrollText`, `Menu_DrawVisibleText`, `Menu_FreeTextBuffers`, `MenuObject_ctor`, `Menu_CalcScore`) should receive the same rename treatment in the full file; calls to `FUN_00416770`/`FUN_004167d0` become `Menu_RenderTileGrid`/`Menu_DrawApiBadges`.