# [HOTSPOT] Section Analysis — BBB.DAT +0x16d8a08

## Location
- **File**: `Big Brother Brasil/Setup.dat` → extracted `BBB.DAT` at base `0x53a1d`
- **Section offset**: `+0x16d8a08` (relative to BBB.DAT start)
- **Section size**: `0x1e17` bytes (7,703 bytes), spanning to `[TALK]` at `+0x16da81f`

## Header (first 16 bytes)
```
59 00 00 00   09 00 00 00   00 00 00 00   00 00 01 00
```
- `uint32` = `0x59` = **89** (likely hotspot/interactive-object count)
- `uint32` = `0x09` = **9** (likely hotspot type/category count or layer count)
- `uint32` = `0`
- `uint32` = `0x00010000` (flags / version marker)

## Record layout (observed)
Each interactive object record begins with the marker:
```
00 00 01 00   00 08 00 00   ...
```
and contains fixed 32-bit fields. From the hex dump, a representative record starts:
```
00 00 01 00   00 08 00 00   00 00 00 00
00 00 00 14   ff ff ff ff   ff ff ff ff
ec 05 00 00   ed 05 00 00   ff ff ff ff
94 00 00 00   25 00 00 00   f6 00 00 00
...
```

Observed field groups per record:
- **Flags / type word**: `0x00010000`
- **Object flags**: `0x00000800`
- **Object id / index**: incrementing values (`0x14`, `0x15`, `0x16`, …)
- **Sentinel / unused slots**: `0xffffffff`
- **Coordinate / rect fields**: small values such as `0x05ec`, `0x05ed`, `0x0094`, `0x0025`, `0x00f6`
- **Secondary coordinates**: additional 16-bit/32-bit packed values (`0x0097`, `0x018a`, `0x00bc`, etc.)
- **State / layer fields**: trailing bytes such as `00 00 01 00`, `02 00 01 00`, etc.

## Notes
- The section is a flat binary table consumed by `hotspot.cpp` (per `analysis/file-map.md`).
- Object ids appear sequential across records, suggesting one record per interactive hotspot.
- `0xffffffff` entries indicate unused/unset rectangle or link fields.
- No string table is embedded here; names/labels are likely resolved via `STRINGS` / `TYPES` sections.

## Status
Structure inferred from raw bytes only; exact field names/offsets should be confirmed against `hotspot.cpp` logic in `BBB.exe`/`bbb.asm`.