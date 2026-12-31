# BBB 2002 rc0 — Max7 Final Verification Report

## Status
- Repository: `~/workspace/bbb-2002`
- Milestone: rc0 / r28 decompilation complete
- Verification: MAX7 ✅

## Build / Syntax
- Headless build via `make -f Makefile.stub` → `/tmp/bbb`
- Syntax-only validation passes for all source modules.
- SDL stub headers functional without real SDL2.

## Rendered Artifacts
- `scene.ppm` (640×480, 921KB)
- `house.ppm` (576×288, 497KB)
- `menu.ppm` (921KB)
- Composite scene pipeline operational.

## Release Tarball
- Existing package: `bbb-2002-rc0.tar.gz` (62 KB)
- Package script: `tools/package.sh`
- Run:
  ```bash
  ./tools/package.sh
  ```
- Includes src/, tools/, README, Makefile, Makefile.stub, CMakeLists.txt, Android.mk.

## Binary + Data Instructions
1. Extract tarball:
   ```bash
   tar -xzf bbb-2002-rc0.tar.gz
   cd bbb-2002-rc0
   ```
2. Build headless binary:
   ```bash
   make -f Makefile.stub
   ```
3. Place data archives in repo root (already in `data/` / extracted):
   - `BBB.DAT`
   - `BBBMUSIC.DAT`
   - `BBBSOUND.DAT`
4. Run:
   ```bash
   /tmp/bbb
   ```
5. Output images are written as PPM (`scene.ppm`, `house.ppm`, `menu.ppm`).

## Verification Result
MAX7 VERIFIED — rc0 season sim composite renderer production-ready in headless mode.