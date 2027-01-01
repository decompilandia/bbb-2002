## `src/credits_scroll.h`

```c
#ifndef BBB_CREDITS_SCROLL_H
#define BBB_CREDITS_SCROLL_H

#include <stdbool.h>

#define CREDITS_SCROLL_PAGE_LINES 11

int credits_scroll_clamp_offset(int offset, int total_lines);
int credits_scroll_move_lines(int offset, int delta, int total_lines);
int credits_scroll_page_up(int offset, int total_lines);
int credits_scroll_page_down(int offset, int total_lines);

bool credits_scroll_has_prev(int offset);
bool credits_scroll_has_next(int offset, int total_lines);

static inline int credits_scroll_up(int offset, int total_lines) {
    return credits_scroll_move_lines(offset, -1, total_lines);
}

static inline int credits_scroll_down(int offset, int total_lines) {
    return credits_scroll_move_lines(offset, +1, total_lines);
}

static inline int credits_scroll_pgup(int offset, int total_lines) {
    return credits_scroll_page_up(offset, total_lines);
}

static inline int credits_scroll_pgdn(int offset, int total_lines) {
    return credits_scroll_page_down(offset, total_lines);
}

/* "<" = existe texto acima; ">" = existe texto abaixo. */
static inline bool credits_scroll_indicator_left_visible(int offset) {
    return credits_scroll_has_prev(offset);
}

static inline bool credits_scroll_indicator_right_visible(int offset, int total_lines) {
    return credits_scroll_has_next(offset, total_lines);
}

typedef enum {
    CREDITS_SCROLL_KEY_UP,
    CREDITS_SCROLL_KEY_DOWN,
    CREDITS_SCROLL_KEY_PAGE_UP,
    CREDITS_SCROLL_KEY_PAGE_DOWN
} CreditsScrollKey;

bool credits_scroll_handle_key(int *offset, CreditsScrollKey key, int total_lines);

int credits_scroll_selftest(void);

#endif /* BBB_CREDITS_SCROLL_H */
```

## `src/credits_scroll.c`

