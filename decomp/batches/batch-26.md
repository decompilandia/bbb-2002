| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 004400db | `_chsize` | CRT | Extends or truncates a file to a requested size | `FUN_0043b184` seek, `FUN_0043c3dc` write, `SetEndOfFile` |
| 00440200 | `_stricmp` | CRT | Case-insensitive string comparison (ASCII/locale-aware) | `DAT_004506ac`, `FUN_0043e545`, `_DAT_00450ba8` |
| 004402d0 | `_strnicmp` | CRT | Case-insensitive comparison of up to N characters | `DAT_004506ac`, `FUN_0043e545` |
| 004403d1 | `__longdouble_mul_core` | CRT | Core mantissa/exponent multiplication for 80-bit floats | `FUN_0043f855`, `FUN_0043f883` |
| 004405f1 | `__longdouble_mul` | CRT | Wrapper for 80-bit floating-point multiplication | calls `FUN_004403d1` |
| 0044066d | `_setmode` | CRT | Sets a file descriptor to binary/text mode | `DAT_00450bc0` |
| 004407a0 | `RtlUnwind` | CRT/OS | Windows unwind primitive import | ntdll `RtlUnwind` |
| 004407a6 | `_strlwr` | CRT | Lowercases a string (ASCII or locale-aware) | `FUN_0043c6bd`, `_malloc`, `FUN_0043eb90`, `FUN_004395fb` |
| 004408e0 | `Unwind_004408e0` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440900 | `Unwind_00440900` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440917 | `Unwind_00440917` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 0044092e | `Unwind_0044092e` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440945 | `Unwind_00440945` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 0044095c | `Unwind_0044095c` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440973 | `Unwind_00440973` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 0044098a | `Unwind_0044098a` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 004409a1 | `Unwind_004409a1` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 004409b8 | `Unwind_004409b8` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 004409cf | `Unwind_004409cf` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 004409e6 | `Unwind_004409e6` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 004409fd | `Unwind_004409fd` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a14 | `Unwind_00440a14` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a2b | `Unwind_00440a2b` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a42 | `Unwind_00440a42` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a59 | `Unwind_00440a59` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a70 | `Unwind_00440a70` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a87 | `Unwind_00440a87` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440a9e | `Unwind_00440a9e` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440ab5 | `Unwind_00440ab5` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |
| 00440acc | `Unwind_00440acc` | game-BBB | Compiler-generated unwind handler for game.cpp | `FUN_004038a0`, `E:\WORK\VSS_APP\BBB\game.cpp` |