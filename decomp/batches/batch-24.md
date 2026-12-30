| Address | Guessed name | Category | Purpose | Key strings/calls |
|---|---|---|---|---|
| 0x0043de25 | __CxxFrameHandler (CRT EH filter) | CRT | Validates C++ exception record (0xE06D7363) and dispatches to handler | FUN_0043ad4c, DAT_004507dc |
| 0x0043de89 | IsBadReadPtr wrapper | CRT | Wraps IsBadReadPtr for safe read checks | IsBadReadPtr |
| 0x0043dea5 | IsBadWritePtr wrapper | CRT | Wraps IsBadWritePtr for safe write checks | IsBadWritePtr |
| 0x0043dec1 | IsBadCodePtr wrapper | CRT | Wraps IsBadCodePtr for safe code-ptr checks | IsBadCodePtr |
| 0x0043dee0 | _strcmp | CRT | Optimized string compare | (none) |
| 0x0043df64 | _amsg_exit (fatal CRT error) | CRT | Logs CRT error, exits process with code 3 | FUN_0043ce86, FUN_0043f617, __exit |
| 0x0043dffc | _ioinit (lowio init) | CRT | Allocates/init file descriptor table & critical sections | _malloc, InitializeCriticalSection |
| 0x0043e11f | _set_osfhnd | CRT | Stores OS handle into an fd slot | SetStdHandle |
| 0x0043e19b | _free_osfhnd | CRT | Clears an fd slot / OS handle | SetStdHandle |
| 0x0043e21a | _get_osfhandle | CRT | Returns OS handle for a given fd | FUN_004395e9/f2 |
| 0x0043e25c | _lock_file / lock fd | CRT | Lazily inits and enters per-fd critical section | InitializeCriticalSection, EnterCriticalSection |
| 0x0043e2bb | _unlock_file / unlock fd | CRT | Leaves per-fd critical section | LeaveCriticalSection |
| 0x0043e2dd | _commit (flush file buffers) | CRT | FlushFileBuffers for an fd, sets errno | FlushFileBuffers, GetLastError |
| 0x0043e370 | _controlfp | CRT | Gets/sets FPU control word with mask | FUN_0043e3bb, FUN_0043e44d |
| 0x0043e3a5 | _controlfp (variant) | CRT | _controlfp with bit 0x00080000 cleared from mask | FUN_0043e370 |
| 0x0043e3bb | get FPU control word | CRT | Reads current floating-point control word | (bitwise helpers) |
| 0x0043e44d | set FPU control word | CRT | Writes floating-point control word | (bitwise helpers) |
| 0x0043e4d6 | CRT float conversion helper | CRT | Floating-point formatting/conversion helper | (bitwise/shift helpers) |
| 0x0043e545 | CRT float conversion helper | CRT | Floating-point formatting/conversion helper | (bitwise/shift helpers) |
| 0x0043e610 | CRT float conversion helper | CRT | Floating-point formatting/conversion helper | (bitwise/shift helpers) |
| 0x0043e659 | CRT float conversion helper | CRT | Floating-point formatting/conversion helper | (bitwise/shift helpers) |
| 0x0043e6af | CRT float conversion helper | CRT | Floating-point formatting/conversion helper | (bitwise/shift helpers) |
| 0x0043e73b | CRT mantissa helper | CRT | Small mantissa shift/normalization helper | (bitwise helpers) |
| 0x0043e756 | CRT mantissa helper | CRT | Small mantissa normalization helper | (bitwise helpers) |
| 0x0043e762 | CRT mantissa helper | CRT | Small mantissa zero/normalize check | (bitwise helpers) |
| 0x0043e77d | CRT mantissa shift helper | CRT | Shifts mantissa by given count | (bitwise helpers) |
| 0x0043e80a | _fltout (long double -> string) | CRT | Converts 80-bit float to decimal string per format descriptor | FUN_0043e73b/756/762/77d/6af |
| 0x0043e976 | _ecvt-style wrapper | CRT | Calls _fltout with descriptor DAT_00447be0 | FUN_0043e80a |
| 0x0043e98c | _fcvt-style wrapper | CRT | Calls _fltout with descriptor DAT_00447bf8 | FUN_0043e80a |
| 0x0043e9a2 | CRT float format entry | CRT | Formats float into buffer via conversion helper | FUN_0043f977, FUN_0043e976 |