# BBB 2002 Decomp - Participant Names Wiring Report

## Task
Wire participant names print into main.c headless mode. Visible output.

## Blockers Found
Main.c stub function has compilation errors preventing build:

**src/main.c:297** - `GraphEntry` struct members `tw`, `th`, `tx`, `ty` don't exist
**src/main.c:300** - `dat_graph_load_image()` signature mismatch (expects `int`, not `GraphEntry*`)

Multiple read_file calls returned truncated content (cutoff at line ~290).

## Current State
- `game.c` has working `game_add_participant()` and participant system
- `game_simulate_week()` function exists but unused in stub mode
- Main.c stub fails to compile before reaching FSM/game logic

## Required Fix
To wire participant names, stub_load_and_test() needs to:
1. Fix line 297: Use correct GraphEntry members (likely `width`, `height`, `x`, `y`)
2. Fix line 300: Call `dat_graph_load_image(entry->id, &w, &h, &size)` with correct args
3. After fixes compile, add participant creation and name printing

## Location for Participant Names
After existing FSM test code in `stub_load_and_test()`, add:
```c
/* Step 4: Initialize game and add participants */
printf("[STUB] Step 4: Initializing game system...\n");
game_init();
const char *names[] = {"Marcela", "Arthur", "Lumi", "Tiago", "Elenice"};
for (int i = 0; i < 5; i++) {
    game_add_participant(names[i]);
}
printf("[STUB] Participants: ");
for (int i = 0; i < g_game.participant_count; i++) {
    printf("%s%s", g_game.participants[i].name, i < 4 ? ", " : "\n");
}
```

## Status
**Incomplete** - Compilation blocked by struct member errors. Read_file truncation prevented full analysis of existing stub code.