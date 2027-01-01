# frente 15 - creditos-rolagem (beam)

TAREFA: creditos rolam 11 linhas/pagina dentro do painel (viewport 416x165). Entregue logica pura C de rolagem: clamp de offset, PgUp/PgDn/setas, indicador < > visivel so quando ha mais texto, + selftest de bordas.

---

```c
/* src/credits_scroll.h */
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

void credits_scroll_selftest(void);

#endif /* BBB_CREDITS_SCROLL_H */
```

```c
/* src/credits_scroll.c */
#include "credits_scroll.h"

#include <assert.h>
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
    return credits_scroll_clamp_offset(offset, 0) > 0;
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

void credits_scroll_selftest(void) {
    /* Lista vazia. */
    assert(credits_scroll_clamp_offset(-3, 0) == 0);
    assert(credits_scroll_clamp_offset(0, 0) == 0);
    assert(credits_scroll_clamp_offset(99, 0) == 0);
    assert(!credits_scroll_has_prev(0));
    assert(!credits_scroll_has_next(0, 0));
    assert(!credits_scroll_indicator_left_visible(0));
    assert(!credits_scroll_indicator_right_visible(0, 0));

    /* Exatamente uma pagina. */
    assert(credits_scroll_clamp_offset(4, 11) == 0);
    assert(!credits_scroll_has_next(0, 11));
    assert(credits_scroll_page_down(0, 11) == 0);
    assert(credits_scroll_page_up(0, 11) == 0);

    /* Um pouco mais que uma pagina. */
    assert(credits_scroll_clamp_offset(0, 12) == 0);
    assert(credits_scroll_clamp_offset(1, 12) == 1);
    assert(credits_scroll_clamp_offset(5, 12) == 1);
    assert(credits_scroll_has_next(0, 12));
    assert(!credits_scroll_has_next(1, 12));
    assert(!credits_scroll_has_prev(0));
    assert(credits_scroll_has_prev(1));

    /* Setas e clamp nas bordas. */
    assert(credits_scroll_move_lines(0, -1, 12) == 0);
    assert(credits_scroll_move_lines(0, 1, 12) == 1);
    assert(credits_scroll_move_lines(1, 1, 12) == 1);
    assert(credits_scroll_up(1, 12) == 0);
    assert(credits_scroll_down(0, 12) == 1);
    assert(credits_scroll_down(1, 12) == 1);

    /* PgUp/PgDn. */
    assert(credits_scroll_page_down(0, 23) == 11);
    assert(credits_scroll_has_next(11, 23));
    assert(credits_scroll_page_down(11, 23) == 12);
    assert(!credits_scroll_has_next(12, 23));
    assert(credits_scroll_page_up(12, 23) == 1);
    assert(credits_scroll_page_up(1, 23) == 0);
    assert(credits_scroll_page_up(0, 23) == 0);

    /* Tratamento de tecla. */
    int offset = 0;
    assert(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12));
    assert(offset == 1);
    assert(!credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_DOWN, 12));
    assert(offset == 1);
    assert(credits_scroll_handle_key(&offset, CREDITS_SCROLL_KEY_PAGE_UP, 12));
    assert(offset == 0);
    assert(!credits_scroll_handle_key(NULL, CREDITS_SCROLL_KEY_DOWN, 12));

    puts("credits_scroll selftest: OK");
}
```

Integração em `menu.c`/`menu_handle_key()`, estado `MENU_STATE_CREDITS`, em no máximo 10 linhas:

```c
static int credits_offset = 0;

/* Dentro de menu_handle_key(), quando state == MENU_STATE_CREDITS: */
if (key == SDLK_UP) credits_offset = credits_scroll_up(credits_offset, credits_count());
else if (key == SDLK_DOWN) credits_offset = credits_scroll_down(credits_offset, credits_count());
else if (key == SDLK_PAGEUP) credits_offset = credits_scroll_pgup(credits_offset, credits_count());
else if (key == SDLK_PAGEDOWN) credits_offset = credits_scroll_pgdn(credits_offset, credits_count());

/* No render: desenhar credits_offset..credits_offset+10;
   indicador "<" se credits_scroll_has_prev(credits_offset);
   indicador ">" se credits_scroll_has_next(credits_offset, credits_count()). */
```
