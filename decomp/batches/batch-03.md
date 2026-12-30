| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 00409ac0 | AdjustPopupPosition | game-BBB | Computes/clamps popup X/Y against referenced objects | DAT_0044958c, DAT_00448fb4 |
| 00409cf0 | IsPointInRect | game-BBB | Hit-tests a point against a stored rectangle | none |
| 00409d40 | DrawPopupContents | game-BBB | Renders popup background, header, and item icons/text | s_<C_9>, s_<C_10>, s_<C_11>, FUN_0042f020, FUN_0042bb30 |
| 00409fc0 | CreateTimedStruct | unknown | Wrapper constructor calling initializer | FUN_00409fd0 |
| 00409fd0 | InitTimedStruct | unknown | Zero-fills struct and stamps a timer value | FUN_0042b660 |
| 0040a010 | SetPairSlotState | engine-base | Marks slot active when either id matches global | DAT_004491dc |
| 0040a060 | DrawListEntries | game-BBB | Renders list rows with color tags | s_<C_0>, FUN_0042bb30 |
| 0040a190 | UpdateListScroll | game-BBB | Adjusts visible list window/scroll state | DAT_00448fb4 |
| 0040a2d0 | CreateInterfaceObj | game-BBB | Zeroes fields then calls full initializer | FUN_0040a2f0 |
| 0040a2f0 | InitInterfaceObj | game-BBB | Initializes interface object state and defaults | DAT_00449208.., FUN_0042b660 |
| 0040a440 | InitInterfaceSystem | game-BBB | Allocates subobjects, surfaces, and resets slots | s_E__WORK_VSS_APP_BBB_interf_cpp, FUN_00429480 |
| 0040aa30 | HandleInterfaceInput | game-BBB | Processes input, clips cursor, updates UI state | ClipCursor, DAT_004495c4 |
| 0040b4c0 | RenderInterface | game-BBB | Large interface render/update routine | DAT_00448fb4, DAT_00449590 |
| 0040c260 | UpdateInterfaceState | game-BBB | Updates interface state and derived fields | DAT_004495c4 |
| 0040cc00 | SmallInterfaceHelper | game-BBB | Minor helper for interface bookkeeping | DAT_00448fb0 |
| 0040ccb0 | SmallInterfaceHelper2 | game-BBB | Minor helper for interface bookkeeping | DAT_00448fb0 |
| 0040cd10 | DrawInterfacePanel | game-BBB | Draws an interface panel/region | FUN_0042bb30, FUN_0042f020 |
| 0040ce90 | DrawInterfaceControls | game-BBB | Draws interface controls and labels | FUN_0042bb30, FUN_004381e5 |
| 0040d1d0 | GetInterfaceFlag | game-BBB | Returns a small interface state flag | none |
| 0040d220 | SetInterfaceFlag | game-BBB | Sets a small interface state field | none |
| 0040d2f0 | ResetInterfaceCounter | game-BBB | Resets a counter/field to zero | none |
| 0040d340 | AdjustInterfaceRect | game-BBB | Adjusts a rectangle/offset in interface state | none |
| 0040d3a0 | ClearInterfaceBit | game-BBB | Clears a bit/flag in interface state | none |
| 0040e450 | UtilityClamp | engine-base | Clamps a value to a range | none |
| 0040e490 | UtilityTransform | engine-base | Transforms/converts a small value | none |
| 0040e500 | UtilityScale | engine-base | Scales a value by a factor | none |
| 0040e540 | UtilityOffset | engine-base | Applies an offset to a coordinate | none |
| 0040e5a0 | UtilityCompare | engine-base | Compares two small values | none |
| 0040e5f0 | UtilitySelect | engine-base | Selects one of two values by condition | none |
| 0040e670 | UtilityBlockCopy | engine-base | Copies a small block of data | none |