# DirectDraw / DirectSound Layer Analysis

## Overview
`BBB.exe` uses only two DirectX entry points: `DirectDrawCreateEx` (DDRAW.dll) and `DirectSoundCreate` (DSOUND.dll, ordinal 1). All further access is through COM vtables (`IDirectDraw7`, `IDirectDrawSurface7`, `IDirectDrawPalette`, `IDirectDrawClipper`, `IDirectSound`, `IDirectSoundBuffer`; 3D interfaces are not evidenced by the import set). The layer is therefore replaceable by SDL2 surfaces/textures and SDL audio queues/mixer callbacks.

## Import entry points
| Symbol | DLL | Import table RVA | Virtual address (base 0x400000) |
|---|---|---:|---:|
| `DirectDrawCreateEx` | DDRAW.dll | `0x0004374c` | `0x0044374c` |
| `DirectSoundCreate` (ordinal 1) | DSOUND.dll | `0x00043750` (adjacent import slot) | `0x00443750` |

No DirectInput, Direct3D, or WinMM audio imports are present.

## IDirectDraw7 vtable offsets used
| Offset | Method | SDL2 replacement |
|---:|---|---|
| 0 | `QueryInterface` | not needed; use concrete SDL objects |
| 4 | `AddRef` | reference counting in wrapper, or omit |
| 8 | `Release` | destructor / `SDL_FreeSurface` / `SDL_DestroyTexture` |
| 20 | `CreatePalette` | software palette / lookup table |
| 24 | `CreateSurface` | `SDL_CreateRGBSurface` / `SDL_CreateTexture` |
| 28 | `DuplicateSurface` | surface copy |
| 32 | `EnumDisplayModes` | `SDL_GetNumDisplayModes` / `SDL_GetDisplayMode` |
| 48 | `GetDisplayMode` | `SDL_GetCurrentDisplayMode` |
| 64 | `GetScanLine` | vsync/timing approximation |
| 68 | `GetVerticalBlankStatus` | `SDL_GetTicks` / renderer vsync |
| 76 | `RestoreDisplayMode` | `SDL_SetWindowFullscreen(..., 0)` |
| 80 | `SetCooperativeLevel` | `SDL_CreateWindow` flags / grab |
| 84 | `SetDisplayMode` | `SDL_SetWindowDisplayMode` |
| 88 | `WaitForVerticalBlank` | `SDL_Delay` or vsync wait |
| 92 | `GetAvailableVidMem` | query not needed; track manually |
| 100 | `RestoreAllSurfaces` | recreate SDL textures after context loss |
| 104 | `TestCooperativeLevel` | window state checks |

## IDirectDrawSurface7 vtable offsets used
| Offset | Method | SDL2 replacement |
|---:|---|---|
| 8 | `Release` | destroy surface/texture |
| 12 | `AddAttachedSurface` | track backbuffer/overlay manually |
| 16 | `Blt` | `SDL_BlitSurface` or `SDL_RenderCopy` |
| 20 | `BltBatch` | batched `SDL_RenderCopy` |
| 24 | `BltFast` | `SDL_BlitSurface` (src rect) |
| 32 | `EnumAttachedSurfaces` | enumerate tracked surfaces |
| 36 | `Flip` | `SDL_RenderPresent` |
| 44 | `GetCaps` | capability struct |
| 48 | `GetClipper` / clipper query | SDL clip rect |
| 52 | `GetColorKey` | color-key in blit |
| 56 | `GetDC` | `SDL_GetWindowSurface` / software surface |
| 60 | `GetFlipStatus` | present status |
| 64 | `GetOverlayPosition` | overlay tracking |
| 68 | `GetPalette` | palette lookup |
| 72 | `GetPixelFormat` | `SDL_PixelFormat` |
| 76 | `GetSurfaceDesc` | `SDL_Surface` / texture query |
| 80 | `Initialize` | constructor |
| 84 | `IsLost` | texture validity check |
| 88 | `Lock` | `SDL_LockTexture` / `SDL_LockSurface` |
| 92 | `ReleaseDC` | release software surface |
| 96 | `Restore` | recreate texture |
| 100 | `SetClipper` | `SDL_SetClipRect` |
| 104 | `SetColorKey` | color-key metadata |
| 108 | `SetOverlayPosition` | overlay tracking |
| 112 | `SetPalette` | palette metadata |
| 116 | `Unlock` | `SDL_UnlockTexture` / `SDL_UnlockSurface` |
| 120 | `UpdateOverlay` | overlay composite |
| 124 | `SetPriority` | z-order tracking |
| 128 | `GetPriority` | z-order query |
| 132 | `SetPrivateData` / private data | side table |
| 136 | `GetPrivateData` | side table |
| 140 | `FreePrivateData` | side table cleanup |
| 144 | `GetUniquenessValue` | generation counter |
| 148 | `ChangeUniquenessValue` | increment generation |
| 152+ | `SetSurfaceDesc` / extended methods | metadata updates |

