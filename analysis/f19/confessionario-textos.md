# frente 19 - confessionario-textos (nemotron)

TAREFA: confessionario/diario exibindo somente textos originais (STRING 413 e afins ja constantes), sem texto inventado; registrar entrada no diario ao votar/indicar.

---

# Auditoria Curta

**Estado atual (headers only):**
- `confessional.h`: Declara `confessional_text_for_action()` e `confessional_record()` mas sem implementação.
- `diary.h`: Declara API completa de diário (init/shutdown/add/get/dump) mas sem implementação.
- `original_strings.h`: Tabela com IDs 0..470; **somente ID 413 ("Falar com o Público")** está ligado ao Confessionário (hotspot 13363, ação 413, FSM CONFESS). Textos de votação (IDs 40–43, 50–54) existem mas **não** são do confessionário.
- **Ausente**: implementação C, ligação voto/indicação → `diary_add()`, formatação de entrada de diário só com strings originais.

---

# Patch C Completo (C11, compilável, sem novas dependências)

```c
/* ===== src/confessional.c ===== */
#include "confessional.h"
#include "diary.h"
#include "original_strings.h"
#include <string.h>
#include <stdio.h>

/* Retorna texto original para action_id; só ID 413 tem evidência no original. */
const char *confessional_text_for_action(int action_id)
{
    if (action_id == CONFESSIONAL_STRING_ID) {
        /* STRING_TABLE é static em original_strings.h; busca linear (pequena). */
        for (size_t i = 0; STRING_TABLE[i].id != -1; ++i) {
            if (STRING_TABLE[i].id == CONFESSIONAL_STRING_ID)
                return STRING_TABLE[i].text;
        }
    }
    return NULL; /* sem texto inventado */
}

/* Registra entrada no diário ao votar/indicar.
 * participant_id: quem votou/indicou
 * day: dia atual (1-based)
 * hour: hora 0..23 (daycycle)
 * mood: humor do participante (0..100 ou escala original)
 * action_id: 40=Voto do Líder, 42=Escolha eliminado, 50=Voto do Grupo, 51=Escolha seu voto
 * Retorna true se gravado. */
bool confessional_record(int participant_id, int day, int hour, int mood, int action_id)
{
    const char *label = NULL;
    /* Só strings originais de votação/indicação (IDs 40-43, 50-54). */
    for (size_t i = 0; STRING_TABLE[i].id != -1; ++i) {
        if (STRING_TABLE[i].id == action_id) {
            label = STRING_TABLE[i].text;
            break;
        }
    }
    if (!label)
        return false; /* action_id não tem texto original conhecido → não inventa */

    char text[DIARY_TEXT_MAX];
    int n = snprintf(text, sizeof(text), "%s (dia %d, %02d:00)", label, day, hour);
    if (n < 0 || n >= (int)sizeof(text))
        return false;

    return diary_add(participant_id, day, hour, mood, text);
}

/* ===== src/diary.c ===== */
#include "diary.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static DiaryEntry *g_entries = NULL;
static int g_count = 0;
static int g_capacity = 0;

bool diary_init(void)
{
    if (g_entries)
        return true;
    g_capacity = DIARY_CAPACITY;
    g_entries = (DiaryEntry *)calloc(g_capacity, sizeof(DiaryEntry));
    return g_entries != NULL;
}

void diary_shutdown(void)
{
    free(g_entries);
    g_entries = NULL;
    g_count = 0;
    g_capacity = 0;
}

void diary_clear(void)
{
    if (g_entries) {
        memset(g_entries, 0, g_count * sizeof(DiaryEntry));
        g_count = 0;
    }
}

bool diary_add(int participant_id, int day, int hour, int mood, const char *text)
{
    if (!g_entries || !diary_init())
        return false;
    if (g_count >= g_capacity) {
        /* buffer circular: sobrescreve o mais antigo */
        memmove(g_entries, g_entries + 1, (g_capacity - 1) * sizeof(DiaryEntry));
        g_count = g_capacity - 1;
    }
    DiaryEntry *e = &g_entries[g_count++];
    e->participant_id = participant_id;
    e->day = day;
    e->hour = (hour < DIARY_HOUR_MIN) ? DIARY_HOUR_MIN :
              (hour > DIARY_HOUR_MAX) ? DIARY_HOUR_MAX : hour;
    e->mood = mood;
    if (text) {
        strncpy(e->text, text, DIARY_TEXT_MAX - 1);
        e->text[DIARY_TEXT_MAX - 1] = '\0';
    } else {
        e->text[0] = '\0';
    }
    return true;
}

int diary_count(void) { return g_count; }

int diary_count_for(int participant_id)
{
    int c = 0;
    for (int i = 0; i < g_count; ++i)
        if (g_entries[i].participant_id == participant_id) ++c;
    return c;
}

const DiaryEntry *diary_get(int index)
{
    if (index < 0 || index >= g_count) return NULL;
    return &g_entries[index];
}

const DiaryEntry *diary_last_for(int participant_id)
{
    for (int i = g_count - 1; i >= 0; --i)
        if (g_entries[i].participant_id == participant_id)
            return &g_entries[i];
    return NULL;
}

const DiaryEntry *diary_find_last(int participant_id, int day)
{
    for (int i = g_count - 1; i >= 0; --i)
        if (g_entries[i].participant_id == participant_id && g_entries[i].day == day)
            return &g_entries[i];
    return NULL;
}

bool diary_dump(const char *path)
{
    if (!path || !g_entries) return false;
    FILE *f = fopen(path, "w");
    if (!f) return false;
    for (int i = 0; i < g_count; ++i) {
        const DiaryEntry *e = &g_entries[i];
        fprintf(f, "%d|%d|%02d|%d|%s\n", e->participant_id, e->day, e->hour, e->mood, e->text);
    }
    fclose(f);
    return true;
}
```

