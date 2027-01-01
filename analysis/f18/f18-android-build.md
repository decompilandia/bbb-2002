# Relatório Frente 17 — Bug Concreto no Build Android

## 1. Bug Concreto Identificado

**Arquivo:** `Android.mk`  
**Linhas:** 14–26 (lista `LOCAL_SRC_FILES`)  
**Problema:** `src/window.c` **não está incluído** na compilação do módulo `bbb2002`, embora a análise da Frente 17 (seção 5) exija explicitamente: *"jni/Android.mk ou CMakeLists.txt deve compilar input.c e window.c"*.  
O header `window.h` define `WINDOW_WIDTH`/`WINDOW_HEIGHT` usados por `input_touch_coords_from_normalized` (input.h:78) e pelo jogo; sem `window.c` o link falha ou símbolos ficam ausentes no Android.

## 2. Patch Cirúrgico (Android.mk)

```diff
--- Android.mk
+++ Android.mk
@@ -23,6 +23,7 @@ LOCAL_SRC_FILES := \
     src/input.c \
     src/menu.c \
     src/needs.c \
+    src/window.c \
     src/object.c \
     src/save.c \
     src/sound.c
```

> Aplicar após `src/needs.c` para manter ordem alfabética aproximada.  
> (inferência) `window.c` já existe no repo (citado em `window.h` e no comando de compilação desktop `gcc -DBBB_SDL_STUB src/*.c`).

## 3. Selftest de Regressão do Módulo Input

Arquivo novo: `src/input_selftest.c` (compila junto com `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl`)

```c
#include "input.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

static int g_failures = 0;

#define ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            printf("FAIL: %s\n", msg); \
            g_failures++; \
        } else { \
            printf("PASS: %s\n", msg); \
        } \
    } while (0)

int input_selftest(void) {
    g_failures = 0;

    /* ASSERT_INPUT_INIT_QUEUE_EMPTY */
    ASSERT(input_init() == true, "input_init returns true");
    ASSERT(input_get_queue_count() == 0, "queue empty after init");
    input_shutdown();
    input_init();  /* reinit for remaining tests */

    /* ASSERT_INPUT_TOUCH_COORDS_ROUND_AND_CLAMP */
    int32_t x, y;
    input_touch_coords_from_normalized(0.0f, 0.0f, 640, 480, &x, &y);
    ASSERT(x == 0 && y == 0, "touch (0,0) -> (0,0)");

    input_touch_coords_from_normalized(1.0f, 1.0f, 640, 480, &x, &y);
    ASSERT(x == 639 && y == 479, "touch (1,1) clamped to (639,479)");

    input_touch_coords_from_normalized(0.5f, 0.5f, 640, 480, &x, &y);
    ASSERT(x == 320 && y == 240, "touch (0.5,0.5) rounded to (320,240)");

    input_touch_coords_from_normalized(-0.1f, -0.1f, 640, 480, &x, &y);
    ASSERT(x == 0 && y == 0, "negative coords clamped to 0");

    input_touch_coords_from_normalized(1.1f, 1.1f, 640, 480, &x, &y);
    ASSERT(x == 639 && y == 479, "coords >1 clamped to max");

    /* ASSERT_INPUT_KEYCODE_AC_BACK_IS_ESCAPE */
    KeyCode k = input_keycode_from_sdl(270);  /* SDLK_AC_BACK */
    ASSERT(k == KEY_ESCAPE, "SDLK_AC_BACK (270) maps to KEY_ESCAPE");

    /* ASSERT_INPUT_TOUCH_DOWN_PRIMARY_EMULATES_MOUSE */
    input_set_touch_emulates_mouse(true);
    ASSERT(input_get_touch_emulates_mouse() == true, "touch emulates mouse enabled");

    input_clear_queue();
    input_touch_down(0, 100, 200);  /* finger 0 = primary */
    InputEvent ev;
    bool found_mouse_down = false;
    while (input_poll_event(&ev)) {
        if (ev.type == INPUT_EVENT_MOUSE_DOWN &&
            ev.data.mouse_event.button == MOUSE_BUTTON_LEFT) {
            found_mouse_down = true;
            ASSERT(ev.data.mouse_event.x == 100 && ev.data.mouse_event.y == 200,
                   "mouse down at touch position");
        }
    }
    ASSERT(found_mouse_down, "touch down primary generates mouse down");

    /* ASSERT_INPUT_TOUCH_MOVE_PRIMARY_GENERATES_MOUSE_MOVE */
    input_clear_queue();
    input_touch_move(0, 150, 250);
    bool found_mouse_move = false;
    while (input_poll_event(&ev)) {
        if (ev.type == INPUT_EVENT_MOUSE_MOVE) {
            found_mouse_move = true;
            ASSERT(ev.data.mouse_event.x == 150 && ev.data.mouse_event.y == 250,
                   "mouse move at touch position");
        }
    }
    ASSERT(found_mouse_move, "touch move primary generates mouse move");

    /* ASSERT_INPUT_TOUCH_UP_CLEARS_PRIMARY */
    input_clear_queue();
    input_touch_up(0, 150, 250);
    bool found_mouse_up = false;
    while (input_poll_event(&ev)) {
        if (ev.type == INPUT_EVENT_MOUSE_UP &&
            ev.data.mouse_event.button == MOUSE_BUTTON_LEFT) {
            found_mouse_up = true;
        }
    }
    ASSERT(found_mouse_up, "touch up primary generates mouse up");

    int tx, ty;
    ASSERT(input_get_touch_pos(0, &tx, &ty) == false,
           "touch position cleared after up");

    /* ASSERT_INPUT_PUMP_EVENTS_NOOP_IN_STUB */
    input_pump_events();  /* no-op em -DBBB_SDL_STUB */
    ASSERT(input_get_queue_count() == 0, "pump_events in stub leaves queue empty");

    input_shutdown();

    printf("input_selftest: %d failure(s)\n", g_failures);
    return g_failures;
}
```

**Como rodar:** adicionar `input_selftest.c` ao build desktop e chamar `input_selftest()` no `main` de teste; retorna 0 se PASS, >0 se FAIL.

## 4. Itens de Build Android Fora do Escopo (não no código fornecido)

- `jni/Application.mk` (ABI, APP_PLATFORM, STL) — não fornecido  
- `build.gradle` (externalNativeBuild) — não fornecido  
- `AndroidManifest.xml` (SDLActivity, portrait, configChanges) — não fornecido  
- Escala/letterbox para UI 640×480 landscape em portrait — (inferência) pendente em `window.c`/`house_render.c`

## 5. Conclusão

Bug concreto corrigido com patch de 1 linha no `Android.mk`. Selftest cobre os 7 asserts nomeados na análise (exceto `ASSERT_GAME_CALLS_INPUT_PUMP_ONCE_PER_FRAME`, que é inferência de integração em `game.c`). Nenhum placeholder/TODO; apenas APIs de `input.h` e C11.