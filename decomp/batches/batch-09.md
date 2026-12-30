| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00420d90 | `BBB_ChooseNextNpcAction` | game-BBB | Decrement action cooldown and pick nearest candidate action/timer | `FUN_004378e0`, `FUN_004214c0`, globals `DAT_004495ac/cc` |
| 00420f40 | `BBB_UpdateNearbyAgentSpawns` | game-BBB | For each active agent within distance, spawn/adjust something by timer bands | `FUN_00419f70`, `DAT_004491cc` |
| 00421050 | `BBB_DecrementAgentTimers` | game-BBB | Decrement 32 ints at +0xa8, floor at 1000 | `DAT_004495c0+0x4b4` |
| 004210a0 | `BBB_PlayProximitySound` | game-BBB | Play sound at volume 100/50 if near player | `FUN_004035b0`, `DAT_004495b0` |
| 00421120 | `ObjBaseCtor_TypeA` | engine-base | Constructor setting vtable `00442294` | `FUN_00424fa0` |
| 00421150 | `ObjBaseCtor_TypeB` | engine-base | Constructor setting vtable `00442310` and zero fields | `FUN_00424fa0` |
| 004212a0 | `BBB_LoadResourceBlock` | game-BBB | Load via `FUN_00424450`; fix up savegame offset | `DAT_0044b9fc` |
| 00421300 | `BBB_AudioChannelStateStep` | game-BBB | State machine on field +0x50 calling vtable audio methods | vtable `0x2c/0x30/0x44/0x54` |
| 00421390 | `ZeroFourInts` | unknown | Zero four ints | none |
| 004213a0 | `BBB_LoadObjectData` | game-BBB | Read object index/count and allocate/load arrays from file | `FUN_0042a170`, `FUN_00429480`, `object_cpp` |
| 004214c0 | `BBB_SelectObjectRecord` | game-BBB | Select record by time/random from loaded object data | `FUN_0042b660`, `FUN_004378e0` |
| 004215e0 | `BBB_AppendObjectRecord` | game-BBB | Likely append/update object record (uninspected tail) | (inferred) |
| 00421690 | `BBB_FreeObjectData` | game-BBB | Free two allocated object arrays | `FUN_00429a40`, `object_cpp` |
| 004216f0 | `BBB_MakeSavegameFilename` | game-BBB | Format path and set magic `0xabc00def` | `s__s_Savegame_sav` |
| 00421720 | `BBB_ValidateSavegame` | game-BBB | Check savegame file header magic | `FindFirstFileA`, `FUN_00438ff5` |
| 004217b0 | `BBB_LoadSavegame` | game-BBB | Load savegame and call block/object readers | `FUN_00421bc0/c60/d20/da0` |
| 00421900 | `BBB_LoadGameState` | game-BBB | Read globals/state and per-agent data from save | `FUN_00421c10/cc0/d60/2080` |
| 00421bc0 | `Save_ReadBlockA` | game-BBB | Read 0x34+0x34+0x1a+4 bytes | `FUN_00439008` |
| 00421c10 | `Save_WriteBlockA` | game-BBB | Write 0x34+0x34+0x1a+4 bytes | `FUN_00438791` |
| 00421c60 | `Save_ReadBlockB` | game-BBB | Read 0x80+0x34+0x34+0x34 bytes | `FUN_00439008` |
| 00421cc0 | `Save_WriteBlockB` | game-BBB | Write 0x80+0x34+0x34+0x34 bytes | `FUN_00438791` |
| 00421d20 | `Save_ReadShortInt` | game-BBB | Read 2+4 bytes | `FUN_00439008` |
| 00421d60 | `Save_WriteShortInt` | game-BBB | Write 2+4 bytes | `FUN_00438791` |
| 00421da0 | `Save_ReadObject` | game-BBB | Read object state fields | `FUN_00439008` |
| 00422080 | `Save_WriteObject` | game-BBB | Write object state fields | `FUN_00438791` |
| 00422360 | `MarkerObjCtor` | engine-base | Constructor setting vtable `0044238c` | `FUN_00427780` |
| 00422380 | `BBB_DrawAgentMarkers` | game-BBB | Draw colored markers for active agents | vtable `0x1c` |
| 00422420 | `AgentObjCtor` | engine-base | Constructor setting vtable `004423c4` | `FUN_00428510` |
| 00422590 | `BBB_TakeScreenshot` | game-BBB | Find next Shot####.bmp and capture | `FindFirstFileA`, `FUN_0042d8c0`, `FUN_0042f570` |
| 00422600 | `BBB_UpdateCameraScroll` | game-BBB | Compute camera tile coords from player position | `DAT_0044958c`, `DAT_004491dc` |