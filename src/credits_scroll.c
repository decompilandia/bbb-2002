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
    long long v = (long long)offset + delta;
    int m = credits_scroll_max_offset(total_lines);
    return v < 0 ? 0 : v > m ? m : (int)v;
}

int credits_scroll_page_up(int offset, int total_lines) {
    return credits_scroll_move_lines(offset, -CREDITS_SCROLL_PAGE_LINES, total_lines);
}

int credits_scroll_page_down(int offset, int total_lines) {
    return credits_scroll_move_lines(offset, CREDITS_SCROLL_PAGE_LINES, total_lines);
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
