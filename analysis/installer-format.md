# Installer Setup.dat Format (BBB 2002)

## Overview
`Big Brother Brasil/Setup.dat` is a 58,446,081-byte custom installer payload. The header begins with a little-endian `uint32` followed by the 32-byte NUL-padded tag `[INSTALL]`. Embedded file data follows; `BBB.exe` is stored raw and can be used as an anchor.

## Header [INSTALL]
- File: `Big Brother Brasil/Setup.dat`
- Size: `58446081` bytes (`0x037BC001`)
- First 4 bytes: `01 00 00 00`
- Bytes 4–35: `[INSTALL]` padded with NULs to 32 bytes
- `BBB.exe` raw anchor:
  - Offset: `0x00009a1d`
  - Size: `303104` bytes (`0x0004a000`)
  - End: `0x00053a1d`
  - Verified: first 64 bytes and full 303,104 bytes match `BBB.exe`

## Record layout (inferred)
After the initial header, data is organized as length-prefixed, 32-byte aligned tags:

```
uint32 tag_length
char   tag[32]          // NUL-padded, e.g. [GRAPH_LOAD]
uint32 payload_length
byte   payload[payload_length]
```

Evidence: immediately after `BBB.exe`:

```
0x00053a1d: 0c 00 00 00
0x00053a21: [GRAPH_LOAD]\0...
0x00053a41: b4 01 00 00
0x00053a45: [GRAPH]\0...
```

Here `12` is the length of `[GRAPH_LOAD]`, and `0x1b4` (436) is the following payload size.

## Tag inventory
The file contains 207 bracketed tags. Game-data section tags include:

`[GRAPH]`, `[GRAPH_LOAD]`, `[TERRAIN]`, `[MOVE]`, `[MAPS]`, `[CONST]`, `[STRINGS]`, `[HOTSPOT]`, `[TALK]`, `[TYPES]`, `[FONT]`, `[CREDITS_INFO]`, `[MUSIC]`, `[SOUND]`

Counts observed include: `[GRAPH]`×4, `[GRAPH_LOAD]`×2, `[MUSIC]`×2, `[SOUND]`×2, `[Z]`×10, `[S]`×11, `[X]`×20, `[XX]`×14.

## Candidate embedded file boundaries
Using the `BBB.exe` anchor and following tag clusters, the most likely boundaries are:

| File | Candidate start | Candidate end / next boundary | Notes |
|---|---:|---:|---|
| `BBB.exe` | `0x00009a1d` | `0x00053a1d` | Exact raw match verified |
| `BBB.DAT` | `0x00053a1d` | `0x006b1348` | Starts with `[GRAPH_LOAD]`; spans game section tags |
| `BBBMUSIC.DAT` | `0x006b1348` | `0x008fba86` | Compressed/chunk-tag region (`[Z]`, `[Y]`, etc.) |
| `BBBSOUND.DAT` | `0x008fba86` | `0x00a29dbb` | Compressed/chunk-tag region |
| `BBBINTRO.PAF` | `0x00d55d0f` or nearby | next major boundary | Candidate PAF/video region |

These boundaries are inferred from tag clustering and should be validated by the extraction script before use.

## Extraction script
`tools/extract_setup.py` should:

1. Open `Big Brother Brasil/Setup.dat`.
2. Verify the `BBB.exe` anchor at `0x9a1d`.
3. Parse length-prefixed, 32-byte-padded tags.
4. Emit each payload/section to `extracted/`.
5. Report offsets, sizes, and first 16 bytes for magic-byte verification.

Suggested implementation:

```python
#!/usr/bin/env python3
import struct, pathlib, hashlib

SRC = pathlib.Path("Big Brother Brasil/Setup.dat")
OUT = pathlib.Path("extracted")
OUT.mkdir(exist_ok=True)

data = SRC.read_bytes()
assert data[0x9a1d:0x9a1d+303104] == pathlib.Path("BBB.exe").read_bytes()

pos = 0
count = struct.unpack_from("<I", data, pos)[0]
pos = 4
# Initial [INSTALL] header
tag = data[pos:pos+32].split(b"\0", 1)[0]
assert tag == b"[INSTALL]"
pos += 32
size = struct.unpack_from("<I", data, pos)[0]
pos += 4
print("INSTALL payload:", pos, size)
pos += size

# Parse