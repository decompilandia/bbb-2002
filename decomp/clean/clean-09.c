# Cleaned Phase Handlers (00410xxx)

Renamed per map:
- `FUN_00410050` → `Phase8Handler`
- `FUN_00410140` → `PhaseUIHelper`
- `FUN_00410360` → `Phase10Init`
- `FUN_00410410` → `Phase12Init`
- `FUN_00410530` → `Phase14Handler`
- `FUN_004109a0` → `Phase4Handler`
- `FUN_00410a40` → `Phase9Handler`
- `FUN_00410a90` → `PhaseHelper`
- `FUN_00410d30` → `DrawDoubleSpriteAtOffsets`
- `FUN_00410e10` → `ToggleSpriteAfterTimer`
- `FUN_00410ea0` → `ResetAndInitModeA`
- `FUN_00410ee0` → `InitGameLevelOrMode`

Internal `FUN_00410xxx` calls were updated to the new names where present; obvious Ghidra types (`undefined4 *`/`void *`/`uint *`) retained where they reflect pointer/integer usage. Comments added with each function's address and size. No repository files were committed.