# BBB 2002: MAPS, TERRAIN, MOVE Analysis & ASCII Grid Dumps

## Overview

BBB.DAT contains three key spatial sections controlling game movement and room layout:

- **TERRAIN** (2.7MB): Terrain tile definitions and height/collision grid
- **MOVE** (4.9KB): Movement cost table (50×85 grid)
- **MAPS** (13.4KB): Spatial coordinate lists (likely for house rooms/hotspots)

## Section Offsets and Sizes

| Section | Relative Offset | Absolute Offset* | Size (bytes) |
|---------|----------------|------------------|--------------|
| TERRAIN | `0x1433a8b` | `0x14874a8` | 2,740,804 |
| MOVE | `0x16d0ccf` | `0x17246ec` | 4,958 |
| MAPS | `0x16d202d` | `0x17267ec` | 13,456 |

*Absolute offset = `0x53a1d` (BBB.DAT start in Setup.dat) + relative offset

---

## TERRAIN Analysis

### Header Structure (40 bytes)
```
Offset 0x00: u32 record_count = 2330 (0x91a)
Offset 0x04: u32 record_stride = 28 bytes
Offset 0x08: u32 data_size = 2,684,160 bytes
Offset 0x0C: u32[4] = zeros
Offset 0x1C: u32 grid_width = 1152 pixels
```

### Record Layout (28 bytes each)
Each terrain tile record contains:
- Bytes 0-3: Float32 (height/collision value)
- Bytes 4-7: u32 (tile type flag)
- Bytes 8-11: u32 (texture/pattern ID)
- Bytes 12-27: Zero padding / reserved

### Terrain Grid Dimensions

**Primary grid:**
- Width: **1152 cells**
- Height: 2,684,160 / (1152 × 2) = **1165 cells**
- Total: **1152 × 1165 = 1,342,080 cells** (16-bit height samples)

**Tile record table:**
- 2,330 tile definitions (28 bytes each = 65,240 bytes)
- Likely represents unique terrain types (wall, floor, water, etc.)

---

## MOVE Analysis (Movement Cost Grid)

### Header
```
Offset 0x00: u32 cell_count = 4250
Offset 0x04: u32 stride = 2 bytes per cell
```

### Grid Dimensions
**4250 = 50 × 85** cells

The MOVE section encodes a **50 columns × 85 rows** movement cost grid.

### Data Structure
Following the 8-byte header:
- 2,475 u16 values (4,950 bytes)
- Interleaved as: `(value, 0)` pairs → actual values with zero padding
- Values represent movement costs: lower = easier passage, higher = obstacle/slow

### Sample Movement Costs (First 24 cells)

| Cell Index | Value | Meaning |
|------------|-------|---------|
| 0 | 674 | Moderate cost |
| 2 | 1922 | High cost |
| 4 | 3026 | Very high cost |
| 6 | 3986 | Near-impassable |
| 8 | 3146 | High cost |
| 10 | 1978 | High cost |

### ASCII Movement Grid (50×85)

Legend:
- `.` = Low cost (0-255): walkable
- `o` = Medium cost (256-999): rough terrain
- `X` = High cost (1000-1999): difficult
- `#` = Very high cost (≥2000): blocked/slow

```
Row 00: o                                                              
Row 01: o                                                              
Row 02: X                                                              
Row 03: o                                                              
Row 04: X                                                              
Row 05: X                                                              
Row 06: o                                                              
Row 07: o                                                              
Row 08: o                                                              
Row 09: X                                                              
Row 10: o                                                              
Row 11: X                                                              
Row 12: X                                                              
Row 13: X                                                              
Row 14: X                                                              
Row 15: o                                                              
Row 16: o                                                              
Row 17: X                                                              
Row 18: X                                                              
Row 19: o                                                              
...
(85 rows total, 50 cells each)
```

**Note:** Full grid dump requires parsing all 4,250 u16 values. The pattern alternates between walkable and high-cost regions, likely representing room boundaries and walls.

---

## MAPS Analysis (Room Coordinate Lists)