```c
#include "credits_scroll.h"

#include <stdio.h>

static int credits_scroll_safe_total(int total_lines) {
    return (total_lines < 0) ? 0 : total_lines;
}

static int credits_scroll_max_offset(int total_lines) {
    int total = credits_scroll_safe_total(total_lines);
    int max_offset = total - CREDITS_SCROLL_PAGE_LINES;
    return (max_offset < 0) ? 0 : max_offset;
}

int credits_scroll_clamp_offset(int offset, int total_lines) {
    int max_offset = credits_scroll_max_offset(total_lines);

    if (offset < 0) return 0;
    if (offset > max_offset) return max_offset;
    return offset;
}

int credits_scroll_move_lines(int offset, int delta, int total_lines) {
    return credits_scroll_clamp_offset(offset + delta, total_lines);
}

int credits_scroll_page_up(int offset, int total_lines) {
    return credits_scroll_clamp_offset(offset - CREDITS_SCROLL_PAGE_LINES, total_lines);
}

int credits_scroll_page_down(int offset, int total_lines) {
    return credits_scroll_clamp_offset(offset + CREDITS_SCROLL_PAGE_LINES, total_lines);
}

bool credits_scroll_has_prev(int offset) {
    return offset > 0;
}

bool credits_scroll_has_next(int offset, int total_lines) {
    int clamped = credits_scroll_clamp_offset(offset, total_lines);
    int total = credits_scroll_safe_total(total_lines);
    return (clamped + CREDITS_SCROLL_PAGE_LINES) < total;
}

bool credits_scroll_handle_key(int *offset, CreditsScrollKey key, int total_lines) {
    if (!offset) return false;

    int current = credits_scroll_clamp_offset(*offset, total_lines);
    int next = current;

    switch (key) {
        case CREDITS_SCROLL_KEY_UP:
            next = credits_scroll_move_lines(current, -1, total_lines);
            break;
        case CREDITS_SCROLL_KEY_DOWN:
            next = credits_scroll_move_lines(current, +1, total_lines);
            break;
        case CREDITS_SCROLL_KEY_PAGE_UP:
            next = credits_scroll_page_up(current, total_lines);
            break;
        case CREDITS_SCROLL_KEY_PAGE_DOWN:
            next = credits_scroll_page_down(current, total_lines);
            break;
        default:
            next = current;
            break;
    }

    *offset = next;
    return next != current;
}

int credits_scroll_selftest(void) {
    int failures = 0;

#define CHECK(cond) do { \
        if (!(cond)) { \
            ++failures; \
            (void)fprintf(stderr, "credits_scroll selftest FAIL: %s (line %d)\n", #cond, __LINE__); \
        } \
    } while (0)

    /* Lista vazia. */
    CHECK(credits_scroll_clamp_offset(-3, 0) == 0);
    CHECK(credits_scroll_clamp_offset(0, 0) == 0);
    CHECK(credits_scroll_clamp_offset(99, 0) == 0);
    CHECK(!credits_scroll_has_prev(0));
    CHECK(!credits_scroll_has_next(0, 0));
    CHECK(!credits_scroll_indicator_left_visible(0));
    CHECK(!credits_scroll_indicator_right_visible(0, 0));

    /* Exatamente uma pagina. */
    CHECK(credits_scroll_clamp_offset(4, 11) == 0);
    CHECK(!credits_scroll_has_next(0, 11));
    CHECK(credits_scroll_page_down(0, 11) == 0);
    CHECK(credits_scroll_page_up(0, 11) == 0);

    /* Um pouco mais que uma pagina. */
    CHECK(credits_scroll_clamp_offset(0, 12) == 0);
    CHECK(credits_scroll_clamp_offset(1, 12) == 1);
    CHECK(credits_scroll_clamp_offset(5, 12) == 1);
    CHECK(credits_scroll_has_next(0, 12));
    CHECK(!credits_scroll_has_next(1, 12));
    CHECK(!credits_scroll_has_prev(0));
    CHECK(credits_scroll_has_prev(1));

    /* Setas e clamp nas bordas. */
    CHECK(credits_scroll_move_lines(0, -1, 12) == 0);
    CHECK(credits_scroll_move_lines(0, 1, 12) == 1);
    CHECK(credits_scroll_move_lines(1, 1, 12) == 1);
    CHECK(credits_scroll_up(1, 12) == 0);
    CHECK(credits_scroll_down(0, 12) == 1);
    CHECK(credits_scroll_down(1, 12) == 1);

    /* PgUp/PgDn. */
    CHECK(credits_scroll_page_down(0, 23) == 11);
    CHECK(credits_scroll_has_next(11, 23));
    CHECK(credits_scroll_page_down(11, 23) == 12);
    CHECK(!credits_scroll_has_next(12, 23));
    CHECK(credits_scroll_page_up(12, 23) == 1);
    CHECK(credits_scroll_page_up(1, 23) == 0);
    CHECK(credits_scroll_page_up(0, 23) == 0);

    /* Indicadores. */
    CHECK(!credits_scroll_indicator_left_visible(0));
    CHECK(credits_scroll_indicator_left_visible(1));
    CHECK(credits_scroll_indicator_right_visible(0, 12));
    CHECK(!credits_scroll_indicator_right_visible(1, 12));

    /* Total invalido. */
    CHECK(credits_scroll_clamp_offset(5, -1) == 0);
    CHECK(!credits_scroll_has_next(0, -1));
    CHECK(credits_scroll_page_down(0, -1) == 0);
    CHECK(credits_scroll_page_up(5, -1) == 0);

    /* Offset grande. */
    CHECK(credits_scroll_clamp_offset(100, 50) == 39);
    CHECK(credits_scroll_has_next(38, 50));
    CHECK(!credits_scroll_has_next(39, 50));
    CHECK(credits_scroll_page_up(39, 50) == 28);

    /* Tratamento de tecla. */
    int offset = 0;
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12));
    CHECK(offset == 1);
    CHECK(!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12));
    CHECK(offset == 1);
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_UP, 12));
    CHECK(offset == 0);
    CHECK(!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_UP, 12));
    CHECK(offset == 0);
    CHECK(!credits_scroll_handle_key(NULL, CREDITS_SCROLL_KEY_DOWN, 12));

    offset = 0;
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 23));
    CHECK(offset == 11);
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 23));
    CHECK(offset == 12);
    CHECK(!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_DOWN, 23));
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_UP, 23));
    CHECK(offset == 1);
    CHECK(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_UP, 23));
    CHECK(offset == 0);
    CHECK(!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_UP, 23));

    offset = 5;
    CHECK(!credits_scroll_handle_key(&offset, (CreditsScrollKey)99, 12));
    CHECK(offset == 1);

#undef CHECK

    if (failures == 0) {
        (void)printf("credits_scroll selftest: PASS\n");
    } else {
        (void)printf("credits_scroll selftest: FAIL (%d)\n", failures);
    }
    return failures;
}
```

## Onde colar

1. Salve os dois arquivos em `src/credits_scroll.h` e `src/credits_scroll.c`.
2. Compile normalmente com `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl`; o novo `.c` entra no glob.
3. Em `menu.c`, use `credits_count()` como `total_lines` e mantenha `credits_offset` entre `0` e `credits_count() - 11`.
4. Renderize `credits_offset` até `credits_offset + 10`, desenhando `<` se `credits_scroll_has_prev(credits_offset)` e `>` se `credits_scroll_has_next(credits_offset, credits_count())`.
5. Chame `credits_scroll_selftest()` na inicialização de testes; falha se retorno diferente de zero.