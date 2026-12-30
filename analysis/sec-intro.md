# BBBINTRO.PAF region report

## Location
- File: `Big Brother Brasil/Setup.dat`
- Region: after `[SOUND]` at `0x204e0da`, before `Cuninst.exe` at `0x36dd2ae`
- PAF file starts at `0x2938446`
- Region/file size to `Cuninst.exe`: `0xda4e68` = 14,306,920 bytes
- Header-declared size field at `+0x28`: `0xda30e8` = 14,299,368 bytes

## Header (`PAF 2.0`)
First 64 bytes:

```text
PAF 2.0\x1a e1 01 00 00  00 02 00 00  38 01 00 00  0f 00 00 00
20 a1 07 00  01 00 00 00  00 00 00 00  0d 02 00 00
e8 30 da 00  74 c6 01 00  c0 bd 19 00  08 00 00 00
44 ac 00 00  00 00 00 00  00 00 00 00  00 00 00 00
```

Parsed little-endian fields:
- magic: `PAF 2.0\x1a`
- frame count: `0x1e1` = 481
- width: `0x200` = 512
- height: `0x138` = 312
- frame rate / timing field: `0x0f` = 15
- max frame / buffer size: `0x7a120` = 500,000
- flags/streams: `1`
- additional count/field: `0x20d` = 525
- total data size: `0xda30e8` = 14,299,368
- video data size: `0x1c674` = 116,340
- audio/secondary size: `0x19bdc0` = 1,686,976
- channel/depth field: `8`
- audio sample rate: `44100`

## Codec/format clues
- This is not a standard AVI/MPG container; it is a custom game format.
- `BBB.exe` contains source path `E:\WORK\VSS\API\DirectX\Paf.cpp`, indicating BBB has its own PAF player/decoder.
- Installer references `%s\BBBINTRO.PAF`.
- No standard codec signature (`RIFF`, `ftyp`, MPEG sync) appears at the PAF start; decoding is handled by the game's PAF module.
- Likely a frame-based animation with interleaved audio, custom compression/RLE-style chunks, and the above header dimensions.

## Frames
- Header indicates 481 frames.
- Display parameters suggested by header: 512×312 at 15 fps, with 44.1 kHz audio.
- Full payload spans roughly 14.3 MB from `0x2938446` to `0x36dd2ae`.

## Notes
- The PAF is embedded directly in `Setup.dat`, not as a separate file entry in the explored region.
- Further chunk-level frame parsing would require inspecting the game's `Paf.cpp` logic and the payload after the 64-byte header.