/* Savegame.sav read/write implementation for BBB 2002
 * Reverse-engineered from decomp/clean/clean-18.c
 * Format: Magic(4) + GlobalState(136) + ObjMetaA(52) + ObjMetaB(52) + Dynamic blocks
 */

#include "save.h"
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
    
    len = snprintf(buffer, bufsize, "%s\\Savegame.sav", directory);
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
    
    /* Assume first field is size (simplified from original structure) */
    size = 1024; /* Default size for stub implementation */
    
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
    
    /* Default size for stub */
    size = 1024;
    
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
 * Save_Load - Load complete savegame from file
 * Matches BBB_LoadSavegame at 004217b0
 ******************************************************************************/
int Save_Load(const char *filename)
{
    FILE *fp;
    uint32_t magic;
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t obj_meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t obj_meta_b[SAVE_OBJ_META_B_SIZE];
    int i;
    
    if (!filename) {
        return 0;
    }
    
    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }
    
    /* Read magic number */
    if (!Save_Read(&magic, sizeof(uint32_t), fp)) {
        fclose(fp);
        return 0;
    }
    
    if (magic != save_magic) {
        fclose(fp);
        return 0;
    }
    
    /* Read global state (0x88 bytes) */
    if (!Save_Read(global_state, SAVE_GLOBAL_STATE_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Read object metadata A (0x34 bytes) */
    if (!Save_Read(obj_meta_a, SAVE_OBJ_META_A_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Read object metadata B (0x34 bytes) */
    if (!Save_Read(obj_meta_b, SAVE_OBJ_META_B_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Read dynamic blocks (agent data, up to 13 agents) */
    for (i = 0; i < SAVE_MAX_AGENTS; i++) {
        uint8_t agent_data[64];
        int16_t agent_id;
        
        /* Read agent ID */
        if (!Save_ReadShortInt(&agent_id, fp)) {
            break; /* End of agent data */
        }
        
        /* Read agent-specific data */
        if (!Save_Read(agent_data, sizeof(agent_data), fp)) {
            fclose(fp);
            return 0;
        }
        
        /* Process agent data here (stub - no actual game state to populate) */
        (void)agent_data; /* Suppress unused warning */
    }
    
    fclose(fp);
    return 1;
}

/*******************************************************************************
 * Save_Save - Write complete savegame to file
 ******************************************************************************/
int Save_Save(const char *filename)
{
    FILE *fp;
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE] = {0};
    uint8_t obj_meta_a[SAVE_OBJ_META_A_SIZE] = {0};
    uint8_t obj_meta_b[SAVE_OBJ_META_B_SIZE] = {0};
    int i;
    
    if (!filename) {
        return 0;
    }
    
    fp = fopen(filename, "wb");
    if (!fp) {
        return 0;
    }
    
    /* Write magic number */
    if (!Save_Write(&save_magic, sizeof(uint32_t), fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Write global state (0x88 bytes) */
    if (!Save_Write(global_state, SAVE_GLOBAL_STATE_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Write object metadata A (0x34 bytes) */
    if (!Save_Write(obj_meta_a, SAVE_OBJ_META_A_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Write object metadata B (0x34 bytes) */
    if (!Save_Write(obj_meta_b, SAVE_OBJ_META_B_SIZE, fp)) {
        fclose(fp);
        return 0;
    }
    
    /* Write placeholder agent data (13 agents) */
    for (i = 0; i < SAVE_MAX_AGENTS; i++) {
        int16_t agent_id = (int16_t)i;
        uint8_t agent_data[64] = {0};
        
        /* Write agent ID */
        if (!Save_WriteShortInt(&agent_id, fp)) {
            fclose(fp);
            return 0;
        }
        
        /* Write agent-specific data */
        if (!Save_Write(agent_data, sizeof(agent_data), fp)) {
            fclose(fp);
            return 0;
        }
    }
    
    fclose(fp);
    return 1;
}
