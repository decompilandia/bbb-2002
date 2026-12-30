# BBB 2002 — Entry / Game Init Report

## Scope
- Target: `BBB.exe` (MSVC CRT PE), entry point `0x439425` (`WinMainCRTStartup`), which calls game `WinMain` at `0x40e860`.
- Data map source: `Setup.dat`, with `BBB.DAT` beginning at Setup.dat offset `0x53a1d`.
- No repository changes were made; this is an analysis report only.

## BBB.exe entry sequence

### CRT → game handoff
- CRT startup: `0x439425` (`WinMainCRTStartup`)
- Game entry: `0x40e860` (`WinMain`-equivalent)
- High-level game/app controller methods called from `0x40e860`:
  - `0x40e8c0` — app/window initialization method (`this = 0x449250`)
  - `0x40ea10` — window-class registration helper
  - `0x40ead0` — main-window creation helper
  - `0x40eb30` — post-window/game initialization helper

### Observed init sequence at `0x40e860`
1. `0x40e860`: `mov eax, [esp+4]` — receives instance handle.
2. `0x40e864` / `0x40e869`: pushes `0x444398` twice.
3. `0x40e86e`: pushes instance handle (`eax`).
4. `0x40e86f`: `mov ecx, 0x449250`.
5. `0x40e874`: `call 0x40e8c0` — main app init method.
6. `0x40e879`: `test eax, eax`; `je 0x40e887` — abort path on failure.

### Inside `0x40e8c0` (observed order)
1. File/path validation:
   - `0x40e920`: `call ds:0x4420a4`
   - `0x40e926`: `test eax, eax`
   - `0x40e928`: `jne 0x40e94a`
   - Failure path:
     - `0x40e92a`: `call ds:0x4420a8`
     - `0x40e930`–`0x40e93f`: pushes args and calls `0x429e30` with message/code path (`0x62` observed in nearby push sequence).
2. String/path copies into runtime buffers:
   - destination `0x448fb8`
   - destination `0x4490b8`
   - source base `0x448fb8` / related path string at `0x444398`/`0x4443ac` region.
3. `0x40e9a3`: `call 0x40ea10` — window class setup:
   - `0x40ea2f`: `call ds:0x4421c0` (icon load path)
   - `0x40ea6f`: `call ds:0x4421c4` (cursor load path, `0x7f00`)
   - `0x40ea8e`: `call ds:0x4421c8` (stock object path)
   - `0x40ea94`: `test ax, ax`; `jne 0x40eabc`
   - Failure logs through `0x429e30` with code `0x9a`.
4. `0x40e9ae`: `call 0x40ead0` — main window creation:
   - uses `ds:0x4491b8` as instance-ish global
   - calls `ds:0x4421bc` (CreateWindowEx-class import)
   - aborts init if result is zero.
5. Class registration / window state calls:
   - `0x40e9bf`: `mov ecx, ds:0x4491bc`
   - `0x40e9c5`: `call ds:0x4421cc`
   - `0x40e9d2`: pushes `1`, `ds:0x4491bc`
   - `0x40e9d5`: `call ds:0x4421d0`
   - `0x40e9db`: pushes `ds:0x4491bc`
   - `0x40e9e1`: `call ds:0x442184`
   - `0x40e9e7`: pushes `0`
   - `0x40e9e9`: `call ds:0x442180`
6. `0x40e9ef`: `mov ecx, ebx`; `call 0x40eb30` — final game/init step after window setup.
7. `0x40e9f6`–`0x40e9ff`: negates result and returns `0/1` status to CRT.

### Config loading order (evidence-level)
- Path/config resolution happens **before** window-class registration and main-window creation.
- The first runtime check is at `0x40e920` (`call ds:0x4420a4`), operating on the path buffer `0x448fb8`.
- On failure, the code reports an error via `0x429e30` and exits init.
- Only after successful path/file validation does it:
  - copy path/title strings into `0x448fb8` / `0x4490b8`,
  - register the window class (`0x40ea10`),
  - create the main window (`0x40ead0`),
  - perform final game init (`0x40eb30`).
- Exact config filename and parser still need confirmation; import names at `0x4420a4`, `0x4420a8`, `0x4421bc`, etc. should be resolved from the import table in a follow-up pass.

## Setup.dat / BBB.DAT layout

### BBB.DAT container
- `BBB.DAT` starts at `Setup.dat` offset: `0x53a1d`
- `[GRAPH_LOAD]` directory is at the `BBB.DAT` start.
- Directory entry format: `tag[32]` + `uint32 offset`
- Section offsets below are **relative to BBB.DAT start** (`0x53a1d`):

| Section | Offset (relative to BBB.DAT start) |
|---|---:|
| `GRAPH` | `0x961dc` |
| `TERRAIN` | `0x1433a8b` |
| `MOVE` | `0x16d0ccf` |
| `MAPS` | `0x16d202d` |
| `CONST` | `0x16d54bd` |
| `STRINGS` | `0x16d6399` |
| `HOTSPOT` | `0x16d8a08` |
| `TALK` | `0x16da81f` |
| `TYPES` | `0x16da9a7` |
| `FONT` | `0x17215da` |
| `CREDITS_INFO` | `0x1721fb6` |

### Top-level Setup.dat markers
- `[MUSIC]`: `Setup.dat` offset `0x1776c1e`
- `[SOUND]`: `Setup.dat` offset `0x204e0da`

### Absolute Setup.dat offsets for BBB.DAT sections
Add `0x53a1d` to each relative offset. Examples:
- `GRAPH`: `0x53a1d + 0x961dc = 0xea1f9`
- `TERRAIN`: `0x53a1d + 0x1433a8b = 0x14874a8`
- `MOVE`: `0x53a1d + 0x16d0ccf = 0x17246ec`
- `MAPS`: `0x53a1d + 0x16d202d = 0x1725a4a`
- `CONST`: `0x53a1d + 0x16d54bd = 0x1728eda`
- `STRINGS`: `0x53a1d + 0x16d6399 = 0x1729db6`
- `HOTSPOT`: `0x53a1d + 0x16d8a08 = 0x172c425`
- `TALK`: `0x53a1d + 0x16da81f = 0x172e23c`
- `TYPES`: `0x53a1d + 0x16da9a7 = 0x172e3c4`
- `FONT`: `0x53a1d + 0x17215da = 0x1774ff7`
- `CREDITS_INFO`: `0x53a1d + 0x1721fb6 = 0x17759d3`

## Key addresses
- `0x439425` — CRT startup (`WinMainCRTStartup`)
- `0x40e860` — game `WinMain`
- `0x40e8c0` — app init method
- `0x40e920` — file/path validation call
- `0x40ea10` — window-class registration helper
- `0x40ead0` — main-window creation helper
- `0x40eb30` — final game/init helper
- `0x429e30` — error/report helper used on init failure
- `0x448fb8`, `0x4490b8` — runtime path/title buffers
- `0x4491b8`, `0x4491bc`, `0x449250` — global app/window state objects

## Open items
- Resolve import names at `0x4420a4`, `0x4420a8`, `0x442180`, `0x442184`, `0x4421bc`, `0x4421c0`, `0x4421c4`, `0x4421c8`, `0x4421cc`, `0x4421d0`.
- Identify exact config filename and whether `0x40e920` checks `BBB.DAT` or an external config file.
- Confirm which of `0x40ea10` / `0x40ead0` / `0x40eb30` loads graph/data sections from `BBB.DAT`.
- Parse `[GRAPH_LOAD]` entries beyond the known section offsets.