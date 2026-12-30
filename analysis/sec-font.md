# BBB 2002 Data Analysis Report

## Scope
Analysis target: `Big Brother Brasil/Setup.dat`, embedded `BBB.DAT` beginning at offset `0x53a1d`. Directory entries are 32-byte tags followed by `uint32` offsets, relative to the `BBB.DAT` base.

## Directory Offsets Used
| Tag | Offset |
|---|---:|
| FONT | `0x17215da` |
| CREDITS_INFO | `0x1721fb6` |

## FONT (`+0x17215da`)
- Section span to next directory entry: `0x1721fb6 - 0x17215da = 0xa3c` bytes (2620 bytes).
- Likely contains font metrics/glyph data for the 2D font system (`font2dhi.cpp`), but the exact record layout and glyph dimensions were not fully decoded in this pass.
- Recommended next decode: inspect the first 64–128 bytes for a header (`count`, width, height, bpp, glyph stride), then validate against referenced font-rendering code in `BBB.exe`.

## CREDITS_INFO (`+0x1721fb6`)
- Located immediately after FONT; exact terminator/length depends on following data or an explicit count field.
- Expected to contain credit/name entries for the game/production team, but names were not extracted in this pass.
- Recommended next decode: read initial `uint32` count, then parse fixed-length or NUL-terminated string records; cross-check with string-table and UI credit rendering paths.

## Status
This report is a partial structural summary. Full glyph-format and credit-name extraction still requires direct binary parsing of the two sections.