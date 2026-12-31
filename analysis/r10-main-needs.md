# BBB 2002 Decomp Report

## Task
Wire `needs.c` functions into main.c headless stub mode for visible output.

## Status: IN Progress (Compilation Errors)

## Work Completed
1. **Added `#include "needs.h"`** to src/main.c
2. **Integrated needs system test** into `stub_load_and_test()` function including:
   - Needs initialization
   - Decay simulation over 10 ticks
   - Application of eat/sleep/fun actions
   - Urgent need detection
   - Critical threshold warning

## Compilation Errors Encountered
The existing main.c stub code has API mismatches that need fixing:
- `GraphEntry` struct fields (`tw`, `th`, `tx`, `ty`, `data_size`) don't match header
- `dat_graph_load_image()` signature mismatch (expects `int image_id, uint16_t*, uint16_t*, uint32_t*`)
- `dat_graph_free()` function not declared
- `game_wire_participants()` and `game_print_participants()` not declared

## What Needs to Happen Next
```c
// Fix lines 298-302 in main.c - comment out broken sprite code or update to match dat.h API
// Fix line 312 - use correct cleanup function
// Fix lines 319,322 - implement or stub missing game functions
```

## Verification Command
```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm && timeout 10 /tmp/bbb
```

## Expected Output (once fixed)
After needs test section:
```
[STUB] Step 5.5: Testing needs system...
[STUB] Initial needs state:
[NEEDS] Char  0: H=70 S=80 Hy=75 F=60 | Urgent: Fun
[STUB] Simulating 10 ticks of needs decay...
[STUB] Tick  1: [NEEDS] Char  0: H=69 S=79 Hy=75 F=59 | Urgent: Fun
...
[STUB] Step 5.5 COMPLETE: Needs system active
```

## Calls Used: 5/7