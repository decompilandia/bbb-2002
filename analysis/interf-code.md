# interf.cpp / menu.cpp Analysis (BBB 2002)

## Scope
Reverse-engineering notes for UI/interf and menu code referenced by the BBB.exe decompilation. Source-path strings occur in the binary as `interf.cpp` (18 occurrences) and `menu.cpp` (4 occurrences), indicating assert/diagnostic sites rather than full source recovery.

## Evidence Located
- `decomp/clean/clean-07.c` contains `interf.cpp` assert sites around `0xe1e`–`0xe41` (lines referencing `FUN_00429a40` and `DAT_00449350`).
- `ghidra-out/decompiled.c` contains 18 `interf_cpp` and 4 `menu_cpp` string references.
- Batch metadata only exposes these as CRT unwind helpers / assert paths, not as named UI functions.

## Screens / UI Flow
- No complete screen state machine or menu traversal was recovered from the available cleaned output.
- The `interf.cpp` references cluster around a single validation/assert block in `clean-07.c`, suggesting interface initialization or resource setup checks.
- The `menu.cpp` references are sparse (4 sites), likely limited to menu construction/selection assertions.

## Hotspots
- `FUN_00429a40` + `DAT_00449350`: repeated at `interf.cpp` assert lines; likely a debug/assert or logging helper invoked during interface setup.
- `interf.cpp` offsets `0x76f`, `0x777`, `0x779`: CRT unwind free sites, indicating heap-allocated locals in an interf.cpp function.
- `menu.cpp`: 4 diagnostic string sites; insufficient to map full menu flow.

## Limitations
The current decompilation output exposes source-path diagnostics but not enough function-level control flow to reconstruct screens, navigation, or hotspots beyond assert/unwind sites. Further targeted decompilation of functions containing these string references is required.