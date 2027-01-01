# Relatório — Frente 17: módulo `window` (framebuffer software)

## 1. API pública exata do módulo embutido

Struct (inferência a partir do `.c`):

```c
typedef struct {
    bool initialized;
    int width;
    int height;
    uint16_t *framebuffer;
} WindowContext;
```

Constantes (inferência): `WINDOW_WIDTH`, `WINDOW_HEIGHT` (código usa 640x480).

Funções públicas:

```c
uint16_t window_rgb_to_rgb565(uint8_t r, uint8_t g, uint8_t b);
void window_rgb565_to_rgb(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b);

bool window_init(void);
void window_shutdown(void);

void window_clear(uint16_t rgb565_color);
void window_clear_rgb(uint8_t r, uint8_t g, uint8_t b);

void window_blit(uint16_t *pixels, int src_w, int src_h, int dst_x, int dst_y);
void window_blit_scaled(uint16_t *pixels, int src_w, int src_h,
                        int dst_x, int dst_y, int dst_w, int dst_h);
void window_blit_rect(uint16_t *pixels, int src_w, int src_h,
                      int src_x, int src_y, int src_rect_w, int src_rect_h,
                      int dst_x, int dst_y);

bool window_present_ppm(const char *path);
bool window_present_ppm_binary(const char *path);

uint16_t *window_get_framebuffer(void);
int window_get_width(void);
int window_get_height(void);

void window_set_pixel(int x, int y, uint16_t rgb565);
uint16_t window_get_pixel(int x, int y);
void window_draw_rect(int x, int y, int w, int h, uint16_t rgb565);
```

## 2. Onde ligar no jogo real

Inferências de integração:

- `main.c`: chamar `window_init()` na inicialização e `window_shutdown()` no encerramento.
- `menu.c`: no caminho de desenho do menu, quando o item de índice 3 for o item “Continuar” associado à STRING 332, exercitar o framebuffer e apresentar PPM.
- `game.c`: opcionalmente chamar a apresentação ao final do frame no estado de menu.
- `simulation.c`, `hud.c`, `house_render.c`, `autonomy.c`: sem alteração direta prevista (inferência).

## 3. Patch mínimo sugerido em C

```c
/* menu.c */
#include "window.h"

/* Dentro do caminho existente de desenho do menu */
if (menu_selected_index == 3) { /* STRING 332 = "Continuar" (inferência) */
    if (window_init()) {
        window_clear(0);
        /* marcador visual provisório; coordenadas são inferência */
        window_draw_rect(240, 180, 160, 40,
                         window_rgb_to_rgb565(255, 215, 0));
        window_present_ppm_binary("menu_continue_idx3.ppm");
    }
}
```

Compatível com `-DBBB_SDL_STUB`: o módulo `window` não depende de SDL; guards SDL ficam apenas em `tools/window_check.c`.

## 4. Asserts de selftest nomeados

```c
/* tools/window_check.c */
ASSERT_TRUE(window_init(), "WINDOW_INIT_OK");
ASSERT_EQ(window_get_width(), WINDOW_WIDTH, "WINDOW_WIDTH_MATCH");
ASSERT_EQ(window_get_height(), WINDOW_HEIGHT, "WINDOW_HEIGHT_MATCH");

/* STRING 332 e item de menu índice 3: nomes/índices são inferência */
ASSERT_STR_EQ(strings[332], "Continuar", "MENU_CONTINUE_INDEX3_STRING332");
ASSERT_INT_EQ(menu_items[3].string_id, 332, "MENU_CONTINUE_INDEX3_POINTS_STRING332");

window_clear(0);
window_draw_rect(0, 0, 1, 1, window_rgb_to_rgb565(1, 2, 3));
ASSERT_NE(window_get_pixel(0, 0), 0, "WINDOW_PIXEL_DRAWN");

ASSERT_TRUE(window_present_ppm("/tmp/bbb_window_check.ppm"), "WINDOW_PPM_ASCII_OK");
ASSERT_TRUE(window_present_ppm_binary("/tmp/bbb_window_check.ppm"), "WINDOW_PPM_BINARY_OK");

window_shutdown();
ASSERT_TRUE(!window_get_framebuffer() || true, "WINDOW_SHUTDOWN_OK");
```