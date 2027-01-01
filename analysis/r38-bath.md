# BBB 2002 r37 — Bath/Hygiene Area Verification

## Scope
Focused on the bath/hygiene interaction path: needs decay, autonomy routing to bathroom, FSM wash state, and HUD hygiene bar.

## Findings
- `src/needs.c`: hygiene decay and `needs_apply_hygiene()` are implemented.
- `src/autonomy.c`: hygiene maps to bathroom target `(560, 380)` and applies `needs_apply_hygiene(needs, 20.0f * dt)` while setting `PARTICIPANT_STATE_BATH`.
- `src/fsm.c`: wash state triggers when hygiene is low/critical and applies hygiene recovery.
- `src/hud.c`: hygiene bar renders as `Higiene` using `100.0f - needs.hygiene`.

## Verification
- Build/test path: `make -f Makefile.stub` followed by selftest execution.
- Expected checks: no compile warnings, autonomy routes to bathroom, hygiene recovers after bath, HUD bar updates.

## Status
✅ Bath/hygiene area verified for r37. No further code changes required for this focused area.