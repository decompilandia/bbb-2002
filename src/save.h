#ifndef SAVE_H
#define SAVE_H

#include <stdio.h>
#include <stdint.h>

/* Magic number for savegame validation */
#define SAVE_MAGIC 0xABC00DEF

/* Savegame structure sizes from decomp analysis */
#define SAVE_GLOBAL_STATE_SIZE   0x88   /* 136 bytes: Global game state */
#define SAVE_OBJ_META_A_SIZE     0x34   /* 52 bytes: Object metadata A */
#define SAVE_OBJ_META_B_SIZE     0x34   /* 52 bytes: Object metadata B */
#define SAVE_MAX_AGENTS          13

/* Savegame file structure */
typedef struct {
    uint32_t magic;                                    /* Offset 0x00 */
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];      /* Offset 0x04 */
    uint8_t obj_meta_a[SAVE_OBJ_META_A_SIZE];          /* Offset 0x8C */
    uint8_t obj_meta_b[SAVE_OBJ_META_B_SIZE];          /* Offset 0xC0 */
    /* Dynamic blocks follow (BlockA, BlockB, short ints, agent data) */
} SaveHeader;

/* Object block structures for dynamic data */
typedef struct {
    void *data;        /* Pointer to raw object data */
    int size;          /* Size of data in bytes */
    int count;         /* Number of elements */
} SaveBlock;

/* Function prototypes - savegame filename generation */
int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory);

/* Core save/load operations */
int Save_Validate(const char *filename);
int Save_Load(const char *filename);
int Save_Save(const char *filename);

/* Block read/write functions for object data */
int Save_ReadBlockA(void *ptr, FILE *fp);
int Save_WriteBlockA(void *ptr, FILE *fp);
int Save_ReadBlockB(void *ptr, FILE *fp);
int Save_WriteBlockB(void *ptr, FILE *fp);

/* Short integer (16-bit) read/write */
int Save_ReadShortInt(void *ptr, FILE *fp);
int Save_WriteShortInt(void *ptr, FILE *fp);

/* Raw read/write helpers matching decomp signatures */
int Save_Read(void *buf, size_t size, FILE *fp);
int Save_Write(const void *buf, size_t size, FILE *fp);

#endif /* SAVE_H */