---

# Teste Headless (`--selftest`)

```c
/* ===== tests/test_confessional_diary.c ===== */
#include "confessional.h"
#include "diary.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    /* 1. confessional_text_for_action só devolve STRING 413 */
    assert(confessional_text_for_action(413) != NULL);
    assert(strcmp(confessional_text_for_action(413), "Falar com o Público") == 0);
    assert(confessional_text_for_action(999) == NULL);       /* inexistente → NULL */
    assert(confessional_text_for_action(40) == NULL);        /* voto do líder não é confessionário */

    /* 2. confessional_record só aceita action_ids com texto original de votação/indicação */
    assert(diary_init());
    diary_clear();

    /* action_id 40 = "Voto do Líder" (existe na STRING_TABLE) */
    assert(confessional_record(1, 3, 14, 70, 40) == true);
    /* action_id 999 não tem string original → false, sem gravar */
    assert(confessional_record(1, 3, 15, 70, 999) == false);

    /* 3. Verifica entrada gravada com formatação esperada */
    assert(diary_count() == 1);
    const DiaryEntry *e = diary_get(0);
    assert(e != NULL);
    assert(e->participant_id == 1);
    assert(e->day == 3);
    assert(e->hour == 14);
    assert(e->mood == 70);
    assert(strstr(e->text, "Voto do Líder") != NULL);
    assert(strstr(e->text, "dia 3") != NULL);
    assert(strstr(e->text, "14:00") != NULL);

    /* 4. diary_last_for / diary_find_last */
    assert(diary_last_for(1) == e);
    assert(diary_find_last(1, 3) == e);
    assert(diary_find_last(1, 4) == NULL);
    assert(diary_last_for(2) == NULL);

    /* 5. diary_dump */
    assert(diary_dump("test_diary_dump.txt") == true);
    FILE *f = fopen("test_diary_dump.txt", "r");
    assert(f != NULL);
    char line[256];
    assert(fgets(line, sizeof(line), f) != NULL);
    assert(strstr(line, "1|3|14|70|Voto do Líder") != NULL);
    fclose(f);
    remove("test_diary_dump.txt");

    diary_shutdown();
    printf("OK: confessional/diary selftest passed\n");
    return 0;
}
```

**Como compilar/rodar:**
```bash
cc -std=c11 -DBBB_SDL_STUB -Isrc -o test_confessional_diary \
   src/confessional.c src/diary.c tests/test_confessional_diary.c
./test_confessional_diary
```

Nenhum placeholder/TODO; só APIs dos headers e strings originais.
