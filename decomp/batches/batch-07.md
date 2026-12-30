| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0041a1c0 | ScaleCombatValueClamped | engine-base | Scales an int by 1e6/divisor and clamps magnitude around 1000. | `*param_1 * 1000000 / param_2` |
| 0041a210 | InitMeleeAttackState13 | game-BBB | Initializes attack state 0x0d, timers, sprites, and target stats. | `FUN_004215e0`, `FUN_004214c0`, `FUN_00437960`, `FUN_0041a1c0` |
| 0041a440 | UpdateMeleeAttackState13 | game-BBB | Decrements timer and advances 3-phase melee attack state machine. | `FUN_0041a090`, `FUN_004210a0`, `FUN_004214c0` |
| 0041a5d0 | InitAttackState14 | game-BBB | Initializes attack state 0x0e with paired target and movement values. | `FUN_00437960`, `FUN_0041a1c0`, `FUN_004210a0` |
| 0041a880 | UpdateAttackState14 | game-BBB | Decrements timer and transitions attack state 0x0e phases. | `FUN_0041a090`, `FUN_004210a0` |
| 0041a9b0 | InitCoordinatedAttack | game-BBB | Initializes a two-unit coordinated attack and syncs both units. | `FUN_00437960`, `FUN_0041a1c0`, `FUN_004035b0` |
| 0041ace0 | UpdateCoordinatedAttack | game-BBB | Decrements timer and finalizes coordinated attack state. | `FUN_0041a090` |
| 0041ad70 | InitAttackState16 | game-BBB | Initializes another attack variant with timing/stat setup. | `FUN_00437960`, `FUN_0041a1c0`, `FUN_004210a0` |
| 0041b150 | UpdateAttackState16 | game-BBB | Updates and phases the attack initialized by 0041ad70. | `FUN_0041a090`, `FUN_004210a0` |
| 0041b2d0 | ConsumeUnitCooldown | game-BBB/engine-base | Checks resource/cooldown arrays and decrements a counter. | array checks at `this+0x128`, `this+0x190` |
| 0041b330 | InitAttackState17 | game-BBB | Initializes attack state 0x11 with timer and stat scaling. | `FUN_00437960`, `FUN_0041a1c0`, `FUN_004210a0` |
| 0041b550 | UpdateAttackState17 | game-BBB | Decrements timer and advances attack state 0x11. | `FUN_0041a090`, `FUN_004210a0` |
| 0041b680 | InitAttackState12 | game-BBB | Initializes another attack variant and syncs partner unit. | `FUN_00437960`, `FUN_0041a1c0` |
| 0041b8e0 | UpdateAttackState12 | game-BBB | Updates and finalizes attack state 0x12. | `FUN_0041a090`, `FUN_004210a0` |
| 0041ba50 | ProcessAttackTargets | game-BBB | Loops over 13 units, deduplicates target pairs, updates target flags. | loop `< 0xd`, `FUN_004214c0` |
| 0041be30 | CalcHitOrCounterChance | game-BBB | Computes hit/counter probability from unit stats and returns bool. | stat bytes `0x54c`-`0x54e`, `FUN_004378e0` |
| 0041c150 | ResolveAttackOutcome | game-BBB | Applies attack result and updates affected unit fields. | `FUN_004214c0`, `FUN_0041fb20` |
| 0041c2d0 | ApplyAttackEffects | game-BBB | Applies post-hit effects and adjusts target state. | unit stat fields, `FUN_00437960` |
| 0041c4f0 | TriggerCounterattacks | game-BBB | Scans units and triggers counterattack state updates. | sets `iVar2+500=1`, `FUN_0041fb20` |
| 0041c640 | ExecuteCombatTurn | game-BBB | Large turn execution routine coordinating attacks/effects. | `FUN_0041c4f0`, `FUN_0041be30` |
| 0041c9d0 | UpdateCombatState | game-BBB | Updates overall combat state and unit timers. | `FUN_0041a090`, `FUN_004210a0` |
| 0041cbd0 | GetCombatConstant | engine-base | Returns a small constant/flag value. | minimal function body |
| 0041cbe0 | RenderCombatOverlay | engine-DirectX | Draws combat UI/overlay elements. | render/DirectX calls |
| 0041cf40 | UpdateCombatUI | game-BBB | Updates combat UI state and selections. | `FUN_004214c0`, `FUN_004210a0` |
| 0041d0b0 | ClampCombatIndex | engine-base | Clamps/validates a combat index. | small bounds check |
| 0041d110 | ProcessCombatInput | game-BBB | Handles combat input and target selection. | `FUN_004214c0`, `FUN_00437960` |
| 0041d3a0 | FinalizeCombatAction | game-BBB | Finalizes a combat action and cleans up state. | state flags, timers |
| 0041d540 | ResetCombatFlags | game-BBB | Resets combat flags for a unit. | byte flag updates |
| 0041d5d0 | UpdateCombatAnimation | game-BBB | Advances combat animation/timer state. | `FUN_004210a0`, `FUN_00437960` |
| 0041d7c0 | EndCombatAction | game-BBB | Ends a combat action and marks completion. | completion flags |