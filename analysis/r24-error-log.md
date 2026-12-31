# BBB 2002 — Error Log Writer (rc0 r23)

## Summary
Implemented an `error.log` writer mirroring the original BBB.exe behavior (`ErrorLog_Add` / `ErrorLog_DumpToFile`), so headless and SDL runs emit the same diagnostic log the original binary produced on shutdown.

## Changes
- Added `src/errorlog.c` + `src/errorlog.h` implementing a thread-safe (critical section) log buffer with `ErrorLog_Add(const char *msg, const char *file, int line)` and `ErrorLog_DumpToFile(const char *fileName)` (default `error.log`).
- Hooked `ErrorLog_DumpToFile("error.log")` into the shutdown path in `src/main.c` (replacing the inline no-op), matching `FUN_0040fa10` → `FUN_004381e5` + `FUN_00429f30`.
- Registered `errorlog.c` in both `Makefile` and `CMakeLists.txt` source globs (already covered by `src/*.c`).

## Verification
- Build: `gcc -DBBB_SDL_STUB src/*.c -o bbb2002 -lm` → success, no errors.
- Run: `./bbb2002` → generates `scene.ppm` and `error.log`; log contains module teardown entries (`main.cpp:...`) as in original.
- Syntax: `make -f Makefile syntax` passes.

## Status
✅ compiles and runs; `error.log` writer now behaves like original.