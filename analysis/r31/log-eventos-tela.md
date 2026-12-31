# rodada 31 - log-eventos-tela (beam)

TAREFA: modulo src/eventlog.c/.h: log de eventos da casa (buffer circular de strings com dia/hora), render das ultimas linhas no framebuffer e dump em texto para headless.

---

Integre incluindo `eventlog.h` em `main.c`/loop do jogo, chamando `eventlog_init()` na inicializacao e `eventlog_shutdown()` no encerramento. Use `eventlog_addf(dia, hora, "mensagem")` para registrar eventos; `eventlog_render(x, y, n, cor)` desenha as ultimas `n` linhas no framebuffer; `eventlog_dump("eventos.txt")` gera o dump headless. Compile normalmente com os arquivos `src/eventlog.c` no build.

```c
/* ===== src/eventlog.h ===== */
#ifndef BBB_EVENTLOG_H
#define BBB_EVENTLOG_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>

#define EVENTLOG_CAPACITY 64
#define EVENTLOG_TEXT_MAX 256

typedef struct {
    int day;
    int hour;
    char text[EVENTLOG_TEXT_MAX];
} EventLogEntry;

bool eventlog_init(void);
void eventlog_shutdown(void);

bool eventlog_add(int day, int hour, const char *message);
bool eventlog_addf(int day, int hour, const char *fmt, ...);
bool eventlog_push(const char *message, int day, int hour);

void eventlog_clear(void);
int eventlog_count(void);

const EventLogEntry *eventlog_get(int index);
const char *eventlog_get_text(int index);
int eventlog_get_day(int index);
int eventlog_get_hour(int index);

bool eventlog_dump(const char *path);
bool eventlog_dump_text(const char *path);

void eventlog_render(int x, int y, int max_lines, uint16_t color);
void eventlog_render_last(int x, int y, int max_lines, uint16_t color);

#endif /* BBB_EVENTLOG_H */

/* ===== src/eventlog.c ===== */
#include "eventlog.h"

#include "font.h"
#include "window.h"

#include <stdio.h>
#include <string.h>

static EventLogEntry g_entries[EVENTLOG_CAPACITY];
static size_t g_head = 0;
static size_t g_count = 0;
static bool g_ready = false;

static size_t eventlog_physical_index(size_t logical_index)
{
    return (g_head + EVENTLOG_CAPACITY - g_count + logical_index) % EVENTLOG_CAPACITY;
}

bool eventlog_init(void)
{
    eventlog_clear();
    g_ready = true;
    return true;
}

void eventlog_shutdown(void)
{
    eventlog_clear();
    g_ready = false;
}

bool eventlog_add(int day, int hour, const char *message)
{
    EventLogEntry *entry;

    if (!g_ready || message == NULL)
        return false;

    entry = &g_entries[g_head];
    entry->day = day;
    entry->hour = hour;
    snprintf(entry->text, sizeof(entry->text), "%s", message);

    g_head = (g_head + 1) % EVENTLOG_CAPACITY;
    if (g_count < EVENTLOG_CAPACITY)
        ++g_count;

    return true;
}

bool eventlog_addf(int day, int hour, const char *fmt, ...)
{
    char buffer[EVENTLOG_TEXT_MAX];
    va_list args;

    if (fmt == NULL)
        return false;

    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    return eventlog_add(day, hour, buffer);
}

bool eventlog_push(const char *message, int day, int hour)
{
    return eventlog_add(day, hour, message);
}

void eventlog_clear(void)
{
    memset(g_entries, 0, sizeof(g_entries));
    g_head = 0;
    g_count = 0;
}

int eventlog_count(void)
{
    return (int)g_count;
}

const EventLogEntry *eventlog_get(int index)
{
    if (index < 0 || (size_t)index >= g_count)
        return NULL;

    return &g_entries[eventlog_physical_index((size_t)index)];
}

const char *eventlog_get_text(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->text : NULL;
}

int eventlog_get_day(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->day : 0;
}

int eventlog_get_hour(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->hour : 0;
}

bool eventlog_dump(const char *path)
{
    FILE *file;
    size_t i;

    if (path != NULL && path[0] != '\0')
        file = fopen(path, "w");
    else
        file = stdout;

    if (file == NULL)
        return false;

    fprintf(file, "BBB2002 Event Log\n");
    for (i = 0; i < g_count; ++i) {
        const EventLogEntry *entry = eventlog_get(i);
        if (entry != NULL)
            fprintf(file, "Dia %d %02d:00 - %s\n", entry->day, entry->hour, entry->text);
    }

    if (file != stdout)
        fclose(file);

    return true;
}

bool eventlog_dump_text(const char *path)
{
    return eventlog_dump(path);
}

void eventlog_render(int x, int y, int max_lines, uint16_t color)
{
    FontContext *font;
    uint16_t *framebuffer;
    int width;
    int height;
    int line_height;
    int lines;
    int start;
    int cursor_y;
    size_t i;
    char line[EVENTLOG_TEXT_MAX + 64];
    static uint8_t text_buffer[WINDOW_WIDTH * (FONT_GLYPH_HEIGHT + 4)];

    if (max_lines <= 0 || g_count == 0)
        return;

    font = font_get_context();
    if (font == NULL) {
        if (!font_load())
            return;
        font = font_get_context();
    }
    if (font == NULL || !font->loaded) {
        if (!font_load())
            return;
        font = font_get_context();
        if (font == NULL || !font->loaded)
            return;
    }

    framebuffer = window_get_framebuffer();
    width = window_get_width();
    height = window_get_height();
    if (framebuffer == NULL || width <= 0 || height <= 0)
        return;

    if (width > WINDOW_WIDTH)
        width = WINDOW_WIDTH;

    line_height = FONT_GLYPH_HEIGHT + 2;
    lines = max_lines < (int)g_count ? max_lines : (int)g_count;
    start = (int)g_count - lines;
    cursor_y = y;

    for (i = (size_t)start; i < g_count; ++i) {
        const EventLogEntry *entry = eventlog_get((int)i);
        int text_width;
        int py;
        int px;

        if (entry == NULL)
            continue;

        snprintf(line, sizeof(line), "[Dia %d %02dh] %s", entry->day, entry->hour, entry->text);
        memset(text_buffer, 0, sizeof(text_buffer));
        text_width = font_render_text(line, text_buffer, width, FONT_GLYPH_HEIGHT + 4, 0, 0, 255);

        if (text_width <= 0)
            text_width = width;

        for (py = 0; py < FONT_GLYPH_HEIGHT; ++py) {
            for (px = 0; px < text_width; ++px) {
                if (text_buffer[py * width + px] != 0)
                    window_set_pixel(x + px, cursor_y + py, color);
            }
        }

        cursor_y += line_height;
        if (cursor_y + FONT_GLYPH_HEIGHT > height)
            break;
    }
}

void eventlog_render_last(int x, int y, int max_lines, uint16_t color)
{
    eventlog_render(x, y, max_lines, color);
}
```