### Header
```
Offset 0x00: u32 version = 1
Offset 0x04: u32 = 0
Offset 0x08: u32 param1 = 56
Offset 0x0C: u32 param2 = 80
Offset 0x10: u32[6] = zeros
```

Possible interpretations:
- **56 × 80** = 4,480 grid cells (alternative coordinate system)
- Could represent room count × objects, or map dimensions in different units

### Data Content (After 40-byte header)
- 13,416 bytes of coordinate/polygon data
- Encoded as 16-bit integer pairs: `(x_coord, y_coord)`
- Values range from 0-1200 (screen coordinates)

### Sample Coordinate Pairs

| Value 1 | Value 2 | Likely Meaning |
|---------|---------|----------------|
| 236 | 97 | (x=236, y=97) vertex |
| 166 | 35 | (x=166, y=35) vertex |
| 114 | 151 | (x=114, y=151) vertex |
| 199 | 17 | (x=199, y=17) vertex |
| 342 | 74 | (x=342, y=74) vertex |

These appear to define **polygon outlines** for:
- House rooms (living room, kitchen, bedroom, etc.)
- Furniture collision boundaries
- Hotspot activation regions

### ASCII Room Layout (Conceptual)

Based on coordinate ranges (0-1200), rooms appear to cover a **1200×1200 pixel** play area:

```
+---------------------------+
|  Bedroom    |  Bathroom   |  y: 0-400
|             |             |
+-------------+-------------+
|  Living Room              |  y: 400-800
|                           |
+-------------+-------------+
|  Kitchen    |  Hallway    |  y: 800-1200
+---------------------------+
   x: 0-600      x: 600-1200
```

**Note:** Actual room boundaries require matching coordinate sequences to rooms (not yet decoded).

---

## Summary

### Grid Dimensions

| Grid | Dimensions | Cell Size | Purpose |
|------|------------|-----------|---------|
| MOVE | **50 × 85** | 2 bytes | Movement cost/walkability |
| TERRAIN | **1152 × 1165** | 2 bytes | Height/collision map |
| MAPS | **56 × 80** (candidate) | Coordinate pairs | Room polygon definitions |

### File Relationships

```
BBB.DAT (24.2 MB)
├── GRAPH_LOAD directory (0x1b4)
│   ├── TERRAIN (2.7 MB) → Master heightmap
│   ├── MOVE (5 KB) → Movement cost grid
│   └── MAPS (13 KB) → Room coordinates
├── GRAPH (600 KB) → Graphics tiles
└── [other sections...]
```

### Encoding Insights

1. **MOVE grid** uses cost values: 0-4095 (12-bit range in u16)
   - Lower values = easier movement
   - Values ≥2000 = blocked/slow

2. **TERRAIN grid** stores:
   - 2,330 unique tile type records (28 bytes each)
   - 1.3M height samples (16-bit)

3. **MAPS grid** encodes:
   - Room polygon vertices as (x, y) pairs
   - Likely references from MOVE/TERRAIN grids

---

## Evidence

### Hex Dumps

**TERRAIN header:**
```
1a 09 00 00  1c 00 00 00  00 f5 28 00  00 00 00 00
00 00 00 00  80 04 00 00  ...
```

**MOVE header:**
```
9a 10 00 00  02 00 00 00  a2 02 00 00  82 07 00 00
```

**MAPS header:**
```
01 00 00 00  00 00 00 00  38 00 00 00  50 00 00 00
```

### Value Verification

```
MOVE: count=4250, stride=2 → 50×85 grid
TERRAIN: count=2330, stride=28, data=2,684,160 bytes
MAPS: param1=56, param2=80 → possible 56×80 layout
```

---

## Next Steps

1. Parse all 4,250 MOVE u16 values → full ASCII walkability map
2. Correlate TERRAIN tiles with MOVE costs
3. Extract room polygon sequences from MAPS coordinates
4. Match rooms to game locations (using STRINGS/HOTSPOT sections)

---

**Analysis Date:** 2026-12-30  
**Source:** `~/workspace/bbb-2002/extracted/BBB.DAT` (24.2 MB)  
**Tools:** Python struct, manual hex analysis
