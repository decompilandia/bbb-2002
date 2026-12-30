| Address | Guessed Name | Category | Purpose | Key strings/calls |
|---|---|---|---|---|
| 0043e9cf | `std::_Num_put::_Fput`/float formatter helper | CRT | Formats a floating value into a digit buffer/state | calls `FUN_0043f977`, `FUN_0043e98c` |
| 0043e9fc | `__cvt` decimal rounding/builder | CRT | Builds rounded decimal digit string from source chars | `_strlen`, `FUN_00438c50` |
| 0043ea73 | `__fptostr` / double-to-string converter | CRT | Converts double inputs to exponent/digits and copies result | `FUN_0043eacf`, `FUN_0043fe48`, `FUN_0043eb90` |
| 0043eacf | `__dtold` (double→extended) | CRT | Normalizes IEEE double into 80-bit/long-double mantissa+exponent | bit manipulation, exponent bias `0x3c00` |
| 0043eb90 | `strcpy` (optimized) | CRT | Copies null-terminated string word-wise | null-byte scan loop |
| 0043eba0 | `strcat` (optimized) | CRT | Finds dest terminator then appends source string | null-byte scan loops |
| 0043ec80 | `_amsg_exit` thunk | CRT | Terminates with runtime error code 2 | `__amsg_exit(2)` |
| 0043ec89 | `_sopen`/file open helper | CRT | Opens/creates file from mode flags and returns handle | `CreateFileA`, security attributes, mode flags |
| 0043ef60 | CRT file helper (unknown) | CRT | Small file/runtime helper used by open path | (not fully captured) |
| 0043efa0 | CRT file helper (unknown) | CRT | Small file/runtime helper used by open path | (not fully captured) |
| 0043efe0 | `_chkstk` stack probe | CRT | Probes large stack allocations page by page | `unaff_retaddr`, 0x1000 probe loop |
| 0043f00f | `GetStringType` wrapper | CRT | Converts string and queries character type info | `MultiByteToWideChar`, `GetStringTypeW/A` |
| 0043f158 | `_isctype` entry | CRT | Checks whether char has requested type bits | calls `FUN_0043f169` |
| 0043f169 | `_isctype` helper | CRT | Tests character against ctype tables/masks | `DAT_0044792e`, `DAT_00450a81` |
| 0043f19a | CRT message-box/report helper | CRT | Lazily loads user32 and displays runtime message | `LoadLibraryA("user32.dll")`, `MessageBoxA`, `GetActiveWindow` |
| 0043f347 | CRT helper (unknown) | CRT | Small runtime helper | (not fully captured) |
| 0043f391 | CRT helper (unknown) | CRT | Small runtime helper | (not fully captured) |
| 0043f3c4 | CRT helper (unknown) | CRT | Small runtime helper | (not fully captured) |
| 0043f3ed | CRT helper/report or init (unknown) | CRT | Larger runtime helper; likely thread/process reporting | (partially captured) |
| 0043f572 | CRT small helper (unknown) | CRT | Small runtime helper near message-box code | (not fully captured) |
| 0043f58e | CRT message-box displayer | CRT | Shows message box via lazily loaded user32 procs | `LoadLibraryA`, `GetProcAddress`, `MessageBoxA` |
| 0043f617 | `_exit`/`_cexit` dispatch | CRT | Dispatches process/thread termination handlers by code | `__exit`, `FUN_0043c647`, `FUN_0043c6a8` |
| 0043f799 | Thread-data accessor helper | CRT | Looks up per-thread data used by exit dispatch | called by `FUN_0043f617` |
| 0043f7d6 | CRT helper (unknown) | CRT | Small runtime helper | (not fully captured) |
| 0043f7f7 | `___add_12` (long-double add) | CRT | Adds 12-byte floating-point values | floating-point mantissa/exponent add |
| 0043f855 | CRT math helper (unknown) | CRT | Small floating-point helper | (not fully captured) |
| 0043f883 | CRT math helper (unknown) | CRT | Small floating-point helper | (not fully captured) |
| 0043f8b0 | CRT floating helper (unknown) | CRT | Larger floating-point helper | (not fully captured) |
| 0043f977 | Float formatting core | CRT | Core conversion/formatting routine for floating output | called by `FUN_0043e9cf`; large digit/exponent logic |
| 0043fe48 | Float formatting helper | CRT | Converts normalized float to digits/exponent | called by `FUN_0043ea73` |