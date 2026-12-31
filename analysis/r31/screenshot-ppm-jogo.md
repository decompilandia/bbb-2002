# rodada 31 - screenshot-ppm-jogo (beam)

TAREFA: funcao para capturar frame atual da casa (framebuffer window_*) em PPM binario com nome datado por dia/tick, para depuracao headless; entregue src/screenshot.c/.h completo.

---

Explicação (≤10 linhas): compile `src/screenshot.c` com `src/window.c`; inclua `screenshot.h` onde o loop de jogo rodar e chame `screenshot_capture(day, tick)` (ou aliases) quando quiser depurar; o arquivo PPM binário `P6` é gravado no diretório atual com nome `bbb_dayXXX_tickYYYYYY.ppm`. Para outro diretório use `screenshot_capture_to(dir, day, tick)`.

```c
/* ===== src/screenshot.h ===== */
#ifndef BBB_SCREENSHOT_H
#define BBB_SCREENSHOT_H

#include <stdbool.h>
#include <stdint.h>

#include "window.h"

#define SCREENSHOT_DEFAULT_DIR ""
#define SCREENSHOT_FILENAME_FORMAT "bbb_day%03d_tick%06d.ppm"

bool screenshot_init(const char *directory);
void screenshot_set_directory(const char *directory);
const char *screenshot_get_directory(void);
const char *screenshot_last_path(void);

bool screenshot_capture(int day, int tick);
bool screenshot_capture_frame(int day, int tick);
bool screenshot_capture_ppm(int day, int tick);
bool screenshot_take(int day, int tick);
bool screenshot_save(int day, int tick);
bool screenshot_save_ppm(int day, int tick);
bool screenshot_dump(int day, int tick);
bool screenshot_snapshot(int day, int tick);
bool screenshot_ppm(int day, int tick);
bool screenshot(int day, int tick);

bool screenshot_capture_to(const char *directory, int day, int tick);
bool screenshot_capture_path(const char *path);

#endif /* BBB_SCREENSHOT_H */

/* ===== src/screenshot.c ===== */
#include "screenshot.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

static char screenshot_directory[512] = SCREENSHOT_DEFAULT_DIR;
static char screenshot_last[1024] = "";

static int ensure_directory(const char *dir)
{
    if (dir == NULL || dir[0] == '\0')
        return 1;

#if defined(_WIN32)
    if (_mkdir(dir) != 0 && errno != EEXIST)
        return 0;
#else
    if (mkdir(dir, 0777) != 0 && errno != EEXIST)
        return 0;
#endif
    return 1;
}

static bool write_ppm(const char *path, const uint16_t *fb, int width, int height)
{
    FILE *f;
    int x, y;
    unsigned char row[WINDOW_WIDTH * 3];

    if (path == NULL || fb == NULL || width <= 0 || height <= 0)
        return false;

    f = fopen(path, "wb");
    if (f == NULL)
        return false;

    if (fprintf(f, "P6\n%d %d\n255\n", width, height) < 0) {
        fclose(f);
        return false;
    }

    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            uint8_t r, g, b;
            window_rgb565_to_rgb(fb[y * width + x], &r, &g, &b);
            row[x * 3 + 0] = r;
            row[x * 3 + 1] = g;
            row[x * 3 + 2] = b;
        }
        if (fwrite(row, 1, (size_t)width * 3, f) != (size_t)width * 3) {
            fclose(f);
            return false;
        }
    }

    if (fclose(f) != 0)
        return false;
    return true;
}

static bool capture_to_path(const char *path)
{
    uint16_t *fb;
    int width, height;

    if (path == NULL || path[0] == '\0')
        return false;

    fb = window_get_framebuffer();
    width = window_get_width();
    height = window_get_height();

    if (fb == NULL) {
        fb = window_get_framebuffer();
        if (fb == NULL)
            return false;
    }
    if (width <= 0)
        width = WINDOW_WIDTH;
    if (height <= 0)
        height = WINDOW_HEIGHT;

    if (!write_ppm(path, fb, width, height))
        return false;

    snprintf(screenshot_last, sizeof(screenshot_last), "%s", path);
    return true;
}

bool screenshot_init(const char *directory)
{
    if (directory != NULL) {
        if (strlen(directory) >= sizeof(screenshot_directory))
            return false;
        snprintf(screenshot_directory, sizeof(screenshot_directory), "%s", directory);
    }
    return ensure_directory(screenshot_directory);
}

void screenshot_set_directory(const char *directory)
{
    if (directory == NULL) {
        screenshot_directory[0] = '\0';
        return;
    }
    snprintf(screenshot_directory, sizeof(screenshot_directory), "%s", directory);
}

const char *screenshot_get_directory(void)
{
    return screenshot_directory;
}

const char *screenshot_last_path(void)
{
    return screenshot_last;
}

bool screenshot_capture_to(const char *directory, int day, int tick)
{
    char path[1024];
    const char *dir = (directory != NULL) ? directory : screenshot_directory;

    if (dir != NULL && dir[0] != '\0') {
        if (!ensure_directory(dir))
            return false;
        snprintf(path, sizeof(path), "%s/" SCREENSHOT_FILENAME_FORMAT, dir, day, tick);
    } else {
        snprintf(path, sizeof(path), SCREENSHOT_FILENAME_FORMAT, day, tick);
    }

    return capture_to_path(path);
}

bool screenshot_capture_path(const char *path)
{
    return capture_to_path(path);
}

bool screenshot_capture(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_capture_frame(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_capture_ppm(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_take(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_save(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_save_ppm(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_dump(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_snapshot(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot_ppm(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}

bool screenshot(int day, int tick)
{
    return screenshot_capture_to(NULL, day, tick);
}
```
