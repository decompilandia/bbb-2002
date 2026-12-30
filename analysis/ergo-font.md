# FONT section decode — `BBB.DAT`

## Location and size

| Item | Value |
|---|---:|
| FONT offset | `0x17215da` |
| Next section, CREDITS | `0x1721fb6` |
| Actual section span | `0x9dc` = **2,524 bytes** |
| Header | **32 bytes** |
| Glyph count | **178** |
| Glyph dimensions | **9 × 11 pixels** |
| Pixel format | **1 bpp**, packed MSB-first |
| Bytes per glyph | **13** |
| Advance/width table | **178 bytes** |

The older `analysis/sec-font.md` value `0xa3c` is an arithmetic error: `0x1721fb6 - 0x17215da = 0x9dc`.

## Header

The first 32 bytes decode as six little-endian `uint32` values followed by eight zero bytes:

| Offset | Value | Interpretation |
|---:|---:|---|
| `+0x00` | `9` | Maximum/nominal glyph width |
| `+0x04` | `0x2b8a` = `11146` | Unknown; not needed for decoding |
| `+0x08` | `9` | Glyph width in pixels |
| `+0x0c` | `11` | Glyph height in pixels |
| `+0x10` | `1` | Bits per pixel |
| `+0x14` | `11` | Likely line height/baseline-related metric |
| `+0x18..+0x1f` | `0` | Reserved/padding |

There is **no explicit glyph-count field** in the header. The count follows from the section geometry:

```text
9 × 11 = 99 bits/glyph
ceil(99 / 8) = 13 bitmap bytes/glyph
1 width byte + 13 bitmap bytes = 14 bytes/glyph

(2524 - 32) / 14 = 178 glyphs exactly
```

## Exact layout

| Component | Section-relative offset | Absolute offset | Size |
|---|---:|---:|---:|
| Header | `0x000` | `0x17215da` | 32 |
| Advance table | `0x020` | `0x17215fa` | 178 |
| Glyph bitmaps | `0x0d2` | `0x17216ac` | 2,314 |
| End | `0x9dc` | `0x1721fb6` | — |

Accounting check:

```text
32 + 178 + 178 × 13
= 32 + 178 + 2314
= 2524
= 0x9dc
```

Thus the section is fully accounted for, with no unexplained trailing payload.

## Advance table and character mapping

The 178-byte table at `section + 32` contains per-glyph horizontal advances, observed in the range **1–9 pixels**. Its opening bytes are:

```text
02 01 03 07 05 09 06 01 03 03 05 05 02 02 01 03 ...
```

These values are consistent with glyph 0 representing the space character and subsequent glyphs following printable ASCII. However, FONT itself does not contain a character-code map, so the precise ASCII/extended-character mapping still requires renderer xref confirmation. The remaining glyphs beyond the ASCII-like run are symbol/extended glyphs; their exact codes should not be inferred solely from the width table.

## Glyph bitmap format

Glyph `i` starts at:

```text
section + 0xd2 + i × 13
```

Each glyph is a continuous **104-bit, MSB-first stream**. Pixels are row-major at nine pixels per row:

```text
bit_index = y × 9 + x                  # x=0..8, y=0..10
byte      = glyph[bit_index // 8]
pixel     = (byte >> (7 - bit_index % 8)) & 1
```

- `1` is rendered as black ink and `0` as white background.
- Rows are **not byte-aligned**; a 2-byte-per-row layout would require 22 bytes and does not fit the section.
- Only bit indices `0..98` contain pixels. The final five bit positions are padding in the low five bits of byte 12.
- This is a monochrome bitmap font, not RGB565 GRAPH data.

## PPM sheet dump

Sheet output: **`extracted/font_sheet.ppm`**

| Property | Value |
|---|---:|
| Format | Binary PPM, `P6` |
| Columns × rows | 16 × 12 |
| Cell size including separator | 10 × 12 |
| Image dimensions | **160 × 144** |
| Pixel payload | **69,120 bytes** |
| File size including 15-byte PPM header | **69,135 bytes** |
| Placement | Glyph `i` at `((i % 16) × 10, (i // 16) × 12)` |

The last row contains two glyphs; unused cells remain white.

Reproducible decoder/dumper:

```python
from pathlib import Path

data = Path("extracted/BBB.DAT").read_bytes()
sec = data[0x17215da:0x1721fb6]

W, H, COUNT = 9, 11, 178
STRIDE = 13
BASE = 32 + COUNT

assert len(sec) == 0x9dc == 2524
assert BASE + COUNT * STRIDE == len(sec)

advances = sec[32:BASE]
assert len(advances) == COUNT
assert min(advances) == 1 and max(advances) == 9

cols = 16
rows = (COUNT + cols - 1) // cols
sheet_w, sheet_h = cols * (W + 1), rows * (H + 1)
pixels = bytearray([255] * (sheet_w * sheet_h * 3))

for glyph_index in range(COUNT):
    start = BASE + glyph_index * STRIDE
    glyph = sec[start:start + STRIDE]
    ox = (glyph_index % cols) * (W + 1)
    oy = (glyph_index // cols) * (H + 1)

    for y in range(H):
        for x in range(W):
            bit_index = y * W + x
            ink = (glyph[bit_index // 8] >> (7 - bit_index % 8)) & 1
            value = 0 if ink else 255
            p = ((oy + y) * sheet_w + ox + x) * 3
            pixels[p:p + 3] = bytes((value, value, value))

out = Path("extracted/font_sheet.ppm")
out.write_bytes(
    f"P6\n{sheet_w} {sheet_h}\n255\n".encode("ascii") + pixels
)

print(f"glyphs={COUNT}, advances={min(advances)}..{max(advances)}")
print(f"{out}: {sheet_w}x{sheet_h}, {out.stat().st_size} bytes")
```

## Status

The container, metrics, advance table, glyph stride, and section-size accounting are decoded exactly. The PPM convention is 16-column, 9×11 monochrome glyphs with MSB-first continuous bit packing. Remaining semantic work is limited to confirming the executable’s character-code mapping, the meaning of header field `0x2b8a`, and the renderer’s precise use of the advance and line-height metrics.