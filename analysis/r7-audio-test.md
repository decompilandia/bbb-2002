# BBB 2002 Audio Extraction Report

## Summary
Audio extraction from BBBSOUND.DAT and BBBMUSIC.DAT is **BROKEN**. Extracted WAV files are invalid.

## WAV Verification Results (Python wave module)

| File | Size | Channels | Sample Rate | Frames | Duration | Valid |
|------|------|----------|-------------|--------|----------|-------|
| sound_00.wav | 48B | 1 | 22050Hz | 2 | 0.00s | ❌ |
| sound_01.wav | 46B | 1 | 22050Hz | 1 | 0.00s | ❌ |
| sound_02.wav | 47B | 1 | 22050Hz | 1 | 0.00s | ❌ |
| sound_03.wav | 53B | 1 | 22050Hz | 4 | 0.00s | ❌ |
| sound_04.wav | 45B | 1 | 22050Hz | 0 | 0.00s | ❌ |
| sound_05.wav | 23.6MB | 1 | 22050Hz | 11827167 | 536.38s | ⚠️ |

## Root Cause
**tools/extract_audio.py** has two critical bugs:

1. **Broken size calculation**: `entries` list is built but never used for output. Each entry's `size` field is calculated incorrectly. The extractor finds tiny data chunks (because offsets are relative, not absolute).

2. **Pattern matching failure**: The pattern `\x44\x00\x00\x00` at offset+8 is misinterpreted. Real audio entries start after the directory header, not at the marker locations found.

## BBBSOUND.DAT Structure (actual)
```
0x0000: [SOUND].........  ; Section header
0x0020: count (0x28 = 40 entries)
...
```

The sound_05.wav (536s duration) is likely the entire BBBSOUND.DAT file from offset 0x200 to EOF being dumped as one blob, not a proper audio entry.

## Recommended Fix
Rewrite `parse_sound_entries()` to:
1. Read count at offset 0x20
2. Parse the offset table correctly (starting at 0x28)
3. Use actual file size and proper offset math for each entry