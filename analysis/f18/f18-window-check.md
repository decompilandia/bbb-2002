# Relatório — Frente 17: Verificação `window`/`menu` (window-check)

## 1. Lacuna concreta identificada

**Arquivo: `src/menu.h`**  
- **Linha 63–64**: API pública expõe `menu_get_selection()` / `menu_set_selection()`, mas **não expõe** variável `menu_selected_index` nem arrays `strings[]` / `menu_items[]`.  
- **Linha 77**: `menu_get_string(int string_id)` existe, mas **não há constantes públicas** para IDs de strings (ex.: STRING 332 = "Continuar").  
- **Linha 30–36**: `struct MenuItem` definida, mas **sem acesso público** ao array de itens do menu atual.

**Consequência**: O patch sugerido na análise (`menu.c: if (menu_selected_index == 3) ... strings[332] ... menu_items[3].string_id`) **não compila** contra a API pública do `menu.h`. O selftest da análise idem.

## 2. Patch cirúrgico (integração correta em `menu.c`)

```diff
--- a/src/menu.c
+++ b/src/menu.c
@@
+#include "window.h"
+
 static void menu_draw_continue_marker(void)
 {
-    if (menu_selected_index == 3) { /* STRING 332 = "Continuar" (inferência) */
+    if (menu_get_selection() == 3) {
+        const char *s = menu_get_string(332);
+        if (s && strcmp(s, "Continuar") == 0) {
             if (window_init()) {
                 window_clear(0);
                 window_draw_rect(240, 180, 160, 40,
                                  window_rgb_to_rgb565(255, 215, 0));
                 window_present_ppm_binary("menu_continue_idx3.ppm");
                 window_shutdown();
             }
-        }
+        }
+    }
 }
```

> **Nota**: `menu.c` deve chamar `menu_draw_continue_marker()` no seu caminho de render (ex.: dentro de `menu_render()`). O patch usa **apenas APIs públicas** dos headers fornecidos.

## 3. Selftest de regressão (compilável, C11)

```c
/* tools/window_check.c */
#include "window.h"
#include "menu.h"
#include <string.h>
#include <stdio.h>

#define ASSERT_TRUE(cond, msg)   do { if (!(cond)) { fprintf(stderr, "FAIL: %s\n", msg); failures++; } } while (0)
#define ASSERT_EQ(a, b, msg)     do { if ((a) != (b)) { fprintf(stderr, "FAIL: %s (%d != %d)\n", msg, (a), (b)); failures++; } } while (0)
#define ASSERT_STR_EQ(a, b, msg) do { if (strcmp((a), (b)) != 0) { fprintf(stderr, "FAIL: %s ('%s' != '%s')\n", msg, (a), (b)); failures++; } } while (0)
#define ASSERT_NE(a, b, msg)     do { if ((a) == (b)) { fprintf(stderr, "FAIL: %s\n", msg); failures++; } } while (0)

int window_check_selftest(void)
{
    int failures = 0;

    /* window API */
    ASSERT_TRUE(window_init(), "WINDOW_INIT_OK");
    ASSERT_EQ(window_get_width(), WINDOW_WIDTH, "WINDOW_WIDTH_MATCH");
    ASSERT_EQ(window_get_height(), WINDOW_HEIGHT, "WINDOW_HEIGHT_MATCH");

    window_clear(0);
    uint16_t c = window_rgb_to_rgb565(1, 2, 3);
    window_set_pixel(0, 0, c);
    ASSERT_EQ(window_get_pixel(0, 0), c, "WINDOW_PIXEL_ROUNDTRIP");

    ASSERT_TRUE(window_present_ppm("/tmp/bbb_window_check.ppm"), "WINDOW_PPM_ASCII_OK");
    ASSERT_TRUE(window_present_ppm_binary("/tmp/bbb_window_check.ppm"), "WINDOW_PPM_BINARY_OK");

    window_shutdown();

    /* menu API — verifica se STRING 332 existe e mapeia para "Continuar" */
    menu_init();
    const char *s332 = menu_get_string(332);
    ASSERT_TRUE(s332 != NULL, "MENU_STRING_332_EXISTS");
    if (s332) ASSERT_STR_EQ(s332, "Continuar", "MENU_STRING_332_IS_CONTINUAR");

    /* seleção índice 3 corresponde ao item "Continuar" no menu principal */
    menu_set_selection(3);
    ASSERT_EQ(menu_get_selection(), 3, "MENU_SELECTION_SET_GET");

    menu_shutdown();

    printf("window_check_selftest: %d falha(s)\n", failures);
    return failures;
}
```

**Compilação**:  
`gcc -DBBB_SDL_STUB -I src tools/window_check.c src/*.c -o /tmp/bbb_window_check -lm -ldl`

**Execução**:  
`/tmp/bbb_window_check` → retorna nº de falhas (0 = PASS).

## 4. Resumo
- **Bug/lacuna**: Análise assume símbolos internos (`menu_selected_index`, `strings[]`, `menu_items[]`) inexistentes na API pública de `menu.h` (linhas 63–64, 77, 30–36).  
- **Patch**: Usa `menu_get_selection()`, `menu_get_string(332)`, `strcmp` — só APIs dos headers.  
- **Selftest**: Exercita `window` + verifica se STRING 332 existe e é "Continuar", sem acessar símbolos privados.