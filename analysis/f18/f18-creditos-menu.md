# Relatório final — item `creditos-menu`

## 1. Bug/lacuna concreta nos artefatos fornecidos

Não há bug concreto reproduzível nos headers fornecidos (`src/credits_scroll.h`, `src/credits.h`): as declarações, a ordem de dependência das funções `static inline` e os limites observados na análise são consistentes com a API documentada.

Lacuna concreta, porém, é de **integração/teste de regressão**: o header declara `credits_scroll_selftest(void)`, mas não foi fornecido um corpo verificável no trecho atual. A ligação real em `menu.c` não pode ser patchada de forma cirúrgica porque o código atual de `menu.c` não foi fornecido; qualquer referência a `Menu_CreditsLoop`, `Render_CreditsLine`, etc. seria inferência (inferência).

## 2. Patch cirúrgico (regressão) — `src/credits_scroll.c`

Substituir/aplicar o corpo abaixo em `credits_scroll_selftest` (se já existir, substituir apenas o corpo; não duplicar símbodo).

```c
#include <stdio.h>

#include "credits_scroll.h"

int credits_scroll_selftest(void) {
    int failures = 0;
    int offset;

    /* Clamp básico e bordas. */
    if (credits_scroll_clamp_offset(4, 11) != 0) {
        failures++;
    }
    if (credits_scroll_clamp_offset(1, 12) != 1) {
        failures++;
    }
    if (credits_scroll_clamp_offset(100, 50) != 39) {
        failures++;
    }
    if (credits_scroll_clamp_offset(5, -1) != 0) {
        failures++;
    }

    /* Indicadores de próxima/anterior página. */
    if (!credits_scroll_has_next(0, 12)) {
        failures++;
    }
    if (credits_scroll_has_next(1, 12)) {
        failures++;
    }
    if (credits_scroll_has_prev(0)) {
        failures++;
    }
    if (!credits_scroll_has_prev(1)) {
        failures++;
    }

    /* Paginação. */
    if (credits_scroll_page_down(0, 23) != 11) {
        failures++;
    }
    if (credits_scroll_page_down(11, 23) != 12) {
        failures++;
    }
    if (credits_scroll_page_up(12, 23) != 1) {
        failures++;
    }

    /* handle_key: seta para baixo. */
    offset = 0;
    if (!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12) || offset != 1) {
        failures++;
    }
    if (credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12) || offset != 1) {
        failures++;
    }

    /* handle_key: page down integrado. */
    offset = 0;
    if (!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 23) || offset != 11) {
        failures++;
    }

    if (failures == 0) {
        (void)fprintf(stdout, "credits_scroll selftest: PASS\n");
    } else {
        (void)fprintf(stderr, "credits_scroll selftest: FAIL (%d)\n", failures);
    }

    return failures;
}
```

## 3. Critério de aceite

- Compilação com `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl`.
- `credits_scroll_selftest()` retorna `0` e imprime `credits_scroll selftest: PASS`.
- Nenhuma string de tela nova foi introduzida; apenas APIs já declaradas em `credits_scroll.h` foram usadas.