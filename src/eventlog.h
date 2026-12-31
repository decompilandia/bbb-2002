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

