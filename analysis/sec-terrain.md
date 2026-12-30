# BBB.DAT terrain/move analysis

## Sections (from `[GRAPH_LOAD]`)
- Base `BBB.DAT` = `Setup.dat` offset `0x53a1d`
- `[TERRAIN]` relative `0x1433a8b` → absolute `0x14874a8`
- `[MOVE]` relative `0x16d0ccf` → absolute `0x17246ec`

## `[TERRAIN]`
Observed header (little-endian):
- `u32 count/width candidate` = `0x0000091a` = 2330
- `u32 record stride` = `0x0000001c` = 28
- `u32 data size` = `0x000028f500` = 2,684,160
- `u32` zeros
- `u32 grid width candidate` = `0x00000480` = 1152
- Then repeated 28-byte records beginning with float-like values, e.g. `a6 5a 43 29`, followed by `u32` fields and zero padding.

Inferred:
- Terrain records are 28 bytes each.
- A likely terrain sample grid is 1152 wide.
- If the 2,684,160-byte block is 16-bit samples, height = `2,684,160 / (1152 * 2)` = 1165.
- Candidate grid dims: **1152 × 1165** (16-bit terrain samples), with 28-byte per-tile/object records.

## `[MOVE]`
Observed header:
- `u32` = `0x0000109a` = 4250
- `u32` = `0x00000002` = 2
- Followed by a dense list of small integer values.

Inferred:
- `4250 = 50 × 85`, suggesting a possible **50 × 85** move grid.
- The trailing `2` likely indicates 2 bytes per move cell / two move layers.
- Section size to next entry (`[MAPS]`) is `0x135e` = 4958 bytes, consistent with a compact move-cost grid plus header/extra data.

## Summary
- Terrain tile/record size: **28 bytes**
- Terrain grid candidate: **1152 × 1165** (if 16-bit samples)
- Move grid candidate: **50 × 85** cells, 2 bytes/cell (pending confirmation from deeper parsing)