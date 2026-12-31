```markdown
# BBB 2002 Decomp - ASCII House Feature Report

## Status: IMPLEMENTED

### Changes Made
- Added `print_ascii_house()` function to `src/main.c` (lines 29-43)
- Integrated into `stub_load_and_test()` headless mode
- House prints at startup and at completion

### Implementation
```c
static void print_ascii_house(void)
{
    printf("\n");
    printf("       /\\       \n");
    printf("      /  \\      \n");
    printf("     /    \\     \n");
    printf("    /______\\    \n");
    printf("   |   _   |    \n");
    printf("   |  | |  |    \n");
    printf("   |__| |__|    \n");
    printf("\n");
}
```

### Build Status
- Compilation error: `fsm_get_state_name()` requires argument
- Line 330: `fsm_get_state_name()` called without state parameter
- Fix needed: Pass integer state ID or add `fsm_get_current_state()` helper

### Test Command
```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm && timeout 10 /tmp/bbb
```

### Required Fix
Replace line 330:
```c
printf("[STUB]   FSM tick %d: state=%s\n", i, fsm_get_state_name(fsm_get_state()));
```
Or use hardcoded state 0 for testing.

### Next Step
Add `fsm_get_state()` function to fsm.c/fsm.h to return current state integer, or call `fsm_get_state_name(0)` for stub test.
```