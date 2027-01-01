# frente 23 - font-glyph-bounds (beam)

TAREFA: auditar fonte: caractere fora do banco nao le fora do buffer, largura de texto vazia e zero. Patch + teste.

---

## 1) Auditoria curta (segundo os headers)

Os headers expõem apenas:

- métricas fixas: `FONT_GLYPH_WIDTH=9`, `FONT_GLYPH_HEIGHT=11`, `FONT_GLYPH_COUNT=224`, `FONT_BYTES_PER_GLYPH=99`;
- `width_table` com 256 avanços indexados por código de caractere;
- `glyph_data` como cobertura antialias 8bpp;
- funções de medida/renderização e validação de índice.

O que **não está evidenciado nos headers** e por isso não pode ser inventado com fidelidade:

1. o mecanismo/container da seção `FONT` e o loader real de `font_load`;
2. a regra exata de mapeamento caractere → índice de glifo (aqui assumo identidade apenas para códigos `0..223`, porque não há função de mapeamento no header);
3. a semântica exata de retorno de `font_render_glyph`/`font_render_text` e o espaçamento entre glifos;
4. o destino/buffer da `font_draw_text` de alto nível.

Risco auditado: qualquer implementação que faça `glyph_data[char * FONT_BYTES_PER_GLYPH]` para caractere `>= 224` lê fora do banco; e a soma de largura pode ficar não inicializada no caso de string vazia.

## 2) Patch C completo

