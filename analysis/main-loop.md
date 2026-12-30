# Main Loop Trace (BBB.exe)

## Entry and bootstrap

| Step | Address | Role |
|---|---:|---|
| 1 | `0x439425` | CRT startup (`WinMainCRTStartup`) |
| 2 | `0x40e860` | Game `WinMain` (`FUN_0040e860`) |

`WinMain` call order:

```text
0x40e860 FUN_0040e860(param_1)
  -> 0x40e8c0 FUN_0040e8c0(&DAT_00449250, param_1, "Big Brother Brasil", "Big Brother Brasil")
     [app/window/data initialization]
  if init succeeds:
     -> 0x40f270 FUN_0040f270()      // likely frame loop / message pump
  -> 0x40fa10 FUN_0040fa10()         // cleanup / finalization
  return 0
```

## Game initialization (`0x40e8c0`)

Observed initialization order inside `FUN_0040e8c0`:

```text
0x40e8c0
  DAT_004491b8 = HINSTANCE (param_1)
  copy title string into DAT_00449250
  copy title string into DAT_00449250 + 0x80
  GetModuleFileNameA -> DAT_00448fb8
  strip executable name -> base directory in DAT_00448fb8
  FUN_004381e5(&DAT_004490b8, ...)   // builds BBB.DAT path
  -> 0x423fe0 FUN_00423fe0()         // path/file validation; 0 = fail
  -> 0x40ea10 FUN_0040ea10()         // register window class
       WNDPROC = 0x40fe50
  -> 0x40ead0 FUN_0040ead0(this)     // CreateWindowExA -> DAT_004491bc
  SetFocus(DAT_004491bc)
  ShowWindow(DAT_004491bc, SW_SHOWNORMAL)
  UpdateWindow(DAT_004491bc)
  ShowCursor(FALSE)
  -> 0x40eb30 FUN_0040eb30()         // final game/init helper
  return (result != 0)
```

Failure reporting uses `0x429e30` (error helper) during init.

## Window / message dispatch

| Symbol | Address | Role |
|---|---:|---|
| Registered WNDPROC | `0x40fe50` | Window message handler installed by `0x40ea10` |
| Main window handle | `DAT_004491bc` | Created by `0x40ead0` |
| App instance | `DAT_004491b8` | Set during `0x40e8c0` |

Main window messages are dispatched through `WNDPROC 0x40fe50`. FSM dispatch is therefore expected to be reachable either from that window procedure or from the frame-loop routine `0x40f270`; the exact FSM entry/dispatch symbol was not resolved in the sampled decompilation.

## Frame loop and FSM dispatch status

```text
0x40e860
  -> 0x40e8c0   // game init
  -> 0x40f270   // frame loop / message pump candidate
  -> 0x40fa10   // cleanup
```

FSM dispatch candidate entry points:

- `0x40fe50` — registered WNDPROC, primary message-dispatch surface
- `0x40f270` — post-init routine likely containing the frame loop
- `0x40eb30` — final init helper, may initialize FSM/game state before loop

## Key global state

| Address | Role |
|---|---|
| `0x448fb8` | Path buffer / module directory |
| `0x4490b8` | Derived data path buffer (BBB.DAT path) |
| `0x4491b8` | HINSTANCE |
| `0x4491bc` | Main HWND |
| `0x449250` | App/window title state object |

## Open items

- Resolve whether `0x40f270` is the actual frame loop or a one-time post-init routine.
- Identify FSM dispatch table/function inside `0x40fe50`, `0x40f270`, or `0x40eb30`.
- Confirm exact validation target of `0x423fe0` (`BBB.DAT` vs external config).
- Resolve import names at `0x4420a4`, `0x4420a8`, `0x4421bc`, etc. for file/path operations.