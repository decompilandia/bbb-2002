# Auditoria de `src/object.c` (BBB 2002)

## (A) Correções seguras implementáveis já

1. **`object_pool_init` (~linhas 17-30)**  
   **Cenário que quebra:** `initial_capacity` muito grande faz `initial_capacity * sizeof(Object)` exceder o espaço endereçável na implementação de `calloc`, com falha/alocação inválida.  
   **Correção mínima:**
   ```c
   if (initial_capacity > 0) {
       if (initial_capacity > (size_t)-1 / sizeof(Object)) {
           pool->capacity = 0;
           pool->objects = NULL;
           return;
       }
       pool->objects = calloc(initial_capacity, sizeof(Object));
       if (!pool->objects) pool->capacity = 0;
   }
   ```

2. **`object_create` (~linhas 43-63)**  
   **Cenário que quebra:** `pool->capacity * 2` pode estourar `uint32_t`; depois `new_capacity * sizeof(Object)` pode estourar `size_t`; também estado inconsistente com `count > capacity` pode indexar fora da alocação.  
   **Correção mínima:**
   ```c
   if (!pool) return NULL;
   if (pool->count > pool->capacity) return NULL;
   if (pool->count >= pool->capacity) {
       uint32_t new_capacity;
       if (pool->capacity == 0) {
           new_capacity = 16;
       } else {
           if (pool->capacity > UINT32_MAX / 2) return NULL;
           new_capacity = pool->capacity * 2;
       }
       if (new_capacity > (size_t)-1 / sizeof(Object)) return NULL;
       Object *new_objects = realloc(pool->objects, new_capacity * sizeof(Object));
       if (!new_objects) return NULL;
       pool->objects = new_objects;
       pool->capacity = new_capacity;
   }
   ```

3. **`object_destroy` (~linhas 65-79)**  
   **Cenário que quebra:** se `pool->objects == NULL` com `count > 0`, ou `count > capacity`, o laço dereferencia ponteiro inválido/fora da alocação.  
   **Correção mínima:**
   ```c
   if (!pool || !obj || pool->count == 0 || !pool->objects ||
       pool->count > pool->capacity) return;
   ```

4. **`object_pool_dump` (~linhas finais, loop sobre `count`)**  
   **Cenário que quebra:** mesmo problema de estado inconsistente: `count > capacity` ou `objects == NULL` com `count > 0` causa leitura fora da alocação.  
   **Correção mínima:**
   ```c
   if (!pool->objects || pool->count > pool->capacity) {
       printf("[ObjectPool invalid]\n");
       return;
   }
   ```

5. **`class_table_load` (~linhas 85-128)**  
   **Cenário que quebra:** `count` pode ser grande o suficiente para fazer `count * sizeof(ClassRecord)` exceder o espaço endereçável em `calloc`; `cumulative_offset += file_offset` pode estourar `uint32_t`, gerando offset inválido aceito como válido.  
   **Correção mínima:**
   ```c
   if (count > (size_t)-1 / sizeof(ClassRecord)) {
       fclose(table->file_handle);
       table->file_handle = NULL;
       table->record_count = 0;
       return false;
   }
   ...
   uint32_t next_offset = cumulative_offset + table->records[i].file_offset;
   if (next_offset < cumulative_offset) {
       class_table_unload(table);
       return false;
   }
   cumulative_offset = next_offset;
   table->records[i].file_offset = cumulative_offset;
   ```

6. **`class_table_select` (~linhas 147-167)**  
   **Cenário que quebra:** se `record_count > 0` mas `records == NULL` por estado corrompido, o acesso `table->records[index]` é inválido.  
   **Correção mínima:**
   ```c
   if (table->record_count > 0 && !table->records) return false;
   ```

## (B) Hipóteses sem evidência

1. **`class_table_select` com `record_count == 0`**  
   O código atual clampa `index` para `0`, grava `selected_index/active_index = 0`, seta `state_flag = CLASS_STATE_SENTINEL` e não busca offset.  
   **Hipótese:** o original pode recusar seleção quando não há registros, em vez de criar estado ativo sem registro. Não há evidência suficiente no trecho para mudar a regra.

2. **`fseek` ignorado em `class_table_select`**  
   O retorno de `fseek` não é verificado.  
   **Hipótese:** o original pode tratar falha de seek como erro e retornar `false`; mas o decompilado fornecido não mostra essa verificação.

3. **`class_table_load` sem limite de `count` além de alocação**  
   Não há validação de quantidade máxima de registros.  
   **Hipótese:** pode existir limite de domínio no original, mas não está evidenciado no código fornecido; não deve ser inventado.

4. **Validação de IDs em 12 slots / dia / hora**  
   O arquivo fornecido não contém campos ou funções de dia/hora nem validação de IDs contra 12 slots.  
   **Hipótese:** essas regras podem existir em outro módulo ou no header não fornecido; não é possível auditar com segurança apenas em `src/object.c`.

5. **`object_destroy` não valida se `obj` pertence ao pool**  
   A função apenas compara endereço.  
   **Hipótese:** o original pode exigir pertencimento e retornar erro; mas o comportamento atual de no-op para ponteiro não encontrado pode ser intencional.

6. **`object_set_personality` com `PersonalityType` sem sinal**  
   A comparação `personality < 0` é inócua se o tipo for sem sinal.  
   **Hipótese:** se o tipo original for assinado, a guarda é necessária; se for sem sinal, é redundante, mas não é bug de segurança.