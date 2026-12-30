# BBB 2002 Savegame.sav Format Analysis Report

## Summary
Analyzed decompiled savegame functions in `decomp/clean/clean-18.c`. Successfully reverse-engineered the savegame format.

## Key Findings

### File Structure
| Offset | Size | Field |
|--------|------|-------|
| 0x00 | 4 | Magic (0xABC00DEF) |
| 0x04 | 136 (0x88) | Global game state |
| 0x8C | 52 (0x34) | Object metadata A |
| 0xC0 | 52 (0x34) | Object metadata B |
| 0xF4+ | Dynamic | BlockA (objects) |
| Var | Dynamic | BlockB (objects) |
| Var | 2+ bytes | Short integers |
| Var | ~52 bytes | Per-agent data (13 agents) |

### Checksum/Validation
- **Magic Number**: `0xABC00DEF` (simple signature)
- **No cryptographic checksum** detected
- Validation compares first 4 bytes against expected magic only

### Read/Write Functions
- `BBB_MakeSavegameFilename` - Generates "%s\\Savegame.sav" path
- `BBB_ValidateSavegame` - Checks file existence and magic
- `BBB_LoadSavegame` - Reads all blocks sequentially
- `Save_ReadBlockA/WriteBlockA` - Primary object data
- `Save_ReadBlockB/WriteBlockB` - Secondary object data
- `Save_ReadShortInt/WriteShortInt` - 16-bit values

### Total Size
Minimum ~300 bytes, actual size varies by:
- Dynamic BlockA/BlockB data sizes
- Number of active agents (max 13)
- Object state complexity

## Output
Full analysis written to: `analysis/SAVEGAME_FORMAT.md`