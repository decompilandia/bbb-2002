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
