# BBB.DAT Reverse-Engineering Report: CONST and HOTSPOT Sections

## Executive Summary

Successfully parsed the `[CONST]` and `[HOTSPOT]` sections from `extracted/BBB.DAT`. Both sections use simple array-of-structures format with 32-bit little-endian integers.

## Directory Structure

| Index | Name | Offset |
|---:|---|---|
| 0 | `[GRAPH_LOAD]` | 0x1b4 |
| 1 | `[GRAPH]` | 0x961dc |
| 2 | `[TERRAIN]` | 0x1433a8b |
| 3 | `[MOVE]` | 0x16d0ccf |
| 4 | `[MAPS]` | 0x16d202d |
| 5 | `[CONST]` | 0x16d54bd |
| 6 | `[STRINGS]` | 0x16d6399 |
| 7 | `[HOTSPOT]` | 0x16d8a08 |
| 8 | `[TALK]` | 0x16da81f |
| 9 | `[TYPES]` | 0x16da9a7 |
| 10 | `[FONT]` | 0x17215da |
| 11 | `[CREDITS_INFO]` | 0x1721fb6 |

---

## CONST Section

**Offset**: `0x16d54bd` (23,942,333)  
**Format**: `uint32 count` + `count × 16 bytes` (4 × uint32)

| Field | Count | Value Range | Interpretation |
|---|---:|---|---|
| Entry count | 950 | — | Header field |
| Entry size | — | 16 bytes | 4 × uint32 |

**Sample Data (first 8 entries)**:

| Index | Field[0] | Field[1] | Field[2] | Field[3] |
|---:|---|---|---|---|
| 0 | 0 | 300 | 600 | 1200 |
| 1 | 13368 | 1529 | 6357228 | 2293926 |
| 2 | 6357228 | 2293926 | 6357228 | 2293926 |
| 3 | 9896050 | 1114311 | 9961797 | 5242960 |
| 4 | 9896261 | 12320983 | 10355105 | 10 |
| 5 | 15335829 | 12 | 15466913 | 12 |
| 6 | 7864320 | 16777408 | 1786 | 1245208 |
| 7 | 29884416 | 1311360 | 900 | 900 |

**Last 3 entries**:

| Index | Field[0] | Field[1] | Field[2] | Field[3] |
|---:|---|---|---|---|
| 947 | 2315255809 | 2013265921 | 1 | 256 |
| 948 | 8 | 0 | 4294901760 | 4294967295 |
| 949 | 99614719 | 99614720 | 99680256 | 4294901760 |

**Section size**: 15,204 bytes (4-byte header + 15,200 bytes data)

**Interpretation**: Constants table with game configuration values. Fields appear to encode numeric parameters (scores, dimensions, limits). Entry[0] suggests resolution-related values (300, 600, 1200). High values (4294901760, 4294967295) are sentinel/mask constants (0xFFF00000, 0xFFFFFFFF).

---

## HOTSPOT Section

**Offset**: `0x16d8a08` (23,955,976)  
**Format**: `uint32 count` + `count × 32 bytes` (8 × uint32)

| Field | Count | Value Range | Interpretation |
|---|---:|---|---|
| Entry count | 89 | — | Header field |
| Entry size | — | 32 bytes | 8 × uint32 |

**Sample Data (first 5 entries)**:

| Index | F[0] | F[1] | F[2] | F[3] | F[4] | F[5] | F[6] | F[7] |
|---:|---|---|---|---|---|---|---|---|
| 0 | 9 | 0 | 65536 | 2048 | 0 | 335544320 | 4278190080 | 4294967295 |
| 1 | 3976200191 | 3976200197 | 4278190085 | 2499805183 | 620756992 | 4127195136 | 2533359616 | 2315255808 |
| 2 | 3154116609 | 0 | 256 | 8 | 0 | 1376256 | 4294901760 | 4294967295 |
| 3 | 99418111 | 99418112 | 99483648 | 9699328 | 2424832 | 16121856 | 12976128 | 25821184 |
| 4 | 15400960 | 0 | 134217729 | 0 | 0 | 5632 | 4294967040 | 4294967295 |

**Last 2 entries**:

| Index | F[0] | F[1] | F[2] | F[3] | F[4] | F[5] | F[6] | F[7] |
|---:|---|---|---|---|---|---|---|---|
| 87 | 2048 | 0 | 4278190080 | 4294967295 | 4294967295 | 4294967295 | 4294967295 | 4294967295 |
| 88 | 1895825407 | 268435456 | 0 | 0 | 1879048192 | 268435456 | 0 | 256 |

**Section size**: 2,852 bytes (4-byte header + 2,848 bytes data)

**Interpretation**: Interactive objects/hotspot definitions. 89 interactable zones. Fields likely encode screen coordinates (x, y, width, height) with additional flags/action IDs. High bit patterns (0xFF...) indicate masks or disabled state. Coordinates may be packed or use high-precision formats.

---

## Summary

| Section | Offset | Entries | Entry Size | Total Size |
|---|---|---|---|---|
| `[CONST]` | 0x16d54bd | 950 | 16 bytes | 15,204 bytes |
| `[HOTSPOT]` | 0x16d8a08 | 89 | 32 bytes | 2,852 bytes |