# frente 22 - eventlog-limites (beam)

TAREFA: auditar o log de eventos: buffer cheio nao transborda nem perde o evento mais recente de forma inconsistente, entradas invalidas recusadas. Patch + teste.

---

## 1. Auditoria curta (segundo os headers)

- `eventlog.h` define apenas a interface e constantes: `EVENTLOG_CAPACITY = 64`, `EVENTLOG_TEXT_MAX = 256`, estrutura `EventLogEntry { day, hour, text[256] }`.
- Não há, nos headers, evidência de: implementação atual, política de overflow, ordem lógica dos índices, validação de `day`/`hour`, formato de `dump`/`dump_text`, backend de `render`/`render_last`, thread-safety, truncamento vs. rejeição de texto longo.
- `game.h` não define faixas válidas para dia/hora nem integração com o event log.
- Portanto, o patch abaixo documenta suposições mínimas: mensagem não nula/não vazia, `day >= 0`, `hour` em `[0,23]`, ordem cronológica do índice `0` = mais antigo, descarte do mais antigo quando cheio, `get` fora de faixa retorna `NULL`.

## 2. Patch C completo (`src/eventlog.c`)

```c
#include "eventlog.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static EventLogEntry g_entries[EVENTLOG_CAPACITY];
static int g_count = 0;

/* Declaracao local de auto-teste; nao faz parte do header publico. */
bool eventlog_selftest(void);

static bool eventlog_message_valid(const char *message)
{
    return message != NULL && message[0] != '\0';
}

static bool eventlog_fields_valid(int day, int hour)
{
    return day >= 0 && hour >= 0 && hour <= 23;
}

bool eventlog_init(void)
{
    memset(g_entries, 0, sizeof(g_entries));
    g_count = 0;
    return true;
}

void eventlog_shutdown(void)
{
    eventlog_clear();
}

bool eventlog_add(int day, int hour, const char *message)
{
    if (!eventlog_message_valid(message))
        return false;
    if (!eventlog_fields_valid(day, hour))
        return false;

    /* Buffer cheio: descarta o mais antigo de forma consistente e
       preserva o evento mais recente. Nao ha escrita fora do array. */
    if (g_count == EVENTLOG_CAPACITY) {
        memmove(g_entries,
                g_entries + 1,
                (EVENTLOG_CAPACITY - 1) * sizeof(EventLogEntry));
        g_count = EVENTLOG_CAPACITY - 1;
    }

    EventLogEntry *entry = &g_entries[g_count];
    memset(entry, 0, sizeof(*entry));
    entry->day = day;
    entry->hour = hour;
    (void)snprintf(entry->text, EVENTLOG_TEXT_MAX, "%s", message);

    ++g_count;
    return true;
}

bool eventlog_addf(int day, int hour, const char *fmt, ...)
{
    char buffer[EVENTLOG_TEXT_MAX];
    va_list args;
    int written;

    if (fmt == NULL)
        return false;

    va_start(args, fmt);
    written = vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    if (written < 0)
        return false;

    return eventlog_add(day, hour, buffer);
}

bool eventlog_push(const char *message, int day, int hour)
{
    return eventlog_add(day, hour, message);
}

void eventlog_clear(void)
{
    memset(g_entries, 0, sizeof(g_entries));
    g_count = 0;
}

int eventlog_count(void)
{
    return g_count;
}

const EventLogEntry *eventlog_get(int index)
{
    if (index < 0 || index >= g_count)
        return NULL;
    return &g_entries[index];
}

const char *eventlog_get_text(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->text : NULL;
}

int eventlog_get_day(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->day : -1;
}

int eventlog_get_hour(int index)
{
    const EventLogEntry *entry = eventlog_get(index);
    return entry != NULL ? entry->hour : -1;
}

static bool eventlog_write_text(FILE *file)
{
    int i;

    for (i = 0; i < g_count; ++i) {
        if (fprintf(file, "%d %d %s\n",
                    g_entries[i].day,
                    g_entries[i].hour,
                    g_entries[i].text) < 0) {
            return false;
        }
    }
    return !ferror(file);
}

bool eventlog_dump(const char *path)
{
    FILE *file;

    if (path == NULL || path[0] == '\0')
        return false;

    file = fopen(path, "w");
    if (file == NULL)
        return false;

    if (!eventlog_write_text(file)) {
        (void)fclose(file);
        return false;
    }

    return fclose(file) == 0;
}

bool eventlog_dump_text(const char *path)
{
    return eventlog_dump(path);
}

/* Renderizacao depende da API SDL, ausente nos headers fornecidos.
   Mantem-se como no-op seguro para compilacao headless. */
void eventlog_render(int x, int y, int max_lines, uint16_t color)
{
    (void)x;
    (void)y;
    (void)max_lines;
    (void)color;
}

void eventlog_render_last(int x, int y, int max_lines, uint16_t color)
{
    (void)x;
    (void)y;
    (void)max_lines;
    (void)color;
}

bool eventlog_selftest(void)
{
    char message[32];
    int i;
    const EventLogEntry *entry;

    eventlog_init();

    if (eventlog_add(0, 0, NULL))
        return false;
    if (eventlog_add(0, 0, ""))
        return false;
    if (eventlog_add(-1, 0, "invalido"))
        return false;
    if (eventlog_add(0, 24, "invalido"))
        return false;
    if (eventlog_addf(0, 0, NULL))
        return false;

    for (i = 0; i < EVENTLOG_CAPACITY; ++i) {
        (void)snprintf(message, sizeof(message), "evento-%d", i);
        if (!eventlog_add(1, i % 24, message))
            return false;
    }

    if (eventlog_count() != EVENTLOG_CAPACITY)
        return false;

    if (!eventlog_add(2, 5, "overflow"))
        return false;
    if (eventlog_count() != EVENTLOG_CAPACITY)
        return false;

    entry = eventlog_get(EVENTLOG_CAPACITY - 1);
    if (entry == NULL || strcmp(entry->text, "overflow") != 0)
        return false;

    entry = eventlog_get(0);
    if (entry == NULL || strcmp(entry->text, "evento-1") != 0)
        return false;

    if (eventlog_get(-1) != NULL)
        return false;
    if (eventlog_get(EVENTLOG_CAPACITY) != NULL)
        return false;

    eventlog_clear();
    if (!eventlog_push("empurrado", 7, 8))
        return false;
    if (eventlog_count() != 1)
        return false;
    if (eventlog_get_text(0) == NULL ||
        strcmp(eventlog_get_text(0), "empurrado") != 0)
        return false;
    if (eventlog_get_day(0) != 7 || eventlog_get_hour(0) != 8)
        return false;

    if (!eventlog_dump("bbb_eventlog_selftest.dump"))
        return false;
    if (!eventlog_dump_text("bbb_eventlog_selftest.txt"))
        return false;

    eventlog_shutdown();
    return eventlog_count() == 0;
}
```

## 3. Teste headless curto para `--selftest`

```c
/* Exemplo de integracao no main.c existente */
#include "eventlog.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        if (!eventlog_selftest()) {
            fprintf(stderr, "eventlog selftest: FALHA\n");
            return 1;
        }
        printf("eventlog selftest: OK\n");
        return 0;
    }

    /* fluxo normal do jogo */
    return 0;
}
```

Comando de compilacao headless sugerido:

```sh
gcc -std=c11 -Wall -Wextra -DBBB_SDL_STUB -Isrc src/eventlog.c main.c -o bbb
./bbb --selftest
```
