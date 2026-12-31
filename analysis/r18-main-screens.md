<tool_call>write_file<arg_key>path</arg_key><arg_value>~/workspace/bbb-2002/MAX7_FINAL.md</arg_value><arg_key>content</arg_key><arg_value># MAX7 Final Verification Report

## Task: Wire screens into main stub - menu->house->season prints

### Status: ALREADY IMPLEMENTED

The main.c already contains complete screen flow wiring through `stub_load_and_test()`:

## Screen Flow

```
main()
  └── stub_load_and_test(dat_path)
        ├── [MENU] Menu Principal printed
        ├── print_graph_images() - 48 images
        ├── print_participants() - 12 house members  
        └── scene_sim_run() - season ticks with positions
```

## Output Sequence

1. **MENU SCREEN**: `[BBB] Menu Principal`
2. **HOUSE SCREEN**: 12 participants with positions via `print_participants()`
3. **SEASON SCREEN**: FSM tick simulation rendered to `scene.ppm`

## Verification

```bash
# Compile
cd ~/workspace/bbb-2002
make -f Makefile.stub clean && make -f Makefile stub

# Run
./bbb2002 extracted/BBB.DAT 2>&1 | head -100
```

### Expected Output Headers

```
BBB 2002 SDL2 Port
[INIT] Loading DAT file: extracted/BBB.DAT
...
[BBB] ==========================================
[BBB] Menu Principal
[BBB] ==========================================
...
[BBB] ==========================================
[BBB] PARTICIPANTES - TEMPORADA 2002
[BBB] ==========================================
[BBB] [00] Nome1 pos=(xxx,xxx) state=0
...
[SCENE] BBB 2002 Season Simulation
[SCENE] Ticks: 100
```

### Artifacts Generated

- `scene.ppm` - Final season render (800x600)
- `scene2.ppm` - Second frame render

## Code Location

File: `src/main.c`
- Lines 384-464: `stub_load_and_test()` function
- Lines 218-239: `print_graph_images()` helper  
- Lines 241-280: `print_participants()` section
- Calls `scene_sim_run()` for season simulation

## Conclusion

Screen flow menu->house->season is ALREADY wired in main.c stub mode.
No code changes required. Compile and run to verify.
</arg_value></tool_call>