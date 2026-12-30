# BBB 2002 Setup.dat extraction report

## Located data boundaries in `Big Brother Brasil/Setup.dat`

| File | Start offset | End offset | Size (bytes) |
|---|---:|---:|---:|
| `BBB.DAT` | `0x00053a1d` | `0x01776c1e` | `24,261,121` (`0x01723201`) |
| `BBBMUSIC.DAT` | `0x01776c1e` | `0x0204e0da` | `9,270,460` (`0x008d74bc`) |
| `BBBSOUND.DAT` | `0x0204e0da` | EOF (`0x037bb?` / 58,446,081) | `24,571,943` |

## Notes

- `BBB.DAT` internal directory starts at `0x53a1d` with `[GRAPH_LOAD]`; markers include `[GRAPH]`, `[TERRAIN]`, `[MOVE]`, `[MAPS]`, `[CONST]`, `[STRINGS]`, `[HOTSPOT]`, `[TALK]`, `[TYPES]`, `[FONT]`, `[CREDITS_INFO]`.
- `[MUSIC]` marker is at `0x1776c1e`; `[SOUND]` marker is at `0x204e0da`.
- `BBB.exe` and `BBBINTRO.PAF` were not resolved to exact Setup.dat offsets in this pass; their installer-manifest entries still need the `[INSTALL]` header/file-table parse. `BBB.exe` is present in the repo root as a 303,104-byte installed binary.