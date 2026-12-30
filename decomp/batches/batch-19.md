| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00438377 | `_except_handler3` (SEH setup) | CRT | Sets up SEH frame and dispatches exception handling | Calls `FUN_004396aa`, `FUN_0043842d`; uses `ExceptionList` |
| 0043842d | `seh_exception_filter` | CRT | SEH filter: unwinds locals or invokes termination handler | Calls `FUN_0043a4da`, `FUN_00438279` |
| 004384a2 | `seh_find_scope_table_entry` | CRT | Searches SEH scope table entries by PC/level | Reads scope table array (stride 0x14) |
| 00438520 | `__global_unwind2` | CRT | Global unwind via `RtlUnwind` | Calls `RtlUnwind` |
| 00438562 | `__local_unwind2` | CRT | Runs local unwind handlers for a frame | Calls termination handlers; uses `ExceptionList` |
| 004385ca | `__abnormal_termination` | CRT | Reports whether termination was abnormal | Checks `ExceptionList` |
| 004385ed | `__NLG_Notify1` | CRT | Non-local goto notification | Sets `DAT_00447254/58/5c` |
| 004385f6 | `nlg_notify_helper` | CRT | NLG notify helper | Sets `DAT_00447254/58/5c` |
| 0043860e | `ftell` | CRT | Public ftell with locking | Calls `FUN_0043aebf`, `FUN_00438630`, `FUN_0043af11` |
| 00438630 | `ftell_lk` | CRT | Unlocked ftell, text-mode position adjustment | Calls `FUN_0043b11f`; handles `\n` counting |
| 00438791 | `fread` | CRT | Public fread with locking | Calls `FUN_0043aebf`, `FUN_004387c0`, `FUN_0043af11` |
| 004387c0 | `fread_lk` | CRT | Unlocked fread from stream buffer/file | Calls `FUN_0043b1f7`, `FUN_0043b2d3` |
| 004388a8 | `fclose` | CRT | Public fclose with locking | Calls `FUN_0043aebf`, `__fclose_lk`, `FUN_0043af11` |
| 004388d9 | `__fclose_lk` | CRT | Unlocked fclose, flush/close, free buffer | Calls `FUN_0043b98e`, `__freebuf`, `FUN_0043b855` |
| 00438925 | `fseek` | CRT | Public fseek with locking | Calls `FUN_0043aebf`, `FUN_00438951`, `FUN_0043af11` |
| 00438951 | `fseek_lk` | CRT | Unlocked fseek via `_lseek` | Calls `FUN_00438630`, `FUN_0043b98e`, `FUN_0043b11f` |
| 004389e0 | `_strncpy` | CRT | Copies up to n chars, padding with NULs | Standard string copy |
| 00438ae0 | `_strncmp` | CRT | Compares up to n chars | Standard string compare |
| 00438b18 | `__ftol` | CRT | Converts float to long long | Uses `ROUND(in_ST0)` |
| 00438b3f | `atexit_register` | CRT | Appends function pointer to atexit table | Uses `DAT_00451cec/cf0`; calls `FUN_0043bbcf`, `FUN_0043ba97` |
| 00438bbd | `_onexit` | CRT | Registers onexit handler, returns 0/-1 | Calls `FUN_00438b3f` |
| 00438bfe | `fp_init` | CRT | Initializes floating-point runtime | Calls `FUN_00438c16`, `FUN_0043bcf0`, `FUN_0043bca0` |
| 00438c15 | `nullsub` | CRT | Empty stub | No calls |
| 00438c16 | `set_fp_cvt_ptrs` | CRT | Sets float conversion function pointers | Assigns `PTR_FUN_00447740..754` |
| 00438c50 | `_memcpy` | CRT | Copies memory block, returns dest | Params dest/src/count; likely memcpy |
| 00438f90 | `__allmul` | CRT | 64-bit integer multiply helper | Compiler support routine |
| 00438fc4 | `_fsopen` | CRT | Opens file with sharing flags | Calls `FUN_0043c2af`, `FUN_0043c13f` |
| 00438ff5 | `_fopen` | CRT | Opens file via `_fsopen` with default sharing | Calls `FUN_00438fc4(...,0x40)` |
| 00439008 | `fwrite` | CRT | Public fwrite with locking | Calls `FUN_0043aebf`, `FUN_00439037`, `FUN_0043af11` |
| 00439037 | `fwrite_lk` | CRT | Unlocked fwrite to stream buffer/file | Calls `FUN_00439bb8`, `FUN_0043c377`, `FUN_0043b520` |