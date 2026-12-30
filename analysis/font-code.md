# font2dhi.cpp — Font Loading / Rendering / Glyph Format (BBB 2002)

Source-tagged in `ghidra-out/decompiled.c` via `s_E__WORK_VSS_API_DirectX_font2dhi_00444e34`; functions live around `0x0042b700–0x0042b8c0+`.

## Object layout
- Font object base zeroed: `0x4010` dwords then `0x6008` dwords.
- `this+0x28064` (`param_1[0xa018]`): `uint glyphCount` (number of glyph records).
- `this+0x28060` (`param_1[0xa019]`? actually `*(char**)(this+0x28060)`): pointer to glyph table (`count * 0x118` bytes).

## Loading — `FUN_0042b730(this, fileHandle, path)`
1. Reset object (`FUN_0042b870`).
2. Open file via `FUN_0042a170`; on failure logged at font2dhi.cpp:43 (45000).
3. Read 4 bytes → `glyphCount` at `this+0x28064`.
4. Allocate `glyphCount * 0x118` bytes (logged line 49 on OOM).
5. Read `glyphCount` records of `0x118` bytes each.
6. For each record, set `record[0x114]` (int) from a color/palette table:
   `DAT_0044b9fc + 0x1480c + (DAT_0044b9fc+0x15c50)*0x144 + 4 + record[0]*0x14`
   (record dword 0 is an index into that table).
7. Initialize 16 sub-buffers/pages: `FUN_0042b8c0(this, page=0..15, 0xff, 0xff, 0xff, 0,0,0)`.

## Glyph record format
- Stride `0x118` (280) bytes per glyph.
- `record+0x00`: `uint` color-table index (used above).
- `record+0x114`: `int` resolved color entry (written at load).
- Remaining fields (metrics/UV/advance) not fully decoded from this slice; likely width/height/texture coords within the 0x118 block. Need cross-ref `Font_DrawText`/`Font_RenderGlyphRun` (batch-14: `0x0042bad0`, `0x0042bb30`, `0x0042ca40`).

## Rendering helpers
- `FUN_0042b8c0`: builds bit-packed texture coordinates for a glyph page:
  `uVar5 = (((color & 8)>>? )...)` — packs `param_2` (color hi), `param_3`, `param_4`, `param_5`, `param_6`, `param_7` into UV words; called 16 times at load (one per page), then per-glyph at draw time.
- `FUN_0042b870`: destructor/reset, frees glyph table via `FUN_00429a40` (line 73).

## Status
- Font file format partially recovered: header = count (u32), then `count` × 280-byte glyph records.
- Full per-glyph field map (advance, bitmap size, UV) requires inspecting `Font_DrawText` (`0x0042bb30`) and `Font_RenderGlyphRun` (`0x0042ca40`) in `decomp/batches/batch-14.c` / `decomp/clean/clean-30.c`. Recommend next pass there.