| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 00416770 | Menu_RenderTileGrid | game-BBB | Render 15x20 tile grid from `this+0x8d0` | FUN_0042f020 |
| 004167d0 | Menu_DrawApiBadges | game-BBB | Draw API/badge markers and labels in grid | `<C_1>`, `<C_5>`, `API_Ba`; FUN_00412350, FUN_0042bb30, FUN_004381e5 |
| 004169d0 | Menu_BlitTileGrid | game-BBB | Blit 15x20 tile rects to surface | FUN_0042d8c0, FUN_0042ee50, DAT_004491c0 |
| 00416a50 | Menu_TinyHelper | game-BBB | Small helper (size 13) | (none visible) |
| 00416a60 | Menu_InitGridState | game-BBB | Initialize menu grid-related state | (decomp) |
| 00416b60 | Menu_UpdateGrid | game-BBB | Update menu grid entries | (decomp) |
| 00416c00 | Menu_ScrollText | game-BBB | Update/render scrolling text entries | FUN_0042bad0, FUN_0042d140, FUN_00412290 |
| 00416dd0 | Menu_DrawVisibleText | game-BBB | Draw visible scrolling text entries | FUN_0042bb30 |
| 00416e30 | Menu_FreeTextBuffers | game-BBB | Free two menu buffers | `menu.cpp`; FUN_00429a40 |
| 00416e80 | MenuObject_ctor | game-BBB | Construct menu object, init arrays | vtable PTR_FUN_004421d8 |
| 00416fa0 | Menu_CalcScore | game-BBB | Compute score/rating from player stats | DAT_004495c0 |
| 00417160 | Menu_SetField | game-BBB | Small setter (size 34) | (decomp) |
| 00417190 | Menu_UpdateField | game-BBB | Update a menu field (size 136) | (decomp) |
| 00417220 | Menu_MainLoop | game-BBB | Large menu state machine/update | DAT_004495c0, DAT_004495ac |
| 004194c0 | Menu_RenderPanel | game-BBB | Render menu panel/UI (size 853) | (decomp) |
| 00419870 | Menu_HandleInput | game-BBB | Handle menu input (size 110) | (decomp) |
| 00419920 | Menu_GetFlag | game-BBB | Tiny accessor (size 38) | (decomp) |
| 00419950 | Menu_UpdateSelection | game-BBB | Update selection state (size 443) | (decomp) |
| 00419b60 | Menu_ResetCounter | game-BBB | Reset counter (size 34) | (decomp) |
| 00419b90 | Menu_DrawItem | game-BBB | Draw a menu item (size 91) | (decomp) |
| 00419c10 | Menu_DrawItemAlt | game-BBB | Alternate item draw (size 91) | (decomp) |
| 00419c70 | Menu_LayoutItems | game-BBB | Layout menu items (size 115) | (decomp) |
| 00419cf0 | Menu_ProcessCommand | game-BBB | Process menu command (size 313) | (decomp) |
| 00419e30 | Menu_GetValue0 | game-BBB | Simple getter (size 55) | (decomp) |
| 00419e70 | Menu_GetValue1 | game-BBB | Simple getter (size 55) | (decomp) |
| 00419eb0 | Menu_GetValue2 | game-BBB | Simple getter (size 55) | (decomp) |
| 00419ef0 | Menu_GetValue3 | game-BBB | Simple getter (size 55) | (decomp) |
| 00419f30 | Menu_GetValue4 | game-BBB | Simple getter (size 55) | (decomp) |
| 00419f70 | Menu_Animate | game-BBB | Animate menu elements (size 287) | (decomp) |
| 0041a090 | Menu_Finalize | game-BBB | Finalize menu state (size 294) | (decomp) |