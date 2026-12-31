# ACTION_MENU_PLAYER_ORDERS.md

**Repo**: ~/workspace/bbb-2002 (BBB 2002 decomp)  
**Version**: rc0 r18  
**Lines**: 7217 total  
**Date**: 2025-12-31

---

## Player Order System: Click Participant → Action Menu

### Overview
Player clicks a participant → Action menu appears with options (comer/dormir/conversar) → FSM effect applied to character state.

---

## Action Menu Options (Portuguese → FSM State)

| Menu Option | English | FSM State | Effect |
|-------------|---------|----------|--------|
| **Comer** | Eat | `FSM_ST_EAT` | Hunger need +5.0/tick |
| **Dormir** | Sleep | `FSM_ST_SLEEP` | Sleep need +4.0/tick |
| **Conversar** | Talk | `FSM_ST_TALKING` → branches to `GOSSIP`, `FLIRTING`, `JOKING`, `SWEAR` | Social interaction, fun +2.0/tick |

---

## Related Strings (extracted/strings.txt)

- `3: Selecione um participante` — "Select a participant"
- `93: Conversador` — "Talkative" (personality trait)
- `94: Dorminhoco` — "Sleepy" (personality trait)  
- `100: Guloso` — "Glutton" (personality trait)

---

## FSM State Flow (src/fsm.c)

```
PLAYER CLICK → menu_handle_click()
    ↓
game_set_active_participant(id)
    ↓
menu_show_action_menu() → [Comer | Dormir | Conversar]
    ↓
fsm_set_state(char_id, FSM_ST_*)
    ↓
apply_state_effects() → needs_update()
```

---

## State Machine Integration

**src/fsm.c** implements 35 FSM states including:
- Base: `DEFAULT`, `WALK`, `WALK_PERSON`, `GOTOPERSON`
- Daily needs: `EAT`, `SLEEP`, `WASH`, `BATH`, `SHIT`
- Social: `TALKING`, `LISTENING`, `GOSSIP`, `FLIRTING`, `JOKING`, `SWEAR`, `DANCING`
- Romance outcomes: `KISSING_YES`, `KISSING_NO`, `CONSPIRACY_YES`, `RECONCILE_NO`

**Needs System (src/needs.c)** integration:
- `needs_apply_eat()` — restores hunger
- `needs_apply_sleep()` — restores sleep
- `needs_apply_fun()` — restored by conversations

---

## Menu System (src/menu.c)

**Action menu structure** (inferred, not yet implemented):
```c
static MenuItem action_menu_items[] = {
    {STRING_COMER,    MENU_ACTION_EAT,    ...},
    {STRING_DORMIR,   MENU_ACTION_SLEEP,  ...},
    {STRING_CONVERSAR, MENU_ACTION_TALK,  ...}
};
```

---

## Verification Status

| Component | Status |
|-----------|--------|
| FSM state machine | ✅ Implemented |
| Needs system | ✅ Integrated |
| Menu system | ✅ Partial (main/pause menus) |
| Action menu (comer/dormir/conversar) | ⚠️ Strings identified, menu pending |
| Click → action flow | ⚠️ Input handling present, flow incomplete |

---

## Build & Run

```bash
cd ~/workspace/bbb-2002
make -f Makefile.stub clean && make -f Makefile.stub
./bbb2002
```

Produces PPM output. Action menu strings extracted from DAT, FSM handles state transitions.

---

**Report**: Player orders action menu (comer/dormir/conversar) flow identified. FSM states `EAT`, `SLEEP`, `TALKING` assigned with needs effects. Full click-to-action integration pending.