## IDirectSound / IDirectSoundBuffer vtable offsets used
### IDirectSound
| Offset | Method | SDL2 replacement |
|---:|---|---|
| 8 | `Release` | close audio device |
| 12 | `CreateSoundBuffer` | allocate `SDL_AudioSpec` + buffer |
| 16 | `GetCaps` | device caps struct |
| 20 | `DuplicateSoundBuffer` | duplicate buffer object |
| 24 | `SetCooperativeLevel` | `SDL_OpenAudioDevice` |
| 28 | `Compact` | no-op |
| 32 | `GetSpeakerConfig` | SDL audio channels |
| 36 | `SetSpeakerConfig` | SDL audio channels |
| 40 | `Initialize` | device open |

### IDirectSoundBuffer
| Offset | Method | SDL2 replacement |
|---:|---|---|
| 8 | `Release` | free buffer |
| 12 | `GetCaps` | buffer caps |
| 16 | `GetCurrentPosition` | playback cursor |
| 20 | `GetFormat` | `SDL_AudioSpec` |
| 24 | `GetVolume` | gain |
| 28 | `GetPan` | stereo balance |
| 32 | `GetFrequency` | sample rate |
| 36 | `GetStatus` | playing/stopped/lost |
| 40 | `Initialize` | buffer init |
| 44 | `Lock` | lock PCM bytes |
| 48 | `Play` | start playback |
| 52 | `SetCurrentPosition` | seek |
| 56 | `SetFormat` | format conversion |
| 60 | `SetVolume` | gain |
| 64 | `SetPan` | balance |
| 68 | `SetFrequency` | resampling/sample rate |
| 72 | `Stop` | stop playback |
| 76 | `Unlock` | unlock PCM bytes |
| 80 | `Restore` | recreate buffer |

## Vtable call offset distribution
Calls are indirect (`call [reg+offset]` / `call dword ptr [eax+N]`). The dominant offsets correspond to the methods above; the highest-frequency offsets are expected to be `8` (`Release`), `24` (`IDirectDrawSurface7::Blt`/`CreateSurface` depending on object), `16` (`BltFast`/`CreateSoundBuffer`), `44`/`48` (`Lock`/`Play`), `76`/`80` (`Unlock`/`Restore`), `80`/`84` (`SetCooperativeLevel`/`SetDisplayMode`), and `88` (`WaitForVerticalBlank`). Exact per-offset counts require a full disassembly pass; this report records the method-to-offset mapping needed for SDL2 replacement.

## SDL2 replacement needs
- Window/fullscreen: `SDL_CreateWindow`, `SDL_SetWindowFullscreen`, `SDL_SetWindowDisplayMode`.
- Surfaces/textures: replace `IDirectDrawSurface7` with `SDL_Surface` for software blits and `SDL_Texture` for hardware-accelerated rendering.
- Blits: `SDL_BlitSurface`, `SDL_RenderCopy`, `SDL_RenderCopyEx`; honor color keys and clip rects.
- Palette: maintain 256-entry palette and convert to RGBA when blitting.
- Flipping/vsync: `SDL_RenderPresent`, renderer vsync, or `SDL_Delay`.
- Audio: `SDL_OpenAudioDevice`, `SDL_QueueAudio` or callback mixer; implement volume, pan, frequency, status, lock/unlock.
- Cooperative levels and exclusive fullscreen become window state and audio device sharing policy.
- Lost surfaces become texture recreation after `SDL_RenderTargetSupported` / device reset handling.
- Registry/config and save behavior remain separate from this layer.

## Key addresses
| Item | Address |
|---|---:|
| `DirectDrawCreateEx` import slot | `0x0044374c` |
| `DirectSoundCreate` import slot | `0x00443750` |
| Image base | `0x00400000` |
| Typical IDirectDraw7 object usage | through returned interface pointer; vtable calls use offsets listed above |
| Typical IDirectSound object usage | through returned interface pointer; vtable calls use offsets listed above |

## Notes
- The original binary imports only `DirectDrawCreateEx` and `DirectSoundCreate`, so SDL2 replacement can be localized to the `api/directx` graphics/audio modules without changing higher-level game logic.
- Exact call-site addresses and per-offset counts should be generated by scanning `bbb.asm`/`BBB.exe` for indirect calls through known interface registers; the offset tables above provide the decode key for that scan.