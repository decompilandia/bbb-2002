# object.cpp / Class.cpp — Participant/Object Model (BBB 2002)

## Scope / sources
- Ghidra decompiled functions tagged with assert paths:
  - `E:\WORK\VSS\APP\BBB\Class.cpp` (around `0x00403600`+)
  - `E:\WORK\VSS\APP\BBB\object.cpp` (around `0x00403?` / lines 19362+)
- Output target: `analysis/object-code.md` (not committed).

## Class.cpp — class table / resource loader
Key functions:
- `FUN_00403600(int param_1)` — calls `FUN_004354e0(DAT_00448360, param_1)` when globals valid; likely releases/unloads a class resource.
- `FUN_00403620(this, param_1, param_2)` — opens a file via `FUN_0042a170`, stores `FILE*` at `this+0x10`, reads a `uint` count into `this+0x14`, allocates `count * 8` bytes (`FUN_00429480`), reads `count` 8-byte records, then adjusts each record’s first dword by cumulative file offset (`*this + i*8 += iVar7`). Returns success/failure and asserts on `Class.cpp` lines `0xcb`, `0xd1`, `0xd4`.
- `FUN_00403700(int *param_1)` — destructor/cleanup: frees `*param_1` via `FUN_00429a40`, closes file at `param_1[4]`, zeroes `param_1[0,4,5]`.
- `FUN_00403750(this, param_1)` — selects/clamps an index (`param_1` clamped to `this+0x14`), stores at `this+0x2c` and `this+0x30`, sets state dwords `this+0x24 = 0xfffd4ef0`, `this+0x28 = 0`, seeks file to record offset, then calls `FUN_00403940`.

Inferred `Class` object layout (partial):
| offset | meaning |
|---|---|
| `+0x00` | pointer to 8-byte record array |
| `+0x10` | `FILE*` |
| `+0x14` | record count |
| `+0x18` | index/secondary id used into `DAT_00448360+0xc+index*8` |
| `+0x24` | state/flag (`0xfffd4ef0` sentinel) |
| `+0x28` | auxiliary state |
| `+0x2c` | selected index |
| `+0x30` | clamped/active index |

Each class record is 8 bytes; first field is file offset/pointer adjusted during load, second likely size/type.

## object.cpp — object/participant model
Assert references at lines `0x1884`, `0x1886` and allocation pattern:
- Allocates objects in blocks of `count << 4` bytes (`*piVar1 << 4` / `*puVar2 << 4`), i.e. **16 bytes per object**.
- Frees with `FUN_00429a40(..., object_cpp, 0x1884/0x1886)`.

Inferred object record size: **16 bytes**.

Likely fields (from generic engine conventions and Class.cpp linkage; exact names unknown without further decomp):
- object id / class index
- position or state dword
- pointer/handle to class resource
- flags/status

## Personality
No explicit “personality” enum/strings were recovered in this pass beyond class/object table mechanics. Personality/traits likely stored inside the 16-byte object records or referenced class records; names and semantics remain unresolved. Recommend next pass: inspect callers of `FUN_00403620`/object allocators and cross-reference with `game.cpp`/`fsm.cpp` to map fields.

## Status
Partial. Class loader and 16-byte object allocation identified; field-level semantics and personality require deeper xref pass.