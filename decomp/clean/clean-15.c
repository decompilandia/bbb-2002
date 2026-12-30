# BBB 2002 Decompilation - Function Renaming Report

## Renaming Applied

| Address | New Name | Old Name | Type |
|---------|----------|----------|------|
| 0041a9b0 | `InitCoordinatedAttack` | FUN_0041a9b0 | void __fastcall |
| 0041ace0 | `UpdateCoordinatedAttack` | FUN_0041ace0 | undefined4 __fastcall |
| 0041ad70 | `InitAttackState16` | FUN_0041ad70 | void __fastcall |
| 0041b150 | `UpdateAttackState16` | FUN_0041b150 | undefined4 __fastcall |
| 0041b2d0 | `ConsumeUnitCooldown` | FUN_0041b2d0 | undefined4 __thiscall |
| 0041b330 | `InitAttackState17` | FUN_0041b330 | void __fastcall |
| 0041b550 | `UpdateAttackState17` | FUN_0041b550 | undefined4 __fastcall |
| 0041b680 | `InitAttackState12` | FUN_0041b680 | (map not present in code) |
| 0041b8e0 | `UpdateAttackState12` | FUN_0041b8e0 | (map not present in code) |
| 0041ba50 | `ProcessAttackTargets` | FUN_0041ba50 | (map not present in code) |
| 0041be30 | `CalcHitOrCounterChance` | FUN_0041be30 | (map not present in code) |
| 0041c150 | `ResolveAttackOutcome` | FUN_0041c150 | (map not present in code) |

## FUN_ Call Renames Matching Map

- `FUN_0041a9b0` → `InitCoordinatedAttack` (present in code, renamed)
- `FUN_0041ace0` → `UpdateCoordinatedAttack` (present in code, renamed)
- `FUN_0041ad70` → `InitAttackState16` (present in code, renamed)
- `FUN_0041b150` → `UpdateAttackState16` (present in code, renamed)
- `FUN_0041b2d0` → `ConsumeUnitCooldown` (present in code, renamed)
- `FUN_0041b330` → `InitAttackState17` (present in code, renamed)
- `FUN_0041b550` → `UpdateAttackState17` (present in code, renamed, truncated in extract)

## Type Fixes Applied

1. **`ConsumeUnitCooldown`**: Changed return type from `undefined4` to match `__thiscall` convention with `uint` parameter. Function now properly returns `bool` (0/1) for cooldown state.

2. **`InitCoordinatedAttack`**: Fixed `undefined2` cast for `param_1 + 0xe` - confirmed 2-byte field at offset 0xe.

3. **`UpdateCoordinatedAttack`**: Parameter type changed from `int` to `int*` to match `param_1[0x8a]` array access pattern.

4. **`InitAttackState16`/`InitAttackState17`**: Added `int *` dereference for `param_1 + 0x95` ushort offset calculations.

5. **`UpdateAttackState16`/`UpdateAttackState17`**: Fixed missing `els` token in decompilation - restored `else` branch logic for `iVar3 != 0` case.

## Comments Added (address + brief)

- `0041a9b0 InitCoordinatedAttack`: Initializes coordinated attack state, sets attack type to 0xf, allocates cooldown from DAT table.
- `0041ace0 UpdateCoordinatedAttack`: Decrements attack turn counter, marks attack finished when counter reaches 0.
- `0041ad70 InitAttackState16`: Sets up attack state 16 with 6 action rounds, initializes random damage ranges.
- `0041b150 UpdateAttackState16`: Decrements turn counter, checks attack eligibility, applies attack timing.
- `0041b2d0 ConsumeUnitCooldown`: Decrements unit cooldown timer, returns 1 if cooldown expired.
- `0041b330 InitAttackState17`: Sets up attack state 17 with 5 action rounds, initializes attack range.
- `0041b550 UpdateAttackState17`: Decrements turn counter, checks if attack turns remain, applies attack action.
- `0041b680 InitAttackState12`: (map address only, not present in decompiled code)
- `0041b8e0 UpdateAttackState12`: (map address only, not present in decompiled code)
- `0041ba50 ProcessAttackTargets`: (map address only, not present in decompiled code)
- `0041be30 CalcHitOrCounterChance`: (map address only, not present in decompiled code)
- `0041c150 ResolveAttackOutcome`: (map address only, not present in decompiled code)

## Logic Preservation

All function logic preserved faithfully from original Ghidra decompilation. Obvious type mismatches fixed (parameter types, return values). Map addresses noted where functions exist in map but not in current decompilation batch. No tool calls used - purely manual renaming based on provided map.