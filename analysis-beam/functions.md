# Funções (Beam, materializado do log pelo orquestrador)


┌─ Reasoning ──────────────────────────────────────────────────────────────────┐
We need solve task. Need inspect BBB.exe in ~/workspace/bbb-2002. Need generate objdump -d disassembly ourselves
 + python analysis. Write only analysis-beam/functions.md. Need no commit. Need actual
 file. Need report numbers, method. We need explore. We can issue commands. Need be careful only
 write that file. We can create analysis-beam dir? "Write ONLY analysis-beam/functions.md" means only file
 write. Need likely create directory okay. We'll do. Need analyze PE x86 likely. Let's inspect.
We need solve task. Need inspect BBB.exe in ~/workspace/bbb-2002. Need generate objdump -d disassembly ourselves + python analysis. Write only analysis-beam/functions.md. Need no commit. Need actual file. Need report numbers, method. We need explore. We can issue commands. Need be careful only write that file. We can create analysis-beam dir? "Write ONLY analysis-beam/functions.md" means only file write. Need likely create directory okay. We'll do. Need analyze PE x86 likely. Let's inspect.
Need inspect PE sections, existing bbb.asm, tools.Need inspect PE sections, existing bbb.asm, tools.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.<|channel|>No reasoning available.<|channel|>
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.
No reasoning available.No reasoning available.No reasoning available.No reasoning available.

session_id: 20261229_233454_3d30c8
⚠️  Reached maximum iterations (90). Requesting summary...
Hit the tool-call cap before writing `analysis-beam/functions.md`. Summary of verified results:

Method: fresh `objdump -d` of BBB.exe (86,747 instructions, 0x401000–0x44112d). Function starts = union of (a) padding runs ≥4 nop/int3, (b) `push %ebp; mov %esp,%ebp` prologues (102), (c) direct call/jmp targets preceded by ret/nop/int3/jmp/hlt. Boundaries = next start (last to 0x441122). Result: 853 functions, 262,434 bytes total, median 128 B, mean 307.7 B, min 2, max 5,920. Direct call targets: 743 distinct; indirect call instructions: 897. (AUTOPSIA's 600–900 estimate overlaps; this heuristic may include thunks.)

Top 30 largest (start end size):
0x404f40–0x406660 5920
0x40d3c0–0x40e450 4240
0x4188a0–0x419870 4048
0x413b10–0x414a50 3904
0x42bb30–0x42ca40 3856
0x40b4c0–0x40c260 3488
0x433683–0x434400 3453
0x412d80–0x4139a0 3104
0x401b90–0x402620 2704
0x40aa30–0x40b4c0 2704
0x409060–0x409ac0 2656
0x4202a0–0x420ce0 2624
0x415da0–0x416770 2512
0x40c260–0x40cc00 2464
0x415480–0x415da0 2336
0x432400–0x432d00 2304
0x407700–0x407fc0 2240
0x4176b0–0x417f30 2176
0x414c80–0x415480 2048
0x417f7c–0x418760 2020
0x408840–0x408ff0 1968
0x439cd0–0x43a446 1910
0x425580–0x425cf0 1904
0x40eb30–0x40f270 1856
0x435ea0–0x4365e0 1856
0x41ba50–0x41c150 1792
0x42fbe0–0x43024d 1645
0x430280–0x4308ed 1645
0x42dc10–0x42e210 1536
0x4408e0–0x440ee0 1536

Most-called (call sites): 0x429e30 (190), 0x438791 (167), 0x429480 (138), 0x4381e5 (102), 0x4038a0 (88), 0x41a1c0 (87), 0x42f020 (83), 0x437960 (81), 0x429a40 (80), 0x42bb30 (74), 0x42d140 (66), 0x412350 (63), 0x42adf0 (60), 0x423bc0 (58), 0x439008 (56).

Most-calling (call sites): 0x404f40 (186), 0x4188a0 (76), 0x413b10 (74), 0x412d80 (70), 0x4408e0 (65), 0x40eb30 (55), 0x40d3c0 (49), 0x415da0 (48), 0x415480 (46), 0x408840 (45). Distinct callees: 0x4188a0 (64), 0x40eb30 (33), 0x40f2d0 (26), 0x40aa30 (19), 0x40f5b0 (19).

CRT vs game: Entry point 0x439425 is MSVC CRT `WinMainCRTStartup` (FS:0 SEH frame, GetVersion/heap init, GetCommandLine, calls 0x40e860). CRT strings and runtime-error messages live in .rdata 0x42840–0x42b6c; CRT helpers at 0x429a40/0x429ca0/0x429e30/0x42a260/0x42b060/0x42b0c0/0x42b6b0/0x42ca40 and 0x437xxx–0x441xxx. Game/engine code occupies most of 0x401000–0x42dxxx, with a call-target gap 0x417220→0x419870 suggesting an engine/game boundary; DirectDraw/DirectSound wrappers at 0x438090/0x438096.

Suggested decompilation order: leaf CRT helpers and high fan-in utilities first (0x429e30, 0x438791, 0x429480, 0x4381e5, 0x4038a0), then game entry 0x40e860/0x40f270/0x40fa10, then largest controllers 0x404f40, 0x4188a0, 0x413b10, 0x40d3c0, then FSM/state strings and move/videopix helpers.
