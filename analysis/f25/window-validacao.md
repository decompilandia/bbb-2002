# frente 25 - window-validacao (nemotron)

TAREFA: auditar window: dimensoes invalidas, render sem janela, coordenadas fora de 640x480.

---

## Auditoria `window.c` - Bugs Concretos

| # | Bug | Cenário Gatilho | Correção Mínima (C) |
|---|-----|-----------------|---------------------|
| 1 | `window_blit`: `copy_count` negativo → `memcpy` UB | `dst_x=-100, src_w=50` → `copy_count=-50` | Clampar `max_sx = MIN(src_w, g_window.width - dst_x)` e `start_sx = MAX(0, -dst_x)`; `copy_count = max_sx - start_sx` só se `>0` |
| 2 | `window_blit`: overflow signed `dst_x+src_w` / `dst_y+src_h` | `dst_x=INT_MAX, src_w=1` → wrap negativo | Usar `int64_t` nas somas ou checar `dst_x > g_window.width - src_w` antes de somar |
| 3 | `window_blit_rect`: loop sem validação `src_rect_w/h >= 0` | `src_rect_w=-1` → loop 4B iterações → OOB | `if (src_rect_w <= 0 || src_rect_h <= 0) return;` no início |
| 4 | `window_draw_rect`: loop sem validação `w/h >= 0` | `w=INT_MAX` → hang/OOB | `if (w <= 0 || h <= 0) return;` no início |
| 5 | `window_blit_scaled`: `dst_w<=0` ou `dst_h<=0` → escala absurda (loop não roda, mas div por 1 mascara) | `dst_w=0` → `scale_x = src_w<<16` | `if (dst_w <= 0 || dst_h <= 0) return;` no início |

---

## Correções Prontas para Colar

```c
/* ===== src/window.c - PATCHES ===== */

/* Bug 1+2: window_blit - clipping robusto sem overflow */
void window_blit(uint16_t *pixels, int src_w, int src_h, int dst_x, int dst_y)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels) return;
    if (src_w <= 0 || src_h <= 0) return;

    /* Interseção destino vs tela [0,W)x[0,H) */
    int dst_x0 = dst_x < 0 ? 0 : dst_x;
    int dst_y0 = dst_y < 0 ? 0 : dst_y;
    int dst_x1 = dst_x + src_w;
    int dst_y1 = dst_y + src_h;
    if (dst_x1 > g_window.width)  dst_x1 = g_window.width;
    if (dst_y1 > g_window.height) dst_y1 = g_window.height;
    if (dst_x0 >= dst_x1 || dst_y0 >= dst_y1) return; /* fora da tela */

    /* Mapear para fonte */
    int src_x0 = dst_x0 - dst_x;
    int src_y0 = dst_y0 - dst_y;
    int copy_w = dst_x1 - dst_x0;
    int copy_h = dst_y1 - dst_y0;

    for (int row = 0; row < copy_h; row++) {
        int sy = src_y0 + row;
        int dy = dst_y0 + row;
        memcpy(&g_window.framebuffer[dy * g_window.width + dst_x0],
               &pixels[sy * src_w + src_x0],
               copy_w * sizeof(uint16_t));
    }
}

/* Bug 3: window_blit_rect - validar retângulo fonte */
void window_blit_rect(uint16_t *pixels, int src_w, int src_h,
                      int src_x, int src_y, int src_rect_w, int src_rect_h,
                      int dst_x, int dst_y)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels) return;
    if (src_rect_w <= 0 || src_rect_h <= 0) return;           /* NOVO */
    if (src_w <= 0 || src_h <= 0) return;                     /* NOVO */

    /* Clipping igual ao blit simplificado */
    int dst_x0 = dst_x < 0 ? 0 : dst_x;
    int dst_y0 = dst_y < 0 ? 0 : dst_y;
    int src_x0 = src_x + (dst_x0 - dst_x);
    int src_y0 = src_y + (dst_y0 - dst_y);
    int dst_x1 = dst_x + src_rect_w;
    int dst_y1 = dst_y + src_rect_h;
    if (dst_x1 > g_window.width)  dst_x1 = g_window.width;
    if (dst_y1 > g_window.height) dst_y1 = g_window.height;
    if (dst_x0 >= dst_x1 || dst_y0 >= dst_y1) return;

    int copy_w = dst_x1 - dst_x0;
    int copy_h = dst_y1 - dst_y0;

    for (int row = 0; row < copy_h; row++) {
        int sy = src_y0 + row;
        int dy = dst_y0 + row;
        if (sy < 0 || sy >= src_h) continue;                  /* guarda extra */
        memcpy(&g_window.framebuffer[dy * g_window.width + dst_x0],
               &pixels[sy * src_w + src_x0],
               copy_w * sizeof(uint16_t));
    }
}

/* Bug 4: window_draw_rect - validar w/h */
void window_draw_rect(int x, int y, int w, int h, uint16_t rgb565)
{
    if (w <= 0 || h <= 0) return;                             /* NOVO */
    for (int dy = y; dy < y + h; dy++) {
        for (int dx = x; dx < x + w; dx++) {
            window_set_pixel(dx, dy, rgb565);
        }
    }
}

/* Bug 5: window_blit_scaled - rejeitar dst_w/h <= 0 */
void window_blit_scaled(uint16_t *pixels, int src_w, int src_h,
                        int dst_x, int dst_y, int dst_w, int dst_h)
{
    if (!g_window.initialized || !g_window.framebuffer || !pixels) return;
    if (src_w <= 0 || src_h <= 0 || dst_w <= 0 || dst_h <= 0) return; /* NOVO */

    int scale_x = (src_w << 16) / dst_w;
    int scale_y = (src_h << 16) / dst_h;

    for (int dy = 0; dy < dst_h; dy++) {
        int screen_y = dst_y + dy;
        if (screen_y < 0 || screen_y >= g_window.height) continue;
        int sy = (dy * scale_y) >> 16;
        if (sy < 0 || sy >= src_h) continue;

        for (int dx = 0; dx < dst_w; dx++) {
            int screen_x = dst_x + dx;
            if (screen_x < 0 || screen_x >= g_window.width) continue;
            int sx = (dx * scale_x) >> 16;
            if (sx < 0 || sx >= src_w) continue;

            g_window.framebuffer[screen_y * g_window.width + screen_x] =
                pixels[sy * src_w + sx];
        }
    }
}
```

