# frente 15 - hud-niveis (beam)

TAREFA: strings 459-463 sao niveis (Aceitacao/Motivacao/Energia/Alimentacao/Higiene) e 464 Tempo Restante. Entregue funcao C pura que formata essas linhas a partir de valores 0..100 e segundos restantes, + selftest. Sem render.

---

```c
/* ===== src/bbb_status_lines.h ===== */
#ifndef BBB_STATUS_LINES_H
#define BBB_STATUS_LINES_H

#include <stddef.h>

#define BBB_STATUS_LINE_COUNT 6
#define BBB_STATUS_LINE_CAP   96

typedef struct {
    char line[BBB_STATUS_LINE_COUNT][BBB_STATUS_LINE_CAP];
} BBB_StatusLines;

/* Formata as linhas 459-464 a partir de valores 0..100 e segundos restantes. */
void bbb_format_status_lines(BBB_StatusLines *out,
                             int acceptance,
                             int motivation,
                             int energy,
                             int food,
                             int hygiene,
                             int seconds_remaining);

#endif /* BBB_STATUS_LINES_H */


/* ===== src/bbb_status_lines.c ===== */
#include "bbb_status_lines.h"

#include <stdio.h>
#include <string.h>

void bbb_format_status_lines(BBB_StatusLines *out,
                             int acceptance,
                             int motivation,
                             int energy,
                             int food,
                             int hygiene,
                             int seconds_remaining)
{
    static const char *const level_fmt[5] = {
        "Nível de Aceitação: %d",
        "Nível de Motivação: %d",
        "Nível de Energia: %d",
        "Nível de Alimentação: %d",
        "Nível de Higiene: %d"
    };

    const int values[5] = { acceptance, motivation, energy, food, hygiene };
    int i;

    if (out == NULL) {
        return;
    }

    for (i = 0; i < 5; ++i) {
        int v = values[i];
        if (v < 0) {
            v = 0;
        } else if (v > 100) {
            v = 100;
        }
        snprintf(out->line[i], BBB_STATUS_LINE_CAP, level_fmt[i], v);
    }

    if (seconds_remaining < 0) {
        seconds_remaining = 0;
    }
    snprintf(out->line[5], BBB_STATUS_LINE_CAP, "Tempo Restante: %02d:%02d",
             seconds_remaining / 60, seconds_remaining % 60);
}

/* ===== selftest (compile with -DBBB_SELFTEST) ===== */
#ifdef BBB_SELFTEST
#include <assert.h>

int main(void)
{
    BBB_StatusLines s;

    bbb_format_status_lines(&s, 100, 50, 0, 25, 75, 125);
    assert(strcmp(s.line[0], "Nível de Aceitação: 100") == 0);
    assert(strcmp(s.line[1], "Nível de Motivação: 50") == 0);
    assert(strcmp(s.line[2], "Nível de Energia: 0") == 0);
    assert(strcmp(s.line[3], "Nível de Alimentação: 25") == 0);
    assert(strcmp(s.line[4], "Nível de Higiene: 75") == 0);
    assert(strcmp(s.line[5], "Tempo Restante: 02:05") == 0);

    bbb_format_status_lines(&s, -1, 101, 0, 0, 0, -3);
    assert(strcmp(s.line[0], "Nível de Aceitação: 0") == 0);
    assert(strcmp(s.line[1], "Nível de Motivação: 100") == 0);
    assert(strcmp(s.line[5], "Tempo Restante: 00:00") == 0);

    return 0;
}
#endif

/*
Integracao (max. 10 linhas):
#include "bbb_status_lines.h"
BBB_StatusLines sl;
bbb_format_status_lines(&sl, (int)needs.acceptance, motivacao, energia,
                        (int)needs.hunger, (int)needs.hygiene, segundos_restantes);
// sl.line[0..5] contem as linhas formatadas; nenhum render e feito aqui.
*/
```
