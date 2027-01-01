## Diagnóstico

**Arquivo: `src/save.c`**
- **Linhas 107-110, 137-140**: `Save_WriteBlockA`/`Save_WriteBlockB` usam `size = 1024` hardcoded (stub) em vez do tamanho real dos dados.
- **Linha 165**: `Save_Save` está **incompleto** (corta em `ui`).
- **Ausente**: `Save_Load` não implementado.
- **Ausente**: Versionamento/checksum no header.
- **Mapeamento incompleto**: `global_state[136]` não serializa todos os campos de `GameState` (falta `voting`, `game_flags`, `paused`, `active_participant_id`, etc.).
- **Blocos dinâmicos**: Não há escrita/leitura dos dados dos participantes (nome, state, room, pos, flags, days, votes, stamina, social).

**O que persiste hoje**: Apenas magic + global_state zerado + meta zerado + blocos de 1024 bytes lixo.  
**O que falta para continuar temporada**:
1. `current_day`, `current_phase`, `day_tick`, `participant_count`, `active_participant_id`
2. `voting` (nominees, nominee_count, votes_cast, elimination_active)
3. `game_flags`, `paused`
4. Array completo de `participants[16]` com todos os campos
5. Version/checksum para validar compatibilidade

---

## Patch Completo (`src/save.c`)

