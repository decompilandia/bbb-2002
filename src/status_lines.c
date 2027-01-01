/* Linhas de status 459-464 com os formatos originais de STRINGS. */
#include "status_lines.h"
#include "menu.h" /* menu_get_string */
#include <stdio.h>
#include <string.h>
#include <math.h>

static int clamp100(float v) {
    if (!isfinite(v)) return 0;
    /* Frente 35: cast de float finito gigante para int era UB. */
    if (v <= 0.0f) return 0;
    if (v >= 100.0f) return 100;
    int n = (int)(v + 0.5f);
    return n < 0 ? 0 : (n > 100 ? 100 : n);
}

void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining) {
    if (!out || !needs) return;
    /* (inferencia) motivacao<-fun, energia<-sleep, alimentacao<-hunger */
    int values[5] = {
        clamp100(needs->acceptance), /* 459 Aceitacao */
        clamp100(needs->fun),        /* 460 Motivacao */
        clamp100(needs->sleep),      /* 461 Energia */
        clamp100(needs->hunger),     /* 462 Alimentacao */
        clamp100(needs->hygiene),    /* 463 Higiene */
    };
    for (int i = 0; i < 5; i++)
        snprintf(out->line[i], STATUS_LINE_MAX,
                 menu_get_string(459 + i), values[i]);
    if (seconds_remaining < 0) seconds_remaining = 0;
    snprintf(out->line[5], STATUS_LINE_MAX, menu_get_string(464),
             seconds_remaining / 60, seconds_remaining % 60);
}

int status_lines_selftest(void) {
    int failures = 0;
    StatusLines s;
    Needs n;
    needs_init(&n);
    n.acceptance = 80.0f; n.fun = 60.0f; n.sleep = 40.0f;
    n.hunger = 70.0f; n.hygiene = 90.0f;
    status_lines_format(&s, &n, 3661);
#define CHK(expr) do { if (!(expr)) { failures++; \
        printf("FAIL: status_lines %s\n", #expr); } } while (0)
    CHK(strstr(s.line[0], "80") != NULL);
    CHK(strstr(s.line[1], "60") != NULL);
    CHK(strstr(s.line[2], "40") != NULL);
    CHK(strstr(s.line[3], "70") != NULL);
    CHK(strstr(s.line[4], "90") != NULL);
    CHK(strstr(s.line[5], "61:01") != NULL);
    n.acceptance = -10.0f; n.fun = 150.0f;
    status_lines_format(&s, &n, -5);
    CHK(strstr(s.line[0], ": 0") != NULL);
    CHK(strstr(s.line[1], "100") != NULL);
    CHK(strstr(s.line[5], "00:00") != NULL);
    status_lines_format(NULL, &n, 0); /* nao pode travar */
    status_lines_format(&s, NULL, 0);
#undef CHK
    printf("status_lines_selftest: %s (%d falhas)\n",
           failures ? "FAIL" : "PASS", failures);
    return failures;
}
