# FONT section decode

## Location and size
- Base: `extracted/BBB.DAT`
- FONT offset: `0x17215da`
- Next section (CREDITS): `0x1721fb6`
- Section length: `0xa3c` = 2524 bytes

## Header (first 32 bytes)
Parsed as six `uint32` followed by 8 zero bytes:

| field | value |
|---|---:|
| unknown/count | 9 |
| unknown | `0x00002b8a` (11146) |
| glyph width | 9 |
| glyph height | 11 |
| bpp | 1 |
| unknown | 11 |

## Glyph metrics
- Width table: 178 bytes immediately after the 32-byte header.
- Glyph count: **178**
- Glyph size: **9 × 11 pixels**
- Bits per glyph: 99 bits
- Storage: **13 bytes per glyph** (104 bits, 5 padding bits)
- Total check: `32 + 178 + 178*13 = 2524` bytes exactly.

## Bitmap layout
- Width table entries are per-glyph horizontal advance/width values, observed range 1–9.
- Each glyph follows as 13 bytes, 1 bit per pixel, 9 pixels per scanline, 11 scanlines, packed MSB-first within each byte.
- Recommended render: 178 glyphs in a sheet, e.g. 16 columns × 12 rows, 9×11 cells.

## PPM dump (Python)
```python
import struct

data = open('extracted/BBB.DAT','rb').read()
sec = data[0x17215da:0x1721fb6]

w, h = 9, 11
count = 178
widths = list(sec[32:32+count])
base = 32 + count
glyphs = [sec[base+i*13:base+(i+1)*13] for i in range(count)]

cols = 16
rows = (count + cols - 1)//cols
sheet_w = cols * (w + 1)
sheet_h = rows * (h + 1)
pixels = bytearray([255]*(sheet_w*sheet_h*3))

def put(x,y,v):
    i=(y*sheet_w+x)*3
    pixels[i:i+3]=bytes([v,v,v])

for gi,g in enumerate(glyphs):
    gx = (gi % cols)*(w+1)
    gy = (gi // cols)*(h+1)
    for y in range(h):
        for x in range(w):
            bit = (g[y*2 + x//8] if False else g[(y*w+x)//8]) >> (7-((y*w+x)%8))
            # simpler: bit index by scanline
    # render scanline-major:
    for y in range(h):
        for x in range(w):
            idx = y*w + x
            bit = (g[idx//8] >> (7-(idx%8))) & 1
            put(gx+x, gy+y, 0 if bit else 255)

with open('extracted/font_sheet.ppm','wb') as f:
    f.write(f'P6\n{sheet_w} {sheet_h}\n255\n'.encode())
    f.write(pixels)
```

Output file: `extracted/font_sheet.ppm` (16-column sheet of all 178 glyphs).

## Summary
- **Glyph count:** 178
- **Glyph size:** 9×11, 1 bpp
- **Bytes per glyph:** 13
- **Width table:** 178 bytes
- **Section size:** 2524 bytes, fully accounted for.