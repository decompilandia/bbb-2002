#ifndef BBB_STATUS_LINES_H
#define BBB_STATUS_LINES_H

#include "needs.h"

/* Linhas de status do participante: STRINGS 459-464 (formatos originais
 * com %d). Mapeamento (inferencia): motivacao<-fun, energia<-sleep,
 * alimentacao<-hunger; aceitacao e higiene diretos. */
#define STATUS_LINES_COUNT 6
#define STATUS_LINE_MAX 64

typedef struct {
    char line[STATUS_LINES_COUNT][STATUS_LINE_MAX];
} StatusLines;

void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining);
int status_lines_selftest(void);

#endif
