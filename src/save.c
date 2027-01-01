/* Savegame.sav read/write implementation for BBB 2002
 * Reverse-engineered from decomp/clean/clean-18.c and clean-19.c:
 *   BBB_MakeSavegameFilename @ 004216f0
 *   BBB_ValidateSavegame   @ 00421720
 *   BBB_LoadSavegame       @ 004217b0
 *   Save_ReadBlockA/B      @ 00421bc0 / 00421c60
 *   Save_ReadShortInt      @ 00421d20
 *   Save_ReadObject        @ 00421da0
 *
 * Original fixed layout (6710 bytes, little-endian):
 *   0x0000  magic (4)                       0xABC00DEF
 *   0x0004  global state (0x88 = 136)
 *   0x008C  meta block A (0x34 = 52)
 *   0x00C0  meta block B (0x34 = 52)
 *   0x00F4  block A (0x86 = 134)
 *   0x017A  block B (0x11C = 284)
 *   0x0296  short-int pair 1 (6: short+int)
 *   0x029C  short-int pair 2 (6: short+int)
 *   0x02A2  12 agent records * 503 bytes = 6036
 *
 * Project extension after 6710 bytes (not in the original binary):
 *   - optional participant extension when participant_count > 12
 *   - simulation_save() blob (existing project state)
 */

#include "save.h"
#include "save_endian.h"
#include "game.h"
#include "simulation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static const uint32_t save_magic = SAVE_MAGIC;

/* Original blocks whose fields are not documented are kept opaque and
 * round-tripped byte-for-byte. Nothing is invented for their contents. */
static uint8_t g_meta_a[SAVE_OBJ_META_A_SIZE];
static uint8_t g_meta_b[SAVE_OBJ_META_B_SIZE];
static uint8_t g_block_a[SAVE_BLOCK_A_SIZE];
static uint8_t g_block_b[SAVE_BLOCK_B_SIZE];
static uint8_t g_short_raw[2][SAVE_SHORT_INT_SIZE];

/* Project extension marker for participants beyond the original 12 slots. */
#define SAVE_EXT_MAGIC 0x45585431u /* "EXT1" */
#define SAVE_EXT_RECORD_SIZE 64

/* GlobalState offsets used by this project (mapped inside original 136 bytes). */
#define GS_DAY        0
#define GS_PHASE      4
#define GS_TICK       8
#define GS_COUNT      12
#define GS_ACTIVE     16
#define GS_NOM0       20
#define GS_NOM1       24
#define GS_NOM2       28
#define GS_NOMCOUNT   32
#define GS_VOTES      36
#define GS_ELIM       40
#define GS_FLAGS      44
#define GS_PAUSED     48

/* Agent record offsets as read/written sequentially by Save_ReadObject.
 * Name lives in original field +0x68 (64 bytes); project fields are stored
 * in the opaque +0xA8 (128-byte) area at record offset 64. */
#define AG_NAME_OFF   0
#define AG_PROJ_OFF   64
#define AG_ID_OFF     (AG_PROJ_OFF + 0)
#define AG_STATE_OFF  (AG_PROJ_OFF + 4)
#define AG_ROOM_OFF   (AG_PROJ_OFF + 8)
#define AG_X_OFF      (AG_PROJ_OFF + 12)
#define AG_Y_OFF      (AG_PROJ_OFF + 16)
#define AG_FLAGS_OFF  (AG_PROJ_OFF + 20)
#define AG_DAYS_OFF   (AG_PROJ_OFF + 24)
#define AG_VOTES_OFF  (AG_PROJ_OFF + 28)
#define AG_STAM_OFF   (AG_PROJ_OFF + 32)
#define AG_SOCIAL_OFF (AG_PROJ_OFF + 33)

static void put_gs(uint8_t *buf, size_t off, int32_t v)
{
    le32_write(buf + off, (uint32_t)v);
}

static int32_t get_gs(const uint8_t *buf, size_t off)
{
    return (int32_t)le32_read(buf + off);
}

/*******************************************************************************
 * Save_MakeFilename - Generate savegame filename path
 * Matches BBB_MakeSavegameFilename at 004216f0:
 *   sprintf(buf, "%s\\Savegame.sav", base); magic stored at buf+0x100.
 ******************************************************************************/
int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory)
{
    int len;

    if (!buffer || bufsize < 264 || !directory) {
        return 0;
    }

    len = snprintf(buffer, 0x100, "%s\\Savegame.sav", directory);
    if (len < 0 || len >= 0x100) {
        return 0;
    }
    le32_write((uint8_t *)buffer + 0x100, save_magic);
    return 1;
}

