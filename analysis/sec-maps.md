# BBB.DAT Section Analysis: MAPS and CONST

## Location / sizes

BBB.DAT starts at Setup.dat offset `0x53a1d`. Parsed `[GRAPH_LOAD]` directory (12 entries, `tag[32] + uint32`).

| Tag | Relative offset | Size to next section |
|---|---:|---:|
| `[MAPS]` | `0x16d202d` | 13,456 bytes (`0x3490`) |
| `[CONST]` | `0x16d54bd` | 3,804 bytes (`0xedc`) |

## `[MAPS]` findings

The section is binary, not text: no printable strings of length ≥ 3 were found. It begins with a small header of 32-bit little-endian values, followed by arrays of 16-bit coordinate/value pairs.

Header-like initial words:

- `0x000003b6` = 950
- `0x00000000`
- `0x0000012c` = 300
- `0x00000258` = 600
- `0x000004b0` = 1200
- `0x00003438` = 13368 (close to section size)

The body contains repeated 16-bit pairs, e.g.

- `(0x00ec, 0x0061)` = (236, 97)
- `(0x00a6, 0x0023)` = (166, 35)
- `(0x0072, 0x0097)` = (114, 151)
- `(0x00c7, 0x0011)` = (199, 17)

These look like map geometry / room polygon vertices or hotspot rectangles rather than raw text. The repeated coordinate pairs and grid-like values suggest a house layout stored as vertex/coordinate lists, likely defining rooms, walls, or walkable regions.

## `[CONST]` findings

`[CONST]` is a compact 3,804-byte table at `0x16d54bd`. It is positioned immediately after `[MAPS]` and before `[STRINGS]`, consistent with a gameplay constants block. In the captured output, the MAPS hex dump consumed the available display budget, so the CONST bytes were not fully rendered here; its size and placement indicate numeric tuning constants rather than layout geometry.

## House-layout clues

- MAPS is the primary spatial data source: coordinate pairs and header dimensions.
- The values are small 16-bit screen/map coordinates, suitable for room outlines or collision polygons.
- CONST likely holds scalar gameplay constants used with those maps, but no decoded constant names were recovered from this pass.