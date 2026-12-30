| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0043c61e | CRT_InitLocks | CRT | Initialize four global critical sections. | InitializeCriticalSection |
| 0043c647 | CRT_Lock | CRT | Lazily create/acquire a numbered CRT critical section. | _malloc, InitializeCriticalSection, EnterCriticalSection |
| 0043c6a8 | CRT_Unlock | CRT | Release a numbered CRT critical section. | LeaveCriticalSection |
| 0043c6bd | CRT_LCMapString | CRT | Locale-aware string mapping with A/W conversion. | LCMapStringA/W, MultiByteToWideChar, WideCharToMultiByte |
| 0043c8e1 | CRT_StrNLen | CRT | Return string length capped at given max. | (none) |
| 0043c90c | CRT_IsMBCType | CRT | Test multibyte character flags via ctype table. | FUN_0043f00f |
| 0043c981 | CRT_GetCmdToken | CRT | Skip/parse a quoted command-line token. | (none) |
| 0043c9d9 | CRT_BuildArgvFromEnv | CRT | Build argv array from environment block. | _malloc, _strlen, __amsg_exit |
| 0043ca92 | CRT_ParseCommandLine | CRT | Parse module/command line into argc/argv. | GetModuleFileNameA, FUN_0043cb2b, _malloc |
| 0043cb2b | CRT_SplitCommandLine | CRT | Split a command line into arguments. | (none) |
| 0043ccdf | CRT_GetEnvironment | CRT | Read and parse process environment strings. | GetEnvironmentStringsA, FreeEnvironmentStringsA (inferred) |
| 0043ce11 | CRT_HeapInit | CRT | Create process heap and initialize heap descriptor. | HeapCreate, FUN_0043cfd9 |
| 0043ce4d | CRT_DoExit | CRT | Run exit handlers / runtime cleanup. | FUN_0043ce86 |
| 0043ce86 | CRT_RuntimeError | CRT | Report runtime error to console or message box. | GetStdHandle, WriteFile, GetModuleFileNameA, MessageBox-style dialog |
| 0043cfd9 | CRT_HeapDescriptorInit | CRT | Allocate and initialize heap control block. | HeapAlloc |
| 0043d017 | CRT_HeapFindBlock | CRT | Find heap block containing an address. | (none) |
| 0043d042 | CRT_HeapAlloc | CRT | Low-level heap allocation with coalescing. | HeapAlloc |
| 0043d36d | CRT_HeapFree | CRT | Free/coalesce heap block. | (none) |
| 0043d676 | CRT_HeapExtend | CRT | Grow heap arena when exhausted. | (none) |
| 0043d727 | CRT_HeapCommit | CRT | Commit heap pages. | (none) |
| 0043d822 | CRT_HeapRealloc | CRT | Reallocate heap block. | (none) |
| 0043db20 | _memset | CRT | Fill memory with byte value. | (none) |
| 0043db78 | _memcpy | CRT | Copy memory block. | (none) |
| 0043db93 | _memmove | CRT | Copy overlapping memory safely. | (none) |
| 0043dbd7 | _strcat | CRT | Append C string. | (none) |
| 0043dc00 | _strlen | CRT | Compute C string length. | (none) |
| 0043dc7b | _strcmp | CRT | Compare two C strings. | (none) |
| 0043dcd4 | _strcpy | CRT | Copy C string. | (none) |
| 0043dd40 | __aulldiv | CRT | Unsigned 64-bit division. | (none) |
| 0043ddb0 | __aullrem | CRT | Unsigned 64-bit remainder. | (none) |