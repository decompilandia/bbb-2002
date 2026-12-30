# graph2dhi.cpp — GRAPH section sprite loading report

## Status
The repository does **not** yet contain a clean, function-level mapping from `graph2dhi.cpp` to concrete BBB.exe addresses. The available evidence is section-level (`analysis/sec-graph.md`) plus DirectDraw vtable method mapping (`analysis/ddraw-layer.md`). No verified per-function pseudocode for sprite loading, pixel format, palette, or blit was recovered in the explored files.

## GRAPH section location
- `Setup.dat` section offset: `0x53a1d + 0x961dc = 0xe9be9`
- BBB.DAT-relative offset: `0x961dc`
- Available bytes from section to EOF: ~57.5 MB
- Section is followed by other game data; not last.

## Tentative GRAPH header
First 64 bytes:

```text
01 00 00 00  30 00 00 00  00 07 00 00  68 34 00 00
2b d8 ed 00  20 00 00 00  20 00 00 00  14 00 00 00
0f 00 00 00  01 00 00 00  00 00 00 00 ...
```

| Field | Raw value | Candidate meaning |
|---|---:|---|
| `u32[0]` | `0x00000001` | bank/version/count |
| `u32[1]` | `0x00000030` (48) | table count or width |
| `u32[2]` | `0x00000700` (1792) | height/stride-related value |
| `u32[3]` | `0x00003468` (13416) | record count / byte size |
| `u32[4]` | `0x00edd82b` | payload size / checksum-like value |
| `u32[5]` | `0x00000020` (32) | block width |
| `u32[6]` | `0x00000020` (32) | block height |
| `u32[7]` | `0x00000014` (20) | palette/color-depth-related value |
| `u32[8]` | `0x0000000f` (15) | format flag / compression type |
| `u32[9]` | `0x00000001` | flags |

After this header, the sampled region is overwhelmingly zero, suggesting sparse sprite slots, an index table, alignment padding, or RLE-like zero runs.

## Candidate pixel format
Not conclusively decoded. Leading fields suggest:

- 32×32 blocks (`0x20 x 0x20`)
- A 20/15-related format parameter (`0x14`, `0x0f`)
- Likely palette-indexed or low-color data, but no validated bit depth yet.

No `BM`, `PK`, or zlib (`78 9C`) signature was found in the sampled prefix.

## Palette
Not yet decoded from the sampled GRAPH prefix. The `0x14` / `0x0f` fields are candidates for palette count or color-depth parameters, but palette entries and color ordering remain unverified.

## Blit path
Blitting is expected to go through DirectDraw surface methods. Relevant method offsets from the repository's DirectDraw layer notes:

| Offset | Method | Use in sprite blit |
|---:|---|---|
| 24 | `Blt` / `CreateSurface` depending on object | full blit with clip/rect |
| 16 | `BltFast` / `CreateSoundBuffer` depending on object | fast transparent/color-key blit |
| 44 | `Lock` | direct pixel access |
| 76 | `Unlock` | release locked surface |
| 8 | `Release` | surface cleanup |

SDL2 replacement equivalents noted in the repo: `SDL_BlitSurface`, `SDL_RenderCopy`, `SDL_RenderCopyEx`, color-key handling, clip rects, and 256-entry palette-to-RGBA conversion.

## Inferred sprite loader pseudocode
This is a reconstruction-level sketch, not a verified decompilation:

```c
// Candidate GRAPH loader (address not yet mapped)
int LoadGraphSection(GraphBank *bank, const uint8_t *section) {
    const uint32_t *h = (const uint32_t *)section;

    bank->bankCount   = h[0];   // 0x00000001
    bank->tableCount  = h[1];   // 0x00000030
    bank->sizeField   = h[2];   // 0x00000700
    bank->recordCount = h[3];   // 0x00003468
    bank->payloadSize = h[4];   // 0x00edd82b
    bank->blockWidth  = h[5];   // 0x00000020
    bank->blockHeight = h[6];   // 0x00000020
    bank->paletteParam = h[7];  // 0x00000014
    bank->formatFlag  = h[8];   // 0x0000000f
    bank->flags       = h[9];   // 0x00000001

    // Remainder is currently observed as a long zero run:
    // likely sparse slots, index table, or compressed/padded payload.
    // Real pixel data location still needs non-zero transition scan.
    return bank->recordCount != 0;
}
```

## Inferred blit pseudocode
```c
// Candidate DirectDraw-backed blit (address not yet mapped)
int BlitSprite(IDirectDrawSurface7 *dst,
               IDirectDrawSurface7 *src,
               const RECT *srcRect,
               const RECT *dstRect,
               DWORD flags) {
    HRESULT hr = dst->Blt(dstRect, src, srcRect, flags, NULL);
    // flags likely include DDBLT_WAIT and/or color-key handling
    return SUCCEEDED(hr);
}
```

## Missing / next required work
1. Xref scan from `[GRAPH]` / `[GRAPH_LOAD]` markers to executable functions.
2. Identify functions in `ghidra-out/decompiled.c` and `decomp/clean/` that reference the GRAPH section offsets.
3. Scan for the first non-zero transition after the header to locate real sprite payloads.
4. Decode palette entries and validate pixel bit depth.
5. Map concrete function addresses and replace inferred pseudocode with verified decompilation.