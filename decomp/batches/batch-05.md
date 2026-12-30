| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 00410d30 | DrawDoubleSpriteAtOffsets | game-BBB | Draws two sprites for a param index using table offsets | DAT_004495c0, FUN_00412290 |
| 00410e10 | ToggleSpriteAfterTimer | game-BBB | Time-gated toggle that redraws sprite and resets timers | FUN_0042b660, FUN_00410d30 |
| 00410ea0 | ResetAndInitModeA | game-BBB | Clears state, init mode, resets arrays when active | FUN_00411d30, FUN_00410ee0, FUN_00414c80 |
| 00410ee0 | InitGameLevelOrMode | game-BBB | Large mode init with sprite/position setup and timers | FUN_00412290, FUN_004035b0 |
| 00411270 | ResetAndInitModeB | game-BBB | Clears state, alternate init, resets arrays when active | FUN_00411d30, FUN_004112b0, FUN_00415480 |
| 004112b0 | SpawnOrAdvanceEntity | game-BBB | Advances entity index, updates counters and draws sprite | FUN_004116b0, FUN_00412290 |
| 004116b0 | PickLeastUsedTarget | game-BBB | Chooses target index based on usage counts | FUN_00420100 |
| 004117a0 | Unknown_004117a0 | unknown | Not inspected in detail | - |
| 004117e0 | Unknown_004117e0 | unknown | Not inspected in detail | - |
| 00411a40 | Unknown_00411a40 | unknown | Not inspected in detail | - |
| 00411bb0 | Unknown_00411bb0 | unknown | Not inspected in detail | - |
| 00411bc0 | Unknown_00411bc0 | unknown | Not inspected in detail | - |
| 00411d30 | ClearStateBlocks | game-BBB | Clears/initializes state blocks | FUN_00410ee0 callers |
| 00412100 | Unknown_00412100 | unknown | Not inspected in detail | - |
| 00412290 | DrawSpriteRect | engine-base | Renders sprite rectangle at given coords | called broadly |
| 00412350 | DrawSpriteMaybe | engine-base | Sprite draw variant returning status byte | - |
| 00412420 | Unknown_00412420 | unknown | Not inspected in detail | - |
| 00412950 | Unknown_00412950 | unknown | Not inspected in detail | - |
| 00412a50 | Unknown_00412a50 | unknown | Not inspected in detail | - |
| 00412bb0 | Unknown_00412bb0 | unknown | Not inspected in detail | - |
| 00412c90 | Unknown_00412c90 | unknown | Not inspected in detail | - |
| 00412d80 | Unknown_00412d80 | unknown | Not inspected in detail | - |
| 004139a0 | Unknown_004139a0 | unknown | Not inspected in detail | - |
| 00413b10 | Unknown_00413b10 | unknown | Not inspected in detail | - |
| 00414a50 | Unknown_00414a50 | unknown | Not inspected in detail | - |
| 00414b60 | Unknown_00414b60 | unknown | Not inspected in detail | - |
| 00414c80 | Unknown_00414c80 | unknown | Not inspected in detail | - |
| 00415480 | Unknown_00415480 | unknown | Not inspected in detail | - |
| 00415da0 | Unknown_00415da0 | unknown | Not inspected in detail | - |