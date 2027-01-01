/*
 * BBB 2002 credits screen data.
 * Source: CREDITS_INFO section of BBB.DAT, loaded by FUN_0040f5b0 ->
 * FUN_00416a60(..., "CREDITS_INFO") (analysis/func-FUN_0040f5b0.md).
 * Section format: u32 count, u32 size, then null-terminated Latin-1 lines
 * prefixed by the original colour tags <C=7> (title) and <C=4> (body).
 */
#ifndef BBB_CREDITS_H
#define BBB_CREDITS_H

#include <stdbool.h>

#define CREDITS_MAX_LINES 96
#define CREDITS_LINE_MAX 160

bool credits_load(void);
void credits_shutdown(void);
int credits_count(void);
const char *credits_line(int index);
int credits_color(int index);   /* 7 = header, 4 = body (original tags) */
const char *credits_copyright(void); /* STRING 16 */

#endif /* BBB_CREDITS_H */
