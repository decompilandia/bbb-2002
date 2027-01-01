#include "credits.h"
#include "dat.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char g_lines[CREDITS_MAX_LINES][CREDITS_LINE_MAX];
static int g_colors[CREDITS_MAX_LINES];
static int g_count;

void credits_shutdown(void) {
    memset(g_lines, 0, sizeof g_lines);
    memset(g_colors, 0, sizeof g_colors);
    g_count = 0;
}

int credits_count(void) { return g_count; }

const char *credits_line(int index) {
    return index >= 0 && index < g_count ? g_lines[index] : NULL;
}

int credits_color(int index) {
    return index >= 0 && index < g_count ? g_colors[index] : 0;
}

const char *credits_copyright(void) {
    return menu_get_string(16);
}

/* latin-1 to UTF-8; 0x81 is the original copyright glyph used in the section
 * ("sob licenca <81> TV Globo", manual creditos.htm). */
static size_t put_utf8(char *dst, size_t cap, size_t pos, unsigned char c) {
    if (c == 0x81) {
        if (pos + 2 < cap) { dst[pos++] = (char)0xc2; dst[pos++] = (char)0xa9; }
        return pos;
    }
    if (c < 0x80) {
        if (pos + 1 < cap) dst[pos++] = (char)c;
        return pos;
    }
    if (pos + 2 < cap) {
        dst[pos++] = (char)(0xc0 | (c >> 6));
        dst[pos++] = (char)(0x80 | (c & 0x3f));
    }
    return pos;
}

/* Returns true when the byte can be part of a credit text line. */
static bool line_byte(unsigned char c) {
    return (c >= 0x20 && c < 0x7f) || c >= 0xa0 || c == 0x81;
}

bool credits_load(void) {
    credits_shutdown();
    uint32_t off = 0, size = 0;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "[CREDITS_INFO]", &off, &size) ||
        size < 9 || size > 65536)
        return false;
    unsigned char *buf = malloc(size);
    if (!buf) return false;
    if (dat_read(DAT_TYPE_PRIMARY, off, buf, size) != size) {
        free(buf);
        return false;
    }
    size_t pos = 8; /* skip count + size header */
    while (pos < size && g_count < CREDITS_MAX_LINES) {
        while (pos < size && buf[pos] == 0) pos++;
        if (pos >= size) break;
        size_t end = pos;
        while (end < size && buf[end] != 0) end++;
        size_t len = end - pos;
        if (len == 0) { pos = end + 1; continue; }
        int i = 0, ok = 1, color = 0;
        while (i < (int)len) { if (!line_byte(buf[pos + i])) { ok = 0; break; } i++; }
        if (!ok) break;
        /* Strip original <C=N> colour tag. */
        if (len >= 5 && buf[pos] == '<' && buf[pos + 1] == 'C' &&
            buf[pos + 2] == '=' && buf[pos + 3] >= '0' && buf[pos + 3] <= '9' &&
            buf[pos + 4] == '>') {
            color = buf[pos + 3] - '0';
            pos += 5;
            len -= 5;
        }
        if (len >= CREDITS_LINE_MAX) len = CREDITS_LINE_MAX - 1;
        size_t o = 0;
        for (size_t i2 = 0; i2 < len; i2++)
            o = put_utf8(g_lines[g_count], CREDITS_LINE_MAX, o, buf[pos + i2]);
        g_lines[g_count][o] = '\0';
        g_colors[g_count] = color;
        g_count++;
        pos = end + 1;
    }
    free(buf);
    return g_count > 0;
}
