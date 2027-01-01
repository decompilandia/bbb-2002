# Auditoria de validação — `src/object.c` (BBB 2002)

## 1. Entradas aceitas sem validação

| Função | Entrada | Comportamento atual | Observação |
|---|---|---|---|
| `object_create` | `object_id` qualquer `uint32_t` | aceita sem verificar faixa | domínio esperado: 12 slots; valores `>= 12` são aceitos |
| `object_create` | `pool` NULL | retorna `NULL` | tratado como caso válido/neutro, sem diagnóstico |
| `object_pool_init` | `initial_capacity` qualquer `uint32_t` | passa direto para `calloc` | sem verificação de overflow de `initial_capacity * sizeof(Object)` |
| `object_pool_init` | `pool` NULL | retorna sem erro | tratado como caso válido/neutro |
| `class_table_load` | `count` lido do arquivo | aceita qualquer valor `uint32_t` | sem limite por tamanho real do arquivo |
| `class_table_load` | `records[i].file_offset` | acumula em `cumulative_offset` | sem verificação de overflow de `uint32_t` |
| `class_table_load` | `table`/`filename` NULL | retorna `false` | validado |
| `class_table_select` | `index` fora do intervalo | clampa para o último válido | não rejeita entrada inválida |
| `class_table_select` | tabela vazia (`record_count == 0`) | retorna `true` e define estado sentinela | aceita seleção sem registro |
| `class_table_read_record` | `size == 0` | `fread(..., 0)` retorna `0 == 0`, retorna `true` | leitura vazia considerada sucesso |
| `class_table_read_record` | `size` gigante | `fread` falha e retorna `false` | não há validação prévia de tamanho |
| `object_set_state` / `object_set_flags` | qualquer `uint32_t` | aceita sem faixa de domínio | sem validação semântica |
| `object_get_personality` | `obj` NULL | retorna `PERSONALITY_NONE` | validado |
| `object_set_personality` | `personality` fora da faixa | normaliza para `PERSONALITY_NONE` | validado |
| `object_dump` / `object_pool_dump` | `obj`/`pool` NULL | imprime marcador e retorna | validado |

### Categorias pedidas

- **id fora dos 12 slots**: `object_create` aceita qualquer `object_id`, inclusive `>= 12`.
- **NULL**: todas as funções públicas verificam ponteiro NULL, mas o tratam como caso neutro (`0`, `false` ou no-op), sem erro explícito.
- **NaN/infinito**: não há parâmetro de ponto flutuante nas funções exibidas; portanto não há entrada NaN/infinito diretamente auditável neste código. Se `Object` ou `ClassRecord` tiverem campos float não mostrados, esta auditoria não cobre.
- **dia/hora inválidos**: não há parâmetro de data/hora nas funções exibidas.
- **tamanhos negativos**: não há parâmetro de tamanho com sinal; `size` é `size_t`. Um valor negativo convertido pelo chamador vira tamanho gigante; o módulo não detecta a origem, apenas falha na leitura.
- **overflow**: presente em `object_pool_init`, `object_create` e `class_table_load`.

---

## 2. Bugs concretos, cenário de gatilho e correção mínima

### Bug 1 — `object_create` não valida `object_id` contra os 12 slots

**Cenário de gatilho:** `object_create(pool, 999)` cria objeto com id inválido; o pool aceita e o id inválido propaga para `object_get_id`.

**Correção mínima:**

```c
Object *object_create(ObjectPool *pool, uint32_t object_id) {
    if (!pool) return NULL;
    if (object_id >= 12u) return NULL;

    /* Expand pool if needed */
    if (pool->count >= pool->capacity) {
        uint32_t new_capacity;
        if (pool->capacity == 0) {
            new_capacity = 16u;
        } else if (pool->capacity > UINT32_MAX / 2u) {
            return NULL;
        } else {
            new_capacity = pool->capacity * 2u;
        }

        size_t new_size = (size_t)new_capacity * sizeof(Object);
        if (new_size / sizeof(Object) != new_capacity) return NULL;

        Object *new_objects = (Object *)realloc(pool->objects, new_size);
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
```

### Bug 2 — Overflow na duplicação de capacidade do pool

**Cenário de gatilho:** pool com `capacity` alto, por exemplo `0x80000000`, ao expandir executa `capacity * 2` com wraparound e aloca tamanho incorreto.

**Correção mínima:** incluída no Bug 1, com guardas:

```c
if (pool->capacity > UINT32_MAX / 2u) {
    return NULL;
}
...
size_t new_size = (size_t)new_capacity * sizeof(Object);
if (new_size / sizeof(Object) != new_capacity) return NULL;
```

### Bug 3 — Overflow em `object_pool_init`

**Cenário de gatilho:** `object_pool_init(pool, UINT32_MAX)` passa valor extremo para `calloc`, com risco de wraparound ou falha não controlada.

**Correção mínima:**

```c
void object_pool_init(ObjectPool *pool, uint32_t initial_capacity) {
    if (!pool) return;

    pool->count = 0;
    pool->capacity = 0;
    pool->objects = NULL;

    if (initial_capacity == 0) return;

    if (initial_capacity > (uint32_t)(SIZE_MAX / sizeof(Object))) return;

    pool->objects = (Object *)calloc(initial_capacity, sizeof(Object));
    if (!pool->objects) return;

    pool->capacity = initial_capacity;
}
```

