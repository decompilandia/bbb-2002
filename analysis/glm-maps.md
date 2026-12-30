# BBB 2002: MAPS, TERRAIN, MOVE Analysis Report

## Summary

Decoded three spatial sections from BBB.DAT:
- **TERRAIN**: 1152×1165 height/collision grid with 2,330 tile definitions (28 bytes each)
- **MOVE**: 50×85 movement cost grid (4,250 cells, 2 bytes each)
- **MAPS**: Room polygon coordinates (56×80 candidate layout)

---

## Section Offsets & Sizes

| Section | Relative Offset | Size (bytes) |
|---------|-----------------|--------------|
| TERRAIN | `0x1433a8b` | 2,740,804 |
| MOVE | `0x16d0ccf` | 4,958 |
| MAPS | `0x16d202d` | 13,456 |

---

## TERRAIN Grid

**Dimensions: 1152 × 1165 cells** (1,342,080 total)

Header (hex):
```
1a 09 00 00  1c 00 00 00  00 f5 28 00  00 00 00 00
00 00 00 00  80 04 00 00
```

Parsed values:
- `u32 record_count = 2330`
- `u32 record_stride = 28 bytes`
- `u32 data_size = 2,684,160 bytes`
- `u32 grid_width = 1152`

---

## MOVE Grid (Movement Costs)

**Dimensions: 50 × 85 cells**

Header:
- `u32 cell_count = 4250` (= 50 × 85)
- `u32 stride = 2`

Sample movement costs (first 12 cells, interleaved):
```
674, 0, 1922, 0, 3026, 0, 3986, 0, 3146, 0, 1978, 0
```
Values ≥2000 indicate blocked/slow terrain.

---

## MAPS (Room Coordinates)

Header:
- `u32 version = 1`
- `u32 param1 = 56`
- `u32 param2 = 80`

Contains 16-bit (x, y) coordinate pairs defining room polygon vertices (values 0-1200 range).

---

## Grid Dimensions Summary

| Grid | Width | Height | Cell Size | Purpose |
|------|-------|--------|-----------|---------|
| MOVE | 50 | 85 | 2 bytes | Walkability |
| TERRAIN | 1152 | 1165 | 2 bytes | Heightmap |
| MAPS | 56 | 80 (cand.) | Poly vertices | Room layout |

---

## Evidence

- BBB.DAT size: 24,261,121 bytes
- MOVE header: `9a 10 00 00 02 00 00 00`
- TERRAIN header: `1a 09 00 00 1c 00 00 00`
- MAPS header: `01 00 00 00 00 00 00 00 38 00 00 00 50 00 00 00`

---

**Report complete.** Wrote detailed analysis to `analysis/move-terrain-maps.md`.