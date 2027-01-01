/* Savegame.sav read/write implementation for BBB 2002
 * Reverse-engineered from decomp/clean/clean-18.c
 * Format: Magic(4) + GlobalState(136) + ObjMetaA(52) + ObjMetaB(52) + Dynamic blocks
 */

#include "save.h"
#include "game.h"
#include "simulation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Magic number constant */
static const uint32_t save_magic = SAVE_MAGIC;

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
 * Save_Validate - Check if savegame exists and has valid magic
 * Matches BBB_ValidateSavegame at 00421720
 ******************************************************************************/
int Save_Validate(const char *filename)
{
    FILE *fp;
    uint32_t magic;
    
    if (!filename) {
        return 0;
    }
    
    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }
    
    /* Read and check magic number */
    if (fread(&magic, sizeof(magic), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    
    fclose(fp);
    
    return (magic == save_magic) ? 1 : 0;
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
 * Used for dynamic BlockA data after header
 ******************************************************************************/
int Save_ReadBlockA(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Read size prefix (int32) */
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }
    
    /* Validate size is reasonable */
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
    /* Read the actual block data */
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
    
    /* Rodada 34: primeiro int32 do bloco e o tamanho total (como a
     * leitura ja assumia); invalido = erro, sem tamanho silencioso. */
    size = *(int *)ptr;
    if (size <= 0 || size > 65536) return 0;
    
    /* Write size prefix */
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }
    
    /* Write the block data */
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

/*******************************************************************************
 * Save_ReadBlockB / Save_WriteBlockB - Secondary object data I/O
 * Used for dynamic BlockB data after BlockA
 ******************************************************************************/
int Save_ReadBlockB(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Read size prefix (int32) */
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }
    
    /* Validate size */
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
    /* Read the block data */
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
    
    size = *(int *)ptr;
    if (size <= 0 || size > 65536) return 0;
    
    /* Write size prefix */
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }
    
    /* Write the block data */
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
 * Save_Load / Save_Save - estado real do jogo (rodada 32)
 * Formato: magic + global(136) + metaA(52) + metaB(52) + agentes
 * (id int16 + 64 bytes: nome[32], state, room, x, y, flags, dias,
 *  votos, stamina, social). Retorna 1 sucesso, 0 falha.
 ******************************************************************************/
static void put32(uint8_t *b, int off, int32_t v) { memcpy(b+off, &v, 4); }
static int32_t get32(const uint8_t *b, int off) { int32_t v; memcpy(&v, b+off, 4); return v; }

int Save_Save(const char *filename)
{
    GameState *gs = game_get_state();
    if (!filename || !gs || gs->participant_count <= 0) return 0;
    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE] = {0};
    uint8_t meta[SAVE_OBJ_META_A_SIZE] = {0};
    put32(global_state, 0, gs->current_day);
    put32(global_state, 4, (int32_t)gs->current_phase);
    put32(global_state, 8, gs->day_tick);
    put32(global_state, 12, gs->participant_count);
    put32(global_state, 16, gs->active_participant_id);
    put32(global_state, 20, gs->voting.nominees[0]);
    put32(global_state, 24, gs->voting.nominees[1]);
    put32(global_state, 28, gs->voting.nominees[2]);
    put32(global_state, 32, gs->voting.nominee_count);
    put32(global_state, 36, gs->voting.votes_cast);
    put32(global_state, 40, gs->voting.elimination_active ? 1 : 0);
    put32(global_state, 44, (int32_t)gs->game_flags);
    put32(global_state, 48, gs->paused ? 1 : 0);
    int ok = Save_Write(&save_magic, sizeof(uint32_t), fp) &&
             Save_Write(global_state, sizeof(global_state), fp) &&
             Save_Write(meta, SAVE_OBJ_META_A_SIZE, fp) &&
             Save_Write(meta, SAVE_OBJ_META_B_SIZE, fp);
    for (int i = 0; ok && i < gs->participant_count; i++) {
        Participant *pt = &gs->participants[i];
        uint8_t agent[64] = {0};
        int16_t id = (int16_t)pt->id;
        memcpy(agent, pt->name, 32);
        put32(agent, 32, (int32_t)pt->state);
        put32(agent, 36, pt->room_id);
        put32(agent, 40, pt->x);
        put32(agent, 44, pt->y);
        put32(agent, 48, (int32_t)pt->flags);
        put32(agent, 52, pt->days_in_game);
        put32(agent, 56, pt->votes_received);
        agent[60] = pt->stamina;
        agent[61] = pt->social;
        ok = Save_WriteShortInt(&id, fp) && Save_Write(agent, sizeof(agent), fp);
    }
    if (ok) simulation_save(fp);
    if (ferror(fp)) ok = 0;
    fclose(fp);
    return ok ? 1 : 0;
}

int Save_Load(const char *filename)
{
    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    uint32_t magic;
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t meta_b[SAVE_OBJ_META_B_SIZE];
    if (!Save_Read(&magic, sizeof(uint32_t), fp) || magic != save_magic ||
        !Save_Read(global_state, sizeof(global_state), fp) ||
        !Save_Read(meta_a, sizeof(meta_a), fp) ||
        !Save_Read(meta_b, sizeof(meta_b), fp)) {
        fclose(fp);
        return 0;
    }
    GameState tmp;
    memset(&tmp, 0, sizeof(tmp));
    tmp.current_day = get32(global_state, 0);
    tmp.current_phase = (DayPhase)get32(global_state, 4);
    tmp.day_tick = get32(global_state, 8);
    tmp.participant_count = get32(global_state, 12);
    tmp.active_participant_id = get32(global_state, 16);
    tmp.voting.nominees[0] = get32(global_state, 20);
    tmp.voting.nominees[1] = get32(global_state, 24);
    tmp.voting.nominees[2] = get32(global_state, 28);
    tmp.voting.nominee_count = get32(global_state, 32);
    tmp.voting.votes_cast = get32(global_state, 36);
    tmp.voting.elimination_active = get32(global_state, 40) != 0;
    tmp.game_flags = (uint32_t)get32(global_state, 44);
    tmp.paused = get32(global_state, 48) != 0;
    if (tmp.participant_count < 0 ||
        tmp.participant_count > GAME_MAX_PARTICIPANTS) {
        fclose(fp);
        return 0;
    }
    for (int i = 0; i < tmp.participant_count; i++) {
        int16_t id; uint8_t agent[64];
        if (!Save_ReadShortInt(&id, fp) ||
            !Save_Read(agent, sizeof(agent), fp)) {
            fclose(fp);
            return 0;
        }
        Participant *pt = &tmp.participants[i];
        pt->id = id;
        memcpy(pt->name, agent, 32);
        pt->name[31] = '\0';
        pt->state = (ParticipantState)get32(agent, 32);
        pt->room_id = get32(agent, 36);
        pt->x = get32(agent, 40);
        pt->y = get32(agent, 44);
        pt->flags = (uint32_t)get32(agent, 48);
        pt->days_in_game = (uint16_t)get32(agent, 52);
        pt->votes_received = (uint16_t)get32(agent, 56);
        pt->stamina = agent[60];
        pt->social = agent[61];
    }
    if (!game_get_state()) game_init();
    GameState *gs = game_get_state();
    if (!gs) { fclose(fp); return 0; }
    *gs = tmp;
    simulation_load(fp);
    fclose(fp);
    return 1;
}
