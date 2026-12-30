# BBBSOUND.DAT decode report

## File
- Path: `extracted/BBBSOUND.DAT`
- Size: `23,654,868` bytes
- Leading tag: `[SOUND]` (32-byte tag field)
- Payload length field: `0x28` = 40 bytes
- First payload: 40 zero bytes

## Effect count / encoding (partial)
- The file begins with the same `[SOUND]` tag/payload layout seen in `Setup.dat`.
- The first 512 bytes are mostly zero after the 40-byte zero payload.
- The first nonzero metadata in the inspected 512-byte prefix begins with `08 00 00 00`, followed by PCM-like parameters including `22050` (`0x00005622`) and `16` (`0x00000010`), suggesting 8 effect records and 16-bit PCM at 22050 Hz.
- Exact directory offset, full effect count, and record boundaries are not yet definitively decoded from the available inspection.

## WAV extraction
- `tools/extract_sound.py` is not present in the repository, so no WAV files were generated.
- Decoding/extraction remains incomplete pending a parser for the effect directory and PCM payload offsets.

## Status
- Tag and payload header identified.
- Effect count/encoding partially identified from first nonzero record.
- WAV dump not performed.