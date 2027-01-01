## Diagnóstico

**Arquivo:linha** - `src/object.c:169-182` - Duas funções de personalidade são stubs que ignoram parâmetros e retornam/fazem nada. O `Object` tem 16 bytes fixos (4×uint32_t) conforme descompilação; não há campo dedicado a personalidade. O campo `flags` (uint32_t) é o único local viável para armazenar sem quebrar layout binário. O enum `PersonalityType` tem 3 valores (0..2) → cabe em 2 bits.

**Risco**: `relations`/`autonomy` (não fornecidos mas declarados no header) chamam esses getters/setters; stubs quebram lógica de comportamento.

**Decisão**: Implementar usando bits 0-1 de `flags` (mask `0x3`). Não criar APIs novas; não alterar struct.

---

## Patch (pronto para colar em `src/object.c`)

```c
/* --- INÍCIO DO PATCH: substitua linhas 169-182 (bloco Personality Operations) --- */

/* Personality bitmask/shift stored in Object.flags (bits 0-1) */
#define OBJ_PERSONALITY_MASK  0x3u
#define OBJ_PERSONALITY_SHIFT 0u

PersonalityType object_get_personality(const Object *obj) {
    if (!obj) return PERSONALITY_NONE;
    return (PersonalityType)((obj->flags >> OBJ_PERSONALITY_SHIFT) & OBJ_PERSONALITY_MASK);
}

void object_set_personality(Object *obj, PersonalityType personality) {
    if (!obj) return;
    obj->flags = (obj->flags & ~(OBJ_PERSONALITY_MASK << OBJ_PERSONALITY_SHIFT)) |
                 ((personality & OBJ_PERSONALITY_MASK) << OBJ_PERSONALITY_SHIFT);
}

/* --- FIM DO PATCH --- */
```

---

## Teste headless (selftest)

```bash
# Compila
gcc -DBBB_SDL_STUB -I./src src/*.c -o /tmp/bbb -lm -ldl

# Teste rápido inline (pode colar em main.c temporário ou rodar via gdb)
/tmp/bbb <<'EOF'
# Se o binário tiver shell/teste interno, use; caso contrário, crie test_obj.c:
EOF

# test_obj.c (compile e rode separado)
cat > /tmp/test_obj.c <<'C'
#include "object.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    ObjectPool pool = {0};
    object_pool_init(&pool, 4);

    Object *o = object_create(&pool, 42);
    assert(o != NULL);
    assert(object_get_personality(o) == PERSONALITY_NONE);

    object_set_personality(o, PERSONALITY_FAIRY);
    assert(object_get_personality(o) == PERSONALITY_FAIRY);

    object_set_personality(o, PERSONALITY_WITCH);
    assert(object_get_personality(o) == PERSONALITY_WITCH);

    /* flags não deve vazar outros bits */
    object_set_flags(o, 0xFFFFFFFC);
    object_set_personality(o, PERSONALITY_FAIRY);
    assert((object_get_flags(o) & ~0x3u) == 0xFFFFFFFCu);
    assert(object_get_personality(o) == PERSONALITY_FAIRY);

    object_destroy(&pool, o);
    object_pool_shutdown(&pool);
    puts("object_personality OK");
    return 0;
}
C
gcc -DBBB_SDL_STUB -I./src /tmp/test_obj.c src/object.c -o /tmp/test_obj -lm -ldl && /tmp/test_obj
```

**Critério de sucesso**: programa imprime `object_personality OK` e retorna 0.