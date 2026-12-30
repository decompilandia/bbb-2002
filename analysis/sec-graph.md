# GRAPH section analysis (`[GRAPH]`)

- **Location:** `Setup.dat` at `0x53a1d + 0x961dc = 0xe9be9` (BBB.DAT-relative offset `0x961dc`).
- **Bytes available from section to EOF:** ~57.5 MB (section is not last; followed by other game data).
- **First 64 bytes (hex):**

```
01 00 00 00  30 00 00 00  00 07 00 00  68 34 00 00
2b d8 ed 00  20 00 00 00  20 00 00 00  14 00 00 00
0f 00 00 00  01 00 00 00  00 00 00 00  ...
```

## Tentative header interpretation

Likely a small binary header followed by a large block of mostly zero padding/unused sprite slots:

| Field | Raw value | Notes |
|---|---:|---|
| `u32[0]` | `0x00000001` | Possibly section/version count or number of sprite banks |
| `u32[1]` | `0x00000030` (48) | Candidate width or table count |
| `u32[2]` | `0x00000700` (1792) | Candidate height/stride-related value |
| `u32[3]` | `0x00003468` (13416) | Candidate byte size / record count |
| `u32[4]` | `0x00edd82b` | Candidate total payload size or checksum-ish value |
| `u32[5]` | `0x00000020` (32) | Candidate bits-per-pixel / block width |
| `u32[6]` | `0x00000020` (32) | Candidate block height |
| `u32[7]` | `0x00000014` (20) | Candidate color depth / palette count |
| `u32[8]` | `0x0000000f` (15) | Candidate format flag / compression type |
| `u32[9]` | `0x00000001` | Candidate flags |

After these fields, the sampled region is overwhelmingly zero, indicating either fixed-size sprite slots, a sparse index table, or alignment padding. No obvious ASCII magic is present at the section start.

## Dimensions / pixel format / count

Not yet conclusively decoded from this sample alone. The leading fields suggest **32×32 blocks** and a **20/15-related format parameter**, but the all-zero region prevents validating dimensions, palette, or pixel layout. The section likely contains a header plus many sprite records/indices; actual pixel data may begin after the zero-filled table or may be compressed/encoded elsewhere in the section.

## Compression

No strong signature for a known container (no `PK`, no zlib header `78 9C`, no `BM`). The long zero run implies either:

- sparse/uninitialized sprite slots,
- RLE/palette-index data with long zero runs,
- or a fixed-size array where most entries are unused.

Entropy of the sampled prefix is very low due to the zero run.

## Sample bytes

```
010000003000000000070000683400002bd8ed002000000020000000140000000f000000010000000000000000000000...
```

## Next steps

- Parse `[GRAPH_LOAD]` first to understand how `[GRAPH]` is consumed.
- Scan for non-zero transitions after the zero run to locate real sprite payloads.
- Cross-reference with `BBB.exe`/`bbb.asm` sprite-loading code and palette handling.
- Compare with PAF/other asset decoders for shared compression.