```c
#include "font.h"

#include <stdint.h>
#include <string.h>

static FontContext g_font_context;

bool font_init(void)
{
    memset(&g_font_context, 0, sizeof(g_font_context));
    return true;
}

void font_shutdown(void)
{
    memset(&g_font_context, 0, sizeof(g_font_context));
}

bool font_load(void)
{
    /*
     * Os headers nao descrevem o container/secao FONT nem como obter seus
     * bytes. Por fidelidade, nao inventamos um loader aqui.
     */
    return false;
}

FontContext *font_get_context(void)
{
    return &g_font_context;
}

bool font_is_valid_glyph(int glyph_index)
{
    return glyph_index >= 0 && glyph_index < FONT_GLYPH_COUNT;
}

uint8_t font_get_glyph_width(int glyph_index)
{
    FontContext *ctx = &g_font_context;

    if (!font_is_valid_glyph(glyph_index)) {
        return 0;
    }

    if (ctx->width_table != NULL) {
        return ctx->width_table[glyph_index];
    }

    return 0;
}

int font_render_glyph(int glyph_index, uint8_t *buffer, int buf_width, int buf_height,
                      int x, int y, uint8_t color)
{
    FontContext *ctx = &g_font_context;
    size_t base;
    int px;
    int py;

    if (!font_is_valid_glyph(glyph_index)) {
        return 0;
    }
    if (buffer == NULL || buf_width <= 0 || buf_height <= 0) {
        return 0;
    }
    if (ctx->glyph_data == NULL) {
        return 0;
    }

    base = (size_t)glyph_index * (size_t)FONT_BYTES_PER_GLYPH;

    /* Se o tamanho da secao for conhecido, nao lemos alem dele. */
    if (ctx->size != 0 &&
        base + (size_t)FONT_BYTES_PER_GLYPH > (size_t)ctx->size) {
        return 0;
    }

    for (py = 0; py < FONT_GLYPH_HEIGHT; ++py) {
        for (px = 0; px < FONT_GLYPH_WIDTH; ++px) {
            int dx = x + px;
            int dy = y + py;

            if (dx < 0 || dy < 0 || dx >= buf_width || dy >= buf_height) {
                continue;
            }

            {
                uint8_t coverage = ctx->glyph_data[base + (size_t)py * FONT_GLYPH_WIDTH + (size_t)px];
                uint8_t value = (uint8_t)(((size_t)coverage * (size_t)color + 127U) / 255U);
                buffer[(size_t)dy * (size_t)buf_width + (size_t)dx] = value;
            }
        }
    }

    return 1;
}

int font_render_text(const char *text, uint8_t *buffer, int buf_width, int buf_height,
                     int x, int y, uint8_t color)
{
    FontContext *ctx = &g_font_context;
    int cursor = x;
    size_t i;

    if (text == NULL || buffer == NULL || buf_width <= 0 || buf_height <= 0) {
        return 0;
    }

    for (i = 0; text[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)text[i];

        /*
         * Codigo fora do banco (>= FONT_GLYPH_COUNT) nunca indexa glyph_data.
         * O avanco ainda pode ser obtido em width_table, que tem 256 entradas.
         */
        if (!font_is_valid_glyph((int)ch)) {
            if (ctx->width_table != NULL) {
                cursor += ctx->width_table[ch];
            }
            continue;
        }

        (void)font_render_glyph((int)ch, buffer, buf_width, buf_height, cursor, y, color);
        cursor += font_get_glyph_width((int)ch);
    }

    return cursor - x;
}

int font_measure_text(const char *text)
{
    FontContext *ctx = &g_font_context;
    int total = 0;
    size_t i;

    if (text == NULL) {
        return 0;
    }

    for (i = 0; text[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)text[i];

        if (font_is_valid_glyph((int)ch)) {
            total += font_get_glyph_width((int)ch);
        } else if (ctx->width_table != NULL) {
            total += ctx->width_table[ch];
        }
    }

    return total;
}

void font_draw_text(const char *text, int x, int y, uint16_t color, int scale)
{
    /*
     * O header nao expoe framebuffer/destino de desenho de alto nivel nem a
     * semantica de scale. Mantemos a API compilavel sem inventar comportamento.
     */
    (void)text;
    (void)x;
    (void)y;
    (void)color;
    (void)scale;
}

/* Teste headless curto para --selftest. Compile com -DBBB_FONT_SELFTEST. */
#ifdef BBB_FONT_SELFTEST
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    FontContext *ctx;
    static uint8_t widths[256];
    static uint8_t glyphs[FONT_GLYPH_COUNT * FONT_BYTES_PER_GLYPH];
    uint8_t buffer[128 * 128];
    char outside[2];
    char empty[1];
    int i;

    if (argc < 2 || strcmp(argv[1], "--selftest") != 0) {
        return 0;
    }

    font_init();
    ctx = font_get_context();

    for (i = 0; i < 256; ++i) {
        widths[i] = 9;
    }
    memset(glyphs, 0, sizeof(glyphs));
    ctx->width_table = widths;
    ctx->glyph_data = glyphs;
    ctx->size = sizeof(glyphs);
    ctx->loaded = true;

    empty[0] = '\0';
    if (font_measure_text(empty) != 0) {
        fprintf(stderr, "FAIL: largura de texto vazio != 0\n");
        return 1;
    }
    if (font_measure_text(NULL) != 0) {
        fprintf(stderr, "FAIL: largura de texto NULL != 0\n");
        return 1;
    }

    if (font_is_valid_glyph(FONT_GLYPH_COUNT)) {
        fprintf(stderr, "FAIL: indice fora do banco considerado valido\n");
        return 1;
    }
    if (font_get_glyph_width(FONT_GLYPH_COUNT) != 0) {
        fprintf(stderr, "FAIL: largura fora do banco != 0\n");
        return 1;
    }

    memset(buffer, 0, sizeof(buffer));
    outside[0] = (char)FONT_GLYPH_COUNT;
    outside[1] = '\0';
    if (font_render_glyph(FONT_GLYPH_COUNT, buffer, 128, 128, 0, 0, 255) != 0) {
        fprintf(stderr, "FAIL: render de glifo fora do banco nao deveria ter sucesso\n");
        return 1;
    }
    if (font_render_text(outside, buffer, 128, 128, 0, 0, 255) < 0) {
        fprintf(stderr, "FAIL: render de texto fora do banco falhou inesperadamente\n");
        return 1;
    }

    outside[0] = (char)255;
    outside[1] = '\0';
    memset(buffer, 0, sizeof(buffer));
    (void)font_render_text(outside, buffer, 128, 128, 0, 0, 255);

    printf("font selftest: OK\n");
    return 0;
}
#endif
```