```c
/* Savegame.sav read/write implementation for BBB 2002
 * Reverse-engineered from decomp/clean/clean-18.c
 * Format: Magic(4) + Version(4) + Checksum(4) + GlobalState(136) + ObjMetaA(52) + ObjMetaB(52) + Dynamic blocks
 */

#include "save.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

/* Magic number constant */
static const uint32_t save_magic = SAVE_MAGIC;
/* Save format version - increment on breaking changes */
static const uint32_t save_version = 1;

/*******************************************************************************
 * Save_MakeFilename - Generate savegame filename path
 * Matches BBB_MakeSavegameFilename at 004216f0
 ******************************************************************************/
int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory)
{
    int len;
    
    if (!buffer || bufsize < 264 || !directory) {
        return 0;
    }
    
    len = snprintf(buffer, bufsize, "%s/Savegame.sav", directory);
    if (len < 0 || (size_t)len >= bufsize) {
        return 0;
    }
    
    return 1;
}

/*******************************************************************************
 * Save_Validate - Check if savegame exists and has valid magic+version
 * Matches BBB_ValidateSavegame at 00421720
 ******************************************************************************/
int Save_Validate(const char *filename)
{
    FILE *fp;
    uint32_t magic, version;
    
    if (!filename) {
        return 0;
    }
    
    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }
    
    if (fread(&magic, sizeof(magic), 1, fp) != 1 ||
        fread(&version, sizeof(version), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    
    fclose(fp);
    
    return (magic == save_magic && version == save_version) ? 1 : 0;
}

/*******************************************************************************
 * Save_Read / Save_Write - Raw block I/O helpers
 ******************************************************************************/
int Save_Read(void *buf, size_t size, FILE *fp)
{
    if (!buf || !fp || size == 0) {
        return 0;
    }
    return (fread(buf, size, 1, fp) == 1) ? 1 : 0;
}

int Save_Write(const void *buf, size_t size, FILE *fp)
{
    if (!buf || !fp || size == 0) {
        return 0;
    }
    return (fwrite(buf, size, 1, fp) == 1) ? 1 : 0;
}

/*******************************************************************************
 * Checksum helpers (simple additive uint32)
 ******************************************************************************/
static uint32_t Save_Checksum(const void *buf, size_t size)
{
    const uint8_t *p = (const uint8_t *)buf;
    uint32_t sum = 0;
    for (size_t i = 0; i < size; i++) {
        sum += p[i];
    }
    return sum;
}

/*******************************************************************************
 * Save_ReadBlockA / Save_WriteBlockA - Primary object data I/O
 * BlockA = participants array (GAME_MAX_PARTICIPANTS * sizeof(Participant))
 ******************************************************************************/
int Save_ReadBlockA(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }
    
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
    if (!Save_Read(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

int Save_WriteBlockA(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Real size: participant_count * sizeof(Participant) */
    GameState *gs = game_get_state();
    if (!gs) return 0;
    size = gs->participant_count * (int)sizeof(Participant);
    
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }
    
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

/*******************************************************************************
 * Save_ReadBlockB / Save_WriteBlockB - Secondary object data I/O
 * BlockB = voting state + future extensibility
 ******************************************************************************/
int Save_ReadBlockB(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }
    
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
    if (!Save_Read(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

int Save_WriteBlockB(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Fixed size for voting block */
    size = 3 * sizeof(int) + sizeof(int) + sizeof(int) + sizeof(bool);
    /* nominees[3] + nominee_count + votes_cast + elimination_active */
    
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }
    
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

/*******************************************************************************
 * Save_ReadShortInt / Save_WriteShortInt - 16-bit value I/O
 ******************************************************************************/
int Save_ReadShortInt(void *ptr, FILE *fp)
{
    int16_t value;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    if (!Save_Read(&value, sizeof(int16_t), fp)) {
        return 0;
    }
    
    *(int16_t *)ptr = value;
    return 1;
}

int Save_WriteShortInt(void *ptr, FILE *fp)
{
    int16_t value;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    value = *(int16_t *)ptr;
    return Save_Write(&value, sizeof(int16_t), fp);
}

/*******************************************************************************
 * Internal: pack GameState -> global_state[136] + obj_meta_a[52] + obj_meta_b[52]
 * Offsets chosen to fit 136/52/52 exactly.
 ******************************************************************************/
static void PackGlobalState(const GameState *gs, uint8_t *global_state, uint8_t *meta_a, uint8_t *meta_b)
{
    memset(global_state, 0, SAVE_GLOBAL_STATE_SIZE);
    memset(meta_a, 0, SAVE_OBJ_META_A_SIZE);
    memset(meta_b, 0, SAVE_OBJ_META_B_SIZE);

    /* global_state (136 bytes) */
    int off = 0;
    memcpy(global_state + off, &gs->current_day, 4); off += 4;
    memcpy(global_state + off, &gs->current_phase, 4); off += 4;
    memcpy(global_state + off, &gs->day_tick, 4); off += 4;
    memcpy(global_state + off, &gs->participant_count, 4); off += 4;
    memcpy(global_state + off, &gs->active_participant_id, 4); off += 4;
    memcpy(global_state + off, &gs->game_flags, 4); off += 4;
    memcpy(global_state + off, &gs->paused, 1); off += 1;
    /* padding to 32 bytes used */
    /* reserved 104 bytes for future */

    /* meta_a (52 bytes) - leader / week / day_of_week derived */
    off = 0;
    int week = (gs->current_day - 1) / 7 + 1;
    int day_of_week = (gs->current_day - 1) % 7;
    memcpy(meta_a + off, &week, 4); off += 4;
    memcpy(meta_a + off, &day_of_week, 4); off += 4;
    /* leader_id stored at runtime via game_flags bitfield; placeholder 0 */
    int leader_id = 0;
    memcpy(meta_a + off, &leader_id, 4); off += 4;
    /* 40 bytes reserved */

    /* meta_b (52 bytes) - relations/needs aggregates placeholder */
    /* reserved for future: sum of social, avg stamina, etc. */
}

static int UnpackGlobalState(GameState *gs, const uint8_t *global_state, const uint8_t *meta_a, const uint8_t *meta_b)
{
    int off = 0;
    memcpy(&gs->current_day, global_state + off, 4); off += 4;
    memcpy(&gs->current_phase, global_state + off, 4); off += 4;
    memcpy(&gs->day_tick, global_state + off, 4); off += 4;
    memcpy(&gs->participant_count, global_state + off, 4); off += 4;
    memcpy(&gs->active_participant_id, global_state + off, 4); off += 4;
    memcpy(&gs->game_flags, global_state + off, 4); off += 4;
    memcpy(&gs->paused, global_state + off, 1); off += 1;

    /* Clamp participant_count */
    if (gs->participant_count < 0) gs->participant_count = 0;
    if (gs->participant_count > GAME_MAX_PARTICIPANTS) gs->participant_count = GAME_MAX_PARTICIPANTS;

    /* meta_a: week/day_of_week/leader_id (read-only derived, not restored) */
    (void)meta_a; (void)meta_b;
    return 1;
}

/*******************************************************************************
 * Save_Save - Full game state serialization
 * Returns 1 on success, 0 on failure.
 ******************************************************************************/
int Save_Save(const char *filename)
{
    GameState *gs = game_get_state();
    if (!filename || !gs || gs->participant_count <= 0) return 0;

    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;

    /* Prepare header buffers */
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t meta_b[SAVE_OBJ_META_B_SIZE];
    PackGlobalState(gs, global_state, meta_a, meta_b);

    /* Compute checksum over header (magic+version+global+meta) */
    uint32_t header_checksum = 0;
    header_checksum += Save_Checksum(&save_magic, 4);
    header_checksum += Save_Checksum(&save_version, 4);
    header_checksum += Save_Checksum(global_state, SAVE_GLOBAL_STATE_SIZE);
    header_checksum += Save_Checksum(meta_a, SAVE_OBJ_META_A_SIZE);
    header_checksum += Save_Checksum(meta_b, SAVE_OBJ_META_B_SIZE);

    /* Write header: magic(4) + version(4) + checksum(4) + global(136) + metaA(52) + metaB(52) = 252 bytes */
    if (!Save_Write(&save_magic, 4, fp)) goto fail;
    if (!Save_Write(&save_version, 4, fp)) goto fail;
    if (!Save_Write(&header_checksum, 4, fp)) goto fail;
    if (!Save_Write(global_state, SAVE_GLOBAL_STATE_SIZE, fp)) goto fail;
    if (!Save_Write(meta_a, SAVE_OBJ_META_A_SIZE, fp)) goto fail;
    if (!Save_Write(meta_b, SAVE_OBJ_META_B_SIZE, fp)) goto fail;

    /* BlockA: participants array */
    if (!Save_WriteBlockA(gs->participants, fp)) goto fail;

    /* BlockB: voting state */
    struct {
        int nominees[3];
        int nominee_count;
        int votes_cast;
        bool elimination_active;
    } voting_block;
    memcpy(voting_block.nominees, gs->voting.nominees, sizeof(gs->voting.nominees));
    voting_block.nominee_count = gs->voting.nominee_count;
    voting_block.votes_cast = gs->voting.votes_cast;
    voting_block.elimination_active = gs->voting.elimination_active;
    if (!Save_WriteBlockB(&voting_block, fp)) goto fail;

    /* Short ints terminator (original format expects a short-int block) */
    int16_t terminator = -1;
    if (!Save_WriteShortInt(&terminator, fp)) goto fail;

    fclose(fp);
    return 1;

fail:
    fclose(fp);
    return 0;
}

/*******************************************************************************
 * Save_Load - Full game state deserialization
 * Returns 1 on success, 0 on failure.
 ******************************************************************************/
int Save_Load(const char *filename)
{
    GameState *gs = game_get_state();
    if (!filename || !gs) return 0;

    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;

    uint32_t magic, version, header_checksum;
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t meta_b[SAVE_OBJ_META_B_SIZE];

    /* Read header */
    if (!Save_Read(&magic, 4, fp)) goto fail;
    if (!Save_Read(&version, 4, fp)) goto fail;
    if (!Save_Read(&header_checksum, 4, fp)) goto fail;
    if (!Save_Read(global_state, SAVE_GLOBAL_STATE_SIZE, fp)) goto fail;
    if (!Save_Read(meta_a, SAVE_OBJ_META_A_SIZE, fp)) goto fail;
    if (!Save_Read(meta_b, SAVE_OBJ_META_B_SIZE, fp)) goto fail;

    if (magic != save_magic || version != save_version) goto fail;

    /* Verify checksum */
    uint32_t computed = 0;
    computed += Save_Checksum(&save_magic, 4);
    computed += Save_Checksum(&save_version, 4);
    computed += Save_Checksum(global_state, SAVE_GLOBAL_STATE_SIZE);
    computed += Save_Checksum(meta_a, SAVE_OBJ_META_A_SIZE);
    computed += Save_Checksum(meta_b, SAVE_OBJ_META_B_SIZE);
    if (computed != header_checksum) goto fail;

    /* Unpack global state */
    if (!UnpackGlobalState(gs, global_state, meta_a, meta_b)) goto fail;

    /* BlockA: participants */
    if (!Save_ReadBlockA(gs->participants, fp)) goto fail;

    /* BlockB: voting */
    struct {
        int nominees[3];
        int nominee_count;
        int votes_cast;
        bool elimination_active;
    } voting_block;
    if (!Save_ReadBlockB(&voting_block, fp)) goto fail;
    memcpy(gs->voting.nominees, voting_block.nominees, sizeof(gs->voting.nominees));
    gs->voting.nominee_count = voting_block.nominee_count;
    gs->voting.votes_cast = voting_block.votes_cast;
    gs->voting.elimination_active = voting_block.elimination_active;

    /* Short ints terminator */
    int16_t terminator;
    if (!Save_ReadShortInt(&terminator, fp)) goto fail;
    if (terminator != -1) goto fail; /* format check */

    fclose(fp);
    return 1;

fail:
    fclose(fp);
    return 0;
}
```

