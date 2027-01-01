# Savegame.sav Format Analysis

## Overview
Analysis of BBB 2002 savegame format from decompiled code in `decomp/clean/clean-18.c`.

## File Structure

### Total Size
The savegame file contains multiple blocks with a minimum size of approximately **300+ bytes** (exact total depends on dynamic agent data).

### Layout
```
Offset  Size    Field
------  ----    -----
0x00    4       Magic number
0x04    0x88    Global game state
0x8C    0x34    Object metadata block A
0xC0    0x34    Object metadata block B
0xF4+   var     BlockA data (dynamic)
var     var     BlockB data (dynamic)
var     2+      Short integers (agent data)
var     var     Per-agent structures (0x30 bytes loop)
```

## Fields Detail

### 1. Magic Number (4 bytes)
- **Offset**: 0x00
- **Size**: 4 bytes (uint32)
- **Value**: `0xABC00DEF`
- **Purpose**: File format signature/validation
- **Location in code**: Set in `BBB_MakeSavegameFilename`:
  ```c
  *(undefined4 *)(param_1 + 0x100) = 0xabc00def;
  ```
- **Validation**: Checked in `BBB_ValidateSavegame` and `BBB_LoadGameState`:
  ```c
  if (local_8c != *(int *)(param_1 + 0x100)) {
      return 0;  // Invalid magic
  }
  ```

### 2. Global Game State (0x88 bytes)
- **Offset**: 0x04
- **Size**: 136 bytes (0x88)
- **Purpose**: Core game state variables
- **Target addresses**: `DAT_004491c8` to `DAT_0044924c`
- **Read**: `FUN_00439008(&DAT_004491c8, 0x88, 1, pFVar2)`
- **Contains**:
  - 9 DWORD values copied to `DAT_00449228` area
  - Multiple 16-bit values (positions, states)
  - Timestamp fields (set from `FUN_0042b660`)

### 3. Object Metadata Block A (0x34 bytes)
- **Offset**: 0x8C
- **Size**: 52 bytes (0x34)
- **Storage**: `DAT_0044bef8`
- **Read**: `FUN_00439008(&DAT_0044bef8, 0x34, 1, pFVar2)`
- **Purpose**: First object/agent metadata array

### 4. Object Metadata Block B (0x34 bytes)
- **Offset**: 0xC0
- **Size**: 52 bytes (0x34)
- **Storage**: `DAT_0044bf2c`
- **Read**: `FUN_00439008(&DAT_0044bf2c, 0x34, 1, pFVar2)`
- **Purpose**: Second object/agent metadata array

### 5. BlockA Data (Variable Size)
- **Offset**: 0xF4+
- **Size**: Dynamic (structure-dependent)
- **Read via**: `Save_ReadBlockA(DAT_004495bc, pFVar2)`
- **Write via**: `Save_WriteBlockA(DAT_004495bc, pFVar1)`
- **Purpose**: Primary object state data

### 6. BlockB Data (Variable Size)
- **Offset**: After BlockA
- **Size**: Dynamic (structure-dependent)
- **Read via**: `Save_ReadBlockB(obj_ptr, pFVar2)`
- **Write via**: `Save_WriteBlockB(obj_ptr, pFVar1)`
- **Purpose**: Secondary object/agent state

### 7. Short Integer Blocks (Variable)
- **Read via**: `Save_ReadShortInt()` multiple calls
- **Addresses**: Offsets 0x54 and 0xCC in object structure
- **Purpose**: 16-bit game values (coordinates, counters, etc.)

### 8. Per-Agent Loop Data
- **Loop range**: 0x04 to 0x30 (13 iterations, 4 bytes each = 52 bytes)
- **Function**: `FUN_00421da0()` for read, `FUN_00422080()` for write
- **Purpose**: Individual agent states and properties

## Checksum/Validation

### Magic Number Validation
- **Primary validation**: Magic number `0xABC00DEF`
- **Implementation**: Simple equality check
- **Code location**: `BBB_ValidateSavegame`:
  ```c
  FUN_00438791(&iStack_144, 4, 1, pFVar2);
  if (iStack_144 != *(int *)(param_1 + 0x100)) {
      return 0;  // Validation failed
  }
  ```

### No Additional Checksum Found
- **Analysis**: No CRC, MD5, or other checksum algorithms detected
- **Confidence**: High (all read/write operations traced)
- **Exception**: Block size fields may exist within structures (not visible in decompiled code)

## Read/Write Functions

### File Operations
| Function | Address | Purpose |
|----------|---------|---------|
| `FUN_00438ff5` | 0x00438ff5 | Open file |
| `FUN_004388a8` | 0x004388a8 | Close file |
| `FUN_00438791` | 0x00438791 | Read from file |
| `FUN_00439008` | 0x00439008 | Write to file |

### Block Operations
| Function | Address | Block Type |
|----------|---------|------------|
| `Save_ReadBlockA` | 0x00421bc0 | BlockA read |
| `Save_WriteBlockA` | 0x00421c10 | BlockA write |
| `Save_ReadBlockB` | 0x00421c60 | BlockB read |
| `Save_WriteBlockB` | 0x00421cc0 | BlockB write |
| `Save_ReadShortInt` | 0x00421d20 | 16-bit read |
| `Save_WriteShortInt` | 0x00421d60 | 16-bit write |

## Key Characteristics

### File Naming
- **Format string**: `s__s_Savegame_sav_00444568`
- **Pattern**: Likely `%s\\Savegame.sav` or similar
- **Function**: `BBB_MakeSavegameFilename`

### Data Dependencies
- **Time-based**: Uses `FUN_0042b660(DAT_0044ba00)` for timestamps
- **Object array**: References `DAT_0044958c` structure hierarchy
- **Agent count**: Loop processes up to 13 agents (0x30/4 = 12, plus base)

### Error Handling
- All read operations check return values
- File closes on any validation failure
- Returns 0 on error, 1 on success

## Reverse Engineering Notes

### Incomplete Information
1. **BlockA/BlockB internal structure**: Implementation not fully visible
2. **Agent data format**: `FUN_00421da0` and `FUN_00422080` need further analysis
3. **Dynamic sizes**: Block sizes stored in object structures (offset 0x40+)

### Recommended Next Steps
1. Analyze `Save_ReadBlockA/WriteBlockA` function bodies
2. Map `DAT_004491c8` global state structure
3. Investigate object structure at offset 0x40 in `DAT_0044958c`
4. Document agent structure fields (0x54, 0xCC, etc.)

## Summary Table

| Component | Offset | Size | Type | Value/Range |
|-----------|--------|------|------|-------------|
| Magic | 0x00 | 4 | uint32 | 0xABC00DEF |
| Global State | 0x04 | 136 | byte[] | Game variables |
| Metadata A | 0x8C | 52 | byte[] | Object metadata |
| Metadata B | 0xC0 | 52 | byte[] | Object metadata |
| BlockA | 0xF4+ | var | struct | Primary objects |
| BlockB | var | var | struct | Secondary objects |
| Shorts | var | 2+ | int16[] | Agent values |
| Agents | var | ~52 | byte[13] | Agent states |

**Total Minimum**: ~300 bytes (excluding dynamic blocks)
**Validation**: Magic number only (no cryptographic checksum)
