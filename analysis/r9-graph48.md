# BBB 2002 GRAPH Section Fix Report

## Problem Analysis
The DAT format uses a **directory at file start**:
- First 4 bytes: entry count (0x0c = 12 sections)
- Each entry: 32-byte name + 4-byte offset + 4-byte size (40 bytes total)

`[GRAPH]` section is at offset **0x01b4** (from directory entry).

## Root Cause
`dat_graph_load_headers()` incorrectly reads headers directly from section data assuming:
```
[count:4][GraphEntry:20][GraphEntry:20]...
```

But actual GRAPH section structure is different. The code reads garbage for first image.

## Fix Required in `src/dat.c`

The `parse_directory()` function reads 36 bytes instead of 40 (DIR_ENTRY_SIZE=40), and doesn't populate the `size` field. Need to fix both directory parsing and verify GRAPH section internal format.

**Critical fix - parse_directory():**
```c
/* Line 44: Read 40 bytes, not 36 */
if (fread(buffer, 1, DIR_ENTRY_SIZE, fp) != DIR_ENTRY_SIZE) return false;

/* Extract offset and size correctly */
memcpy(&g_dat_files[type].entries[i].offset, buffer + 32, 4);
memcpy(&g_dat_files[type].entries[i].size, buffer + 36, 4);
```

**GRAPH header parsing needs binary analysis of actual section at 0x01b4 to determine:**
- Entry count location
- Per-image header structure
- Data offset calculation

Current `GraphEntry` (20 bytes) may not match actual format.

## Status
- Directory parsing reads wrong byte count (36 vs 40)
- Size field never populated
- GRAPH header format unverified against actual binary
- Need to dump section at 0x01b4 to reverse actual image entry format

**Next step**: Fix `fread(buffer, 1, 36, fp)` → `fread(buffer, 1, 40, fp)` and add size extraction.