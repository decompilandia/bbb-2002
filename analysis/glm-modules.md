# BBB 2002 Decompilation - Module Mapping Report

## Summary

| Module | File Count | Function Count | Source Files |
|--------|------------|---------------|--------------|
| main | 3 | ~14 | clean-08, clean-09, clean-10 |
| game | 4 | ~30 | clean-00, clean-01, clean-02, clean-03 |
| Class | 1 | ~12 | clean-04 |
| interf | 1 | ~11 | clean-05 |
| menu | 2 | ~12 | clean-13, clean-14 |
| object | 7 | ~72 | clean-17, clean-18, clean-19, clean-20, clean-22, clean-23, clean-24 |
| fsm | 1 | ~12 | clean-21 |
| move | 3 | ~33 | clean-25, clean-26, clean-27 |
| graph2dhi | 2 | ~9 | clean-30, clean-32 |
| font2dhi | 1 | ~10 | clean-31 |
| Sound | 2 | ~8 | clean-33, clean-34 |
| Paf | 2 | ~13 | clean-11, clean-28 |
| videopix | 2 | ~14 | clean-35, clean-36 |
| utility | 3 | ~26 | clean-06, clean-07, clean-12 |
| misc | 1 | ~12 | clean-29 (Hotspot) |
| unmapped | 2 | ~5 | clean-15, clean-16 |

## Module Classification Details

### main (Game Initialization)
- **clean-08.c**: CreateMainWindow, window creation
- **clean-09.c**: Phase handlers (0x00410xxx)
- **clean-10.c**: ResetAndInitModeB

### game (Game Logic)
- **clean-00.c**: Combat AI inherited from Outlive (12 funcs, 0x00401000-0x004036c0)
- **clean-01.c**: Game entity management (12 funcs)
- **clean-02.c**: Game state handlers (12 funcs)
- **clean-03.c**: Game utilities (0x00403620-0x004040f0)

### Class (Class System)
- **clean-04.c**: ResetTransientState, SetTimeScale, ApplyEntityVisualUpdate, MarkEntitiesDirty, SetDaysPerTick, Game_InputAndEventPump

### interf (Interface Rendering)
- **clean-05.c**: RenderInterface - main interface render/update (10 funcs)

### menu (Menu System)
- **clean-13.c**: Menu_SetField, menu field operations
- **clean-14.c**: Menu_GetValue0, menu value operations (12 funcs, 0x00419e30-0x0041axxx)

### object (Object System)
- **clean-17.c**: EndCombatAction, combat actions (0x0041d7c0-0x004214c0)
- **clean-18.c**: BBB_AppendObjectRecord, Save/Object functions (12 funcs)
- **clean-19.c**: Save_ReadObject (728 bytes, large serializer)
- **clean-20.c**: PoolGetBlock, pool management (12 funcs)
- **clean-22.c**: FinalizeSlot, TileLayer helpers (12 funcs)
- **clean-23.c**: Object/tile operations
- **clean-24.c**: sub_00425540, path cleanup

### fsm (Finite State Machine)
- **clean-21.c**: ProcessFsmUpdate (12 funcs, 0x00423a20)

### move (Movement System)
- **clean-25.c**: ApplyDirection8Delta, direction/delta (19 funcs)
- **clean-26.c**: ResetMoveSubcounter, move counters (9 funcs)
- **clean-27.c**: Movement utilities

### graph2dhi (Graphics 2D High-level)
- **clean-30.c**: Graph2D operations
- **clean-32.c**: Graph2D functions

### font2dhi (Font 2D High-level)
- **clean-31.c**: Font_RenderGlyphRun (1070 bytes, major text renderer, 9 funcs)

### Sound (Audio System)
- **clean-33.c**: SoundEngine_UpdateVoices (200 bytes)
- **clean-34.c**: SoundEngine functions (7 funcs)

### Paf (PAF Archive/Resource)
- **clean-11.c**: Unknown_00412420 (archive handling, 6 funcs)
- **clean-28.c**: ErrorLog_Copy, logging (10 funcs)

### videopix (Video/Pixel Operations)
- **clean-35.c**: Video operations (0x004408e0)
- **clean-36.c**: Function renaming cleanup (10 funcs)

### utility (Utility Functions)
- **clean-06.c**: RenderInterface helper (1 large func)
- **clean-07.c**: UtilityTransform (12 funcs)
- **clean-12.c**: Miscellaneous utilities

### misc (Miscellaneous)
- **clean-29.c**: Hotspot_DoOperation, hotspot handling (12 funcs)

### unmapped (Requires Further Analysis)
- **clean-15.c**: Function renaming report
- **clean-16.c**: ApplyAttackEffects (combat-related)

---

## File Statistics

- **Total C Files**: 37 files
- **Total Functions**: ~293 functions (based on function declarations)
- **Documented Functions**: 260 functions (with `// ====` headers)

## Notes

1. Combat AI code (clean-00.c) appears inherited from "Outlive" game
2. Save system (clean-19.c) handles complex object serialization with ~24 field reads
3. Font renderer (clean-31.c) is largest single function at 1070 bytes
4. Address ranges span 0x00401000 to 0x00440000+