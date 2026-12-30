| Address | Guessed Name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 0x00430ea0 | Paf_ApplySampleFilter | engine-DirectX | Switchable fixed-point sample filter/gain pass over 16-bit PCM | DAT_0044eab8, DAT_0044fac0, DAT_0044fab8 |
| 0x00431420 | Paf_DispatchCodecBlock | engine-DirectX | Dispatches audio codec block via function pointer table | DAT_0044ea90, indirect jump |
| 0x00431630 | Paf_Init | engine-DirectX | Zeroes 8 stream slots, critical section, global audio init | InitializeCriticalSection, FUN_004335a0 |
| 0x004316c0 | Paf_OpenDevice | engine-DirectX | Resets streams and checks audio device mode 0x10 | FUN_0042d9f0, CreateEventA |
| 0x00431710 | Paf_ResetAllStreams | engine-DirectX | Closes active streams and zeroes all slots/event | FUN_00431ba0, FUN_00431ca0, CloseHandle |
| 0x004317a0 | Paf_OpenFile | engine-DirectX | Opens file into free slot, allocates buffers, configures stream | CreateFileA, FUN_00429480, FUN_0042d6e0 |
| 0x00431ba0 | Paf_CloseSlot | engine-DirectX | Stops/closes one active stream slot and frees resources | FUN_00431fd0, FUN_0042d860, FUN_00435b70 |
| 0x00431ca0 | Paf_SeekSlot | engine-DirectX | Seeks/resets stream slot position and updates mixer state | FUN_00431fd0, FUN_0042d860, FUN_00435b70 |
| 0x00431d60 | Paf_StartStream | engine-DirectX | Starts playback for a slot, timing/buffer setup, thread if needed | FUN_0042b6d0, FUN_0043809c, FUN_004333c0 |
| 0x00431f50 | Paf_ResetSlot | engine-DirectX | Resets a slot's file pointer and counters | SetFilePointer |
| 0x00431fd0 | Paf_FreeSlot | engine-DirectX | Frees slot buffers/events and marks slot idle | FUN_00429a40, CloseHandle |
| 0x004320a0 | Paf_IsPlaying | engine-DirectX | Returns playback status for a slot | (tiny accessor) |
| 0x004320d0 | Paf_SetVolume | engine-DirectX | Sets volume for a stream slot | slot volume fields |
| 0x00432150 | Paf_SetPan | engine-DirectX | Sets pan for a stream slot | slot pan fields |
| 0x004321e0 | Paf_UpdateThunk | engine-DirectX | Small thunk into mixer update | jump to FUN_00432200 |
| 0x00432200 | Paf_UpdateStream | engine-DirectX | Updates one stream's decode/mix state | FUN_00431420, Sleep |
| 0x00432400 | Paf_MixAllStreams | engine-DirectX | Large mixer loop combining active Paf streams | FUN_00430ea0, buffer copies |
| 0x00432d00 | Paf_ConvertFormat | engine-DirectX | Converts decoded audio between sample formats | format conversion loops |
| 0x00432db0 | Paf_FillBuffer | engine-DirectX | Fills output buffer from stream data | ReadFile/SetFilePointer |
| 0x00432e80 | Paf_GetPosition | engine-DirectX | Returns current playback position/duration | slot time fields |
| 0x00432f90 | Paf_ProcessLooping | engine-DirectX | Handles loop points and wraparound | slot loop fields |
| 0x00433310 | Paf_SyncTiming | engine-DirectX | Synchronizes stream timing to clock | FUN_0042b6b0 |
| 0x004333c0 | Paf_ReadHeader | engine-DirectX | Reads/parses Paf file header into slot | CreateFileA, header fields |
| 0x004335a0 | Paf_InitAudioSystem | engine-DirectX | Global audio system initialization | called by Paf_Init |
| 0x00433683 | _ftol (CRT helper) | CRT | Floating-point to long conversion helper | called by __ftol usage |
| 0x00434400 | Paf_AllocBuffer | engine-DirectX | Allocates aligned audio buffer | FUN_00429480 |
| 0x00434480 | Paf_FreeBuffer | engine-DirectX | Frees audio buffer and slot memory | FUN_00429a40 |
| 0x004346a0 | Paf_GetSlotCount | engine-DirectX | Returns number of active streams | slot state check |
| 0x00434700 | Paf_StreamThread | engine-DirectX | Background streaming thread proc | CreateThread, Sleep, events |
| 0x00434b90 | Paf_Shutdown | engine-DirectX | Shuts down audio system and frees all slots | FUN_00431710, CloseHandle |