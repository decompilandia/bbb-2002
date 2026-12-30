| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0x00437860 | InitKeyboardBuffer | engine-base | Zeroes keyboard buffer counter then initializes key queue. | calls FUN_00437880 |
| 0x00437880 | ResetKeyboardQueue | engine-base | Clears key state arrays and seeds random/sequence buffer. | calls FUN_00437750, FUN_00436df0 |
| 0x004378e0 | GetNextKey | engine-base | Dequeues next buffered key event; refills queue when exhausted. | calls FUN_00436df0 |
| 0x00437960 | ClearKeyArrays | engine-base | Zeroes two keyboard state arrays. | none |
| 0x00437990 | KeyboardHelperA | engine-base | Small keyboard state helper. | none observed |
| 0x004379c0 | KeyboardHelperB | engine-base | Small keyboard state helper. | none observed |
| 0x004379f0 | KeyboardHelperC | engine-base | Small keyboard state helper. | none observed |
| 0x00437a20 | EnqueueKeyEvent | engine-base | Queues key down/up events into keyboard ring buffer. | s_E__WORK_VSS_API_WinAPI_winkeyboa...; calls FUN_00429e30 |
| 0x00437c40 | SetInputDeviceEnabled | engine-base | Selects keyboard/mouse subobject and enables event collection. | calls FUN_00437c70 |
| 0x00437c70 | ProcessMouseQueue | engine-base | Processes/flushes queued mouse events into state. | DAT_0044721c table |
| 0x00437cb0 | MouseHelperA | engine-base | Mouse state update helper. | none observed |
| 0x00437d30 | MouseHelperB | engine-base | Mouse state update helper. | none observed |
| 0x00437d70 | MouseHelperC | engine-base | Mouse state update helper. | none observed |
| 0x00437e00 | MouseHelperD | engine-base | Mouse state update helper. | none observed |
| 0x00437e40 | MouseHelperE | engine-base | Mouse state update helper. | none observed |
| 0x00437ea0 | MouseHelperF | engine-base | Mouse state update helper. | none observed |
| 0x00437fb0 | EnqueueMouseEvent | engine-base | Queues mouse events into ring buffer with overflow check. | s_E__WORK_VSS_API_WinAPI_winmouse...; calls FUN_00429e30 |
| 0x0043809c | MouseHelperG | engine-base | Mouse state helper. | none observed |
| 0x00438113 | MouseHelperH | engine-base | Mouse state helper. | none observed |
| 0x004381a6 | MouseHelperI | engine-base | Mouse state helper. | none observed |
| 0x004381e5 | SprintfWrapper | CRT | Formatted string write with bounds checking. | calls FUN_00439cd0, FUN_00439bb8 |
| 0x00438237 | ExceptionJumpThunk | CRT | Indirect exception-control transfer thunk. | UNRECOVERED_JUMPTABLE |
| 0x0043826b | LockThunkA | CRT | Lock/unlock then indirect jump. | LOCK/UNLOCK |
| 0x00438272 | LockThunkB | CRT | Lock/unlock then indirect jump. | LOCK/UNLOCK |
| 0x00438279 | RtlUnwindWrapper | CRT | Wraps RtlUnwind for exception unwinding. | RtlUnwind |
| 0x004382c8 | ExceptionFilter | CRT | Calls exception handling filter helper. | calls FUN_0043a4da |
| 0x004382fe | CallSettingFrame | CRT | Sets exception frame and calls target function. | __CallSettingFrame_12 |
| 0x00438352 | ExceptionHandler | CRT | Exception handler trampoline. | calls FUN_0043a4da |