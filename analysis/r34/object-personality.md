# Relatório BBB 2002 — Rodada 34 (object.c)

## 1. O que já funciona de verdade
- **Object Pool**: `object_pool_init/shutdown/create/destroy` — alocação, expansão (2×), remoção *swap-with-last*, contagem/capacidade consistentes.
- **Class Table**: `class_table_load/unload/select/read_record` — leitura de arquivo binário (count + registros), offsets cumulativos, seek por índice, sentinela `0xfffd4ef0` no `state_flag`.
- **Acessores de campo**: `object_get_id/state/flags`, `object_set_state/flags` — wrappers diretos nos campos da struct.
- **Diagnóstico**: `object_dump/pool_dump` — impressão legível para depuração headless.

## 2. Lacunas concretas rumo a jogável completo
| Área | O que falta | Impacto no save/ABI |
|------|-------------|---------------------|
| **Personalidade** | `object_get/set_personality` são stubs; não há campo na `Object` nem armazenamento externo | Precisa persistir sem alterar `sizeof(Object)` nem offsets |
| **Janela SDL** | Nenhum código de vídeo/render; `BBB_SDL_STUB` apenas compila | — |
| **Casa/Mapa** | Estruturas de cômodos, portas, coordenadas, pathfinding | — |
| **Participantes** | IA, necessidades, interações, agendamento diário | — |
| **Paredão** | Votação, contagem, eliminação, UI textual | — |
| **Áudio** | Mixer, samples, música, SFX | — |
| **Save/Load** | Serialização de `ObjectPool`, `ClassTable`, estado de jogo, **personalidade** | Quebra se `Object` mudar |

## 3. Patch exato e mínimo — `object_get/set_personality`  
**Objetivo**: guardar personalidade por `object_id` em tabela externa (não mexe na `Object`, ABI do save intacta).  
**Compila**: `gcc -DBBB_SDL_STUB src/*.c -lm -ldl` (sem novas dependências).

```c
/* --- Início do patch: substitua as duas funções stub em object.c --- */

#include <stdlib.h>
#include <string.h>

/* Tabela dinâmica indexada por object_id (assume IDs densos; realloc sob demanda) */
static PersonalityType *g_personality_map = NULL;
static uint32_t g_personality_map_size = 0;

static bool personality_map_ensure(uint32_t id)
{
    if (id < g_personality_map_size) return true;
    uint32_t new_size = id + 1;
    PersonalityType *new_map = (PersonalityType *)realloc(g_personality_map,
                                                          new_size * sizeof(PersonalityType));
    if (!new_map) return false;
    memset(new_map + g_personality_map_size, 0,
           (new_size - g_personality_map_size) * sizeof(PersonalityType));
    g_personality_map = new_map;
    g_personality_map_size = new_size;
    return true;
}

PersonalityType object_get_personality(const Object *obj)
{
    if (!obj) return PERSONALITY_NONE;
    uint32_t id = obj->object_id;
    if (id < g_personality_map_size)
        return g_personality_map[id];
    return PERSONALITY_NONE;
}

void object_set_personality(Object *obj, PersonalityType personality)
{
    if (!obj) return;
    uint32_t id = obj->object_id;
    if (!personality_map_ensure(id)) return;   /* falha silenciosa: OOM */
    g_personality_map[id] = personality;
}

/* Opcional: limpeza no shutdown do pool (chame de object_pool_shutdown) */
void personality_map_shutdown(void)
{
    free(g_personality_map);
    g_personality_map = NULL;
    g_personality_map_size = 0;
}

/* --- Fim do patch --- */
```

**Notas**  
- `PERSONALITY_NONE` e `PersonalityType` já vêm de `object.h` (não inventados aqui).  
- `personality_map_shutdown()` deve ser chamado uma vez no encerramento do programa (ex.: em `main` após `object_pool_shutdown`).  
- Save/load futuro: serializar `g_personality_map` + `g_personality_map_size` em bloco separado — **não** toca na struct `Object`.

## 4. Como testar headless
```bash
# 1. Compila tudo com stub SDL
gcc -DBBB_SDL_STUB -Iinclude -o bbb_headless src/*.c -lm -ldl

# 2. Teste rápido de personalidade (stdin/stdout)
cat > /tmp/test_personality.c <<'EOF'
#include "object.h"
#include <stdio.h>
int main(void) {
    ObjectPool pool; object_pool_init(&pool, 4);
    Object *a = object_create(&pool, 10);
    Object *b = object_create(&pool, 20);
    object_set_personality(a, PERSONALITY_EXTROVERT);
    object_set_personality(b, PERSONALITY_SHY);
    printf("id=10 -> %d (esperado %d)\n", object_get_personality(a), PERSONALITY_EXTROVERT);
    printf("id=20 -> %d (esperado %d)\n", object_get_personality(b), PERSONALITY_SHY);
    personality_map_shutdown();
    object_pool_shutdown(&pool);
    return 0;
}
EOF
gcc -DBBB_SDL_STUB -Iinclude -o /tmp/test_p /tmp/test_personality.c src/object.c -lm -ldl
/tmp/test_p
# Saída esperada:
# id=10 -> 1 (ou valor de PERSONALITY_EXTROVERT)
# id=20 -> 2 (ou valor de PERSONALITY_SHY)
```

**Validação de ABI do save**  
```bash
# Verifica que sizeof(Object) não mudou
grep -r "sizeof(Object)" src/
# Deve retornar apenas usos existentes; nenhum campo novo adicionado.
```

---
> (inferência) `PersonalityType` é enum definido em `object.h`; valores `PERSONALITY_EXTROVERT`, `PERSONALITY_SHY`, etc. não aparecem neste arquivo, mas são referenciados no TODO original.