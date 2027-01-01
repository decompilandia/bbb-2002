# frente 28 - eventlog-validacao2 (nemotron)

TAREFA: auditar eventlog (2a passagem): overflow de entradas, dump, reinit, mensagem longa.

---

### Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **1. Overflow horizontal no framebuffer** | `eventlog_render(x, y, ...)` com `x < 0` ou `x + text_width > width` (ex: `x=630`, `text_width=20`). `window_set_pixel` escreve fora do buffer de vídeo (640x480). | No loop interno de `px`, validar `draw_x` antes de chamar `window_set_pixel`. |
| **2. Overflow vertical no framebuffer (linha atual)** | `eventlog_render(x, y, ...)` com `y` próximo a `height` (ex: `y=470`, `FONT_GLYPH_HEIGHT=16`). O `break` verifica a *próxima* linha, mas desenha a *atual* fora (`cursor_y + 15 >= 480`). | Verificar `cursor_y + FONT_GLYPH_HEIGHT <= height` **antes** do loop de `py`. |
| **3. `stdout` não flushado no dump** | `eventlog_dump(NULL)` ou `eventlog_dump("")` escreve no `stdout` bufferizado; se o processo travar ou for pipeado, log perde dados. | Adicionar `fflush(file);` antes do `return true;` (cobre `stdout` e arquivo). |
| **4. `eventlog_render` usa `width` (clamped) como pitch do `text_buffer` mas aloca com `WINDOW_WIDTH`** | Se `window_get_width() < WINDOW_WIDTH` (ex: modo janela menor), `font_render_text` escreve com pitch `width` num buffer alocado para `WINDOW_WIDTH`. Leitura posterior em `py * width + px` lê lixo/underflow se `width < WINDOW_WIDTH`. | Alocar `text_buffer` dinamicamente no stack com `width * (FONT_GLYPH_HEIGHT + 4)` ou usar `WINDOW_WIDTH` no pitch do `font_render_text`. Correção mínima: forçar pitch `WINDOW_WIDTH` na chamada. |

---

### Correções no Código (`src/eventlog.c`)

#### Correção 1, 2 e 4: `eventlog_render` (substituir a função inteira)
```c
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

    /* Buffer com pitch fixo WINDOW_WIDTH para casar com alocação estática/stack máxima */
    uint8_t text_buffer[WINDOW_WIDTH * (FONT_GLYPH_HEIGHT + 4)];

    for (i = (size_t)start; i < g_count; ++i) {
        const EventLogEntry *entry = eventlog_get((int)i);
        int text_width;
        int py;
        int px;

        if (entry == NULL)
            continue;

        /* Checa overflow vertical DA LINHA ATUAL antes de desenhar */
        if (cursor_y + FONT_GLYPH_HEIGHT > height)
            break;
        if (cursor_y < -FONT_GLYPH_HEIGHT) { /* Linha totalmente acima */
            cursor_y += line_height;
            continue;
        }

        snprintf(line, sizeof(line), "[Dia %d %02dh] %s", entry->day, entry->hour, entry->text);
        memset(text_buffer, 0, sizeof(text_buffer));
        /* Usa WINDOW_WIDTH como pitch para garantir escrita linear segura no buffer estático */
        text_width = font_render_text(line, text_buffer, WINDOW_WIDTH, FONT_GLYPH_HEIGHT + 4, 0, 0, 255);

        if (text_width <= 0)
            text_width = width;
        if (text_width > width)
            text_width = width;

        for (py = 0; py < FONT_GLYPH_HEIGHT; ++py) {
            int draw_y = cursor_y + py;
            if (draw_y < 0 || draw_y >= height)
                continue;

            for (px = 0; px < text_width; ++px) {
                int draw_x = x + px;
                /* Correção 1: Checa limites horizontais */
                if (draw_x < 0 || draw_x >= width)
                    continue;

                if (text_buffer[py * WINDOW_WIDTH + px] != 0)
                    window_set_pixel(draw_x, draw_y, color);
            }
        }

        cursor_y += line_height;
    }
}
```

