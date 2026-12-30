| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 00434d80 | DS_CreateSecondaryBuffer | engine-DirectX | Creates a DirectSound secondary buffer from format/size params | `s_E__WORK...Sound.cpp`, DS buffer desc `0x24` |
| 00434e50 | SoundEngine_PlayOrQueue | engine-DirectX | Acquires/reuses a voice slot and starts queued playback | Critical sections, `FUN_00435570/57c0/58d0/5c80` |
| 004353e0 | SoundEngine_FindCandidateSlot | engine-DirectX | Searches voice/buffer slots for a reusable playback slot | returns slot index or -1 |
| 004354e0 | SoundEngine_StopSlot | engine-DirectX | Stops/releases one active sound slot | DS buffer `Stop/Reset` vtable calls |
| 00435570 | SoundEngine_FindFreeVoice | engine-DirectX | Finds an available hardware/software voice | slot scan, status flags |
| 004357c0 | SoundEngine_ReclaimFinishedVoices | engine-DirectX | Reclaims voices whose buffers finished playing | `GetStatus`, resets slot fields |
| 004358d0 | SoundEngine_UpdateVoices | engine-DirectX | Updates voice positions/status and refreshes buffers | status bit checks, DS calls |
| 004359a0 | SoundEngine_MixOrFlushBuffers | engine-DirectX | Handles buffer locks/unlocks and mixing updates | `Lock/Unlock`, `SetCurrentPosition` |
| 00435b70 | SoundEngine_SmallHelper | engine-DirectX | Minor voice/buffer helper | vtable dispatch |
| 00435bc0 | SoundEngine_AdjustVoiceParams | engine-DirectX | Sets volume/pan/frequency on a voice | DS `SetVolume/SetPan/SetFrequency` |
| 00435c80 | SoundEngine_RecoverFromBufferLoss | engine-DirectX | Restores lost DS buffers and replays state | `Restore`, position recalculation |
| 00435ea0 | SoundEngine_MixerThread | engine-DirectX | Background mixer/scheduler loop servicing queued sounds | critical section, event wait, timing |
| 004365c0 | SoundEngine_TinyAccessor | engine-DirectX | Simple accessor/update helper | field update |
| 004365e0 | SoundEngine_SetListenerParams | engine-DirectX | Updates 3D listener position/orientation | 3D listener vtable calls |
| 00436670 | SoundEngine_GetListenerParams | engine-DirectX | Reads current 3D listener state | 3D listener getters |
| 004366f0 | SoundEngine_Set3DMode | engine-DirectX | Toggles/sets 3D sound processing mode | mode flags |
| 00436770 | SoundEngine_Create3DBuffer | engine-DirectX | Creates a 3D sound buffer | DS3D buffer creation |
| 00436950 | SoundEngine_Update3DBuffer | engine-DirectX | Updates a 3D buffer position/velocity | 3D buffer setters |
| 00436a70 | SoundEngine_ComputeDistanceGain | engine-DirectX | Calculates attenuation from distance | floating-point math |
| 00436b50 | SoundEngine_Play3DSound | engine-DirectX | Plays a positioned 3D sound | queue + 3D params |
| 00436cd0 | SoundEngine_PauseAll | engine-DirectX | Pauses active sounds | stop/pause dispatch |
| 00436d10 | SoundEngine_ResumeAll | engine-DirectX | Resumes paused sounds | play dispatch |
| 00436da0 | SoundEngine_StopAll | engine-DirectX | Stops all active sounds | reset slots |
| 00436df0 | SoundEngine_LoadSoundResource | engine-DirectX | Loads/creates a sound from resource/data | file/resource reads, buffer init |
| 00436fc0 | SoundEngine_UnloadSound | engine-DirectX | Releases a sound buffer/resource | buffer release, slot cleanup |
| 00437290 | SoundEngine_SetMasterVolume | engine-DirectX | Sets master volume for all voices | volume scaling |
| 004374d0 | SoundEngine_GetStatus | engine-DirectX | Returns engine/sound status | status flags |
| 00437520 | SoundEngine_Init | engine-DirectX | Initializes DirectSound device and mixer | `DirectSoundCreate`, caps, threads |
| 00437680 | SoundEngine_Shutdown | engine-DirectX | Shuts down sound engine and releases DS | release device/thread |
| 00437750 | SoundEngine_Reset | engine-DirectX | Resets buffers/state after device loss | restore/reinit helpers |