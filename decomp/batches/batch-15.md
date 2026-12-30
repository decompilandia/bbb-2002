| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 0042d6e0 | Graph2D_CreateSurfaceSlot / AllocSurface | engine-DirectX | Allocates/fills a surface slot and binds texture/color conversion | `FUN_0042d950`, `FUN_0042d970`, `FUN_0042ead0`, `E_...graph2dh` |
| 0042d860 | Graph2D_FreeSurfaceSlot | engine-DirectX | Releases a surface slot and decrements active count | `Release` vtable `+8`, slot stride `0x1480` |
| 0042d8c0 | Graph2D_SetActiveSurface / PumpDevice | engine-DirectX | Sets current surface index or waits on device state | `FUN_0042e6b0`, HRESULT `-0x7789fde4/-0x7789fe3e` |
| 0042d950 | Graph2D_FindFreeSlot | engine-base | Scans 16 slots for first null entry | slot stride `0x1480`, returns index or -1 |
| 0042d970 | Graph2D_GetSurfaceDesc | engine-DirectX | Queries surface description and builds scanline offsets | `GetSurfaceDesc` vtable `+0x58` |
| 0042d9f0 | Graph2D_GetSurfaceMetric | engine-DirectX | Returns width/height/pitch for a slot | slot offsets `+0x10/+0x14/+0x5c` |
| 0042da30 | Graph2D_ComputeColorMasks | engine-DirectX | Derives RGB bit positions/masks from pixel format | masks `0xf800/0x7e0/0x1f`, `DAT_0044fab8/fabc/fac0` |
| 0042dc10 | Graph2D_LoadTextureFile | engine-DirectX/game-BBB | Loads a texture file, converts pixels, builds mip/subrect tables | `FUN_0042a170`, `FUN_0042e480`, `FUN_0042e520`, `FUN_0042ead0` |

Note: I was unable to read the remaining functions in this batch before the tool cutoff; the above covers the first 8 of 30 functions visible in `decomp/batches/batch-15.c`.