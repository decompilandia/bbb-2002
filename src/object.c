/*
 * BBB 2002 Object/Participant Model Implementation
 * Based on analysis/object-code.md and function decompilation
 */

#include "object.h"
#include <stdlib.h>
#include <string.h>

/* Sentinel value from Class.cpp analysis */
#define CLASS_STATE_SENTINEL 0xfffd4ef0

/*
 * Object Pool Management
 */

void object_pool_init(ObjectPool *pool, uint32_t initial_capacity) {
    if (!pool) return;
    
    pool->count = 0;
    pool->capacity = initial_capacity;
    pool->objects = NULL;
    
    if (initial_capacity > 0) {
        pool->objects = (Object *)calloc(initial_capacity, sizeof(Object));
        if (!pool->objects) {
            pool->capacity = 0;
        }
    }
}

void object_pool_shutdown(ObjectPool *pool) {
    if (!pool) return;
    
    if (pool->objects) {
        free(pool->objects);
        pool->objects = NULL;
    }
    pool->count = 0;
    pool->capacity = 0;
}

Object *object_create(ObjectPool *pool, uint32_t object_id) {
    if (!pool) return NULL;
    
    /* Expand pool if needed */
    if (pool->count >= pool->capacity) {
        uint32_t new_capacity = pool->capacity == 0 ? 16 : pool->capacity * 2;
        Object *new_objects = (Object *)realloc(pool->objects, 
                                                new_capacity * sizeof(Object));
        if (!new_objects) return NULL;
        
        pool->objects = new_objects;
        pool->capacity = new_capacity;
    }
    
    /* Create new object */
    Object *obj = &pool->objects[pool->count++];
    memset(obj, 0, sizeof(Object));
    obj->object_id = object_id;
    
    return obj;
}

void object_destroy(ObjectPool *pool, Object *obj) {
    if (!pool || !obj || pool->count == 0) return;
    
    /* Find and remove object from pool */
    for (uint32_t i = 0; i < pool->count; i++) {
        if (&pool->objects[i] == obj) {
            /* Move last object to this slot */
            if (i < pool->count - 1) {
                pool->objects[i] = pool->objects[pool->count - 1];
            }
            pool->count--;
            return;
        }
    }
}

/*
 * Class Table Operations (Class.cpp functions)
 */

bool class_table_load(ClassTable *table, const char *filename) {
    if (!table || !filename) return false;
    
    memset(table, 0, sizeof(ClassTable));
    
    /* Open file: FUN_00403620 behavior */
    table->file_handle = fopen(filename, "rb");
    if (!table->file_handle) return false;
    
    /* Read count: FUN_00403620 reads uint at offset into +0x14 */
    uint32_t count;
    if (fread(&count, sizeof(uint32_t), 1, table->file_handle) != 1) {
        fclose(table->file_handle);
        table->file_handle = NULL;
        return false;
    }
    
    table->record_count = count;
    
    /* Allocate count * 8 bytes: FUN_00403620 pattern */
    if (count > 0) {
        table->records = (ClassRecord *)calloc(count, sizeof(ClassRecord));
        if (!table->records) {
            fclose(table->file_handle);
            table->file_handle = NULL;
            table->record_count = 0;
            return false;
        }
        
        /* Read count records and adjust: FUN_00403620 pattern */
        uint32_t cumulative_offset = 0;
        for (uint32_t i = 0; i < count; i++) {
            if (fread(&table->records[i], sizeof(ClassRecord), 1, 
                      table->file_handle) != 1) {
                class_table_unload(table);
                return false;
            }
            cumulative_offset += table->records[i].file_offset;
            table->records[i].file_offset = cumulative_offset;
        }
    }
    
    return true;
}

void class_table_unload(ClassTable *table) {
    if (!table) return;
    
    /* FUN_00403700: destructor behavior */
    if (table->records) {
        free(table->records);
        table->records = NULL;
    }
    
    if (table->file_handle) {
        fclose(table->file_handle);
        table->file_handle = NULL;
    }
    
    memset(table, 0, sizeof(ClassTable));
}

bool class_table_select(ClassTable *table, uint32_t index) {
    if (!table || !table->file_handle) return false;
    
    /* FUN_00403750: clamp index and update state */
    if (index >= table->record_count) {
        index = table->record_count > 0 ? table->record_count - 1 : 0;
    }
    
    table->selected_index = index;
    table->active_index = index;
    table->state_flag = CLASS_STATE_SENTINEL;
    table->aux_state = 0;
    
    /* Seek to record offset */
    if (index < table->record_count) {
        uint32_t offset = table->records[index].file_offset;
        fseek(table->file_handle, offset, SEEK_SET);
    }
    
    return true;
}

bool class_table_read_record(ClassTable *table, void *buffer, size_t size) {
    if (!table || !table->file_handle || !buffer) return false;
    
    /* FUN_00403940 equivalent: read data at current position */
    return fread(buffer, 1, size, table->file_handle) == size;
}

/*
 * Object Field Accessors
 */

uint32_t object_get_id(const Object *obj) {
    return obj ? obj->object_id : 0;
}

uint32_t object_get_state(const Object *obj) {
    return obj ? obj->state : 0;
}

uint32_t object_get_flags(const Object *obj) {
    return obj ? obj->flags : 0;
}

void object_set_state(Object *obj, uint32_t state) {
    if (obj) obj->state = state;
}

void object_set_flags(Object *obj, uint32_t flags) {
    if (obj) obj->flags = flags;
}

/*
 * Personality Operations (stub functions)
 */

/* Rodada 34: personalidade guardada no byte alto de flags (bits 24-31),
 * sem mudar o registro de 16 bytes nem o formato de save. Valores fora
 * de PERSONALITY_COUNT voltam como PERSONALITY_NONE. */
#define OBJECT_PERSONALITY_SHIFT 24
#define OBJECT_PERSONALITY_MASK 0xff000000u

PersonalityType object_get_personality(const Object *obj) {
    if (!obj) return PERSONALITY_NONE;
    uint32_t v = (obj->flags & OBJECT_PERSONALITY_MASK) >> OBJECT_PERSONALITY_SHIFT;
    return v < (uint32_t)PERSONALITY_COUNT ? (PersonalityType)v : PERSONALITY_NONE;
}

void object_set_personality(Object *obj, PersonalityType personality) {
    if (!obj) return;
    if (personality < 0 || personality >= PERSONALITY_COUNT)
        personality = PERSONALITY_NONE;
    obj->flags = (obj->flags & ~OBJECT_PERSONALITY_MASK) |
                 ((uint32_t)personality << OBJECT_PERSONALITY_SHIFT);
}

/*
 * Debug/Diagnostic Functions
 */

void object_dump(const Object *obj) {
    if (!obj) {
        printf("[Object NULL]\n");
        return;
    }
    printf("[Object id=%u state=0x%08x handle=0x%08x flags=0x%08x]\n",
           obj->object_id, obj->state, obj->class_handle, obj->flags);
}

void object_pool_dump(const ObjectPool *pool) {
    if (!pool) {
        printf("[ObjectPool NULL]\n");
        return;
    }
    printf("[ObjectPool count=%u capacity=%u]\n", pool->count, pool->capacity);
    for (uint32_t i = 0; i < pool->count; i++) {
        printf("  [%u] ", i);
        object_dump(&pool->objects[i]);
    }
}