/*******************************************************************************
 * Save_Validate - Check if savegame exists and has valid magic
 * Matches BBB_ValidateSavegame at 00421720 (FindFirstFileA + read 4 bytes).
 ******************************************************************************/
int Save_Validate(const char *filename)
{
    FILE *fp;
    uint8_t raw[4];

    if (!filename) {
        return 0;
    }

    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }

    if (fread(raw, sizeof(raw), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    if (le32_read(raw) != save_magic) {
        fclose(fp);
        return 0;
    }
    /* Magic sozinho nao basta: save truncado habilitava o Continuar e o
     * load falhava depois. Exige o layout fixo original completo. */
    if (fseek(fp, 0, SEEK_END) != 0 || ftell(fp) < (long)SAVE_FIXED_SIZE) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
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
 * Save_ReadBlockA / Save_WriteBlockA - Primary object data I/O
 * Save_ReadBlockA @ 00421bc0:
 *   read(this, 0x34); read(this+0x34, 0x34);
 *   read(this+0x68, 0x1a); read(this+0x84, 4);
 ******************************************************************************/
int Save_ReadBlockA(void *ptr, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp) return 0;
    /* On disk the four chunks are consecutive (no struct padding):
     * 0x34 + 0x34 + 0x1a + 4 = 0x86 bytes. */
    return Save_Read(p, 0x34, fp) &&
           Save_Read(p + 0x34, 0x34, fp) &&
           Save_Read(p + 0x68, 0x1a, fp) &&
           Save_Read(p + 0x82, 4, fp);
}

int Save_WriteBlockA(const void *ptr, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Write(p, 0x34, fp) &&
           Save_Write(p + 0x34, 0x34, fp) &&
           Save_Write(p + 0x68, 0x1a, fp) &&
           Save_Write(p + 0x82, 4, fp);
}

/*******************************************************************************
 * Save_ReadBlockB / Save_WriteBlockB - Secondary object data I/O
 * Save_ReadBlockB @ 00421c60:
 *   read(this+0x14, 0x80); read(this+0x94, 0x34);
 *   read(this+0xc8, 0x34); read(this+0xfc, 0x34);
 ******************************************************************************/
int Save_ReadBlockB(void *ptr, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Read(p, 0x80, fp) &&
           Save_Read(p + 0x80, 0x34, fp) &&
           Save_Read(p + 0xb4, 0x34, fp) &&
           Save_Read(p + 0xe8, 0x34, fp);
}

int Save_WriteBlockB(const void *ptr, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Write(p, 0x80, fp) &&
           Save_Write(p + 0x80, 0x34, fp) &&
           Save_Write(p + 0xb4, 0x34, fp) &&
           Save_Write(p + 0xe8, 0x34, fp);
}

/*******************************************************************************
 * Save_ReadShortInt / Save_WriteShortInt - short @ +0x44, int @ +0x58
 * Save_ReadShortInt @ 00421d20 / Save_WriteShortInt @ 00421d60.
 ******************************************************************************/
int Save_ReadShortInt(void *ptr, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    uint8_t raw[SAVE_SHORT_INT_SIZE];

    if (!p || !fp) return 0;
    if (!Save_Read(raw, sizeof(raw), fp)) return 0;
    le16_write(p + 0x44, le16_read(raw));
    le32_write(p + 0x58, le32_read(raw + 2));
    return 1;
}

int Save_WriteShortInt(const void *ptr, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    uint8_t raw[SAVE_SHORT_INT_SIZE];

    if (!p || !fp) return 0;
    le16_write(raw, le16_read(p + 0x44));
    le32_write(raw + 2, le32_read(p + 0x58));
    return Save_Write(raw, sizeof(raw), fp);
}

/* Raw opaque accessors. */
void Save_SetRawMetaA(const void *data) { if (data) memcpy(g_meta_a, data, sizeof g_meta_a); }
void Save_GetRawMetaA(void *out)        { if (out)  memcpy(out, g_meta_a, sizeof g_meta_a); }
void Save_SetRawMetaB(const void *data) { if (data) memcpy(g_meta_b, data, sizeof g_meta_b); }
void Save_GetRawMetaB(void *out)        { if (out)  memcpy(out, g_meta_b, sizeof g_meta_b); }
void Save_SetRawBlockA(const void *data){ if (data) memcpy(g_block_a, data, sizeof g_block_a); }
void Save_GetRawBlockA(void *out)       { if (out)  memcpy(out, g_block_a, sizeof g_block_a); }
void Save_SetRawBlockB(const void *data){ if (data) memcpy(g_block_b, data, sizeof g_block_b); }
void Save_GetRawBlockB(void *out)       { if (out)  memcpy(out, g_block_b, sizeof g_block_b); }

void Save_SetRawShortBlocks(const void *first, const void *second)
{
    if (first) memcpy(g_short_raw[0], first, SAVE_SHORT_INT_SIZE);
    if (second) memcpy(g_short_raw[1], second, SAVE_SHORT_INT_SIZE);
}

void Save_GetRawShortBlocks(void *first, void *second)
{
    if (first) memcpy(first, g_short_raw[0], SAVE_SHORT_INT_SIZE);
    if (second) memcpy(second, g_short_raw[1], SAVE_SHORT_INT_SIZE);
}

/* Pack one participant into the 503-byte agent record. */
static void pack_agent_record(uint8_t rec[SAVE_AGENT_RECORD_SIZE],
                              const Participant *pt)
{
    memset(rec, 0, SAVE_AGENT_RECORD_SIZE);
    memcpy(rec + AG_NAME_OFF, pt->name, 32);
    rec[AG_NAME_OFF + 31] = '\0';
    le32_write(rec + AG_ID_OFF, (uint32_t)pt->id);
    le32_write(rec + AG_STATE_OFF, (uint32_t)pt->state);
    le32_write(rec + AG_ROOM_OFF, (uint32_t)pt->room_id);
    le32_write(rec + AG_X_OFF, (uint32_t)pt->x);
    le32_write(rec + AG_Y_OFF, (uint32_t)pt->y);
    le32_write(rec + AG_FLAGS_OFF, pt->flags);
    le32_write(rec + AG_DAYS_OFF, (uint32_t)pt->days_in_game);
    le32_write(rec + AG_VOTES_OFF, (uint32_t)pt->votes_received);
    rec[AG_STAM_OFF] = pt->stamina;
    rec[AG_SOCIAL_OFF] = pt->social;
}

static void unpack_agent_record(const uint8_t rec[SAVE_AGENT_RECORD_SIZE],
                                Participant *pt)
{
    memcpy(pt->name, rec + AG_NAME_OFF, 32);
    pt->name[31] = '\0';
    pt->id = (int)le32_read(rec + AG_ID_OFF);
    pt->state = (ParticipantState)le32_read(rec + AG_STATE_OFF);
    pt->room_id = (int)le32_read(rec + AG_ROOM_OFF);
    pt->x = (int)le32_read(rec + AG_X_OFF);
    pt->y = (int)le32_read(rec + AG_Y_OFF);
    pt->flags = le32_read(rec + AG_FLAGS_OFF);
    pt->days_in_game = (uint16_t)le32_read(rec + AG_DAYS_OFF);
    pt->votes_received = (uint16_t)le32_read(rec + AG_VOTES_OFF);
    pt->stamina = rec[AG_STAM_OFF];
    pt->social = rec[AG_SOCIAL_OFF];
}

static void pack_ext_record(uint8_t rec[SAVE_EXT_RECORD_SIZE],
                            const Participant *pt)
{
    memset(rec, 0, SAVE_EXT_RECORD_SIZE);
    memcpy(rec, pt->name, 32);
    rec[31] = '\0';
    le32_write(rec + 32, (uint32_t)pt->state);
    le32_write(rec + 36, (uint32_t)pt->room_id);
    le32_write(rec + 40, (uint32_t)pt->x);
    le32_write(rec + 44, (uint32_t)pt->y);
    le32_write(rec + 48, pt->flags);
    le32_write(rec + 52, (uint32_t)pt->days_in_game);
    le32_write(rec + 56, (uint32_t)pt->votes_received);
    rec[60] = pt->stamina;
    rec[61] = pt->social;
    le16_write(rec + 62, (uint16_t)pt->id);
}

static void unpack_ext_record(const uint8_t rec[SAVE_EXT_RECORD_SIZE],
                              Participant *pt)
{
    memcpy(pt->name, rec, 32);
    pt->name[31] = '\0';
    pt->state = (ParticipantState)le32_read(rec + 32);
    pt->room_id = (int)le32_read(rec + 36);
    pt->x = (int)le32_read(rec + 40);
    pt->y = (int)le32_read(rec + 44);
    pt->flags = le32_read(rec + 48);
    pt->days_in_game = (uint16_t)le32_read(rec + 52);
    pt->votes_received = (uint16_t)le32_read(rec + 56);
    pt->stamina = rec[60];
    pt->social = rec[61];
    pt->id = (int)le16_read(rec + 62);
}

int Save_Save(const char *filename)
{
    GameState *gs = game_get_state();
    uint8_t raw4[4];
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    int ok;

    if (!filename || !gs) return 0;
    if (gs->participant_count <= 0 ||
        gs->participant_count > GAME_MAX_PARTICIPANTS) return 0;

    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;

    /* 0x00: magic */
    le32_write(raw4, save_magic);
    ok = Save_Write(raw4, sizeof raw4, fp);

    /* 0x04: global state (0x88) */
    memset(global_state, 0, sizeof global_state);
    put_gs(global_state, GS_DAY, gs->current_day);
    put_gs(global_state, GS_PHASE, (int32_t)gs->current_phase);
    put_gs(global_state, GS_TICK, gs->day_tick);
    put_gs(global_state, GS_COUNT, gs->participant_count);
    put_gs(global_state, GS_ACTIVE, gs->active_participant_id);
    put_gs(global_state, GS_NOM0, gs->voting.nominees[0]);
    put_gs(global_state, GS_NOM1, gs->voting.nominees[1]);
    put_gs(global_state, GS_NOM2, gs->voting.nominees[2]);
    put_gs(global_state, GS_NOMCOUNT, gs->voting.nominee_count);
    put_gs(global_state, GS_VOTES, gs->voting.votes_cast);
    put_gs(global_state, GS_ELIM, gs->voting.elimination_active ? 1 : 0);
    put_gs(global_state, GS_FLAGS, (int32_t)gs->game_flags);
    put_gs(global_state, GS_PAUSED, gs->paused ? 1 : 0);
    ok = ok && Save_Write(global_state, sizeof global_state, fp);

    /* 0x8C and 0xC0: two 52-byte metadata blocks */
    ok = ok && Save_Write(g_meta_a, SAVE_OBJ_META_A_SIZE, fp);
    ok = ok && Save_Write(g_meta_b, SAVE_OBJ_META_B_SIZE, fp);

    /* 0xF4: block A (134 bytes), 0x17A: block B (284 bytes) */
    ok = ok && Save_WriteBlockA(g_block_a, fp);
    ok = ok && Save_WriteBlockB(g_block_b, fp);

    /* 0x296 and 0x29C: two short+int pairs (6 bytes each) */
    for (int s = 0; ok && s < 2; s++) {
        SaveShortIntBlock blk;
        memset(&blk, 0, sizeof blk);
        le16_write((uint8_t *)&blk + 0x44, le16_read(g_short_raw[s]));
        le32_write((uint8_t *)&blk + 0x58, le32_read(g_short_raw[s] + 2));
        ok = Save_WriteShortInt(&blk, fp);
    }

    /* 0x2A2: 12 fixed agent records (503 bytes each) */
    for (int i = 0; ok && i < SAVE_AGENT_COUNT; i++) {
        uint8_t rec[SAVE_AGENT_RECORD_SIZE];
        memset(rec, 0, sizeof rec);
        if (i < gs->participant_count)
            pack_agent_record(rec, &gs->participants[i]);
        ok = Save_Write(rec, sizeof rec, fp);
    }

    /* Project extension: extra participants (only when > 12). */
    if (ok && gs->participant_count > SAVE_AGENT_COUNT) {
        le32_write(raw4, SAVE_EXT_MAGIC);
        ok = Save_Write(raw4, sizeof raw4, fp);
        le32_write(raw4, (uint32_t)gs->participant_count);
        ok = ok && Save_Write(raw4, sizeof raw4, fp);
        for (int i = SAVE_AGENT_COUNT; ok && i < gs->participant_count; i++) {
            uint8_t rec[SAVE_EXT_RECORD_SIZE];
            pack_ext_record(rec, &gs->participants[i]);
            ok = Save_Write(rec, sizeof rec, fp);
        }
    }

    /* Project extension: simulation state (existing format). */
    if (ok) simulation_save(fp);
    if (ferror(fp)) ok = 0;
    fclose(fp);
    return ok ? 1 : 0;
}

int Save_Load(const char *filename)
{
    uint8_t raw4[4];
    uint8_t magic[4];
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t meta_b[SAVE_OBJ_META_B_SIZE];
    uint8_t block_a[SAVE_BLOCK_A_SIZE];
    uint8_t block_b[SAVE_BLOCK_B_SIZE];
    GameState tmp;

    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;

    /* 0x00 magic, 0x04 global, 0x8C/0xC0 meta blocks */
    if (!Save_Read(magic, sizeof magic, fp) ||
        le32_read(magic) != save_magic ||
        !Save_Read(global_state, sizeof global_state, fp) ||
        !Save_Read(meta_a, sizeof meta_a, fp) ||
        !Save_Read(meta_b, sizeof meta_b, fp)) {
        fclose(fp);
        return 0;
    }

    /* 0xF4 block A, 0x17A block B */
    if (!Save_ReadBlockA(block_a, fp) ||
        !Save_ReadBlockB(block_b, fp)) {
        fclose(fp);
        return 0;
    }

    /* 0x296/0x29C short-int pairs */
    uint8_t short_raw[2][SAVE_SHORT_INT_SIZE];
    for (int s = 0; s < 2; s++) {
        SaveShortIntBlock blk;
        memset(&blk, 0, sizeof blk);
        if (!Save_ReadShortInt(&blk, fp)) {
            fclose(fp);
            return 0;
        }
        le16_write(short_raw[s], le16_read((uint8_t *)&blk + 0x44));
        le32_write(short_raw[s] + 2, le32_read((uint8_t *)&blk + 0x58));
    }

    memset(&tmp, 0, sizeof tmp);
    tmp.current_day = get_gs(global_state, GS_DAY);
    tmp.current_phase = (DayPhase)get_gs(global_state, GS_PHASE);
    tmp.day_tick = get_gs(global_state, GS_TICK);
    tmp.participant_count = get_gs(global_state, GS_COUNT);
    tmp.active_participant_id = get_gs(global_state, GS_ACTIVE);
    tmp.voting.nominees[0] = get_gs(global_state, GS_NOM0);
    tmp.voting.nominees[1] = get_gs(global_state, GS_NOM1);
    tmp.voting.nominees[2] = get_gs(global_state, GS_NOM2);
    tmp.voting.nominee_count = get_gs(global_state, GS_NOMCOUNT);
    tmp.voting.votes_cast = get_gs(global_state, GS_VOTES);
    tmp.voting.elimination_active = get_gs(global_state, GS_ELIM) != 0;
    tmp.game_flags = (uint32_t)get_gs(global_state, GS_FLAGS);
    tmp.paused = get_gs(global_state, GS_PAUSED) != 0;

    if (tmp.participant_count <= 0 ||
        tmp.participant_count > GAME_MAX_PARTICIPANTS) {
        fclose(fp);
        return 0;
    }

    /* 0x2A2: always 12 fixed agent records, even if fewer participants. */
    for (int i = 0; i < SAVE_AGENT_COUNT; i++) {
        uint8_t rec[SAVE_AGENT_RECORD_SIZE];
        if (!Save_Read(rec, sizeof rec, fp)) {
            fclose(fp);
            return 0;
        }
        if (i < tmp.participant_count)
            unpack_agent_record(rec, &tmp.participants[i]);
    }

    /* Optional project extension for participants 13..16. */
    int have_ext = 0;
    long pos = ftell(fp);
    if (pos >= 0 && Save_Read(raw4, sizeof raw4, fp) &&
        le32_read(raw4) == SAVE_EXT_MAGIC) {
        if (!Save_Read(raw4, sizeof raw4, fp)) {
            fclose(fp);
            return 0;
        }
        uint32_t count = le32_read(raw4);
        /* Extensao tem de concordar com o global_state: divergencia
         * carregava participantes fantasmas ou ignorava existentes. */
        if (count <= SAVE_AGENT_COUNT || count > GAME_MAX_PARTICIPANTS ||
            count != (uint32_t)tmp.participant_count) {
            fclose(fp);
            return 0;
        }
        for (uint32_t i = SAVE_AGENT_COUNT; i < count; i++) {
            uint8_t rec[SAVE_EXT_RECORD_SIZE];
            if (!Save_Read(rec, sizeof rec, fp)) {
                fclose(fp);
                return 0;
            }
            unpack_ext_record(rec, &tmp.participants[i]);
        }
        tmp.participant_count = (int)count;
        have_ext = 1;
    } else if (pos >= 0) {
        fseek(fp, pos, SEEK_SET);
    }
    if (tmp.participant_count > SAVE_AGENT_COUNT && !have_ext) {
        fclose(fp);
        return 0;
    }

    /* Apply raw blocks and game state only after full validation. */
    memcpy(g_meta_a, meta_a, sizeof g_meta_a);
    memcpy(g_meta_b, meta_b, sizeof g_meta_b);
    memcpy(g_block_a, block_a, sizeof g_block_a);
    memcpy(g_block_b, block_b, sizeof g_block_b);
    memcpy(g_short_raw, short_raw, sizeof g_short_raw);

    if (!game_get_state()) game_init();
    GameState *gs = game_get_state();
    if (!gs) { fclose(fp); return 0; }
    *gs = tmp;

    /* Existing project state; optional trailing blob after fixed save. */
    simulation_load(fp);
    fclose(fp);
    return 1;
}