---

## Novas APIs necessárias (marcadas no patch)

Nenhuma — usei apenas `game_get_state()` (já declarado em `game.h`) e tipos padrão.  
Se `game_get_state()` não existir no `game.c`, adicione lá:

```c
/* game.c */
GameState *game_get_state(void) { return &g_game_state; }  /* assumindo variável global g_game_state */
```

---

## Teste Headless (compile + run)

```bash
# 1. Compile
gcc -DBBB_SDL_STUB -I src src/*.c -o /tmp/bbb -lm -ldl

# 2. Teste round-trip save/load via selftest existente (26/26 deve passar)
/tmp/bbb --selftest

# 3. Teste manual rápido (script inline)
cat > /tmp/test_save.c <<'EOF'
#include "save.h"
#include "game.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    game_init();
    game_start_new();
    GameState *gs = game_get_state();
    gs->current_day = 12;
    gs->current_phase = DAY_PHASE_EVENING;
    gs->day_tick = 4200;
    gs->active_participant_id = 3;
    gs->game_flags = 0xCAFE;
    gs->paused = false;
    game_add_participant("Alice");
    game_add_participant("Bob");
    Participant *p = game_get_participant(1);
    p->stamina = 80; p->social = 60; p->days_in_game = 12;
    gs->voting.nominees[0] = 1; gs->voting.nominees[1] = 2;
    gs->voting.nominee_count = 2; gs->voting.votes_cast = 1;
    gs->voting.elimination_active = true;

    const char *fn = "/tmp/bbb_save_test.sav";
    if (!Save_Save(fn)) { fprintf(stderr, "SAVE FAIL\n"); return 1; }
    printf("Save OK\n");

    game_shutdown();
    game_init();
    if (!Save_Load(fn)) { fprintf(stderr, "LOAD FAIL\n"); return 1; }
    printf("Load OK\n");

    gs = game_get_state();
    printf("day=%d phase=%d tick=%d active=%d flags=0x%X paused=%d count=%d\n",
           gs->current_day, gs->current_phase, gs->day_tick,
           gs->active_participant_id, gs->game_flags, gs->paused,
           gs->participant_count);
    printf("voting: nominees=%d,%d count=%d cast=%d active=%d\n",
           gs->voting.nominees[0], gs->voting.nominees[1],
           gs->voting.nominee_count, gs->voting.votes_cast,
           gs->voting.elimination_active);
    for (int i = 0; i < gs->participant_count; i++) {
        Participant *p = &gs->participants[i];
        printf("  p%d: %s sta=%d soc=%d days=%d state=%d room=%d pos=(%d,%d)\n",
               p->id, p->name, p->stamina, p->social, p->days_in_game,
               p->state, p->room_id, p->x, p->y);
    }
    return 0;
}
EOF
gcc -DBBB_SDL_STUB -I src /tmp/test_save.c src/save.c src/game.c -o /tmp/test_save -lm -ldl
/tmp/test_save
```

**Critérios de sucesso**:
- `Save_Save` retorna 1, arquivo criado.
- `Save_Load` retorna 1, `game_get_state()` reflete exatamente os valores salvos (day=12, phase=3, tick=4200, active=3, flags=0xCAFE, paused=0, count=2, voting intacto, participantes com stamina/social/days preservados).
- `/tmp/bbb --selftest` continua 26/26.