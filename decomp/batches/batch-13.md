| Address | Guessed name | Category | Purpose | Key strings/calls |
|---|---|---|---|---|
| 00428510 | VideoComponent_ctor | game-BBB | Constructor; sets vtable and zeroes state fields | calls FUN_00427370; vtable PTR_LAB_00442648 |
| 00428760 | VideoComponent_Reset | game-BBB | Calls virtual methods then zeroes 0x40 ints | vtable dispatch 0,4,8,0x14,0x1c,0x20 |
| 00429230 | VideoComponent_Destroy | game-BBB | Frees video resources/arrays and resets fields | E:\...\Components\video...; FUN_00427710, FUN_0042d860, FUN_00429a40 |
| 00429340 | Convert8bppBlock_To16bpp | engine-base | Converts 24x24 indexed block to 16-bit via lookup | stride global _DAT_0044c108 |
| 004293a0 | Convert8bppBlock_To16bpp_Reverse | engine-base | Same conversion, right-to-left row order | stride global _DAT_0044c108 |
| 00429400 | MemPool_ctor | engine-base | Initializes critical section and zeroes pool state | InitializeCriticalSection |
| 00429450 | MemPool_AlignSize | engine-base | Rounds allocation size up to 32 bytes | none |
| 00429480 | MemPool_Alloc | engine-base | Allocates/splits pool block or VirtualAlloc; logs failure | VirtualAlloc, Enter/LeaveCriticalSection, _strncpy |
| 00429a40 | MemPool_Free | engine-base | Frees block and coalesces/updates pool stats | E:\...\video... line args |
| 00429ca0 | MemPool_CheckExisting | engine-base | Checks/records duplicate allocation context | used by MemPool_Alloc |
| 00429e00 | MemPool_Helper | engine-base | Small pool helper (unread) | unknown |
| 00429e30 | ErrorLog_Add | engine-base | Appends error entry to circular log buffer | Enter/LeaveCriticalSection |
| 00429ef0 | ErrorLog_Copy | engine-base | Copies 0x880 dwords of log state to caller buffer | Enter/LeaveCriticalSection |
| 00429f30 | ErrorLog_DumpToFile | engine-base | Writes accumulated error log to file | FUN_00438ff5, FUN_00439141, "Application Error Log" |
| 0042a040 | Unknown_0042a040 | unknown | Small unread helper | unknown |
| 0042a050 | Hotspot_LoadData | engine-base | Parses hotspot binary data and allocates buffers | E:\...\API\base\hotspot.cpp; FUN_00429480, FUN_00438791 |
| 0042a110 | Hotspot_Helper | engine-base | Small hotspot helper (unread) | unknown |
| 0042a140 | GetBaseName | CRT/utility | Returns filename component from path | used by allocator/hotspot |
| 0042a170 | File_Open | CRT | Opens a file for hotspot loading | returns FILE* |
| 0042a210 | Hotspot_GetField | engine-base | Hotspot accessor helper (unread) | unknown |
| 0042a260 | Hotspot_Load | engine-base | Loads hotspot file, parses header/records, fixes offsets | "hotspot.cpp"; FUN_0042a170, FUN_00429480 |
| 0042a470 | Hotspot_Reset | engine-base | Frees hotspot allocations and resets state | FUN_00429a40; sets 0xffff bounds |
| 0042a510 | Hotspot_Process | engine-base | Processes hotspot records/params (partially read) | operates on this+0x220c |
| 0042a7b0 | Hotspot_FindOrUpdate | engine-base | Hotspot query/update routine | reads 0x3f-byte records |
| 0042a9b0 | Hotspot_GetShort | engine-base | Returns a 16-bit field from hotspot record | indexes param_1*0x3f |
| 0042a9f0 | Hotspot_SetFlag | engine-base | Sets a hotspot field and recomputes dependent value | switch on field id |
| 0042aa50 | Hotspot_DoOperation | engine-base | Hotspot operation over records | unknown |
| 0042ab60 | Hotspot_GetIndex | engine-base | Returns index/value from hotspot state | unknown |
| 0042abc0 | Hotspot_UpdateAll | engine-base | Updates multiple hotspot records | uses 0x3f stride |
| 0042adf0 | Hotspot_SetField | engine-base | Setter switch for hotspot fields with dependent updates | cases 2-5,0xf-0x12 |