# frente 25 - status-lines-validacao (nemotron)

TAREFA: auditar status_lines: tempo restante negativo, buffer curto, NULL.

---

### Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **UB em `clamp100` com NaN/Inf** | `needs->fun = NAN` ou `INFINITY` -> cast para `int` é UB, valor indeterminado vaza para `snprintf("%d")`. | Incluir `<math.h>` e tratar NaN/Inf no início de `clamp100`. |
| **`snprintf` com `format` NULL** | `menu_get_string(459-464)` retorna `NULL` (tabela de strings não carregada/corrompida) -> crash imediato. | Verificar retorno de `menu_get_string`; *fallback* seguro (`"%d"` / `"%d:%02d"`). |

---

### Correções Prontas para Colar (`src/status_lines.c`)

```c
/* --- Topo do arquivo: adicionar include --- */
#include <math.h>  /* isnan, isinf */

/* --- Substituir clamp100 --- */
static int clamp100(float v) {
    if (isnan(v) || isinf(v)) return 0;
    int n = (int)(v + 0.5f);
    return n < 0 ? 0 : (n > 100 ? 100 : n);
}

/* --- Substituir status_lines_format --- */
void status_lines_format(StatusLines *out, const Needs *needs,
                         int seconds_remaining) {
    if (!out || !needs) return;
    int values[5] = {
        clamp100(needs->acceptance),
        clamp100(needs->fun),
        clamp100(needs->sleep),
        clamp100(needs->hunger),
        clamp100(needs->hygiene),
    };
    for (int i = 0; i < 5; i++) {
        const char *fmt = menu_get_string(459 + i);
        if (!fmt) fmt = "%d";
        snprintf(out->line[i], STATUS_LINE_MAX, fmt, values[i]);
    }
    if (seconds_remaining < 0) seconds_remaining = 0;
    const char *fmt_time = menu_get_string(464);
    if (!fmt_time) fmt_time = "%d:%02d";
    snprintf(out->line[5], STATUS_LINE_MAX, fmt_time,
             seconds_remaining / 60, seconds_remaining % 60);
}
```

---

### Teste Headless Atualizado (`status_lines_selftest`)

```c
/* --- Dentro de status_lines_selftest, adicionar no topo --- */
#include <math.h>  /* NAN, INFINITY */

/* --- Substituir o corpo da função status_lines_selftest --- */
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
    /* Novos testes: NaN/Inf não crasham e clampam para 0 */
    n.acceptance = NAN; n.fun = INFINITY; n.sleep = -INFINITY;
    n.hunger = 1.0f/0.0f; n.hygiene = 0.0f/0.0f;
    status_lines_format(&s, &n, 0);
    CHK(strstr(s.line[0], " 0") != NULL || strstr(s.line[0], ": 0") != NULL);
    CHK(strstr(s.line[1], " 0") != NULL || strstr(s.line[1], ": 0") != NULL);
    CHK(strstr(s.line[2], " 0") != NULL || strstr(s.line[2], ": 0") != NULL);
    CHK(strstr(s.line[3], " 0") != NULL || strstr(s.line[3], ": 0") != NULL);
    CHK(strstr(s.line[4], " 0") != NULL || strstr(s.line[4], ": 0") != NULL);
    /* NULL pointers não travam */
    status_lines_format(NULL, &n, 0);
    status_lines_format(&s, NULL, 0);
#undef CHK
    printf("status_lines_selftest: %s (%d falhas)\n",
           failures ? "FAIL" : "PASS", failures);
    return failures;
}
```
