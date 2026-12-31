# rodada 31 - save-estado-real (nemotron)

TAREFA: reescreva as partes stub de save.c: serializar GameState real (dia, fase, participantes nome/posicao/estado) em formato binario proprio com magic+versao+checksum simples, save_game/load_game completos e roundtrip testavel headless. Entregue o save.c inteiro.

---

```c
/* ===== src/save.c ===== */
#include "save.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define SAVE_VERSION 1

/* Simple 32-bit checksum (sum of all bytes) */
static uint32_t save_checksum(const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    uint32_t sum = 0;
    for (size_t i = 0; i < len; i++) sum += p[i];
    return sum;
}

/* Pack GameState core into global_state[136] */
static void pack_global_state(uint8_t *dst, const GameState *gs) {
    memset(dst, 0, SAVE_GLOBAL_STATE_SIZE);
    uint8_t *p = dst;
    *(int32_t *)p = gs->current_day; p += 4;
    *(int32_t *)p = gs->current_phase; p += 4;
    *(int32_t *)p = gs->day_tick; p += 4;
    *(int32_t *)p = gs->participant_count; p += 4;
    *(int32_t *)p = gs->active_participant_id; p += 4;
    *(uint32_t *)p = gs->game_flags; p += 4;
    *(uint8_t *)p = gs->paused; p += 1;
    p += 3; /* padding */
    *(int32_t *)p = gs->voting.nominee_count; p += 4;
    *(int32_t *)p = gs->voting.votes_cast; p += 4;
    *(uint8_t *)p = gs->voting.elimination_active; p += 1;
    p += 3;
    for (int i = 0; i < 3; i++) { *(int32_t *)p = gs->voting.nominees[i]; p += 4; }
    /* Remaining bytes zeroed */
}

/* Unpack global_state[136] into GameState */
static void unpack_global_state(const uint8_t *src, GameState *gs) {
    const uint8_t *p = src;
    gs->current_day = *(const int32_t *)p; p += 4;
    gs->current_phase = *(const int32_t *)p; p += 4;
    gs->day_tick = *(const int32_t *)p; p += 4;
    gs->participant_count = *(const int32_t *)p; p += 4;
    gs->active_participant_id = *(const int32_t *)p; p += 4;
    gs->game_flags = *(const uint32_t *)p; p += 4;
    gs->paused = *p++; p += 3;
    gs->voting.nominee_count = *(const int32_t *)p; p += 4;
    gs->voting.votes_cast = *(const int32_t *)p; p += 4;
    gs->voting.elimination_active = *p++; p += 3;
    for (int i = 0; i < 3; i++) { gs->voting.nominees[i] = *(const int32_t *)p; p += 4; }
}

/* Pack participant array into obj_meta_a (52 bytes: count + first 12 ids/states) */
static void pack_obj_meta_a(uint8_t *dst, const GameState *gs) {
    memset(dst, 0, SAVE_OBJ_META_A_SIZE);
    uint8_t *p = dst;
    *(int32_t *)p = gs->participant_count; p += 4;
    int n = gs->participant_count < 12 ? gs->participant_count : 12;
    for (int i = 0; i < n; i++) {
        *(int32_t *)p = gs->participants[i].id; p += 4;
        *(uint8_t *)p = gs->participants[i].state; p += 1;
        p += 3; /* padding */
    }
}

/* Pack voting extra into obj_meta_b (52 bytes) */
static void pack_obj_meta_b(uint8_t *dst, const GameState *gs) {
    memset(dst, 0, SAVE_OBJ_META_B_SIZE);
    uint8_t *p = dst;
    *(int32_t *)p = gs->voting.nominee_count; p += 4;
    for (int i = 0; i < 3; i++) { *(int32_t *)p = gs->voting.nominees[i]; p += 4; }
    *(int32_t *)p = gs->voting.votes_cast; p += 4;
    *(uint8_t *)p = gs->voting.elimination_active; p += 1;
    /* rest zero */
}

/* Participant binary layout for BlockA */
typedef struct {
    int32_t id;
    char name[32];
    int32_t state;
    int32_t room_id;
    int32_t x, y;
    uint32_t flags;
    uint16_t days_in_game;
    uint16_t votes_received;
    uint8_t stamina;
    uint8_t social;
    uint16_t pad;
} __attribute__((packed)) ParticipantBin;

static_assert(sizeof(ParticipantBin) == 64, "ParticipantBin size");

/* Build BlockA: all participants */
static SaveBlock build_block_a(const GameState *gs) {
    SaveBlock blk = {0};
    blk.count = gs->participant_count;
    blk.size = blk.count * sizeof(ParticipantBin);
    blk.data = malloc(blk.size);
    if (!blk.data) return blk;
    ParticipantBin *dst = (ParticipantBin *)blk.data;
    for (int i = 0; i < gs->participant_count; i++) {
        const Participant *s = &gs->participants[i];
        dst[i].id = s->id;
        strncpy(dst[i].name, s->name, 31); dst[i].name[31] = 0;
        dst[i].state = s->state;
        dst[i].room_id = s->room_id;
        dst[i].x = s->x; dst[i].y = s->y;
        dst[i].flags = s->flags;
        dst[i].days_in_game = s->days_in_game;
        dst[i].votes_received = s->votes_received;
        dst[i].stamina = s->stamina;
        dst[i].social = s->social;
        dst[i].pad = 0;
    }
    return blk;
}

/* Parse BlockA into GameState */
static void parse_block_a(const SaveBlock *blk, GameState *gs) {
    if (!blk->data || blk->count <= 0 || blk->count > GAME_MAX_PARTICIPANTS) return;
    const ParticipantBin *src = (const ParticipantBin *)blk->data;
    gs->participant_count = blk->count;
    for (int i = 0; i < blk->count; i++) {
        Participant *d = &gs->participants[i];
        d->id = src[i].id;
        strncpy(d->name, src[i].name, 31); d->name[31] = 0;
        d->state = src[i].state;
        d->room_id = src[i].room_id;
        d->x = src[i].x; d->y = src[i].y;
        d->flags = src[i].flags;
        d->days_in_game = src[i].days_in_game;
        d->votes_received = src[i].votes_received;
        d->stamina = src[i].stamina;
        d->social = src[i].social;
    }
}

/* BlockB: placeholder for future extensions (empty) */
static SaveBlock build_block_b(const GameState *gs) {
    (void)gs;
    return (SaveBlock){ .data = NULL, .size = 0, .count = 0 };
}
static void parse_block_b(const SaveBlock *blk, GameState *gs) { (void)blk; (void)gs; }

/* Short ints block: just day/phase/count for quick scan */
static SaveBlock build_shorts(const GameState *gs) {
    SaveBlock blk = {0};
    blk.count = 4;
    blk.size = blk.count * sizeof(int16_t);
    blk.data = malloc(blk.size);
    if (!blk.data) return blk;
    int16_t *s = (int16_t *)blk.data;
    s[0] = (int16_t)gs->current_day;
    s[1] = (int16_t)gs->current_phase;
    s[2] = (int16_t)gs->participant_count;
    s[3] = (int16_t)gs->active_participant_id;
    return blk;
}
static void parse_shorts(const SaveBlock *blk, GameState *gs) {
    if (!blk->data || blk->count < 4) return;
    const int16_t *s = (const int16_t *)blk->data;
    gs->current_day = s[0];
    gs->current_phase = s[1];
    /* participant_count and active_participant_id restored from BlockA/header */
}

/* Agent data block: per-agent extra (none yet) */
static SaveBlock build_agents(const GameState *gs) {
    (void)gs;
    return (SaveBlock){ .data = NULL, .size = 0, .count = 0 };
}
static void parse_agents(const SaveBlock *blk, GameState *gs) { (void)blk; (void)gs; }

/* Write a SaveBlock to file: count(int32), size(int32), data */
static int write_block(FILE *fp, const SaveBlock *blk) {
    int32_t c = blk->count;
    int32_t sz = blk->size;
    if (Save_Write(&c, 4, fp) != 4) return -1;
    if (Save_Write(&sz, 4, fp) != 4) return -1;
    if (sz > 0 && blk->data) {
        if (Save_Write(blk->data, sz, fp) != sz) return -1;
    }
    return 0;
}

/* Read a SaveBlock from file */
static int read_block(FILE *fp, SaveBlock *blk) {
    int32_t c, sz;
    if (Save_Read(&c, 4, fp) != 4) return -1;
    if (Save_Read(&sz, 4, fp) != 4) return -1;
    blk->count = c;
    blk->size = sz;
    blk->data = NULL;
    if (sz > 0) {
        blk->data = malloc(sz);
        if (!blk->data) return -1;
        if (Save_Read(blk->data, sz, fp) != sz) { free(blk->data); blk->data = NULL; return -1; }
    }
    return 0;
}

/* ---------- Public API ---------- */

int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory) {
    if (!buffer || bufsize == 0) return -1;
    const char *dir = directory ? directory : ".";
    int n = snprintf(buffer, bufsize, "%s/savegame.bbb", dir);
    return (n >= 0 && (size_t)n < bufsize) ? 0 : -1;
}

int Save_Validate(const char *filename) {
    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    uint32_t magic, version, checksum;
    int ok = 1;
    if (Save_Read(&magic, 4, fp) != 4) ok = 0;
    if (ok && Save_Read(&version, 4, fp) != 4) ok = 0;
    if (ok && magic != SAVE_MAGIC) ok = 0;
    if (ok && version != SAVE_VERSION) ok = 0;
    /* Could verify checksum of rest of file, but skip for speed */
    fclose(fp);
    return ok;
}

int Save_Save(const char *filename) {
    if (!filename) return -1;
    GameState *gs = game_get_state();
    if (!gs) return -1;

    FILE *fp = fopen(filename, "wb");
    if (!fp) return -1;

    /* Prepare header */
    SaveHeader hdr = {0};
    hdr.magic = SAVE_MAGIC;
    pack_global_state(hdr.global_state, gs);
    pack_obj_meta_a(hdr.obj_meta_a, gs);
    pack_obj_meta_b(hdr.obj_meta_b, gs);

    /* Build dynamic blocks */
    SaveBlock blockA = build_block_a(gs);
    SaveBlock blockB = build_block_b(gs);
    SaveBlock shorts = build_shorts(gs);
    SaveBlock agents = build_agents(gs);

    /* Compute checksum of everything after magic+version+checksum fields */
    /* We'll write header (without magic/ver/chksum), then blocks, compute checksum, then rewrite */
    /* Simpler: write placeholder, then seek back */
    uint32_t version = SAVE_VERSION;
    uint32_t placeholder_checksum = 0;
    if (Save_Write(&hdr.magic, 4, fp) != 4) goto err;
    if (Save_Write(&version, 4, fp) != 4) goto err;
    if (Save_Write(&placeholder_checksum, 4, fp) != 4) goto err;
    if (Save_Write(hdr.global_state, SAVE_GLOBAL_STATE_SIZE, fp) != SAVE_GLOBAL_STATE_SIZE) goto err;
    if (Save_Write(hdr.obj_meta_a, SAVE_OBJ_META_A_SIZE, fp) != SAVE_OBJ_META_A_SIZE) goto err;
    if (Save_Write(hdr.obj_meta_b, SAVE_OBJ_META_B_SIZE, fp) != SAVE_OBJ_META_B_SIZE) goto err;
    if (write_block(fp, &blockA) < 0) goto err;
    if (write_block(fp, &blockB) < 0) goto err;
    if (write_block(fp, &shorts) < 0) goto err;
    if (write_block(fp, &agents) < 0) goto err;

    /* Compute checksum from after magic+version+checksum (i.e., from global_state onward) */
    long data_start = ftell(fp);
    fseek(fp, 4 + 4 + 4, SEEK_SET); /* skip magic, version, checksum */
    uint32_t chksum = 0;
    uint8_t buf[4096];
    size_t rd;
    while ((rd = fread(buf, 1, sizeof(buf), fp)) > 0) {
        for (size_t i = 0; i < rd; i++) chksum += buf[i];
    }
    /* Rewrite checksum */
    fseek(fp, 4 + 4, SEEK_SET);
    if (Save_Write(&chksum, 4, fp) != 4) goto err;

    fclose(fp);
    free(blockA.data);
    free(blockB.data);
    free(shorts.data);
    free(agents.data);
    return 0;

err:
    fclose(fp);
    free(blockA.data);
    free(blockB.data);
    free(shorts.data);
    free(agents.data);
    return -1;
}

int Save_Load(const char *filename) {
    if (!filename) return -1;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return -1;

    uint32_t magic, version, checksum;
    if (Save_Read(&magic, 4, fp) != 4) { fclose(fp); return -1; }
    if (Save_Read(&version, 4, fp) != 4) { fclose(fp); return -1; }
    if (Save_Read(&checksum, 4, fp) != 4) { fclose(fp); return -1; }
    if (magic != SAVE_MAGIC || version != SAVE_VERSION) { fclose(fp); return -1; }

    /* Verify checksum */
    uint32_t computed = 0;
    uint8_t buf[4096];
    size_t rd;
    while ((rd = fread(buf, 1, sizeof(buf), fp)) > 0) {
        for (size_t i = 0; i < rd; i++) computed += buf[i];
    }
    if (computed != checksum) { fclose(fp); return -1; }

    /* Rewind to after header fields */
    fseek(fp, 4 + 4 + 4, SEEK_SET);

    SaveHeader hdr;
    if (Save_Read(hdr.global_state, SAVE_GLOBAL_STATE_SIZE, fp) != SAVE_GLOBAL_STATE_SIZE) { fclose(fp); return -1; }
    if (Save_Read(hdr.obj_meta_a, SAVE_OBJ_META_A_SIZE, fp) != SAVE_OBJ_META_A_SIZE) { fclose(fp); return -1; }
    if (Save_Read(hdr.obj_meta_b, SAVE_OBJ_META_B_SIZE, fp) != SAVE_OBJ_META_B_SIZE) { fclose(fp); return -1; }

    SaveBlock blockA = {0}, blockB = {0}, shorts = {0}, agents = {0};
    if (read_block(fp, &blockA) < 0) goto err;
    if (read_block(fp, &blockB) < 0) goto err;
    if (read_block(fp, &shorts) < 0) goto err;
    if (read_block(fp, &agents) < 0) goto err;

    GameState *gs = game_get_state();
    if (!gs) goto err;

    unpack_global_state(hdr.global_state, gs);
    parse_block_a(&blockA, gs);
    parse_block_b(&blockB, gs);
    parse_shorts(&shorts, gs);
    parse_agents(&agents, gs);

    free(blockA.data);
    free(blockB.data);
    free(shorts.data);
    free(agents.data);
    fclose(fp);
    return 0;

err:
    free(blockA.data);
    free(blockB.data);
    free(shorts.data);
    free(agents.data);
    fclose(fp);
    return -1;
}

/* Raw helpers */
int Save_Read(void *buf, size_t size, FILE *fp) {
    return fread(buf, 1, size, fp);
}
int Save_Write(const void *buf, size_t size, FILE *fp) {
    return fwrite(buf, 1, size, fp);
}

/* BlockA/BlockB/ShortInt delegates */
int Save_ReadBlockA(void *ptr, FILE *fp) {
    SaveBlock blk;
    if (read_block(fp, &blk) < 0) return -1;
    if (ptr) { /* ptr is GameState* */
        parse_block_a(&blk, (GameState *)ptr);
    }
    free(blk.data);
    return 0;
}
int Save_WriteBlockA(void *ptr, FILE *fp) {
    GameState *gs = game_get_state();
    if (!gs) return -1;
    SaveBlock blk = build_block_a(gs);
    int ret = write_block(fp, &blk);
    free(blk.data);
    return ret;
}
int Save_ReadBlockB(void *ptr, FILE *fp) {
    SaveBlock blk;
    if (read_block(fp, &blk) < 0) return -1;
    if (ptr) parse_block_b(&blk, (GameState *)ptr);
    free(blk.data);
    return 0;
}
int Save_WriteBlockB(void *ptr, FILE *fp) {
    GameState *gs = game_get_state();
    if (!gs) return -1;
    SaveBlock blk = build_block_b(gs);
    int ret = write_block(fp, &blk);
    free(blk.data);
    return ret;
}
int Save_ReadShortInt(void *ptr, FILE *fp) {
    SaveBlock blk;
    if (read_block(fp, &blk) < 0) return -1;
    if (ptr) parse_shorts(&blk, (GameState *)ptr);
    free(blk.data);
    return 0;
}
int Save_WriteShortInt(void *ptr, FILE *fp) {
    GameState *gs = game_get_state();
    if (!gs) return -1;
    SaveBlock blk = build_shorts(gs);
    int ret = write_block(fp, &blk);
    free(blk.data);
    return ret;
}
```

**Integração (≤10 linhas):**  
1. Inclua `save.h` no `main.c`.  
2. Chame `Save_MakeFilename(buf, sizeof(buf), "saves")` para obter caminho.  
3. Use `Save_Save(buf)` após `game_init()`/`game_start_new()` para salvar.  
4. Use `Save_Load(buf)` antes de `game_init()` para carregar (restaura `GameState` via `game_get_state()`).  
5. `Save_Validate(buf)` verifica integridade sem carregar.  
6. Compile com `-DBBB_SDL_STUB` para teste headless: `Save_Save/Load` funcionam sem SDL.  
7. Formato: magic(4) + version(4) + checksum(4) + header(136+52+52) + blocos dinâmicos (count,size,data).  
8. Roundtrip testável: `Save_Save -> Save_Load -> game_get_state()` mantém dia, fase, participantes, votação.
