# frente 25 - screenshot-validacao (beam)

TAREFA: auditar screenshot: dimensoes invalidas, buffer NULL/curto, caminho invalido.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| `write_ppm` usa `row[WINDOW_WIDTH * 3]`, mas indexa por `width` sem limite superior | `width > WINDOW_WIDTH` corrompe a pilha/heap do buffer estático; `width <= 0` já era rejeitado, mas `> WINDOW_WIDTH` não | Rejeitar dimensões fora de `[1, WINDOW_WIDTH]`/`[1, WINDOW_HEIGHT]` antes de escrever |
| `capture_to_path` mascara dimensões inválidas trocando por padrão e reconsulta framebuffer inutilmente | `width <= 0`/`height <= 0` podem mascarar estado inválido e acessar `fb` com dimensões incompatíveis | Exigir `fb != NULL` e dimensões válidas; remover fallback |
| `screenshot_set_directory` trunca silenciosamente entrada longa | diretório maior que 511 caracteres gera caminho parcial/corrompido | Validar `strlen(directory) >= sizeof(screenshot_directory)` e não modificar o estado atual |
| `screenshot_capture_to` não detecta truncamento do caminho | diretório + nome gerado pode exceder 1023 caracteres e `path` fica truncado | Verificar retorno de `snprintf` contra `sizeof(path)` |
| `capture_to_path` pode truncar `screenshot_last` | `path` maior ou igual a 1024 corrompe o último caminho | Rejeitar `path` com `strlen(path) >= sizeof(screenshot_last)` |

### Correções prontas para colar

```c
static bool write_ppm(const char *path, const uint16_t *fb, int width, int height)
{
    FILE *f;
    int x, y;
    unsigned char row[WINDOW_WIDTH * 3];

    if (path == NULL || path[0] == '\0' || fb == NULL ||
        width <= 0 || height <= 0 ||
        width > WINDOW_WIDTH || height > WINDOW_HEIGHT)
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

    if (path == NULL || path[0] == '\0' ||
        strlen(path) >= sizeof(screenshot_last))
        return false;

    fb = window_get_framebuffer();
    width = window_get_width();
    height = window_get_height();

    if (fb == NULL || width <= 0 || width > WINDOW_WIDTH ||
        height <= 0 || height > WINDOW_HEIGHT)
        return false;

    if (!write_ppm(path, fb, width, height))
        return false;

    if (snprintf(screenshot_last, sizeof(screenshot_last), "%s", path) < 0)
        return false;
    return true;
}

void screenshot_set_directory(const char *directory)
{
    if (directory == NULL) {
        screenshot_directory[0] = '\0';
        return;
    }
    if (strlen(directory) >= sizeof(screenshot_directory))
        return;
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

    if (n < 0 || (size_t)n >= sizeof(path))
        return false;
    return capture_to_path(path);
}
```

Adicione em `screenshot.h`:

```c
bool screenshot_selftest(void);
```

### Teste headless para `--selftest`

```c
bool screenshot_selftest(void)
{
    uint16_t fb[WINDOW_WIDTH * WINDOW_HEIGHT];
    char long_dir[sizeof(screenshot_directory) + 8];
    char long_path[sizeof(screenshot_last) + 8];
    char saved_dir[sizeof(screenshot_directory)];
    size_t i;

    for (i = 0; i < sizeof(long_dir) - 1; ++i)
        long_dir[i] = 'a';
    long_dir[sizeof(long_dir) - 1] = '\0';

    for (i = 0; i < sizeof(long_path) - 1; ++i)
        long_path[i] = 'a';
    long_path[sizeof(long_path) - 1] = '\0';

    if (write_ppm("x.ppm", fb, 0, 1)) return false;
    if (write_ppm("x.ppm", fb, 1, 0)) return false;
    if (write_ppm("x.ppm", fb, -1, 1)) return false;
    if (write_ppm("x.ppm", fb, 1, -1)) return false;
    if (write_ppm("x.ppm", fb, WINDOW_WIDTH + 1, 1)) return false;
    if (write_ppm("x.ppm", fb, 1, WINDOW_HEIGHT + 1)) return false;

    if (write_ppm("x.ppm", NULL, 1, 1)) return false;
    if (write_ppm(NULL, fb, 1, 1)) return false;
    if (write_ppm("", fb, 1, 1)) return false;

    memcpy(saved_dir, screenshot_directory, sizeof(saved_dir));

    if (screenshot_init(long_dir)) return false;
    if (memcmp(screenshot_directory, saved_dir, sizeof(saved_dir)) != 0) return false;

    screenshot_set_directory(long_dir);
    if (memcmp(screenshot_directory, saved_dir, sizeof(saved_dir)) != 0) return false;

    if (screenshot_capture_to(long_dir, 1, 2)) return false;
    if (screenshot_capture_path(long_path)) return false;

    screenshot_set_directory(NULL);
    if (screenshot_get_directory()[0] != '\0') return false;

    screenshot_set_directory(saved_dir);
    return true;
}
```
