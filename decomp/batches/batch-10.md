| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00422680 | PresentFrame | engine-DirectX | End scene and present rendered frame via device | DAT_0044b9f8 (+0x24,+0x2c) |
| 004226d0 | InitBaseObject | engine-base | Base constructor/initializer | none |
| 004226f0 | PoolInsertBlock | engine-base | Insert data block into pool free/active list | memcpy word/byte loops |
| 004227b0 | PoolLookupBlock | engine-base | Find block by key and copy data out | list traversal |
| 00422840 | PoolRemoveBlock | engine-base | Remove block by key back to free list | list unlink |
| 004228b0 | PoolGetBlock | engine-base | Get block by key with lock flag | returns 0/1 |
| 00422970 | FreeFsmArrays | game-BBB | Free allocated FSM arrays and reset | s_E__WORK...fsm; FUN_00429a40 |
| 00422a20 | IsBlockLocked | engine-base | Check high bit/lock state of cached block | none |
| 00422a60 | FreeTwoAllocs | game-BBB | Free two allocations and zero fields | s_E__WORK...fsm; FUN_00429a40 |
| 00422ac0 | InitVtableObject | engine-base | Set vtable PTR_LAB_00442404 and zero fields | none |
| 00423730 | DestroyFsmComponent | game-BBB | Cleanup FSM component | unknown |
| 004237a0 | InitFsmComponent | game-BBB | Construct FSM component | calls FUN_004226d0 |
| 004237c0 | LoadFsmData | game-BBB | Allocate arrays and init FSM from params | s_E__WORK...fsm; FUN_00429480, FUN_004226f0 |
| 004238a0 | ProcessFsmEvent | game-BBB | Dispatch event to slot and cache block | vtable call, FUN_00423940, FUN_004227b0 |
| 00423940 | ResetStateSlot | game-BBB | Reset slot state count | none |
| 00423980 | UpdateSlotState | game-BBB | Slot state helper | unknown |
| 004239e0 | SlotHelperSmall | unknown | Small slot helper | unknown |
| 00423a20 | ProcessFsmUpdate | game-BBB | Larger FSM update routine | unknown |
| 00423b10 | SlotHelperA | unknown | Small helper | unknown |
| 00423b50 | SlotHelperB | unknown | Small helper | unknown |
| 00423b90 | SlotHelperC | unknown | Small helper | unknown |
| 00423bc0 | HandleFsmMessage | game-BBB | Larger FSM message handler | unknown |
| 00423cf0 | FreeSlot | game-BBB | Free/reset a slot | called by 00423f90 |
| 00423d40 | SlotHelperD | unknown | Slot helper | unknown |
| 00423dd0 | DestroyFsmArrays | game-BBB | Free arrays and reset fields | s_E__WORK...fsm; FUN_00429a40 |
| 00423ec0 | InitFsmSlot | game-BBB | Initialize FSM slot object | vtable PTR_FUN_00442464 |
| 00423f10 | IsSlotActive | game-BBB | Check slot active state | none |
| 00423f30 | Noop | unknown | Empty function | none |
| 00423f40 | ActivateSlot | game-BBB | Activate slot and notify | DAT_00449598, FUN_00426f40 |
| 00423f90 | FinalizeSlot | game-BBB | Finalize slot if conditions met | calls FUN_00423cf0 |