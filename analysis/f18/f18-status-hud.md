# Relatório — ITEM: status-hud

## 1. Lacuna concreta encontrada

`src/status_lines.h` não inclui `menu.h`, embora a implementação de `status_lines_format` precise de `menu_get_string` (ids 459–464). Nos trechos fornecidos, o header atual tem apenas `#include "needs.h"`.

- Arquivo/linha: `src/status_lines.h:4` (bloco de includes; falta `#include "menu.h"` após `#include "needs.h"`).

Além disso, não há implementação de `src/status_lines.c` nos trechos fornecidos (inferência); entrego abaixo implementação completa e compatível com os headers dados.

## 2. Patch cirúrgico — header

```c
/* src/status_lines.h */
#ifndef BBB_STATUS_LINES_H
#define BBB_STATUS_LINES_H

#include "needs.h"
#include "menu.h"   /* ADICIONADO: menu_get_string (STRINGS 459-464) */

#define STATUS_LINES_COUNT 6
#define STATUS_LINE_MAX 64

typedef struct {
    char line[STATUS_LINES_COUNT][STATUS_LINE_MAX];
} StatusLines;

void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining);
int status_lines_selftest(void);

#endif
```

## 3. Patch cirúrgico — implementação

```c
/* src/status_lines.c */
#include "status_lines.h"

#include <stdio.h>
#include <string.h>

static int clamp_need(float v)
{
    if (v < 0.0f) v = 0.0f;
    else if (v > 100.0f) v = 100.0f;
    return (int)(v + 0.5f);
}

void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining)
{
    Needs src;
    const char *fmt;
    int i;
    int values[5];
    int mins;
    int secs;

    if (out == NULL) return;

    if (needs != NULL) {
        src = *needs;
    } else {
        memset(&src, 0, sizeof(src));
    }

    if (seconds_remaining < 0) seconds_remaining = 0;

    values[0] = clamp_need(src.acceptance); /* 459 Aceitação */
    values[1] = clamp_need(src.fun);        /* 460 Motivação (inferência) */
    values[2] = clamp_need(src.sleep);      /* 461 Energia (inferência) */
    values[3] = clamp_need(src.hunger);     /* 462 Alimentação (inferência) */
    values[4] = clamp_need(src.hygiene);    /* 463 Higiene */

    for (i = 0; i < 5; i++) {
        fmt = menu_get_string(459 + i);
        if (fmt != NULL) {
            snprintf(out->line[i], STATUS_LINE_MAX, fmt, values[i]);
        } else {
            out->line[i][0] = '\0';
        }
    }

    mins = seconds_remaining / 60;
    secs = seconds_remaining % 60;

    fmt = menu_get_string(464); /* 464 Tempo Restante */
    if (fmt != NULL) {
        snprintf(out->line[5], STATUS_LINE_MAX, fmt, mins, secs);
    } else {
        out->line[5][0] = '\0';
    }
}

int status_lines_selftest(void)
{
    int failures = 0;
    StatusLines sl;
    Needs n;

    needs_init(&n);
    n.acceptance = 80.0f;
    n.fun = 60.0f;
    n.sleep = 40.0f;
    n.hunger = 70.0f;
    n.hygiene = 90.0f;

    status_lines_format(&sl, &n, 3661);

    if (strstr(sl.line[0], "80") == NULL) failures++;
    if (strstr(sl.line[1], "60") == NULL) failures++;
    if (strstr(sl.line[2], "40") == NULL) failures++;
    if (strstr(sl.line[3], "70") == NULL) failures++;
    if (strstr(sl.line[4], "90") == NULL) failures++;
    if (strstr(sl.line[5], "61:01") == NULL) failures++;

    needs_init(&n);
    n.acceptance = -10.0f;
    n.fun = 150.0f;

    status_lines_format(&sl, &n, -5);

    if (strstr(sl.line[0], "0") == NULL) failures++;
    if (strstr(sl.line[1], "100") == NULL) failures++;
    if (strstr(sl.line[5], "00:00") == NULL) failures++;

    /* Robustez: não deve travar com ponteiros nulos. */
    status_lines_format(NULL, &n, 0);
    status_lines_format(&sl, NULL, 0);

    return failures;
}
```

## 4. Observações de compatibilidade

- Usa apenas APIs dos headers fornecidos (`needs.h`, `menu.h`, `status_lines.h`) e C padrão.
- Não aloca memória; `StatusLines` permanece na stack do chamador.
- Tempo negativo é convertido para `0`.
- Necessidades são clampadas para `0..100`.
- Strings de tela vêm exclusivamente de `menu_get_string(459..464)`; nenhum texto fixo de HUD foi inventado.
- Mapeamento `motivação<-fun`, `energia<-sleep`, `alimentação<-hunger` está marcado como inferência, conforme análise.

## 5. Como validar

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

O selftest embutido retorna `0` em caso de PASS. Se o harness do projeto chamar `status_lines_selftest()`, o resultado esperado é `0` falhas.