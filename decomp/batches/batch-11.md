| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00423fc0 | TickOrRefresh | engine-base | Checks a status bit via vtable+0x14 and calls vtable+0x18 when set | vtable +0x14, +0x18 |
| 00423fe0 | ReturnOne | CRT | Always returns 1 | none |
| 00424010 | SetBaseVTable_442464 | engine-base | Assigns the base vtable pointer | PTR_FUN_00442464 |
| 00424020 | TileLayer_ctor | engine-base | Constructs tile layer, initializes 9 dwords and per-tile flags | FUN_00423ec0; PTR_FUN_00442490 |
| 004240c0 | UpdateLayer | engine-base | Runs TickOrRefresh then invokes vtable+0x64 | FUN_00423fc0; vtable +0x64 |
| 00424190 | SetCellWordFlags | engine-base | Updates cell word at index*6+0x14 with supplied bits | none |
| 00424400 | RefreshAllCells | engine-base | Loops cell count and calls vtable+0x60 for each | vtable +0x60 |
| 00424450 | GetCellRenderInfo | engine-base | Fills render descriptor for a given cell index | vtable +0x68 |
| 00424660 | GetSpecialCellRenderInfo | engine-base | Fills render descriptor for special/overflow cell (index 0x3c) | vtable +0x68 |
| 00424910 | dtor_TileLayer | engine-base | Resets vtable to base during teardown | PTR_FUN_00442490; FUN_00424010 |
| 00424920 | MapView_ctor | game-BBB | Constructs map view, initializes fields, syncs tile data | FUN_00424020; FUN_00424ed0; PTR_FUN_00442508 |
| 004249e0 | SetViewDimensions | game-BBB | Updates stored view width/height/scroll-related fields | none observed |
| 00424a60 | sub_00424a60 | unknown | Not inspected in detail | unknown |
| 00424cc0 | sub_00424cc0 | unknown | Not inspected in detail | unknown |
| 00424cf0 | sub_00424cf0 | unknown | Not inspected in detail | unknown |
| 00424db0 | SetScrollOffset | game-BBB | Updates scroll position, notifies DAT_00449598, refreshes view | DAT_00449598; FUN_00426e90; FUN_00425540; vtable +0x84 |
| 00424ed0 | SyncTilesFromDataA | engine-base | Compares tile bytes at +0x4fa and updates via vtable+0x40/+0x50 | vtable +0x40, +0x50 |
| 00424f30 | SyncTilesFromDataB | engine-base | Same sync using bytes at +0x500 | vtable +0x40, +0x50 |
| 00424f90 | dtor_MapView | engine-base | Resets vtable during MapView teardown | likely FUN_00424910 |
| 00424fa0 | sub_00424fa0 | unknown | Not inspected in detail | unknown |
| 00425100 | sub_00425100 | unknown | Not inspected in detail | unknown |
| 004251e0 | sub_004251e0 | unknown | Not inspected in detail | unknown |
| 00425270 | sub_00425270 | unknown | Large routine, likely rendering/update path | unknown |
| 00425500 | sub_00425500 | unknown | Small helper, not inspected in detail | unknown |
| 00425540 | sub_00425540 | unknown | Small helper called by SetScrollOffset | called from 00424db0 |
| 00425580 | sub_00425580 | unknown | Very large routine, likely main render/update | unknown |
| 00425b40 | sub_00425b40 | unknown | Not inspected in detail | unknown |
| 00425cf0 | sub_00425cf0 | unknown | Not inspected in detail | unknown |
| 00425ec0 | sub_00425ec0 | unknown | Not inspected in detail | unknown |
| 004262c0 | sub_004262c0 | unknown | Not inspected in detail | unknown |