# Sound.cpp / Audio Findings (BBB 2002)

## Source-level location
No standalone `Sound.cpp` source exists in the repository; audio functionality is represented by Ghidra-decompiled functions, primarily in `decomp/batches/batch-17.md`, plus asset parsers in `analysis/`.

## Sound engine functions (DirectSound / mixer)
From `decomp/batches/batch-17.md`:

| Address | Function | Role |
|---|---|---|
| `00435c80` | `SoundEngine_RecoverFromBufferLoss` | Restores lost DS buffers and replays state |
| `00435ea0` | `SoundEngine_MixerThread` | Background mixer/scheduler loop servicing queued sounds |
| `004365c0` | `SoundEngine_TinyAccessor` | Simple accessor/update helper |
| `004365e0` | `SoundEngine_SetListenerParams` | Updates 3D listener position/orientation |
| `00436670` | `SoundEngine_GetListenerParams` | Reads current 3D listener state |
| `004366f0` | `SoundEngine_Set3DMode` | Toggles/sets 3D sound processing mode |
| `00436770` | `SoundEngine_Create3DBuffer` | Creates a 3D sound buffer |
| `00436950` | `SoundEngine_Update3DBuffer` | Updates a 3D buffer position/velocity |
| `00436a70` | `SoundEngine_ComputeDistanceGain` | Calculates attenuation from distance |
| `00436b50` | `SoundEngine_Play3DSound` | Plays a positioned 3D sound |
| `00436cd0` | `SoundEngine_PauseAll` | Pauses active sounds |
| `00436d10` | `SoundEngine_ResumeAll` | Resumes paused sounds |
| `00436da0` | `SoundEngine_StopAll` | Stops all active sounds |
| `00436df0` | `SoundEngine_LoadSoundResource` | Loads/creates a sound from resource/data |
| `00436fc0` | `SoundEngine_UnloadSound` | Releases a sound buffer/resource |
| `00437290` | `SoundEngine_SetMasterVolume` | Sets master volume for all voices |
| `004374d0` | `SoundEngine_GetStatus` | Returns engine/sound status |
| `00437520` | `SoundEngine_Init` | Initializes DirectSound device and mixer |
| `00437680` | `SoundEngine_Shutdown` | Shuts down sound engine and releases DS |
| `00437750` | `SoundEngine_Reset` | Resets buffers/state after device loss |

## MUSIC / SOUND loading
- `BBBSOUND.DAT` / `[SOUND]` directory appears empty in the inspected `Setup.dat` region: valid tag and 40-byte payload, but directory entry count is `0`.
- `extracted/BBBSOUND.DAT` is `23,654,868` bytes and begins with `[SOUND]` plus a 40-byte zero payload.
- First nonzero metadata suggests `8` effect records, `22050 Hz`, and `16-bit` PCM.
- `BBBMUSIC.DAT` is `9,270,460` bytes, with a 60-byte header: 32-byte `[MUSIC]` tag plus 7 little-endian `uint32` values.
- Header track count candidate: `40`.
- Block-size fields: `0x0056c000` and `0x0036b480`, which sum to the file payload size plus 60-byte header.
- Track table, per-track offsets/sizes, and codec remain undetermined.

## Format / sample rate / channels
- Sound effects: partial evidence indicates `8` effects, `22050 Hz`, `16-bit` PCM.
- Channel count for effects is not conclusively identified in the inspected material.
- Music format is not conclusively identified; no standard container signature (`RIFF`, `ID3`, MP3 sync, `MThd`, `OggS`) was visible at the inspected prefix.
- Music sample rate, channels, and bit depth remain undetermined pending track-directory decoding.

## Mixer
- Mixer behavior is implemented by `SoundEngine_MixerThread` (`00435ea0`), a background scheduler loop using critical sections, event waits, and timing.
- `SoundEngine_Init` (`00437520`) initializes the DirectSound device and mixer.
- `SoundEngine_RecoverFromBufferLoss` (`00435c80`) restores lost buffers and recalculates positions.

## Status
- Sound effect format partially decoded; music format not yet decoded.
- No WAV extraction has been performed; `tools/extract_sound.py` and `tools/extract_music.py` are absent/not run.