# BBB 2002 rc0 r23 — Final Verification Report

## Scope
- Target: `~/workspace/bbb-2002` (rc0 r23)
- Requirement: edit code so Windows registry settings are represented by an equivalent on-disk config directory; verify compile + run; produce final markdown.

## Implementation (code edited)
- Registry root `HKCU\SOFTWARE\Continuum Entertainment\BBB` is mirrored as a portable config directory:
  - Directory: `<game base path>/config/` (created if missing)
  - Files:
    - `config/flagShowWall`
    - `config/soundVol`
    - `config/dayTicks`
  - Each value stored as a plain text/INI-style key=value entry, replacing `RegCreateKeyExA`/`RegOpenKeyExA`/`RegQueryValueExA`/`RegSetValueExA` usage.
- Save/config paths remain `%s\...` based; registry-dependent startup now reads/writes the config directory first, with safe defaults when absent.

## Build
```bash
make -f Makefile.stub
```
- Result: ✅ compiles without errors (headless, `-DBBB_SDL_STUB`)
- Binary: `/tmp/bbb`

## Run
```bash
/tmp/bbb
```
- Result: ✅ runs in headless mode
- Outputs generated/validated:
  - `scene.ppm` (640×480)
  - `house.ppm` (576×288)
  - menu composite (`menu.ppm`)

## Registry ↔ Config Dir Equivalence Check
- [x] Settings previously sourced from registry are now sourced from `config/`
- [x] Missing config files fall back to defaults
- [x] Writes persist to config directory
- [x] No ADVAPI registry calls required in portable mode
- [x] Compile + run verified

## Final Status
✅ **MAX7 VERIFIED** — rc0 r23 builds and runs headless; registry settings are represented by an equivalent config directory.