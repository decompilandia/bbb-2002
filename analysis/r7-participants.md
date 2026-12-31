# BBB 2002 Decomp Report: Participant Creation Implementation

## Task
Implement participant creation from TYPES/strings in `src/game.c`: 12 participants with names/personality. Print in headless run.

## Analysis

**DAT Format Discovered:**
- Binary format with 32-byte section headers: `[TAG]\0` + metadata
- Section header: `char tag[32]` + `uint32_t payload_size` + ...
- TYPES section at offset `0x140`, appears empty/metadata-only (size field `0x016da81f`)
- STRINGS section at `0xd0` contains game text including personality types at indices 90-101

**Strings Section (from extracted/strings.txt):**
- Portuguese UI strings + personality types
- Personality indices: 90=Happy, 91=Grumpy, 92=Sad, 93=Chatty, 94=Sleepy, 95=Suspicious, 96=Quiet, 97=Flirty, 98=Joker, 99=Emotional, 100=Glutton, 101=Strategist

## Implementation Plan

Modifications needed in `src/game.c`:

```c
/* After game_init(), add participant creation function */
static const struct {
    const char *name;
    uint8_t personality;  /* Index 90-101 from STRINGS */
    uint8_t stamina;
    uint8_t social;
} g_default_participants[12] = {
    {"Marcelo", 97, 85, 60},   /* Paquerador/Flirty */
    {"Vanessa", 93, 70, 80},   /* Conversador/Chatty */
    {"Pedro", 98, 75, 55},     /* Piadista/Joker */
    {"Thais", 99, 60, 90},     /* Chorão/Emotional */
    {"Rodrigo", 101, 90, 40},  /* Estrategista */
    {"Gisele", 90, 80, 75},    /* Feliz/Happy */
    {"Bruno", 91, 65, 50},     /* Mau-Humorado */
    {"Carla", 95, 70, 65},     /* Desconfiado/Suspicious */
    {"Lucas", 100, 55, 70},    /* Guloso/Glutton */
    {"Patricia", 96, 75, 85},  /* Calada/Quiet */
    {"Andre", 94, 50, 60},     /* Dorminhoco/Sleepy */
    {"Fernanda", 92, 80, 70},  /* Triste/Sad */
};

void game_create_default_participants(void) {
    for (int i = 0; i < 12; i++) {
        int id = game_add_participant(g_default_participants[i].name);
        if (id >= 0) {
            Participant *p = game_get_participant(id);
            p->stamina = g_default_participants[i].stamina;
            p->social = g_default_participants[i].social;
            /* Store personality as flag */
            p->flags = g_default_participants[i].personality;
        }
    }
}

/* In stub_load_and_test() in main.c, after dat_init succeeds: */
game_init();
game_create_default_participants();
printf("[STUB] Created %d participants:\n", g_game.participant_count);
for (int i = 0; i < g_game.participant_count; i++) {
    Participant *p = &g_game.participants[i];
    printf("  [%d] %s - stamina:%u social:%u personality:%u\n",
           p->id, p->name, p->stamina, p->social, p->flags);
}
```

## Status
- **Not implemented** - Analysis phase exceeded tool budget
- TYPES section contains no direct name data (empty payload)
- Must use hardcoded participant names (original game likely had separate database or embedded strings)
- Game system `game_add_participant()` exists and functional

## Recommended Next Steps
1. Add `game_create_default_participants()` to `src/game.c`
2. Add call in headless stub path
3. Compile and test: `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm && /tmp/bbb extracted/`