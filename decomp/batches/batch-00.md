| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00401000 | ResetAIPlayerState | game-BBB | Zeroes AI player arrays and state field. | param_1 arrays; no calls |
| 00401030 | AssignInitialAITeams | game-BBB | Initializes 12 AI slots with constrained random team/type values. | FUN_004031e0; FUN_004378e0; DAT_004491dc |
| 004010b0 | UpdateAITargetAssignments | game-BBB | Updates per-slot AI targets for modes 10 and 14. | DAT_004491cc/91dc/91da/91e2; DAT_0044958c |
| 004011c0 | LinkMutualAITargets | game-BBB | Sets reciprocal target links when both slots are state 2. | this+0x34/+0x68 |
| 00401200 | ProcessAIPlayers | game-BBB | Main per-frame AI loop dispatching actions for 12 slots. | FUN_004013d0/1430/1570/1680/1770/1b90/26a0/27a0; FUN_004378e0 |
| 004013d0 | SendHighResourceAlert | game-BBB | Sends 3-byte alert when resource thresholds are exceeded. | FUN_004238a0; DAT_0044958c |
| 00401430 | AttemptAIAttackSlot | game-BBB | Finds a valid target slot and attempts an attack action. | FUN_004202a0; FUN_004027b0; FUN_004238a0 |
| 00401570 | EvaluateAIAction | game-BBB | Chooses best of five resource metrics and executes action. | FUN_00402880; DAT_0044958c |
| 00401680 | AttemptAIReinforcement | game-BBB | Attempts reinforcement when timer/random conditions pass. | FUN_004202a0; FUN_004027b0; FUN_004238a0; FUN_004378e0 |
| 00401770 | PlanAIAttack | game-BBB | Builds sorted target lists and selects attack plan. | DAT_004481fe/8200/82a6/82a8; DAT_004491cc |
| 00401b90 | ExecuteAICombatDecision | game-BBB | Large combat decision routine with many conditional branches. | FUN_00402620; FUN_004027b0; FUN_004238a0; DAT_004482c0 |
| 00402620 | CountAvailableSlots | game-BBB | Returns count/availability value used to gate actions. | small helper; no strings |
| 004026a0 | AttemptSecondaryAIAction | game-BBB | Secondary AI action attempt for a slot. | FUN_004378e0; DAT_0044958c |
| 004027a0 | ReturnZero | unknown | Constant zero return helper. | no calls |
| 004027b0 | ValidateOrApplyAction | game-BBB | Validates/applies an AI action and returns status. | DAT_0044958c |
| 00402880 | ExecuteAIAction | game-BBB | Executes selected AI action by index. | DAT_0044958c |
| 00402ab0 | UnknownHelper00402ab0 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402b10 | UnknownHelper00402b10 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402b70 | UnknownHelper00402b70 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402c00 | UnknownHelper00402c00 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402c90 | UnknownHelper00402c90 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402cf0 | UnknownHelper00402cf0 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402dc0 | UnknownHelper00402dc0 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402e20 | UnknownHelper00402e20 | unknown | Small helper, behavior not fully identified. | no strings |
| 00402f20 | UnknownHelper00402f20 | unknown | Small helper, behavior not fully identified. | no strings |
| 00403030 | UnknownHelper00403030 | unknown | Small helper, behavior not fully identified. | no strings |
| 004030a0 | UnknownHelper004030a0 | unknown | Small helper, behavior not fully identified. | no strings |
| 00403100 | UnknownHelper00403100 | unknown | Small helper, behavior not fully identified. | no strings |
| 00403160 | UnknownHelper00403160 | unknown | Small helper, behavior not fully identified. | no strings |
| 004031e0 | ZeroAIState | game-BBB | Zeroes AI state structure. | called by 00401030 |