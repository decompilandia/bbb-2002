# frente 27 - talk-validacao (nemotron)

TAREFA: auditar talk: ids fora dos slots, topico invalido, NULL.

---

### Tabela de Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
|-----|---------|---------------------|
| **`g_string_count` superconta IDs duplicados** | `[STRINGS]` contém múltiplos registros com mesmo `id` (ex.: atualizações). O loop incrementa `g_string_count` mesmo se `g_strings[id]` já existe. | Em `load_strings()`, mover incremento para dentro do bloco de alocação bem-sucedida: |
| **`talk_select_frame_at` aceita offset negativo** | Chamada com `frame_offset < 0` promove para `uint32_t` grande, causa *wrap* em `first_frame + off` e retorna frame inválido (negativo). | No início de `talk_select_frame_at`: `if (frame_offset < 0) return -1;` |
| **`talk_pick_group` viola contrato para `group_count <= 12`** | Spec: "random group in `[12, group_count)`, -1 if unavailable". Código cai para `[0, group_count)` se `group_count <= 12`. | Substituir lógica por: `if (g_group_count <= 12) return -1; uint32_t base = 12; ...` |

---

### Correções no `src/talk.c` (prontas para colar)

```c
/* --- load_strings: fix g_string_count duplicate counting --- */
static bool load_strings(void)
{
    uint32_t size = 0;
    uint8_t *buf = read_section("[STRINGS]", &size);
    if (!buf)
        return false;
    if (size < 12) {
        free(buf);
        return false;
    }
    uint32_t count = le32(buf);
    uint32_t slots = le32(buf + 4);
    uint32_t blob_size = le32(buf + 8);
    if (count > TALK_MAX_STRINGS || slots > TALK_MAX_STRINGS ||
        (uint64_t)12 + (uint64_t)count * 12 + blob_size > size) {
        free(buf);
        return false;
    }
    const uint8_t *blob = buf + 12 + (size_t)count * 12;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *rec = buf + 12 + (size_t)i * 12;
        uint32_t id = le32(rec);
        uint32_t off = le32(rec + 4);
        uint32_t len = le32(rec + 8);
        if (id >= TALK_MAX_STRINGS || (uint64_t)off + len > blob_size)
            continue;
        if (!g_strings[id]) {
            g_strings[id] = to_utf8(blob + off, len);
            if (g_strings[id])
                g_string_count++;
        }
    }
    free(buf);
    return true;
}

/* --- talk_select_frame_at: reject negative offset --- */
int talk_select_frame_at(int group, int frame_offset)
{
    if (group < 0 || (uint32_t)group >= g_group_count)
        return -1;
    if (frame_offset < 0)                 /* <-- NOVO */
        return -1;
    const TalkGroup *g = &g_groups[group];
    if (!g->frame_count)
        return -1;
    uint32_t off = (uint32_t)frame_offset % g->frame_count;
    g_last_frame[group] = (int)(g->first_frame + off);
    return g_last_frame[group];
}

/* --- talk_pick_group: honor [12, group_count) contract --- */
int talk_pick_group(void)
{
    if (!g_group_count)
        return -1;
    if (g_group_count <= 12)              /* <-- NOVO: indisponível */
        return -1;
    uint32_t base = 12u;
    uint32_t span = g_group_count - base;
    return (int)(base + (uint32_t)rand() % span);
}
```

---

### Teste Headless `--selftest` (colar em `src/selftest.c` ou similar)

```c
#include "talk.h"
#include <assert.h>
#include <stdio.h>

void talk_selftest(void)
{
    /* Requer BBB.DAT válido (24 grupos, 236 frames) ou stub headless que o forneça */
    assert(talk_init() && "talk_init falhou");

    /* 1. talk_select_frame_at com offset negativo deve retornar -1 */
    int frame = talk_select_frame_at(12, -1);
    assert(frame == -1 && "talk_select_frame_at(-1) != -1");

    frame = talk_select_frame_at(12, -100);
    assert(frame == -1 && "talk_select_frame_at(-100) != -1");

    /* 2. talk_pick_group só retorna [12, 23] com 24 grupos */
    for (int i = 0; i < 5000; i++) {
        int g = talk_pick_group();
        assert(g >= 12 && g < 24 && "talk_pick_group fora de [12, group_count)");
    }

    /* 3. talk_string_count == número de strings não-NULL (IDs únicos) */
    int counted = 0;
    for (int i = 0; i < 4096; i++)       /* TALK_MAX_STRINGS */
        if (talk_string(i))
            counted++;
    assert(counted == talk_string_count() && "talk_string_count diverge de ponteiros válidos");

    talk_shutdown();
    puts("talk_selftest: OK");
}
```

**Como rodar:** Compilar com `-DBBB_SDL_STUB -DSELFTEST` e chamar `talk_selftest()` no `main` antes do loop principal. O teste valida as 3 correções acima sem dependências gráficas.