### Bug 4 — Overflow acumulado em `class_table_load`

**Cenário de gatilho:** arquivo com dois registros cujos `file_offset` são `0x80000000`; a soma excede `UINT32_MAX` e gera offset incorreto para `fseek`.

**Correção mínima:**

```c
/* dentro de class_table_load, após alocar records */
uint32_t cumulative_offset = 0;
for (uint32_t i = 0; i < count; i++) {
    if (fread(&table->records[i], sizeof(ClassRecord), 1,
              table->file_handle) != 1) {
        class_table_unload(table);
        return false;
    }

    if (table->records[i].file_offset > UINT32_MAX - cumulative_offset) {
        class_table_unload(table);
        return false;
    }

    cumulative_offset += table->records[i].file_offset;
    table->records[i].file_offset = cumulative_offset;
}
```

Também é recomendável validar a alocação antes de ler:

```c
if (count > SIZE_MAX / sizeof(ClassRecord)) {
    fclose(table->file_handle);
    table->file_handle = NULL;
    table->record_count = 0;
    return false;
}
```

### Bug 5 — `class_table_select` retorna sucesso em tabela vazia

**Cenário de gatilho:** tabela com `record_count == 0`, chamada `class_table_select(&table, 0)` retorna `true`, define `state_flag = CLASS_STATE_SENTINEL` e não possui registro válido.

**Correção mínima:**

```c
bool class_table_select(ClassTable *table, uint32_t index) {
    if (!table || !table->file_handle) return false;
    if (table->record_count == 0) return false;

    if (index >= table->record_count) {
        index = table->record_count - 1;
    }

    table->selected_index = index;
    table->active_index = index;
    table->state_flag = CLASS_STATE_SENTINEL;
    table->aux_state = 0;

    if (index < table->record_count) {
        uint32_t offset = table->records[index].file_offset;
        fseek(table->file_handle, offset, SEEK_SET);
    }

    return true;
}
```

### Bug 6 — `class_table_read_record` aceita `size == 0` como sucesso

**Cenário de gatilho:** chamada com `size = 0` retorna `true` sem ler nada, mascarando erro do chamador.

**Correção mínima:**

```c
bool class_table_read_record(ClassTable *table, void *buffer, size_t size) {
    if (!table || !table->file_handle || !buffer) return false;
    if (size == 0) return false;

    return fread(buffer, 1, size, table->file_handle) == size;
}
```

---

## 3. Teste headless para `--selftest`

Arquivo sugerido: `tests/object_selftest.c`

```c
#include "object.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s\n", (msg)); \
        failures++; \
    } \
} while (0)

static void test_object_id_range(void) {
    ObjectPool pool;
    object_pool_init(&pool, 4);

    CHECK(object_create(&pool, 12u) == NULL, "id 12 deve ser rejeitado");
    CHECK(object_create(&pool, 100u) == NULL, "id 100 deve ser rejeitado");

    Object *obj = object_create(&pool, 0u);
    CHECK(obj != NULL, "id 0 deve ser aceito");
    if (obj) CHECK(obj->object_id == 0u, "id armazenado incorreto");

    object_pool_shutdown(&pool);
}

static void test_pool_init_overflow(void) {
    ObjectPool pool;
    object_pool_init(&pool, UINT32_MAX);

    CHECK(pool.objects == NULL, "capacity extrema nao deve alocar");
    CHECK(pool.capacity == 0u, "capacity deve permanecer 0");

    object_pool_shutdown(&pool);
}

static void test_object_create_overflow_guard(void) {
    ObjectPool pool;
    memset(&pool, 0, sizeof(pool));
    pool.capacity = 0x80000000u;
    pool.count = pool.capacity;
    pool.objects = NULL;

    CHECK(object_create(&pool, 0u) == NULL,
          "expansao com overflow deve retornar NULL");
}

static void test_class_table_overflow(void) {
    const char *filename = "object_selftest_overflow.bin";
    FILE *f = fopen(filename, "wb");
    CHECK(f != NULL, "nao foi possivel criar arquivo de teste");
    if (!f) return;

    uint32_t count = 2u;
    fwrite(&count, sizeof(count), 1, f);

    ClassRecord rec[2];
    memset(rec, 0, sizeof(rec));
    rec[0].file_offset = 0x80000000u;
    rec[1].file_offset = 0x80000000u;
    fwrite(rec, sizeof(ClassRecord), 2, f);
    fclose(f);

    ClassTable table;
    memset(&table, 0, sizeof(table));
    CHECK(!class_table_load(&table, filename),
          "offset acumulado com overflow deve falhar");

    class_table_unload(&table);
    remove(filename);
}

static void test_class_table_empty_select(void) {
    const char *filename = "object_selftest_empty.bin";
    FILE *f = fopen(filename, "wb");
    CHECK(f != NULL, "nao foi possivel criar arquivo vazio de teste");
    if (!f) return;

    uint32_t count = 0u;
    fwrite(&count, sizeof(count), 1, f);
    fclose(f);

    ClassTable table;
    memset(&table, 0, sizeof(table));
    CHECK(class_table_load(&table, filename),
          "tabela com count 0