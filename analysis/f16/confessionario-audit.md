## Auditoria (inferência)

- O único texto original ligado ao Confessionário é STRINGS ID 413 (`"Falar com o Público"`); não há prosa de diário no DAT, então `DiaryEntry.text` deve guardar esse texto original, não texto inventado.
- Falta ligar a ação 413 ao fluxo: ao executar a ação do hotspot/FSM `CONFESS`, chamar `confessional_record`/`confessional_on_action`.
- Falta persistência: `diary` não é salvo/carregado em `simulation_save`/`simulation_load`.
- Falta validação/teste de round-trip e limites de hora/capacidade.

## Onde colar (máx. 10 linhas)

1. `src/diary.h`: adicionar `#include <stdio.h>`, `diary_save`, `diary_load`, `diary_selftest`.
2. `src/confessional.h`: adicionar `confessional_on_action`, `confessional_selftest`.
3. Acrescentar as funções abaixo ao final de `src/diary.c` e `src/confessional.c`.
4. Em `src/simulation.c`: `#include "diary.h"`; em `simulation_save` chamar `diary_save(fp)`; em `simulation_load` chamar `diary_clear(); diary_load(fp);`.
5. No ponto da ação 413 (house_objects/autonomy, inferência): `confessional_on_action(participant, 413, day, hour, mood);`.

## Código

```c
/* src/diary.h: adicionar */
#include <stdio.h>
bool diary_save(FILE *fp);
bool diary_load(FILE *fp);
int diary_selftest(void);
```

```c
/* src/confessional.h: adicionar */
bool confessional_on_action(int participant_id, int action_id, int day, int hour, int mood);
int confessional_selftest(void);
```

```c
/* Acrescentar ao final de src/diary.c */
#include <stdio.h>
#include <string.h>

bool diary_save(FILE *fp) {
    if (!fp) return false;
    int n = diary_count();
    if (fwrite(&n, sizeof n, 1, fp) != 1) return false;
    for (int i = 0; i < n; i++) {
        const DiaryEntry *e = diary_get(i);
        if (!e || fwrite(e, sizeof *e, 1, fp) != 1) return false;
    }
    return true;
}

bool diary_load(FILE *fp) {
    if (!fp) return false;
    int n;
    if (fread(&n, sizeof n, 1, fp) != 1) return false;
    if (n < 0 || n > DIARY_CAPACITY) return false;
    diary_clear();
    for (int i = 0; i < n; i++) {
        DiaryEntry e;
        if (fread(&e, sizeof e, 1, fp) != 1) { diary_clear(); return false; }
        e.text[DIARY_TEXT_MAX - 1] = '\0';
        if (!diary_add(e.participant_id, e.day, e.hour, e.mood, e.text)) {
            diary_clear();
            return false;
        }
    }
    return true;
}

int diary_selftest(void) {
    int failures = 0;
    diary_init();
    diary_clear();
    if (diary_count() != 0) failures++;
    if (!diary_add(1, 2, 3, 4, "abc")) failures++;
    if (diary_count() != 1) failures++;
    const DiaryEntry *e = diary_get(0);
    if (!e || e->participant_id != 1 || e->day != 2 || e->hour != 3 || e->mood != 4 || strcmp(e->text, "abc") != 0) failures++;
    if (diary_count_for(1) != 1 || diary_count_for(2) != 0) failures++;
    const DiaryEntry *l = diary_last_for(1);
    if (!l || l->day != 2) failures++;
    const DiaryEntry *f = diary_find_last(1, 2);
    if (!f || f->hour != 3) failures++;
    if (diary_add(1, 2, DIARY_HOUR_MAX + 1, 4, "x")) failures++;

    FILE *fp = tmpfile();
    if (!fp) failures++;
    else {
        if (!diary_save(fp)) failures++;
        rewind(fp);
        diary_clear();
        if (!diary_load(fp)) failures++;
        if (diary_count() != 1) failures++;
        fclose(fp);
    }

    const char *path = "/tmp/bbb-diary-selftest.txt";
    if (!diary_dump(path)) failures++;
    else {
        FILE *f2 = fopen(path, "rb");
        if (!f2) failures++;
        else {
            fseek(f2, 0, SEEK_END);
            if (ftell(f2) <= 0) failures++;
            fclose(f2);
            remove(path);
        }
    }
    diary_clear();
    printf("diary_selftest: %s\n", failures ? "FAIL" : "PASS");
    return failures;
}
```

```c
/* Acrescentar ao final de src/confessional.c */
#include "diary.h"
#include <string.h>

bool confessional_on_action(int participant_id, int action_id, int day, int hour, int mood) {
    if (action_id != CONFESSIONAL_STRING_ID) return false;
    return confessional_record(participant_id, day, hour, mood);
}

int confessional_selftest(void) {
    int failures = 0;
    const char *text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (!text || strcmp(text, "Falar com o Público") != 0) failures++;
    if (confessional_text_for_action(999999) != NULL) failures++;

    diary_clear();
    if (!confessional_record(7, 1, 2, 3)) failures++;
    if (diary_count() != 1) failures++;
    const DiaryEntry *e = diary_get(0);
    if (!e || e->participant_id != 7 || e->day != 1 || e->hour != 2 || e->mood != 3 || !text || strcmp(e->text, text) != 0) failures++;

    if (!confessional_on_action(8, CONFESSIONAL_STRING_ID, 4, 5, 6)) failures++;
    if (confessional_on_action(8, 123, 4, 5, 6)) failures++;
    if (diary_count() != 2) failures++;

    diary_clear();
    printf("confessional_selftest: %s\n", failures ? "FAIL" : "PASS");
    return failures;
}
```

```c
/* Em src/simulation.c: adicionar include e chamadas */
#include "diary.h"

/* dentro de simulation_save, antes de retornar: */
diary_save(fp);

/* dentro de simulation_load, apos limpar estado: */
diary_clear();
diary_load(fp);
```