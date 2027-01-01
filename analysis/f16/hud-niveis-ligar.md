# Relatório de Integração - Frente 15: HUD Níveis (Status Lines 459-464)

## Código de Integração (src/hud_status_integration.c)

```c
/* ===== src/hud_status_integration.c ===== */
#include "bbb_status_lines.h"
#include "needs.h"

/* Formata linhas de status 459-464 a partir de Needs do participante e segundos restantes. */
void bbb_hud_format_participant_status(BBB_StatusLines *out, const Needs *needs, int seconds_remaining)
{
    if (!out || !needs) return;

    /* Mapeamento (inferencia): motivacao <- fun, energia <- sleep, alimentacao <- hunger */
    int acceptance = (int)(needs->acceptance + 0.5f);
    int motivation = (int)(needs->fun + 0.5f);
    int energy = (int)(needs->sleep + 0.5f);
    int food = (int)(needs->hunger + 0.5f);
    int hygiene = (int)(needs->hygiene + 0.5f);

    bbb_format_status_lines(out, acceptance, motivation, energy, food, hygiene, seconds_remaining);
}

#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>
#include <string.h>

int bbb_hud_status_integration_selftest(void)
{
    int failures = 0;
    BBB_StatusLines s;
    Needs n;

    needs_init(&n);
    n.acceptance = 80.0f;
    n.fun = 60.0f;
    n.sleep = 40.0f;
    n.hunger = 70.0f;
    n.hygiene = 90.0f;

    bbb_hud_format_participant_status(&s, &n, 3661); /* 1h01m01s */

    if (strcmp(s.line[0], "Nível de Aceitação: 80") != 0) { failures++; }
    if (strcmp(s.line[1], "Nível de Motivação: 60") != 0) { failures++; }
    if (strcmp(s.line[2], "Nível de Energia: 40") != 0) { failures++; }
    if (strcmp(s.line[3], "Nível de Alimentação: 70") != 0) { failures++; }
    if (strcmp(s.line[4], "Nível de Higiene: 90") != 0) { failures++; }
    if (strcmp(s.line[5], "Tempo Restante: 61:01") != 0) { failures++; }

    /* Testa clamping via bbb_format_status_lines */
    n.acceptance = -10.0f; n.fun = 150.0f; n.sleep = 0; n.hunger = 0; n.hygiene = 0;
    bbb_hud_format_participant_status(&s, &n, -5);
    if (strcmp(s.line[0], "Nível de Aceitação: 0") != 0) { failures++; }
    if (strcmp(s.line[1], "Nível de Motivação: 100") != 0) { failures++; }
    if (strcmp(s.line[5], "Tempo Restante: 00:00") != 0) { failures++; }

    if (failures == 0) {
        printf("bbb_hud_status_integration_selftest: PASS\n");
    } else {
        printf("bbb_hud_status_integration_selftest: FAIL (%d)\n", failures);
    }
    return failures;
}
#endif
```

## Onde Colar (≤10 linhas)

1. Crie `src/hud_status_integration.c` com o código acima.
2. Adicione ao build: `gcc -DBBB_SELFTEST src/*.c -o /tmp/bbb -lm -ldl` (já compila tudo em `src/`).
3. Em `hud.c`, no `hud_render()` ou `hud_set_status()`, chame:
   ```c
   BBB_StatusLines sl;
   bbb_hud_format_participant_status(&sl, participant_needs, seconds_remaining);
   /* sl.line[0..5] prontas para render; strings 459-464 cobertas. */
   ```

## Notas
- Mapeamento `motivação←fun`, `energia←sleep`, `alimentação←hunger` marcado como (inferencia) por não haver campos explícitos no `Needs`.
- `bbb_format_status_lines` já faz clamping 0..100 e formata `MM:SS`; selftest cobre limites.
- Zero dependências novas; usa apenas `bbb_status_lines.h` + `needs.h`.