# CONST + HOTSPOT parse summary

## CONST section
- Offset in `BBB.DAT`: `0x16d54bd`
- Size to next section (`HOTSPOT`): `0x354b` bytes (13,643 bytes)
- Header starts with `0x000003b6` (950), followed by zero and several small/large constants (`0x12c`, `0x258`, `0x4b0`, `0x3438`, `0x5f9`, `0xec`, `0x61`, `0xa6`, `0x23`, repeated).
- Interpretation: flat constant table; exact semantic names remain to be confirmed against `BBB.exe`/`bbb.asm`.

## HOTSPOT section
- Offset in `BBB.DAT`: `0x16d8a08`
- Size to next section (`TALK`): `0x1e17` bytes (7,703 bytes)
- Header:
  - `uint32 count = 0x59` (**89 interactive hotspot records**)
  - `uint32 = 0x09` (9)
  - `uint32 = 0`
  - `uint32 = 0x00010000` (flags/version)
- Record stride: `0x3f` bytes (**63 bytes** per hotspot), confirmed by decompiled `hotspot.cpp` loader.
- Loader behavior:
  - Allocates `count * 0x3f` bytes for hotspot records.
  - Allocates `count * 4` bytes for auxiliary index/pointer table.
  - Reads 256 entries of 8 bytes into `this+0x1a0c`.
  - For records whose first byte is `0x04`, fixes an internal pointer at record offset `+7` by adding the allocated auxiliary buffer base.
  - For the 256-entry table, fixes entries whose second field is `> 0`.

## Interactive object records
- Total records: **89**
- Each record is 63 bytes and begins with a type/flag byte followed by packed 32-bit fields.
- Observed fields include:
  - type/flag byte (e.g. `0x00`, `0x04` in some records)
  - flags such as `0x00000800`
  - sequential object IDs starting around `0x14`
  - coordinate/rectangle values such as `0x05ec`, `0x05ed`, `0x0094`, `0x0025`, `0x00f6`, `0x0097`, `0x018a`, `0x00bc`
  - unused/unset slots represented by `0xffffffff`
- Names are not embedded in `HOTSPOT`; labels are resolved through `STRINGS`/`TYPES`, so this parse gives record geometry/IDs rather than human-readable names.

## Evidence
- Section offsets and sizes from `analysis/sec-hotspot.md`.
- Stride `0x3f` and fixup rules from `decomp/clean/clean-28.c` (`Hotspot_Load`).
- Raw header bytes: `59 00 00 00 09 00 00 00 00 00 00 00 00 00 01 00`.