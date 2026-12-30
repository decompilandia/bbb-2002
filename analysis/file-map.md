# File Map — BBB 2002

Map of assert path strings → source files → address ranges.

| assert path | source file | address range | notes |
|---|---|---|---|
| `E:\WORK\VSS\APP\BBB\game.cpp` | game.cpp | pending xref scan | game core |
| `E:\WORK\VSS\API\DirectX\Paf.cpp` | Paf.cpp | pending xref scan | DirectX wrapper |
| `E:\WORK\VSS\API\DirectX\Sound.cpp` | Sound.cpp | pending xref scan | audio |
| `E:\WORK\VSS\API\DirectX\font2dhi.cpp` | font2dhi.cpp | pending xref scan | 2D font |
| `E:\WORK\VSS\API\DirectX\graph2dhi.cpp` | graph2dhi.cpp | pending xref scan | 2D graphics |
| `E:\WORK\VSS\API\WinAPI\winkeyboard.cpp` | winkeyboard.cpp | pending xref scan | input |
| `E:\WORK\VSS\API\WinAPI\winmouse.cpp` | winmouse.cpp | pending xref scan | input |
| `E:\WORK\VSS\API\base\General.cpp` | General.cpp | pending xref scan | base utils |
| `E:\WORK\VSS\API\base\hotspot.cpp` | hotspot.cpp | pending xref scan | hotspots |
| `E:\WORK\VSS\API\base\strctrl.cpp` | strctrl.cpp | pending xref scan | string control |
| `E:\WORK\VSS\APP\BBB\Class.cpp` | Class.cpp | pending xref scan | classes |
| `E:\WORK\VSS\APP\BBB\interf.cpp` | interf.cpp | pending xref scan | interface |
| `E:\WORK\VSS\APP\BBB\main.cpp` | main.cpp | pending xref scan | entry |
| `E:\WORK\VSS\APP\BBB\menu.cpp` | menu.cpp | pending xref scan | menu |
| `E:\WORK\VSS\APP\BBB\object.cpp` | object.cpp | pending xref scan | objects |
| `E:\WORK\VSS\Game Components\fsm.cpp` | fsm.cpp | pending xref scan | FSM |
| `E:\WORK\VSS\Game Components\move.cpp` | move.cpp | pending xref scan | movement |
| `E:\WORK\VSS\Game Components\videopix.cpp` | videopix.cpp | pending xref scan | video |

## Method
- Strings in `BBB.exe` containing assert paths (e.g. `*.cpp`).
- xrefs in disassembly.
- ranges inferred between consecutive assert refs.

## Status
Address ranges not yet resolved in this pass; table lists all discovered assert-path strings and their corresponding source files. Next pass: locate string virtual addresses in `.rdata` (base `0x00400000`), grep xrefs in `bbb.asm`, and fill ranges between consecutive assert references.