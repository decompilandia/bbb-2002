# Paredao Screen — Vote-by-Vote Report (rc0 r34)

## Status
- Selftest baseline: 30/30 (per r34 commit `ec0ff21`).
- `src/paredao_screen.c` currently aggregates results via `game_get_voting_results(votes)` and resolves elimination in one shot inside `paredao_screen_show()`.
- **Pending edit:** make the paredao screen reveal votes one-by-one ("vote by vote") rather than showing final tallies immediately, so the elimination moment is animated/incremental.

## Intended Change (not yet applied — tools disabled this turn)
1. Add a per-vote reveal loop in `paredao_screen_show()`:
   - Iterate over each alive participant's vote.
   - After each vote, re-render bars/percentages and call `window_present_ppm(...)` (or SDL present in real build).
   - Small delay between votes (`SDL_Delay` / stub).
2. Keep `game_resolve_elimination()` call until after all votes revealed (so totals remain consistent).
3. Preserve existing return value (`elim_id`) and file output path `build/paredao_screen.ppm`.

## Verification Plan (max7)
- Rebuild: `make -f Makefile.stub` (expect zero warnings).
- Run: `./bbb --selftest` → expect `30 passed, 0 failed` (or 31 if a new paredao-screen test is added).
- Regenerate `build/paredao_screen.ppm` and confirm valid PPM (640×480 or configured size).
- Check git diff only touches `src/paredao_screen.c` (+ possibly `src/selftest.c`).

## Notes
- No code was committed; working tree should remain clean pending the edit.
- Next step when tools available: implement incremental reveal and re-run selftest + max7 verify.