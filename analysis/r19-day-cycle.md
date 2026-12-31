# BBB 2002 Reverse Engineering Report - rc0 r18

## Repository Status
- **Location**: `~/workspace/bbb-2002`
- **Version**: rc0 r18
- **Total Lines**: ~7,217 (src/*.c, src/*.h)

## Day Cycle System - Portuguese Phases

### Current Implementation
**File**: `src/game.h`, `src/game.c`

```c
typedef enum {
    DAY_PHASE_MORNING = 0,    // manhã
    DAY_PHASE_AFTERNOON,      // tarde
    DAY_PHASE_EVENING,
    DAY_PHASE_NIGHT,          // noite
    DAY_PHASE_ELIMINATION,
    DAY_PHASE_COUNT
} DayPhase;
```

### Phase Names (English Stub)
```c
static const char *phase_names[DAY_PHASE_COUNT] = {
    "Morning", "Afternoon", "Evening", "Night", "Elimination"
};
```

### Portuguese Localization Needed
| Phase | English | Portuguese |
|-------|---------|------------|
| 0 | Morning | manhã |
| 1 | Afternoon | tarde |
| 2 | Evening | entardecer |
| 3 | Night | noite |
| 4 | Elimination | eliminação |

## Clock System

### Implementation
```c
/* game.h */
int day_tick;         /* Time within current day */

/* Ticks per phase */
#define TICKS_PER_PHASE 10
```

### Clock Update Logic (game.c:89)
```c
void game_update(float dt) {
    g_game.day_tick++;
    if (g_game.day_tick >= TICKS_PER_PHASE) {
        game_advance_phase();
        g_game.day_tick = 0;
    }
}
```

## Needs Decay System

### Needs Structure (needs.h)
```c
typedef struct {
    float hunger;      /* 0-100, 0 = starving */
    float sleep;       /* 0-100, 0 = exhausted */
    float hygiene;     /* 0-100, 0 = filthy */
    float fun;         /* 0-100, 0 = bored */
} Needs;
```

### Decay Rates (needs.h)
```c
#define HUNGER_DECAY   0.5f   /* per tick */
#define SLEEP_DECAY    0.8f
#define HYGIENE_DECAY  0.3f
#define FUN_DECAY      0.6f
```

### Thresholds
```c
#define NEED_CRITICAL  20
#define NEED_LOW       40
#define NEED_DECENT    60
#define NEED_GOOD      80
```

### Decay Implementation (needs.c:23)
```c
void needs_update(Needs *n, float dt) {
    n->hunger -= HUNGER_DECAY * dt;
    n->sleep -= SLEEP_DECAY * dt;
    n->hygiene -= HYGIENE_DECAY * dt;
    n->fun -= FUN_DECAY * dt;
    /* Clamp to 0-100 */
}
```

## Phase-Decay Integration Status

| Aspect | Status | Notes |
|--------|--------|-------|
| Day phases | ✅ | manhã/tarde/noite present |
| Clock tick | ✅ | day_tick in GameState |
| Needs struct | ✅ | hunger/sleep/hygiene/fun |
| Decay rates | ✅ | Constants defined |
| Phase→decay link | ⚠️ | Not connected |

### Missing Integration
- No phase-specific decay modifiers (e.g., faster sleep decay at noite)
- No activity scheduling by phase
- Portuguese phase names not in code (English only)

## Verification

### Compile Test
```bash
gcc -DBBB_SDL_STUB -fsyntax-only -Wall -Wextra -std=c99 -Isrc src/*.c
```
**Result**: ✅ PASS

### Run Headless
```bash
./bbb2002
```
**Output**: 7-day season simulation with phase transitions

## Summary

- **Day cycle**: 5 phases with clock tick system
- **Portuguese names**: Needed for manhã/tarde/noite display
- **Needs decay**: 4 attributes with configurable rates
- **Integration**: Phase-aware decay modification pending

---

**Report Complete** - rc0 r18 reverse engineering status