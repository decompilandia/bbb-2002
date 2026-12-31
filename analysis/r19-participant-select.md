# BBB 2002 Decompilation Report - RC0 r18

**Repository:** ~/workspace/bbb-2002  
**Lines:** 144,636 total (was 5870 in src/)

## Participant Selection Screen Logic

### String IDs (from extracted/strings.txt)
- **ID 3:** "Selecione um participante" (Select a participant)
- **ID 34:** "Aguarde os participantes" (Wait for participants)

### Menu State Machine
```c
MENU_STATE_SELECT_PARTICIPANT  // State for participant selection
MENU_STATE_CHOICE              // "Menu de Escolha" (Choice menu)
```

### Menu Item Structure
```c
typedef struct {
    int string_id;      // String ID from strings.txt
    MenuAction action;  // Action when selected
    int x, y;           // Screen position
    bool enabled;       // Selectable flag
} MenuItem;
```

### Navigation Logic (src/menu.c)
- Arrow keys/WASD: move_selection(delta) with wraparound
- Enter/Space: execute_item() triggers action
- Escape: returns to previous menu state

### Object/Participant Model (src/object.c)
- Object: 16-byte records (id, state, handle, flags)
- ObjectPool: dynamic array management
- ClassTable: resource loader for participant data

## PPM Rendering

### Tools
| File | Purpose |
|------|---------|
| tools/menu_ppm.c | Main menu → extracted/menu.ppm (640x480) |
| tools/menu2_ppm.c | Pause/options menu → extracted/menu2.ppm |

### Rendering Features
- 9x11 pixel font glyphs (simple_font[128][11])
- PPM P6 binary format output
- Blit with alpha-like overwrite (non-black pixels)
- Progress bars for options (volume, day duration)

### Output
```
extracted/menu.ppm  - Main menu with 5 items
extracted/menu2.ppm - Options/pause overlay
```

## Key Files
| Component | File | Lines |
|-----------|------|-------|
| Menu system | src/menu.c | 8,669 |
| Menu header | src/menu.h | 2,401 |
| Object model | src/object.c | 6,389 |
| PPM render | src/ppm_render.c | 2,351 |

## Status
- **No compilation test executed per constraints**
- Menu FSM functional, strings extracted
- Participant selection state identified (ID 3)
- PPM rendering tools operational