# BBB.DAT MAPS / TERRAIN / MOVE Analysis Report

## Section offsets and sizes

| Section | Relative offset | Size (bytes) |
|---|---:|---:|
| TERRAIN | `0x1433a8b` | 2,740,804 |
| MOVE | `0x16d0ccf` | 4,958 |
| MAPS | `0x16d202d` | 13,456 |

## TERRAIN

Header (little-endian `u32`):

- value 1: `0x0000091a` = 2330
- value 2: `0x0000001c` = 28 (record stride)
- value 3: `0x0000028f500` = 2,684,160 (data size)
- following words: zeros, then `0x00000480` = 1152

Inference:

- Terrain records are **28 bytes each**.
- `2330 × 28 = 65,240` bytes, consistent with a record table preceding the large sample block.
- Candidate terrain grid: **1152 × 1165** if the 2,684,160-byte block is 16-bit samples:
  - `2,684,160 / (1152 × 2) = 1165`.
- The 28-byte records likely describe terrain tiles/objects; full tile-id decoding is not yet confirmed.

## MOVE

Header (little-endian `u32`):

- value 1: `0x0000109a` = 4250
- value 2: `0x00000002` = 2

Inference:

- `4250 = 50 × 85`, strongly suggesting a **50 × 85 move grid**.
- The trailing `2` may indicate two bytes/layers per cell, or a secondary move table count.
- Section size (4,958 bytes) is consistent with a compact grid plus header/extra offset data, but the exact cell encoding and walkability tile IDs remain unconfirmed.

## MAPS

Header (little-endian `u32`):

- value 1: `1`
- value 2: `0`
- value 3: `56` (`0x38`)
- value 4: `80` (`0x50`)
- remaining header words: zeros

Body observations:

- After the zero-padded header, MAPS contains repeated 16-bit integer arrays.
- Early nonzero 16-bit runs include increments of 7, e.g. values around `0x015a, 0x0161, 0x0168, ...`.
- Later runs include values around `0x04b5, 0x04bc, ...`, plus values around `0x07b3, 0x07ba, ...`.
- These patterns are consistent with **coordinate lists / room or hotspot rectangles**, not a simple dense tile grid.

House-room status:

- MAPS appears to store spatial geometry (likely room/wall/hotspot coordinate lists), but a full room segmentation and ASCII floorplan have not been decoded from this pass.
- No confirmed tile-id table for house rooms was recovered; the 16-bit coordinate runs are the primary evidence.

## ASCII map

Not produced: the MAPS coordinate encoding and MOVE cell encoding are not yet fully decoded, so a reliable ASCII floorplan cannot be generated without additional reverse engineering. Candidate dimensions to target are **MOVE 50 × 85** and **TERRAIN 1152 × 1165**.