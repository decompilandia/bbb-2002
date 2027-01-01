# Kitchen/Cooking FSM Report

## Status
Exploration halted before code edits were applied. No repository files were modified in this session.

## Relevant Code Found
- `src/fsm.c` defines `FSM_ST_COOKING` and `FSM_ST_PRAISE_COOK`.
- Cooking is already grouped with timed activity states (`FSM_ST_COOKING` transitions after `state_timer > 4.0f`).
- Hunger need can select `FSM_ST_COOKING` in `pick_need_based_state()`.
- State name table includes `"COOKING"` and `"PRAISE_COOK"`.

## Intended Next Edit
Implement/verify kitchen/cooking FSM behavior:
1. Ensure `FSM_ST_COOKING` updates character position toward kitchen area instead of only timing out.
2. Add completion side effects (hunger reduction / cooking praise transition).
3. Add or update tests covering cooking entry, timer, completion, and need effects.
4. Run `make` / `max7` verification and record results.

## Verification
Not run; no edits were made.