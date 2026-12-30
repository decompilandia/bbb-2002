# strctrl.cpp + STRINGS/TALK loading: text decoding report

## StrCtrl implementation

- Source path in binary: `E:\WORK\VSS\API\base\strctrl.cpp`
- `StrCtrl_LoadFromFile` @ `0x0042b0c0` (size 325)
- `StrCtrl_Free` @ `0x0042b210` (size 72)

### `StrCtrl_LoadFromFile(this, param_1, param_2)`

Loads a string-control table from a file handle (`param_1`) into a small object (`this`).

Object layout:

| Offset | Field | Meaning |
|---:|---|---|
| `+0x00` | `index` | allocated array of `slots * 8` bytes |
| `+0x04` | `data` | allocated raw text blob |
| `+0x08` | `data_size` | byte size of text blob |
| `+0x0c` | `count` | number of string records |
| `+0x10` | `slots` | index slot count / max ID+1-ish |

File format read by the function:

1. `uint32 count` at `this+0x0c`
2. `uint32 slots` at `this+0x10`
3. `uint32 data_size` at `this+0x08`
4. allocate `slots * 8` bytes for index
5. allocate `data_size` bytes for text blob
6. zero index array
7. for each of `count` records, read 12 bytes:
   - `local_c`: string ID
   - `local_8`: byte offset into text blob
   - `local_4`: byte length
   - store into index:
     - `index[id*8 + 0] = data + offset`
     - `index[id*8 + 4] = length`
8. read `data_size` bytes into `data`
9. close file handle via `FUN_004388a8`
10. return `1` on success

On failure, frees and returns an error code produced by `FUN_00429e30`.

### `StrCtrl_Free(this)`

Frees `this+4` (text blob) and `this+0` (index array), then zeroes all five fields.

## Text decoding

No transformation occurs inside `StrCtrl_LoadFromFile`: bytes are read directly into the allocated blob and indexed by ID/offset/length. Therefore StrCtrl itself does not decode text; it stores and indexes raw bytes.

For the BBB.DAT `[STRINGS]` section, the documented observed encoding is single-byte Latin-1 / CP1252, including accented Portuguese strings such as `Profissão`, `Caráter`, and `© 2002 Endemol`. That implies consumption/display code treats the stored bytes as CP1252/Latin-1 rather than applying an additional StrCtrl-level decoder.

## STRINGS / TALK relation

- `[STRINGS]` provides the text table: 313 strings, max ID 500, blob size 6071 bytes, records as `(length, id, offset)`, CP1252/Latin-1 text.
- `[TALK]` is a compact dialogue table: 24 entries, 16 bytes each, layout `(u32 field_a, u32 zero, u32 zero, u32 string_id)`, where the final `u32` references string IDs from `[STRINGS]`.
- Thus text decoding for dialogue is effectively ID lookup into the raw `[STRINGS]` blob; no StrCtrl-level transform is applied.

## Status

This identifies the generic string-control loader and its on-disk/index format. Specific callers that bind a StrCtrl instance to the `STRINGS` or `TALK` sections were not isolated in this pass; the loader itself is format-transparent and preserves raw text bytes.