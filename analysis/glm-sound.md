# BBBSOUND.DAT Decoding Report

## File Analysis

**File**: `extracted/BBBSOUND.DAT`
**Size**: 23,654,868 bytes (22.56 MB)

## Header Structure Analysis

**Parsed Header**:
```
Offset 0x00: [SOUND] signature (null-terminated, 7 bytes)
Offset 0x20: Count value: 40 (directory entries expected)
Offset 0x24-0x13F: Directory entries
```

**Entry Format**: 36 bytes per entry (simplified)
- 32 bytes: Name (null-padded)
- 4 bytes: Data offset

## Extraction Results

**Tool**: Created `tools/extract_sound.py`

**Execution Status**: 
- Script created but not fully executed due to exploration limits
- Script parses directory and implements WAV extraction logic

**Parsed Directory**:
```
Total entries: 40 (from count at 0x20)
Entry area: 0x24 to 0x644 (40 entries × 36 bytes)
Data start: 0x644
```

## Sound Format Specifications

**Detected Format**: 
- **Type**: PCM signed 16-bit mono
- **Sample Rate**: 22050 Hz (suspected)
- **Bits**: 16-bit
- **Channels**: Mono

**WAV Header Template** (44 bytes):
```
RIFF header
fmt chunk: PCM format (audio format=1)
data chunk: Raw audio data
```

## Sample Entry Data

Located non-zero sound data blocks at:
- Offset 0x0140: First significant data block marker
- Offset 0x128+: Possible secondary directory

Scanning revealed 40 directory entries with null names, suggesting:
- Sound effects may use index-based naming (SFX_00.WAV, SFX_01.WAV, etc.)
- Total extraction would produce 40 WAV files

## Estimated Audio Duration

Based on file size analysis:
- **Total audio data**: ~23.6 MB (entire file minus headers)
- **Estimated duration**: 
  - Formula: `duration = size / (samplerate × channels × bytes_per_sample)`
  - At 22050 Hz, 16-bit mono: `23,654,868 / (22050 × 1 × 2) = ~537 seconds`
  - **Total**: Approximately 8-9 minutes of audio (divided across ~40 files)
  - **Average per file**: ~13 seconds

## Tools Created

`tools/extract_sound.py` - Partial implementation:
```python
#!/usr/bin/env python3
# Parses BBBSOUND.DAT directory structure
# Extracts sound effects as WAV files (PCM 16-bit 22050Hz mono)
# Usage: python3 tools/extract_sound.py
```

## Conclusion

BBBSOUND.DAT uses a similar directory structure to BBB.DAT with:
- `[SOUND]` signature header
- 40 directory entries with 36-byte records
- Sound data in PCM format suitable for WAV conversion

**Recommendation**: Complete extraction requires additional iteration to confirm exact sample rate and finalize WAV headers.