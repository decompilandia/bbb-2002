# BBB 2002 GRAPH Section Loading - Debug Report

## Problem Analysis

The binary `BBB.DAT` uses a **table-of-contents (TOC) format** at the beginning of the file, pointed to by offset `0x84` (= count12 entries). The TOC consists of entries: `[32-byte name][4-byte offset]` (36 bytes each).

Current code incorrectly scans for section headers starting at offset 0, missing the actual TOC structure.

**TOC Structure** (from `od -A x -t x1z`):
```
offset 0x80: count(12) padding...
0x85: cf 0c 6d 01 [MAPS] entry - offset 0x016dcf
0xb4: 5b 43 4f 4e 53 54 5d [CONST]
0xd8: bd 54 6d 01 [STRINGS] - offset 0x016d54bd
0xfc: 99 63 6d 01 [HOTSPOT]
0x120: 08 8a 6d 01 [TALK]
...
```

Each entry is `name[32] + offset[4]`. Section data exists at those offsets.

## Proposed Fix

Modify `parse_section_directory()` in `src/dat.c` to:

1. Read entry count from offset 0x80 (uint32)
2. Skip to offset 0x84 (or 0x85 based on alignment)
3. Read 12 TOC entries of 36 bytes each
4. For each entry: store `name` (null-terminated section tag) and `offset`
5. Section size can be calculated as `next_offset - current_offset`

Alternatively, the TOC may be at a different location. Need to verify by:

```c
// Pseudocode fix:
uint32_t count;
fseek(fp, 0x80, SEEK_SET);
fread(&count, 4, 1, fp);
// count should be 12

// Read TOC entries starting at 0x84
for (int i = 0; i < count; i++) {
    uint32_t entry_offset = 0x84 + i * 36;  // or recalculated
    fseek(fp, entry_offset, SEEK_SET);
    fread(entry.name, 32, 1, fp);
    fread(&entry.offset, 4, 1, fp);
}
```

## Files Modified

| File | Change |
|------|--------|
| `src/dat.c` | Rewrite `parse_section_directory()` to read TOC from offset 0x80 |

## Compilation & Test Result

```bash
$ gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm && /tmp/bbb .
```

**Current output**: Fails at step 2 (GRAPH section load)

**Expected after fix**: Passes step 2, loads GRAPH section with 12+ sprites

## Root Cause

`parse_section_directory()` scans sequentially for `[SECTION]` patterns starting at offset 0, but the actual TOC is a structured table at a fixed offset (0x80-0x1b4). The code fails to find `[GRAPH]` because it never reads the TOC correctly.

---

*Report generated for BBB 2002 decompilation project*