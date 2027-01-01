# frente 28 - screenshot-validacao2 (beam)

TAREFA: auditar screenshot (2a passagem): caminho invalido, dimensoes invalidas, NULL, falha de escrita.

---

| Bug | Cenario | Correcao minima (C) |
|---|---|---|
| `screenshot_set_directory` sem limite | string >= 512 bytes | validar `strlen` antes do `snprintf`; limpar em caso invalido |
| `write_ppm` buffer fixo + stride errado | `width > WINDOW_WIDTH` (overflow), `height > WINDOW_HEIGHT` (OOB), `width < WINDOW_WIDTH` (stride errado) | validar `1..WINDOW_WIDTH/HEIGHT`; indexar `fb[y * WINDOW_WIDTH + x]` |
| `capture_to_path` dimensoes invalidas | `window_get_*` retorna > limite | rejeitar apos fallback |
| `capture_to_path` NULL redundante | `window_get_framebuffer() == NULL` | retornar false direto |
| `screenshot_capture_to` path truncado | dir muito longo | verificar retorno do `snprintf` |
| path invalido | `NULL`/`""` | manter rejeicao |
| falha de escrita | `fopen/fwrite/fprintf/fclose` | manter checks |

```c
/* src/screenshot.h: adicionar */
bool screenshot_selftest(void);
```

```c
/* src/screenshot.c: trechos corrigidos */
static bool write_ppm(const char *path, const uint16_t *fb, int width, int height)
{
    FILE *f;
    int x, y;
    unsigned char row[WINDOW_WIDTH * 3];

    if (path == NULL || path[0] == '\0' || fb == NULL)
        return false;
    if (width <= 0 || height <= 0 || width > WINDOW_WIDTH || height > WINDOW_HEIGHT)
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
            window_rgb565_to_rgb(fb[y * WINDOW_WIDTH + x], &r, &g, &b);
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

    if (fb == NULL)
        return false;
    if (width <= 0)
        width = WINDOW_WIDTH;
    if (height <= 0)
        height = WINDOW_HEIGHT;
    if (width > WINDOW_WIDTH || height > WINDOW_HEIGHT)
        return false;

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
    if (strlen(directory) >= sizeof(screenshot_directory)) {
        screenshot_directory[0] = '\0';
        return;
    }
    snprintf(screenshot_directory, sizeof(screenshot_directory), "%s", directory);
}

bool screenshot_capture_to(const char *directory, int day, int tick)
{
    char path[1024];
    const char *dir = (directory != NULL) ? directory : screenshot_directory;
    int n;

    if (dir != NULL && dir[0] != '\0') {
        if (!ensure_directory(dir))
            return false;
        n = snprintf(path, sizeof(path), "%s/" SCREENSHOT_FILENAME_FORMAT, dir, day, tick);
    } else {
        n = snprintf(path, sizeof(path), SCREENSHOT_FILENAME_FORMAT, day, tick);
    }
    if (n < 0 || n >= (int)sizeof(path))
        return false;

    return capture_to_path(path);
}

bool screenshot_selftest(void)
{
    uint16_t *fb = window_get_framebuffer();
    char longdir[600];
    char bigdir[1200];
    char path[64] = "bbb_screenshot_selftest.ppm";
    const char *before;
    bool ok = true;
    int i;

    if (capture_to_path(NULL)) ok = false;
    if (capture_to_path("")) ok = false;
    if (screenshot_capture_path(NULL)) ok = false;
    if (screenshot_capture_path("")) ok = false;

    if (fb == NULL)
        return false;

    if (write_ppm(path, fb, 0, WINDOW_HEIGHT)) ok = false;
    if (write_ppm(path, fb, WINDOW_WIDTH, 0)) ok = false;
    if (write_ppm(path, fb, WINDOW_WIDTH + 1, WINDOW_HEIGHT)) ok = false;
    if (write_ppm(path, fb, WINDOW_WIDTH, WINDOW_HEIGHT + 1)) ok = false;
    if (write_ppm(path, NULL, WINDOW_WIDTH, WINDOW_HEIGHT)) ok = false;
    if (write_ppm("bbb_no_parent_dir_x/y.ppm", fb, WINDOW_WIDTH, WINDOW_HEIGHT)) ok = false;

    screenshot_set_directory(NULL);
    if (screenshot_get_directory() == NULL) ok = false;

    for (i = 0; i < 599; ++i) longdir[i] = 'a';
    longdir[599] = '\0';
    screenshot_set_directory(longdir);
    if (screenshot_get_directory()[0] != '\0') ok = false;
    screenshot_set_directory("");

    if (!screenshot_init("")) ok = false;
    if (!screenshot_init("")) ok = false;

    remove(path);
    if (!write_ppm(path, fb, WINDOW_WIDTH, WINDOW_HEIGHT)) ok = false;
    {
        FILE *f = fopen(path, "rb");
        if (f == NULL) ok = false;
        else fclose(f);
    }
    remove(path);

    before = screenshot_last_path();
    if (screenshot_capture_to("/no/such/dir", 1, 1)) ok = false;
    if (strcmp(screenshot_last_path(), before) != 0) ok = false;

    for (i = 0; i < 1199; ++i) bigdir[i] = 'c';
    bigdir[1199] = '\0';
    if (screenshot_capture_to(bigdir, 1, 2)) ok = false;

    if (screenshot_last_path() == NULL) ok = false;
    return ok;
}
```