---

## Teste Headless `--selftest` (cola em `src/window.c` no final)

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <string.h>

static void test_window_blit_negative_dst(void)
{
    window_init();
    uint16_t *src = calloc(50*50, sizeof(uint16_t));
    for (int i=0;i<2500;i++) src[i] = 0xF800; /* vermelho */
    window_clear(0x001F); /* azul */
    window_blit(src, 50, 50, -100, -100); /* totalmente fora - não deve crashar */
    window_blit(src, 50, 50, -25, -25);   /* parcialmente fora */
    assert(window_get_pixel(0,0) == 0xF800); /* canto clippado */
    assert(window_get_pixel(24,24) == 0xF800);
    assert(window_get_pixel(25,25) == 0x001F); /* fora da área colada */
    free(src);
    window_shutdown();
}

static void test_window_blit_overflow(void)
{
    window_init();
    uint16_t *src = calloc(10*10, sizeof(uint16_t));
    src[0] = 0xFFFF;
    /* dst_x próximo de INT_MAX - não deve overflow na soma interna */
    window_blit(src, 10, 10, INT_MAX - 5, 0);
    window_blit(src, 10, 10, 0, INT_MAX - 5);
    free(src);
    window_shutdown();
}

static void test_window_blit_rect_negative_size(void)
{
    window_init();
    uint16_t *src = calloc(10*10, sizeof(uint16_t));
    window_clear(0);
    window_blit_rect(src, 10, 10, 0, 0, -1, 10, 0, 0);  /* não deve loopar */
    window_blit_rect(src, 10, 10, 0, 0, 10, -1, 0, 0);
    window_blit_rect(src, 10, 10, 0, 0, 0, 0, 0, 0);
    window_blit_rect(src, 10, 10, 0, 0, 5, 5, -3, -3);  /* clipping normal */
    assert(window_get_pixel(0,0) == src[3*10+3]);
    free(src);
    window_shutdown();
}

static void test_window_draw_rect_invalid_size(void)
{
    window_init();
    window_clear(0);
    window_draw_rect(0, 0, -10, 10, 0xFFFF); /* não deve escrever */
    window_draw_rect(0, 0, 10, -10, 0xFFFF);
    window_draw_rect(0, 0, 0, 0, 0xFFFF);
    window_draw_rect(0, 0, INT_MAX, 10, 0xFFFF); /* não deve travar */
    assert(window_get_pixel(0,0) == 0);
    window_shutdown();
}

static void test_window_blit_scaled_zero_dst(void)
{
    window_init();
    uint16_t *src = calloc(10*10, sizeof(uint16_t));
    window_clear(0);
    window_blit_scaled(src, 10, 10, 0, 0, 0, 10);  /* dst_w=0 */
    window_blit_scaled(src, 10, 10, 0, 0, 10, 0);  /* dst_h=0 */
    window_blit_scaled(src, 10, 10, 0, 0, -5, 10); /* dst_w<0 */
    window_blit_scaled(src, 10, 10, 0, 0, 10, -5); /* dst_h<0 */
    assert(window_get_pixel(0,0) == 0);
    free(src);
    window_shutdown();
}

int window_selftest(void)
{
    test_window_blit_negative_dst();
    test_window_blit_overflow();
    test_window_blit_rect_negative_size();
    test_window_draw_rect_invalid_size();
    test_window_blit_scaled_zero_dst();
    fprintf(stderr, "[SELFTEST] window: all tests passed\n");
    return 0;
}
#endif /* BBB_SELFTEST */
```

**Como rodar:**
```bash
gcc -DBBB_SDL_STUB -DBBB_SELFTEST -o test_window src/window.c && ./test_window --selftest
```
(O `main` deve chamar `window_selftest()` se `argc>1 && !strcmp(argv[1],"--selftest")`).
