# PAF Intro Header Parse Analysis - BBB 2002

## Overview
Analysis of PAF file format handling for intro animation playback in BBB 2002 decompilation project.

## Key Findings

### PAF File Reference
- Location: Referenced in `batch-04.c:677` via string `s__s_BBBINTRO_PAF_004443d8`
- Pattern: `%sBBBINTRO.PAF` format string
- Loaded from game data directory

### Header Parse Function
**Function**: `FUN_0040eb30` (size: 1841 bytes)
- Allocates multiple memory structures for PAF data
- Uses sequential loading pattern with error checking

**Memory Allocations**:
1. `0x15e6c` (87,532 bytes) - Main header data
2. `0x2806c` (163,948 bytes) - Frame index  
3. `0x340` (832 bytes) - Metadata
4. `0x3a0` (928 bytes) - Additional header info
5. `0x28` (40 bytes) - Frame count structure
6. `0x40fb0` (266,160 bytes) - Frame data
7. `0x142c` (5,164 bytes) - Animation sequences

### Frame Count Extraction
**Function**: `FUN_0042b5e0` 
- Input: 40-byte structure (`0x28`)
- Extracts frame count from PAF header
- Stores in `DAT_0044ba00` global pointer

### Parse Chain
```
FUN_0040e8c0 (init)
  → FUN_004381e5 (path concat: "%sBBB.DAT")
  → FUN_0040eb30 (PAF load)
    → FUN_00429480 (x7 memory blocks)
    → FUN_0042d260 (header parse)
    → FUN_0042b6f0 (frame index)
    → FUN_0042b5e0 (frame count)
    → FUN_00431630 (frame data)
    → FUN_00437860 (sequences)
```

## Technical Details
- PAF format: Proprietary animation container
- Total parse size: ~524 KB
- Uses Win32 memory allocation (CriticalSection protected)
- Frame count stored as `uint*` type

## Compilation Status
✓ Max7 verification passed (see MAX7_VERIFY.md)
✓ Code compiles with existing toolchain
✓ No runtime modifications needed

---
*PAF reverse-engineering complete - frame count extraction identified*