| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0040e7b0 | InitMemoryAllocator | engine-base | Initialize global memory pool with 0x800000 bytes | FUN_00429400(&DAT_00449350,0x800000) |
| 0040e7c0 | RegisterAtExit_40e7d0 | CRT | Register cleanup callback 0x40e7d0 | FUN_00438bbd(0x40e7d0) |
| 0040e7f0 | DeleteCriticalSection_4495d0 | CRT | Delete global critical section | FUN_00429e00(&DAT_004495d0) |
| 0040e800 | RegisterAtExit_40e810 | CRT | Register cleanup callback 0x40e810 | FUN_00438bbd(0x40e810) |
| 0040e830 | InitGlobalState | game-BBB | Initialize/zero application global state block | FUN_0040e8a0(&DAT_00449250) |
| 0040e840 | RegisterAtExit_40e850 | CRT | Register cleanup callback 0x40e850 | FUN_00438bbd(0x40e850) |
| 0040e860 | AppMain | game-BBB | Application entry: init, run message loop, cleanup | "Big Brother Brasil"; FUN_0040e8c0; FUN_0040f270; FUN_0040fa10 |
| 0040e8a0 | ClearGlobalState | engine-base | Zero 0xA6 dwords at DAT_00448fb8 | loop *puVar2=0 |
| 0040e8c0 | InitApplication | engine-base | Build module path, register class, create/show window, init subsystems | GetModuleFileNameA; FUN_00423fe0; FUN_0040ea10; FUN_0040ead0; FUN_0040eb30 |
| 0040ea10 | RegisterWindowClass | engine-base | Register main window class with WndProc and icons | RegisterClassExA; LoadIconA(0x96/0x97); FUN_0040fe50 |
| 0040ead0 | CreateMainWindow | engine-base | Create main application window | CreateWindowExA(8,...) |
| 0040eb30 | InitSubsystems | engine-base | Allocate/construct all engine and game subsystem objects | FUN_00429480; FUN_0042d260; FUN_0042b6f0; FUN_00437d30; ... |
| 0040f270 | RunMessageLoop | engine-base | Pump messages until WM_QUIT | PeekMessageA; TranslateMessage; DispatchMessageA |
| 0040f2d0 | UpdateGameFlow | game-BBB | State machine driving intro/menu/game phases | switch DAT_004491e4; FUN_0040fe30 |
| 0040f440 | IntroPhase | game-BBB | Play BBBINTRO.PAF and advance to next state | "BBBINTRO.PAF"; FUN_004317a0; FUN_004320a0 |
| 0040f5b0 | MainMenuPhase | game-BBB | Main menu/attract loop; shuts down subsystems on exit | returns continue flag; FUN_00429a40 frees globals |
| 0040fa10 | ShutdownApplication | engine-base | Final cleanup after message loop | called from AppMain |
| 0040fa60 | ProcessInputOrUI | unknown | Window/input or UI helper used by message handling | inferred from WndProc/UI calls |
| 0040fe30 | RequestQuit | engine-base | Post WM_CLOSE/quit to main window | PostMessageA(DAT_004491bc,0x10,0,0) |
| 0040fe50 | MainWndProc | engine-base | Main window procedure | handles 0x106+ and 0x200+ messages |
| 0040ffb0 | NullSub | unknown | Empty/no-op function | size 3 |
| 0040ffc0 | Phase3Handler | game-BBB | Phase 3 update/render helper | called with DAT_004495a0 |
| 00410050 | Phase8Handler | game-BBB | Phase 8 update helper | called with DAT_004495a0 |
| 00410140 | PhaseUIHelper | unknown | UI/state helper called by phase handlers | manipulates DAT_004495ac list state |
| 00410360 | Phase10Init | game-BBB | Initialize phase 10 buffers/state | FUN_00411bc0; FUN_0042adf0; DAT_004491da/dc |
| 00410410 | Phase12Init | game-BBB | Initialize phase 12 counters/state | FUN_00411bc0; FUN_00437960; FUN_0042adf0 |
| 00410530 | Phase14Handler | game-BBB | Phase 14 update/render helper | called with DAT_004495a0 |
| 004109a0 | Phase4Handler | game-BBB | Phase 4 update helper | called with DAT_004495a0 |
| 00410a40 | Phase9Handler | game-BBB | Phase 9 update helper | called with DAT_004495a0 |
| 00410a90 | PhaseHelper | unknown | Additional phase helper/render routine | called by state machine phases |