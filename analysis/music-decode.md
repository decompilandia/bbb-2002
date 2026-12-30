# BBBMUSIC.DAT decoding report

## File / header
- File: `extracted/BBBMUSIC.DAT`
- Size: `9,270,460` bytes (`0x8d74bc`)
- Header: 60 bytes = 32-byte `[MUSIC]` tag + 7 little-endian `uint32`
- Parsed header values:
  - track count candidate: `0x28` = 40
  - secondary value: `2`
  - reserved: `0`
  - block value 1: `0x0056c000`
  - block value 2: `0x0056c000`
  - data size: `0x0036b480`
  - reserved: `0`
- Check: `0x56c000 + 0x36b480 = 0x8d7480`; plus 60-byte header = `0x8d74bc`, matching full file size.

## Payload prefix
- Bytes after header through offset `0x93d` are zero.
- First nonzero payload begins at file offset `0x93e` (2306 zero bytes after header).
- Prefix bytes at `0x93e`:
  - `ff ff 00 00 ... ff ff 00 00 ... ff ff 00 00 ff ff ff ff 00 00 ff ff ff ff 00 00 00 00 ...`
- No immediate standard container signature was observed in inspected prefix (`RIFF`, `ID3`, MP3 sync, `MThd`, `OggS`).

## Current findings / limits
- Track table location, per-track offsets/sizes, audio encoding, sample rate, channel count, and bit depth remain undetermined in this pass.
- The two block-size fields suggest an internal split of `0x56c000` + `0x36b480` bytes, but track-level directory entries were not yet located/decoded.
- `tools/extract_music.py` was not created/run in this bounded pass; WAV extraction of track 0 is therefore not yet available.

## Next required work
1. Scan the region around/after `0x93e` for a 40-entry track directory (likely fixed-stride records containing offset/size).
2. Validate candidate offsets against the two block boundaries.
3. Inspect candidate audio blocks for PCM/ADPCM/MP3-frame signatures and derive sample rate/channels.
4. Implement and run `tools/extract_music.py` to dump track 0 as WAV and report duration/stats.