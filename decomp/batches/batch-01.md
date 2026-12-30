| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 00403210 | SoundEngine_InitState | game-BBB | Zeroes/initializes sound engine fields and reset global. | DAT_00448360=0 |
| 00403240 | SoundEngine_Init | game-BBB | Creates sound device, events, thread, volume buffers; opens BBBSOUND.DAT. | "E:\\WORK\\VSS\\APP\\BBB\\Class.cpp", "BBBSOUND.DAT", "SOUND", CreateEventA, FUN_0043809c |
| 00403460 | SoundEngine_Shutdown | game-BBB | Stops thread, closes handles, frees sound device and buffers. | FUN_00434b90, FUN_004346a0, FUN_00429a40 |
| 00403530 | Sound_SetVolume | game-BBB | Sets per-channel volume and applies to DirectSound buffer. | DAT_00448360, vtable +0x3c/+0x40 |
| 004035b0 | Sound_Play | game-BBB | Plays a sound id at scaled volume. | FUN_00434e50 |
| 00403600 | Sound_Stop | game-BBB | Stops a playing sound if engine active. | FUN_004354e0 |
| 00403620 | Music_LoadBank | game-BBB | Opens music bank file and reads track table. | "BBBMUSIC.DAT"? via caller, FUN_0042a170, FUN_00438791 |
| 00403700 | Music_FreeBank | game-BBB | Frees track table and closes music bank file. | FUN_00429a40, FUN_004388a8 |
| 00403750 | Music_PlayTrack | game-BBB | Starts a music track and configures DirectSound playback. | FUN_00435bc0, vtable +0x30/+0x3c/+0x40/+0x50 |
| 00403830 | Music_StopOrReset | game-BBB | Stops/resets current music playback. | DAT_00448360 |
| 004038a0 | Music_GetState | game-BBB | Small accessor/state helper. | DAT_00448360 |
| 004038c0 | Music_StreamNextChunk | game-BBB | Advances music stream and fills next buffer. | FUN_00435bc0, FUN_00438925, FUN_00438791 |
| 00403940 | Music_FeedBuffer | game-BBB | Feeds decoded music data to DirectSound. | vtable +0x4c |
| 00403b60 | Music_IsFinished | game-BBB | Returns whether music stream reached end. | (size 11) |
| 00403b70 | SoundThreadProc | game-BBB | Thread entry for sound processing. | called by FUN_0043809c |
| 00403b90 | SoundEngine_ProcessCommands | game-BBB | Processes queued sound commands/events. | DAT_0044958c, FUN_0041fe90, FUN_00423940 |
| 00403e40 | SoundEngine_UpdateMusic | game-BBB | Updates music playback state and timing. | FUN_004010b0, FUN_00422600, FUN_004217b0 |
| 004040f0 | GameClock_Update | game-BBB | Advances game clock/calendar fields. | FUN_00404460, FUN_0042b660 |
| 00404330 | ResetTransientState | game-BBB | Clears a small global state block. | DAT_0044958c |
| 00404340 | SetTimeScale | game-BBB | Adjusts time scaling globals. | DAT_00449210, DAT_00449214 |
| 00404370 | ApplyEntityVisualUpdate | game-BBB | Updates entity visuals/positions. | vtable +0x78, DAT_0044958c |
| 004043d0 | MarkEntitiesDirty | game-BBB | Marks active entities for redraw/update. | DAT_0044958c |
| 00404430 | SetDaysPerTick | game-BBB | Recomputes day counter from parameter. | DAT_00449210, DAT_00449214 |
| 00404460 | Game_InputAndEventPump | game-BBB | Pumps input/events and dispatches game actions. | FUN_00437ea0, FUN_00437cb0, FUN_0042a510 |
| 00404890 | Game_UpdateEntities | game-BBB | Updates entity list and related state. | DAT_0044958c, vtable +0x78 |
| 004049b0 | Game_GetFlag | game-BBB | Small flag accessor. | DAT_0044958c |
| 004049d0 | Game_HandleEvent | game-BBB | Handles a game event and updates state. | DAT_0044958c, FUN_00423940 |
| 00404b10 | Game_UpdateUI | game-BBB | Updates UI/HUD elements. | DAT_0044958c |
| 00404b90 | Game_CheckEndCondition | game-BBB | Checks game end/transition condition. | DAT_0044958c |
| 00404bf0 | Game_MainTick | game-BBB | Main per-frame game tick/update. | FUN_00404460, FUN_004040f0 |