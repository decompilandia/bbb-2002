# frente 27 - credits-scroll-validacao (beam)

TAREFA: auditar credits_scroll: velocidade/dt invalido, fim do scroll, NULL.

---

| Bug | Cenário | Correção mínima (C) |
|---|---|---|
| Overflow em `move_lines`/`page_up`/`page_down` | velocidade/dt inválido gera delta ou offset gigante; `offset ± delta/PAGE_LINES` estoura `int` e corrompe o clamp | somar/subtrair em `long long`, clampar, depois converter |
| Fim do scroll e `NULL` | sem bug concreto: `has_next` já trata o fim (`offset + 11 < total`); `handle_key` já retorna `false` para `offset == NULL` | nenhuma alteração |

Correção mínima para colar:

```c
int credits_scroll_move_lines(int offset, int delta, int total_lines) {
    long long pos = (long long)offset + (long long)delta;
    int max_offset = credits_scroll_max_offset(total_lines);
    if (pos < 0) pos = 0;
    if (pos > max_offset) pos = max_offset;
    return (int)pos;
}

int credits_scroll_page_up(int offset, int total_lines) {
    long long pos = (long long)offset - CREDITS_SCROLL_PAGE_LINES;
    int max_offset = credits_scroll_max_offset(total_lines);
    if (pos < 0) pos = 0;
    if (pos > max_offset) pos = max_offset;
    return (int)pos;
}

int credits_scroll_page_down(int offset, int total_lines) {
    long long pos = (long long)offset + CREDITS_SCROLL_PAGE_LINES;
    int max_offset = credits_scroll_max_offset(total_lines);
    if (pos < 0) pos = 0;
    if (pos > max_offset) pos = max_offset;
    return (int)pos;
}
```

Teste headless para `--selftest` (adicionar antes de `#undef CHECK`):

```c
#include <limits.h>

CHECK(credits_scroll_move_lines(INT_MAX, 1, 23) == 12);
CHECK(credits_scroll_move_lines(INT_MIN, -1, 23) == 0);
CHECK(credits_scroll_page_down(INT_MAX, 23) == 12);
CHECK(credits_scroll_page_up(INT_MIN, 23) == 0);
```