#### Correção 3: `eventlog_dump` (adicionar `fflush`)
```c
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

    fflush(file); /* Correção 3: Garante persistência imediata no stdout/arquivo */

    if (file != stdout)
        fclose(file);

    return true;
}
```

---

### Teste Headless (`--selftest`)

Adicionar em `src/eventlog.c` (compilado apenas com `-DBBB_SELFTEST` ou similar):

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <string.h>
#include <stdio.h>

/* Stubs mínimos para rodar sem SDL (headless) */
uint16_t g_fb[640 * 480];
int g_fb_w = 640, g_fb_h = 480;
FontContext g_font_ctx = { .loaded = 1 };
FontContext *font_get_context(void) { return &g_font_ctx; }
bool font_load(void) { return true; }
int font_render_text(const char *t, uint8_t *b, int pw, int ph, int x, int y, uint8_t c) {
    (void)t; (void)x; (void)y; (void)c;
    memset(b, 1, pw * ph); return pw; /* Preenche buffer dummy */
}
uint16_t *window_get_framebuffer(void) { return g_fb; }
int window_get_width(void) { return g_fb_w; }
int window_get_height(void) { return g_fb_h; }
void window_set_pixel(int x, int y, uint16_t c) {
    assert(x >= 0 && x < g_fb_w && y >= 0 && y < g_fb_h); /* Crash se OOB */
    g_fb[y * g_fb_w + x] = c;
}

void eventlog_selftest(void)
{
    /* Teste 1: Overflow de entradas (65 entradas, cap 64) */
    assert(eventlog_init());
    for (int d = 0; d < 65; ++d)
        assert(eventlog_add(d, 12, "msg"));
    assert(eventlog_count() == 64);
    assert(eventlog_get_day(0) == 1);       /* Mais antiga (idx 0) foi sobrescrita, agora dia 1 */
    assert(eventlog_get_day(63) == 64);     /* Mais nova */
    eventlog_shutdown();

    /* Teste 2: Reinit após shutdown */
    assert(eventlog_init());
    assert(eventlog_add(99, 10, "reinit"));
    assert(eventlog_count() == 1);
    assert(eventlog_get_day(0) == 99);
    eventlog_shutdown();

    /* Teste 3: Mensagem longa (truncamento seguro) */
    assert(eventlog_init());
    char long_msg[EVENTLOG_TEXT_MAX + 100];
    memset(long_msg, 'A', sizeof(long_msg));
    long_msg[sizeof(long_msg)-1] = '\0';
    assert(eventlog_add(1, 1, long_msg));
    const char *t = eventlog_get_text(0);
    assert(strlen(t) == EVENTLOG_TEXT_MAX - 1); /* snprintf garante terminação */
    eventlog_shutdown();

    /* Teste 4: Dump em stdout (flush) e arquivo */
    assert(eventlog_init());
    eventlog_add(1, 1, "dump_test");
    assert(eventlog_dump(NULL));        /* stdout - testa fflush */
    assert(eventlog_dump("/dev/null")); /* arquivo - testa fclose */
    eventlog_shutdown();

    /* Teste 5: Render bounds (OOB horizontal/vertical) */
    assert(eventlog_init());
    eventlog_add(1, 1, "bounds");
    /* Cenário A: x negativo */
    eventlog_render(-10, 10, 1, 0xFFFF); /* Não deve assertar no window_set_pixel */
    /* Cenário B: x > width */
    eventlog_render(635, 10, 1, 0xFFFF); /* text_width ~80, x+px > 640 */
    /* Cenário C: y > height */
    eventlog_render(10, 475, 1, 0xFFFF); /* y + 16 > 480 */
    /* Cenário D: y negativo grande */
    eventlog_render(10, -100, 1, 0xFFFF);
    eventlog_shutdown();

    printf("EVENTLOG SELFTEST: OK\n");
}
#endif
```

**Como rodar:** Compilar com `-DBBB_SELFTEST -DBBB_SDL_STUB` e chamar `eventlog_selftest()` no `main` antes do loop principal. O `assert` em `window_set_pixel` garante detecção imediata de OOB.
