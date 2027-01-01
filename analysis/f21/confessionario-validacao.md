# frente 21 - confessionario-validacao (beam)

TAREFA: validar participant_id/day/hour/mood ao registrar confissao no diario, recusando entrada invalida; texto continua somente o original. Patch + teste.

---

## Auditoria curta (segundo os headers)

- Evidenciado: `DIARY_HOUR_MIN`, `DIARY_HOUR_MAX`, `DIARY_CAPACITY`, `DIARY_TEXT_MAX`, estrutura `DiaryEntry`, APIs de diário e `CONFESSIONAL_STRING_ID = 413`.
- `confessional_text_for_action(int)` e `confessional_record(...)` são a superfície natural para fixar o texto original e validar antes de `diary_add`.
- Não evidenciado nos headers: quantidade/IDs válidos de participantes, intervalo válido de `day`, enum/faixa válida de `mood`, tabela real de strings do DAT e se `diary_add` já valida. Por isso o patch não inventa limites superiores nem enum de humor; valida o que é evidenciado (`hour`) e invariantes não-negativos básicos, documentando essa lacuna.

## Patch C

```c
#include "confessional.h"
#include "diary.h"

#include <string.h>

#define CONFESSIONAL_ORIGINAL_TEXT "Falar com o Público"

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
    /* O header nao define enum/faixa de humor; valida apenas o invariante
     * nao-negativo. Se o projeto tiver enum de humor, substitua aqui. */
    return mood >= 0;
}

const char *confessional_text_for_action(int action_id)
{
    if (action_id != CONFESSIONAL_STRING_ID) {
        return NULL;
    }
    return CONFESSIONAL_ORIGINAL_TEXT;
}

bool confessional_record(int participant_id, int day, int hour, int mood)
{
    const char *text;

    if (!confessional_valid_participant_id(participant_id) ||
        !confessional_valid_day(day) ||
        !confessional_valid_hour(hour) ||
        !confessional_valid_mood(mood)) {
        return false;
    }

    text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL || strlen(text) >= DIARY_TEXT_MAX) {
        return false;
    }

    /* Texto continua somente o original associado ao Confessionario. */
    return diary_add(participant_id, day, hour, mood, text);
}

int confessional_selftest(void)
{
    const DiaryEntry *entry;

    if (!diary_init()) {
        return 1;
    }
    diary_clear();

    if (!confessional_record(0, 1, 12, 1)) {
        diary_shutdown();
        return 2;
    }
    if (diary_count() != 1) {
        diary_shutdown();
        return 3;
    }

    entry = diary_last_for(0);
    if (entry == NULL ||
        entry->participant_id != 0 ||
        entry->day != 1 ||
        entry->hour != 12 ||
        entry->mood != 1 ||
        strcmp(entry->text, CONFESSIONAL_ORIGINAL_TEXT) != 0) {
        diary_shutdown();
        return 4;
    }

    /* Entradas invalidas devem ser recusadas e nao alterar o diario. */
    if (confessional_record(-1, 1, 12, 1)) {
        diary_shutdown();
        return 5;
    }
    if (confessional_record(0, -1, 12, 1)) {
        diary_shutdown();
        return 6;
    }
    if (confessional_record(0, 1, DIARY_HOUR_MAX + 1, 1)) {
        diary_shutdown();
        return 7;
    }
    if (confessional_record(0, 1, 12, -1)) {
        diary_shutdown();
        return 8;
    }
    if (diary_count() != 1) {
        diary_shutdown();
        return 9;
    }

    if (confessional_text_for_action(0) != NULL) {
        diary_shutdown();
        return 10;
    }

    diary_shutdown();
    return 0;
}
```

## Teste headless para `--selftest`

Chame a função abaixo no caminho de `--selftest` do executável stub:

```c
if (confessional_selftest() != 0) {
    fprintf(stderr, "FAIL: confessional_selftest\n");
    return 1;
}
fprintf(stdout, "PASS: confessional_selftest\n");
```

O teste prova o item: registra uma confissão válida com o texto original `"Falar com o Público"`, confere os campos armazenados e recusa `participant_id`, `day`, `hour` e `mood` inválidos sem alterar a contagem do diário.
