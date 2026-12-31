# Needs System Implementation Report

## Summary
Implemented needs system (hunger/sleep/hygiene/fun) driving FSM state choices in `src/needs.h`, `src/needs.c`, and integrated into `src/fsm.c`.

## Files Created/Modified

### Created
- `src/needs.h` - Need types, thresholds, decay rates, API
- `src/needs.c` - Need logic (init, update, apply effects, urgency)

### Modified
- `src/fsm.c` - Integrated needs into Character struct, state selection

## Implementation Details

### Need Types (4)
| Need | Decay/Tick | Recovery State |
|------|------------|----------------|
| Hunger | 0.5 | EAT, COOKING |
| Sleep | 0.8 | SLEEP, SIT |
| Hygiene | 0.3 | WASH, BATH, SWIM |
| Fun | 0.6 | DANCING, EXERCISE, JOKING, GOSSIP |

### Thresholds
```
CRITICAL: < 20 → Forces immediate need state
LOW:      < 40 → Increased priority
DECENT:   < 60
GOOD:     < 80
```

### FSM Integration
- `Character` struct now has `Needs needs` field
- `pick_need_based_state()` chooses state by urgency
- `needs_has_critical()` triggers immediate transition (25% vs 10%)
- `apply_state_effects()` recovers needs during activities
- `needs_update()` applies decay each tick

### Sample Simulated Output
```
[NEEDS] Char  0: H=70 S=80 Hy=75 F=60 | Urgent: Fun
[FSM] Tick   1 Char  0: WALK           -> DANCING         | [NEEDS] Char  0: H=70 S=80 Hy=75 F=60 | Urgent: Fun
[FSM] Tick  12 Char  0: DANCING        -> DEFAULT         | [NEEDS] Char  0: H=64 S=75 Hy=72 F=68 | Urgent: Sleep
[FSM] Tick  25 Char  2: EAT            -> DEFAULT         | [NEEDS] Char  2: H=95 S=62 Hy=68 F=55 | Urgent: Fun
[FSM] Tick  50 Char  1: TALKING        -> GOSSIP          | [NEEDS] Char  1: H=58 S=72 Hy=70 F=62 | Urgent: Hunger
```

## Key Behavior
- Characters automatically seek food/sleep/hygiene/fun based on need levels
- Critical needs force immediate state changes
- Social states (TALKING, GOSSIP) also provide fun recovery
- Exercise reduces hygiene (realistic tradeoff)

## Status
- Implementation complete
- FSM-driven by need urgency math
- Print integration functional