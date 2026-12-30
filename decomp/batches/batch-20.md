| Address | Guessed Name | Category | Purpose | Key strings/calls |
|---|---|---|---|---|
| 00439141 | crt_fprintf_locked | CRT | Lock stream/file object, format and write, unlock | FUN_0043aebf, FUN_0043c567, FUN_00439cd0, FUN_0043c5f4, FUN_0043af11 |
| 0043917d | _toupper | CRT | Simple/locked uppercase conversion for a-z | DAT_004506ac, FUN_004391ec |
| 004391ec | _toupper_l | CRT | Locale-aware uppercase conversion | LCMapStringW via FUN_0043c6bd, PTR_DAT_00447924 |
| 004392c0 | __alldiv | CRT | 64-bit signed division helper | none |
| 0043938f | _atoi | CRT | Parse signed decimal integer from string | FUN_0043c90c, PTR_DAT_00447924 |
| 0043941a | atoi_void_thunk | CRT | Calls atoi and discards result | FUN_0043938f |
| 00439425 | mainCRTStartup | CRT | Process startup, version/heap/locale init, run main | GetVersion, FUN_0043ce11, FUN_0043af63, GetStartupInfoA, FUN_0040e860 |
| 0043952d | __amsg_exit | CRT | Print runtime error and exit | FUN_0043ce4d, FUN_0043ce86, __exit |
| 00439552 | crt_fatal_exit | CRT | Print error and ExitProcess | FUN_0043ce4d, FUN_0043ce86, ExitProcess |
| 00439576 | _dosmaperr | CRT | Map DOS/OS error code to errno | FUN_004395f2, FUN_004395e9, DAT_00447288 |
| 004395e9 | get_doserrno_ptr | CRT | Return pointer to doserrno slot | FUN_004396aa |
| 004395f2 | get_errno_ptr | CRT | Return pointer to errno slot | FUN_004396aa |
| 004395fb | free | CRT | CRT heap free | FUN_0043c647(9), param_1 |
| 00439643 | _heap_init | CRT | Initialize CRT heap | heap globals |
| 00439697 | getptd_or_null | CRT | Retrieve per-thread data if present | FUN_004396aa |
| 004396aa | _getptd | CRT | Get/create per-thread data block | thread storage globals |
| 00439711 | _createptd | CRT | Allocate and initialize thread data | FUN_004396aa |
| 004397b1 | _mtinit | CRT | Initialize multithread support | thread globals |
| 0043983e | initterm_e_wrapper | CRT | Run initializer table with error check | FUN_00439944 |
| 0043986b | exit_wrapper | CRT | Run exit path with status code | FUN_0043987c/__exit |
| 0043987c | __exit | CRT | Run atexit handlers and fatal exit | FUN_00439944, FUN_00439552 |
| 0043988d | seh_init | CRT | Install/initialize SEH handling | exception globals |
| 00439932 | lock_13 | CRT | Lock CRT critical section 13 | FUN_0043c647(0xd) |
| 0043993b | unlock_13 | CRT | Unlock CRT critical section 13 | FUN_0043c6a8(0xd) |
| 00439944 | _call_atexit | CRT | Invoke function-pointer range | atexit tables |
| 0043995e | unhandled_exception_filter | CRT | Dispatch unhandled exceptions to frame handlers | FUN_00439a9c, UnhandledExceptionFilter |
| 00439a9c | find_exception_record | CRT | Search exception registration table | DAT_0044747c |
| 00439b9d | local_unwind_caller | CRT | Call __local_unwind2 | __local_unwind2 |
| 00439bb8 | _XcptFilter | CRT | Filter OS exceptions and dispatch handlers | exception tables |
| 00439cd0 | _output | CRT | Core printf/vfprintf formatting engine | __aulldiv, __aullrem, FUN_0043a446, FUN_0043a477, FUN_0043dc7b |