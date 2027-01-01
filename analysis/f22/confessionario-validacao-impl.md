# frente 22 - confessionario-validacao-impl (beam)

TAREFA: implementar o gap f21: validar participant_id/day/hour/mood ao registrar confissao no diario, recusando entrada invalida; texto somente o original. Patch + teste.

---

## 1. Auditoria curta segundo os headers

Estado observável pelos headers:

- `diary.h` define capacidade fixa `DIARY_CAPACITY = 128`, limite de texto `DIARY_TEXT_MAX = 160` e faixa de hora `DIARY_HOUR_MIN = 0` / `DIARY_HOUR_MAX = 23`.
- `DiaryEntry` contém `participant_id`, `day`, `hour`, `mood` e `text[DIARY_TEXT_MAX]`.
- `confessional.h` define `CONFESSIONAL_STRING_ID = 413` e expõe `confessional_text_for_action()` e `confessional_record()`.
- O comentário do header identifica o texto original apenas como o rótulo `STRINGS ID 413 ("Falar com o Público")`; não há prosa de confissão/diário além desse rótulo.
- **Faltam nos headers, portanto não podem ser inventados com certeza:** quantidade/faixa válida de participantes, faixa válida de `day`, faixa/enum válido de `mood`, contrato de inicialização obrigatória para `diary_add`, e indicação de onde a validação deve ocorrer (`diary_add`, `confessional_record` ou ambos).
- Consequência: o patch valida `hour` com as constantes existentes; `participant_id`, `day` e `mood` recusam apenas valores negativos, sem inventar máximos; o texto é exatamente o rótulo original do ID 413.

## 2. Patch C completo

```c
/* src/diary.c */
#include "diary.h"

#include <stdio.h>
#include <string.h>

static DiaryEntry diary_entries[DIARY_CAPACITY];
static int diary_entry_count = 0;

static bool diary_valid_participant_id(int participant_id)
{
    return participant_id >= 0;
}

static bool diary_valid_day(int day)
{
    return day >= 0;
}

static bool diary_valid_hour(int hour)
{
    return hour >= DIARY_HOUR_MIN && hour <= DIARY_HOUR_MAX;
}

static bool diary_valid_mood(int mood)
{
    return mood >= 0;
}

bool diary_init(void)
{
    diary_clear();
    return true;
}

void diary_shutdown(void)
{
    diary_clear();
}

void diary_clear(void)
{
    memset(diary_entries, 0, sizeof(diary_entries));
    diary_entry_count = 0;
}

bool diary_add(int participant_id, int day, int hour, int mood, const char *text)
{
    size_t text_length;

    if (!diary_valid_participant_id(participant_id)) {
        return false;
    }
    if (!diary_valid_day(day)) {
        return false;
    }
    if (!diary_valid_hour(hour)) {
        return false;
    }
    if (!diary_valid_mood(mood)) {
        return false;
    }
    if (text == NULL) {
        return false;
    }

    text_length = strlen(text);
    if (text_length == 0 || text_length >= DIARY_TEXT_MAX) {
        return false;
    }
    if (diary_entry_count >= DIARY_CAPACITY) {
        return false;
    }

    diary_entries[diary_entry_count].participant_id = participant_id;
    diary_entries[diary_entry_count].day = day;
    diary_entries[diary_entry_count].hour = hour;
    diary_entries[diary_entry_count].mood = mood;
    strcpy(diary_entries[diary_entry_count].text, text);

    diary_entry_count++;
    return true;
}

int diary_count(void)
{
    return diary_entry_count;
}

int diary_count_for(int participant_id)
{
    int count = 0;
    int i;

    for (i = 0; i < diary_entry_count; i++) {
        if (diary_entries[i].participant_id == participant_id) {
            count++;
        }
    }
    return count;
}

const DiaryEntry *diary_get(int index)
{
    if (index < 0 || index >= diary_entry_count) {
        return NULL;
    }
    return &diary_entries[index];
}

const DiaryEntry *diary_last_for(int participant_id)
{
    int i;

    for (i = diary_entry_count - 1; i >= 0; i--) {
        if (diary_entries[i].participant_id == participant_id) {
            return &diary_entries[i];
        }
    }
    return NULL;
}

const DiaryEntry *diary_find_last(int participant_id, int day)
{
    int i;

    for (i = diary_entry_count - 1; i >= 0; i--) {
        if (diary_entries[i].participant_id == participant_id &&
            diary_entries[i].day == day) {
            return &diary_entries[i];
        }
    }
    return NULL;
}

bool diary_dump(const char *path)
{
    FILE *file;
    int i;

    if (path == NULL) {
        return false;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    for (i = 0; i < diary_entry_count; i++) {
        if (fprintf(file, "%d %d %d %d %s\n",
                    diary_entries[i].participant_id,
                    diary_entries[i].day,
                    diary_entries[i].hour,
                    diary_entries[i].mood,
                    diary_entries[i].text) < 0) {
            fclose(file);
            return false;
        }
    }

    if (fclose(file) != 0) {
        return false;
    }
    return true;
}

/* src/confessional.c */
#include "confessional.h"

#include "diary.h"

#include <string.h>

static bool confessional_valid_participant_id(int participant_id)
{
    return participant_id >= 0;
}

static bool confessional_valid_day(int day)
{
    return day >= 0;
}

static bool confessional_valid_hour(int hour)
{
    return hour >= DIARY_HOUR_MIN && hour <= DIARY_HOUR_MAX;
}

static bool confessional_valid_mood(int mood)
{
    return mood >= 0;
}

const char *confessional_text_for_action(int action_id)
{
    if (action_id != CONFESSIONAL_STRING_ID) {
        return NULL;
    }
    return "Falar com o Público";
}

bool confessional_record(int participant_id, int day, int hour, int mood)
{
    const char *text;

    if (!confessional_valid_participant_id(participant_id)) {
        return false;
    }
    if (!confessional_valid_day(day)) {
        return false;
    }
    if (!confessional_valid_hour(hour)) {
        return false;
    }
    if (!confessional_valid_mood(mood)) {
        return false;
    }

    text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL) {
        return false;
    }

    return diary_add(participant_id, day, hour, mood, text);
}
```

## 3. Teste headless curto para `--selftest`

```c
/* tests/confessional_selftest.c */
#include "confessional.h"
#include "diary.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static int confessional_selftest(void)
{
    const DiaryEntry *entry;

    assert(diary_init());

    assert(!confessional_record(-1, 0, 12, 0));
    assert(!confessional_record(0, -1, 12, 0));
    assert(!confessional_record(0, 0, 24, 0));
    assert(!confessional_record(0, 0, 12, -1));
    assert(diary_count() == 0);

    assert(confessional_record(0, 0, 12, 1));
    assert(diary_count() == 1);

    entry = diary_get(0);
    assert(entry != NULL);
    assert(entry->participant_id == 0);
    assert(entry->day == 0);
    assert(entry->hour == 12);
    assert(entry->mood == 1);
    assert(strcmp(entry->text, confessional_text_for_action(CONFESSIONAL_STRING_ID)) == 0);

    assert(confessional_text_for_action(999) == NULL);

    diary_shutdown();
    printf("confessional selftest: OK\n");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        return confessional_selftest();
    }
    return 0;
}
```
