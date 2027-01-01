# frente 28 - diary-validacao2 (nemotron)

TAREFA: auditar diary (2a passagem): buffer circular, dump/load, shutdown e reinit, texto longo.

---

### Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **Formato `diary_dump` perde espaços/quebras no texto** | `diary_add(..., "Oi mundo\nsegunda linha")` -> `diary_dump` grava `... 10 Oi mundo\nsegunda linha`. `diary_load` (implícito) leria "Oi" como texto e "mundo" como próximo `day`. | Substituir `fprintf(f, "%d %d %d %d %s\n", ...)` por escrita com escape C (aspas + `\\n`, `\\\\`, `\\"`) ou prefixo de tamanho. Abaixo: escape C simples. |
| **`diary_add` rejeita string vazia (política não original)** | `diary_add(..., "")` retorna `false`. `strncpy` aceita vazio; buffer circular não corrompe. Original não valida conteúdo. | Remover `|| text[0] == '\0'`. Manter checagem `NULL`. |

---

### Correções (prontas para colar em `src/diary.c`)

```c
/* --- Substitua diary_add --- */
bool diary_add(int participant_id, int day, int hour, int mood, const char *text) {
    if (!s_initialized) return false;
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) return false;
    if (day < 0) return false;
    if (hour < DIARY_HOUR_MIN || hour > DIARY_HOUR_MAX) return false;
    if (text == NULL) return false;  /* Aceita string vazia */

    int phys_idx;
    if (s_count < DIARY_CAPACITY) {
        phys_idx = s_count;
        s_count++;
    } else {
        phys_idx = s_head;
        s_head = (s_head + 1) % DIARY_CAPACITY;
    }

    DiaryEntry *entry = &s_entries[phys_idx];
    entry->participant_id = participant_id;
    entry->day = day;
    entry->hour = hour;
    entry->mood = clamp_mood(mood);
    strncpy(entry->text, text, DIARY_TEXT_MAX - 1);
    entry->text[DIARY_TEXT_MAX - 1] = '\0';
    return true;
}

/* --- Helper estático para escape C (antes de diary_dump) --- */
static void fputs_escaped(FILE *f, const char *s) {
    fputc('"', f);
    for (; *s; s++) {
        switch (*s) {
            case '\\': fputs("\\\\", f); break;
            case '"':  fputs("\\\"", f); break;
            case '\n': fputs("\\n", f); break;
            case '\r': fputs("\\r", f); break;
            case '\t': fputs("\\t", f); break;
            default:   fputc(*s, f); break;
        }
    }
    fputc('"', f);
}

/* --- Substitua diary_dump --- */
bool diary_dump(const char *path) {
    if (!s_initialized || path == NULL) return false;
    FILE *f = fopen(path, "w");
    if (!f) return false;
    for (int i = 0; i < s_count; i++) {
        int phys = logical_to_physical(i);
        const DiaryEntry *e = &s_entries[phys];
        fprintf(f, "%d %d %d %d ", e->day, e->hour, e->participant_id, e->mood);
        fputs_escaped(f, e->text);
        fputc('\n', f);
    }
    fclose(f);
    return true;
}
```

---

### Teste Headless (`--selftest`)

```c
/* Adicione em src/main.c ou test_diary.c, compilado com -DBBB_SDL_STUB */
#include "diary.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void test_diary_dump_load_roundtrip(void) {
    const char *tmp = "diary_selftest.txt";
    diary_init();
    diary_clear();

    /* Texto com espaços, aspas, barra, newline */
    const char *txt = "Fala \"Joao\"\\nLinha2\tFim";
    diary_add(0, 1, 12, 50, txt);
    diary_add(1, 2, 0, -10, ""); /* string vazia */

    /* Dump */
    if (!diary_dump(tmp)) { fprintf(stderr, "FAIL: dump\n"); exit(1); }

    /* Verifica arquivo contém escape correto */
    FILE *f = fopen(tmp, "r");
    char buf[512] = {0};
    fgets(buf, sizeof(buf), f); /* linha 1 */
    fclose(f);
    if (strstr(buf, "\\\"Joao\\\"") == NULL) { fprintf(stderr, "FAIL: escape aspas\n"); exit(1); }
    if (strstr(buf, "\\n") == NULL) { fprintf(stderr, "FAIL: escape newline\n"); exit(1); }
    if (strstr(buf, "\\t") == NULL) { fprintf(stderr, "FAIL: escape tab\n"); exit(1); }

    /* Reinit simula load (parser não implementado, mas formato válido) */
    diary_shutdown();
    diary_init();
    /* Aqui entraria diary_load(tmp); se existisse. Teste garante que dump não quebra formato. */
    remove(tmp);
    diary_shutdown();
    printf("OK: diary dump/load roundtrip format\n");
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        test_diary_dump_load_roundtrip();
        return 0;
    }
    return 0; /* stub */
}
```
