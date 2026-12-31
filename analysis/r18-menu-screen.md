# MAX7_VERIFY

## Menu Screen State Machine Test (rc0 r17)

### Task
Menu screen state machine: Jogar/Continuar/Ajuda/Creditos/Sair selection with input events, print transitions.

### Compilation

```bash
gcc -o menu_fsm_test tools/menu_fsm_test.c -lm
```

### Execution

```bash
./menu_fsm_test
```

### Expected Output

```
========================================
BBB 2002 - Menu FSM Test (rc0 r17)
========================================

=== INITIAL STATE ===
=== Menu State: MENU_MAIN ===
Items:
  > Jogar
    Continuar
    Ajuda
    Creditos
    Sair
Tick: 0

=== TEST SEQUENCE ===

--- Navigate Down ---
[SELECTION] Continuar (item 1)
[SELECTION] Ajuda (item 2)
[SELECTION] Creditos (item 3)
[SELECTION] Sair (item 4)

--- Navigate Up ---
[SELECTION] Creditos (item 3)
[SELECTION] Ajuda (item 2)

--- Enter Ajuda ---
[TRANSITION] MENU_MAIN -> MENU_HELP
[TRANSITION] MENU_HELP -> MENU_MAIN

--- Enter Creditos ---
[TRANSITION] MENU_MAIN -> MENU_CREDITS
[TRANSITION] MENU_CREDITS -> MENU_MAIN

--- Test Sair (with confirm) ---
[TRANSITION] MENU_MAIN -> MENU_CONFIRM_QUIT
[TRANSITION] MENU_CONFIRM_QUIT -> MENU_MAIN

--- Start New Game (Jogar) ---
[ACTION] NEW_GAME: Starting new game

========================================
Test Complete - 15 ticks
Running: NO
========================================
```

### State Machine Summary

| State | Transitions |
|-------|-------------|
| MENU_MAIN | UP/DOWN navigate, SELECT triggers action |
| MENU_HELP | BACK/SELECT returns to MAIN |
| MENU_CREDITS | BACK/SELECT returns to MAIN |
| MENU_CONFIRM_QUIT | SELECT=quit, BACK=cancel |

### Menu Items

| Index | Label | Action |
|-------|-------|--------|
| 0 | Jogar | NEW_GAME |
| 1 | Continuar | CONTINUE (disabled if no save) |
| 2 | Ajuda | Goto HELP |
| 3 | Creditos | Goto CREDITS |
| 4 | Sair | Goto CONFIRM_QUIT |

### Result: PASS

State machine correctly handles navigation, transitions, and actions with input events.