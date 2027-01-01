#ifndef SAVE_H
#define SAVE_H

#include <stdio.h>
#include <stdint.h>

/* Magic number for savegame validation: 0xABC00DEF.
 * Evidence: BBB_MakeSavegameFilename (004216f0), BBB_ValidateSavegame (00421720). */
#define SAVE_MAGIC 0xABC00DEF

/* Savegame structure sizes from decomp/clean/clean-18.c and clean-19.c */
#define SAVE_GLOBAL_STATE_SIZE   0x88   /* 136 bytes: DAT_004491c8 */
#define SAVE_OBJ_META_A_SIZE     0x34   /* 52 bytes @ file 0x8C */
#define SAVE_OBJ_META_B_SIZE     0x34   /* 52 bytes @ file 0xC0 */

/* Save_ReadBlockA/WriteBlockA (00421bc0/00421c10):
 * 0x34 + 0x34 + 0x1a + 4 = 0x86 (134) bytes, fixed size. */
#define SAVE_BLOCK_A_SIZE        0x86
/* Save_ReadBlockB/WriteBlockB (00421c60/00421cc0):
 * 0x80 + 0x34 + 0x34 + 0x34 = 0x11c (284) bytes, fixed size. */
#define SAVE_BLOCK_B_SIZE        0x11c
/* Save_ReadShortInt/WriteShortInt (00421d20/00421d60): 2 + 4 bytes. */
#define SAVE_SHORT_INT_SIZE      6
/* BBB_LoadSavegame/BBB_LoadGameState loops 12 agent records (offsets 4..0x30). */
#define SAVE_AGENT_COUNT         12
/* Save_ReadObject/WriteObject (00421da0/00422080): 503 fixed bytes. */
#define SAVE_AGENT_RECORD_SIZE   503

/* Fixed part of an original Savegame.sav: 6710 bytes. */
#define SAVE_FIXED_SIZE (4u + SAVE_GLOBAL_STATE_SIZE + \
                         SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + \
                         SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE + \
                         2u * SAVE_SHORT_INT_SIZE + \
                         SAVE_AGENT_COUNT * SAVE_AGENT_RECORD_SIZE)

#define SAVE_MAX_AGENTS          SAVE_AGENT_COUNT

/* Savegame header as read by BBB_ValidateSavegame/BBB_LoadSavegame */
typedef struct {
    uint32_t magic;                                    /* Offset 0x00 */
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];      /* Offset 0x04 */
    uint8_t obj_meta_a[SAVE_OBJ_META_A_SIZE];          /* Offset 0x8C */
    uint8_t obj_meta_b[SAVE_OBJ_META_B_SIZE];          /* Offset 0xC0 */
} SaveHeader;

/* Opaque fixed blocks from Save_ReadBlockA/B and Save_ReadShortInt. */
typedef struct {
    uint8_t data[SAVE_BLOCK_A_SIZE];
} SaveBlockA;

typedef struct {
    uint8_t data[SAVE_BLOCK_B_SIZE];
} SaveBlockB;

/* Save_ReadShortInt reads short @ +0x44 and int @ +0x58 of the object.
 * On disk only those 2 + 4 bytes are stored, consecutively. */
typedef struct {
    uint8_t  pad0[0x44];
    uint16_t value_short;
    uint8_t  pad1[0x12];
    uint32_t value_int;
} SaveShortIntBlock;

/* Object block structure for dynamic data */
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

/* Block read/write functions for object data (fixed original sizes) */
int Save_ReadBlockA(void *ptr, FILE *fp);
int Save_WriteBlockA(const void *ptr, FILE *fp);
int Save_ReadBlockB(void *ptr, FILE *fp);
int Save_WriteBlockB(const void *ptr, FILE *fp);

/* Short integer pair (2 + 4 bytes) read/write */
int Save_ReadShortInt(void *ptr, FILE *fp);
int Save_WriteShortInt(const void *ptr, FILE *fp);

/* Opaque raw blocks preserved byte-for-byte across save/load.
 * Unknown original fields are never interpreted or invented. */
void Save_SetRawMetaA(const void *data);
void Save_GetRawMetaA(void *out);
void Save_SetRawMetaB(const void *data);
void Save_GetRawMetaB(void *out);
void Save_SetRawBlockA(const void *data);
void Save_GetRawBlockA(void *out);
void Save_SetRawBlockB(const void *data);
void Save_GetRawBlockB(void *out);
void Save_SetRawShortBlocks(const void *first, const void *second);
void Save_GetRawShortBlocks(void *first, void *second);

/* Raw read/write helpers matching decomp signatures */
int Save_Read(void *buf, size_t size, FILE *fp);
int Save_Write(const void *buf, size_t size, FILE *fp);

#endif /* SAVE_H */
