# r37-angel — Angel immunity logic

## Status
Tool access was disabled before code edits could be applied. No repository files were modified in this turn.

## Intended implementation
- Add an angel immunity flag to participant state (e.g. `PARTICIPANT_FLAG_ANGEL_IMMUNE` or `g_ImmuneTarget` style globals) plus setter/getter helpers.
- Wire an "Anjo" event in daycycle/prova flow: select an angel winner, grant temporary immunity to one nominated participant, and clear expired immunity at phase/day boundaries.
- Respect immunity in elimination resolution (`game_resolve_elimination`) and nomination validation so an immune participant cannot be eliminated/nominated.
- Add selftest coverage for immunity grant, expiry, and elimination protection.

## Verification (planned)
- `make` clean build, `./selftest`, and targeted checks for paredão nomination/elimination with immune target.

## Blocker
Final response requested with tool calls disabled; actual edits and file creation (`analysis/r37-angel.md`) could not be completed.