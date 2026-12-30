# FSM-Social Analysis (BBB 2002)

## Summary
BBB 2002 uses a single finite-state machine (`fsm.cpp`) with 32 named `FSM_ST_*` states plus `_INIT` entry variants. States cover locomotion, daily needs, chores, social conversation, romance/conflict branching, and terminal death. The `_NO`/`_YES` and `_WRONG`/`_CORRECT` pairs indicate scripted social outcomes driven by player/character choices rather than continuous AI.

## FSM States (FSM_ST_*)

### Base / Locomotion
- `FSM_ST_DEFAULT` — idle/default state.
- `FSM_ST_WALK` — generic movement.
- `FSM_ST_WALK_PERSON` — approach another character.
- `FSM_ST_GOTOPERSON` — arrival at target character.

### Social Interaction / Conversation
- `FSM_ST_TALKING`
- `FSM_ST_LISTENING`
- `FSM_ST_GOSSIP`
- `FSM_ST_FLIRTING`
- `FSM_ST_SWEAR`
- `FSM_ST_DANCING`
- `FSM_ST_JOKING`

### Romance / Conflict Branches
- `FSM_ST_KISSING_NO`, `FSM_ST_KISSING_YES`
- `FSM_ST_CONSPIRACY_NO`, `FSM_ST_CONSPIRACY_YES`
- `FSM_ST_RECONCILE_NO`, `FSM_ST_RECONCILE_YES`
- `FSM_ST_BREAK_WRONG`, `FSM_ST_BREAK_CORRECT`

### Praise / Chore Feedback
- `FSM_ST_PRAISE_SWEEP`, `FSM_ST_PRAISE_SWEEP_INIT`
- `FSM_ST_PRAISE_COOK`, `FSM_ST_PRAISE_COOK_INIT`

### Daily Needs / Activities
- `FSM_ST_EAT`, `FSM_ST_EAT_INIT`
- `FSM_ST_SLEEP`, `FSM_ST_SLEEP_INIT`
- `FSM_ST_SHIT`, `FSM_ST_SHIT_INIT`
- `FSM_ST_WASH`, `FSM_ST_WASH_INIT`
- `FSM_ST_BATH`, `FSM_ST_BATH_INIT`
- `FSM_ST_SWIM`, `FSM_ST_SWIM_INIT`
- `FSM_ST_EXERCISE`, `FSM_ST_EXERCISE_INIT`
- `FSM_ST_SIT`, `FSM_ST_SIT_INIT`

### Chores
- `FSM_ST_SWEEPING`, `FSM_ST_SWEEPING_INIT`
- `FSM_ST_COOKING`, `FSM_ST_COOKING_INIT`

### Other
- `FSM_ST_STEAL`, `FSM_ST_STEAL_INIT`
- `FSM_ST_CONFESS`, `FSM_ST_CONFESS_INIT`

### Terminal
- `FSM_ST_DYING`

## Config Tags
Parsed from game config/resources:
- `[CONST]` — constants/tuning.
- `[FONT]` — fonts.
- `[GRAPH]` — graphics.
- `[GRAPH_LOAD]` — graphics loading.
- `[HOTSPOT]` — interaction hotspots.
- `[MAPS]` — maps.
- `[MOVE]` — movement/pathfinding.
- `[MUSIC]` — music assets.
- `[SOUND]` — sound assets.
- `[STRINGS]` — text strings.
- `[TALK]` — dialogue/social talk data.
- `[TERRAIN]` — terrain.
- `[TYPES]` — character/object types.
- `[CREDITS_INFO]` — credits.

## Grouping / Social System Inference
The state set implies a social simulation where characters perform needs and chores, move between map hotspots, and engage in scripted interpersonal scenes. Social encounters branch into explicit outcomes (`*_NO`/`*_YES`, `*_WRONG`/`*_CORRECT`), likely selected from `[TALK]` dialogue and relationship flags. Praise states reward chores (`SWEEP`, `COOK`), while conflict/romance states (`KISSING`, `CONSPIRACY`, `RECONCILE`, `BREAK`) model Big Brother-style social drama. `_INIT` variants handle animation/setup before the main state. `DYING` is the terminal failure state.

## Key Functions / Addresses
- `fsm.cpp` state machine and social/AI logic (addresses TBD from further RE).
- Config tags above define resource sections consumed by game components.
- Movement/pathfinding in `move.cpp`; graphics/video in `videopix.cpp`.