/*
 * BBB 2002 Object/Participant Model Header
 * Based on analysis/object-code.md and function decompilation
 * 
 * Class resource loader (Class.cpp) and 16-byte object records (object.cpp)
 */

#ifndef BBB_OBJECT_H
#define BBB_OBJECT_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Class record structure - 8 bytes each (from Class.cpp analysis) */
typedef struct {
    uint32_t file_offset;    /* Adjusted file offset during load */
    uint32_t size_or_type;   /* Likely size or type information */
} ClassRecord;

/* Class table structure - resource loader from Class.cpp */
typedef struct {
    ClassRecord *records;     /* +0x00: Array of class records */
    uint32_t pad_04;          /* +0x04: Padding/reserved */
    uint32_t pad_08;          /* +0x08: Padding/reserved */
    uint32_t pad_0c;          /* +0x0c: Padding/reserved */
    FILE *file_handle;        /* +0x10: Open file handle */
    uint32_t record_count;    /* +0x14: Number of records */
    uint32_t index_or_id;     /* +0x18: Index or secondary ID */
    uint32_t pad_1c;          /* +0x1c: Reserved */
    uint32_t pad_20;          /* +0x20: Reserved */
    uint32_t state_flag;      /* +0x24: State/flag (0xfffd4ef0 sentinel) */
    uint32_t aux_state;       /* +0x28: Auxiliary state */
    uint32_t selected_index;  /* +0x2c: Selected index */
    uint32_t active_index;    /* +0x30: Active/clamped index */
} ClassTable;

/* Object structure - 16 bytes each (from object.cpp analysis) */
typedef struct {
    uint32_t object_id;      /* Object ID / class index */
    uint32_t state;          /* Position or state dword */
    uint32_t class_handle;   /* Pointer/handle to class resource */
    uint32_t flags;          /* Flags/status */
} Object;

/* Object pool structure */
typedef struct {
    Object *objects;         /* Array of object records */
    uint32_t count;          /* Number of objects */
    uint32_t capacity;       /* Capacity of object array */
} ObjectPool;

/* Personality types (placeholder - exact semantics TBD) */
typedef enum {
    PERSONALITY_NONE = 0,
    PERSONALITY_FAIRY,
    PERSONALITY_WITCH,
    PERSONALITY_COUNT
} PersonalityType;

/* Object creation/destruction */
Object *object_create(ObjectPool *pool, uint32_t object_id);
void object_destroy(ObjectPool *pool, Object *obj);
void object_pool_init(ObjectPool *pool, uint32_t initial_capacity);
void object_pool_shutdown(ObjectPool *pool);

/* Class table operations (Class.cpp functions) */
bool class_table_load(ClassTable *table, const char *filename);
void class_table_unload(ClassTable *table);
bool class_table_select(ClassTable *table, uint32_t index);
bool class_table_read_record(ClassTable *table, void *buffer, size_t size);

/* Object field accessors */
uint32_t object_get_id(const Object *obj);
uint32_t object_get_state(const Object *obj);
uint32_t object_get_flags(const Object *obj);
void object_set_state(Object *obj, uint32_t state);
void object_set_flags(Object *obj, uint32_t flags);

/* Personality operations (stub functions) */
PersonalityType object_get_personality(const Object *obj);
void object_set_personality(Object *obj, PersonalityType personality);

/* Debug/diagnostic functions */
void object_dump(const Object *obj);
void object_pool_dump(const ObjectPool *pool);

#endif /* BBB_OBJECT_H */
