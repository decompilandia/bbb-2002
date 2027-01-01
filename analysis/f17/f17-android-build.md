# Frente 17 — Relatório de integração do módulo de input

## 1. API pública exata observada em `input.c`

Funções públicas:

| Função | Assinatura |
|---|---|
| Inicialização | `bool input_init(void);` |
| Encerramento | `void input_shutdown(void);` |
| Conversão touch | `void input_touch_coords_from_normalized(float nx, float ny, int width, int height, int32_t *x, int32_t *y);` |
| Mapeamento SDL key | `KeyCode input_keycode_from_sdl(int32_t sdl_key);` |
| Emulação touch→mouse | `void input_set_touch_emulates_mouse(bool enabled);` |
| Estado emulação | `bool input_get_touch_emulates_mouse(void);` |
| Touch down | `void input_touch_down(int32_t finger_id, int32_t x, int32_t y);` |
| Touch move | `void input_touch_move(int32_t finger_id, int32_t x, int32_t y);` |
| Touch up | `void input_touch_up(int32_t finger_id, int32_t x, int32_t y);` |
| Pump de plataforma | `void input_pump_events(void);` |
| Poll de evento | `bool input_poll_event(InputEvent *event);` |
| Estado de tecla | `bool input_is_key_down(KeyCode key);` |
| Estado de mouse | `bool input_is_mouse_down(MouseButton button);` |
| Posição do mouse | `void input_get_mouse_pos(int *x, int *y);` |
| Posição de toque | `bool input_get_touch_pos(int finger_id, int *x, int *y);` |
| Limpar fila | `void input_clear_queue(void);` |
| Postar evento sintético | `void input_post_event(const InputEvent *event);` |
| Contagem da fila | `int input_get_queue_count(void);` |

Tipos/constantes usados pelo módulo, definidos em `input.h` e observados no `.c`:

- `InputEvent` com campo `type` e união `data` contendo `key_event`, `mouse_event`, `touch_event`.
- `KeyCode`, `MouseButton`.
- Eventos: `INPUT_EVENT_QUIT`, `INPUT_EVENT_KEY_DOWN`, `INPUT_EVENT_KEY_UP`, `INPUT_EVENT_MOUSE_DOWN`, `INPUT_EVENT_MOUSE_UP`, `INPUT_EVENT_MOUSE_MOVE`, `INPUT_EVENT_TOUCH_DOWN`, `INPUT_EVENT_TOUCH_MOVE`, `INPUT_EVENT_TOUCH_UP`.
- Teclas: `KEY_ESCAPE`, `KEY_ENTER`, `KEY_SPACE`, `KEY_UP`, `KEY_DOWN`, `KEY_LEFT`, `KEY_RIGHT`, `KEY_F1`..`KEY_F12`, `KEY_UNKNOWN`; letras/números mapeados diretamente.
- Mouse: `MOUSE_BUTTON_LEFT`, `MOUSE_BUTTON_RIGHT`, `MOUSE_BUTTON_MIDDLE`.
- Modificadores: `MOD_SHIFT`, `MOD_CTRL`, `MOD_ALT`, `MOD_GUI`.
- Macros externas: `INPUT_QUEUE_SIZE` em `input.h`; `WINDOW_WIDTH`, `WINDOW_HEIGHT` em `window.h`.

Observação: `MAX_TOUCHES` é interno ao `.c` (`static`), não é API pública.

## 2. Onde ligar no jogo real

Inferências marcadas como tal.

- `main.c`: chamar `input_init()` após criar a janela; chamar `input_pump_events()` uma vez por frame antes da atualização; chamar `input_shutdown()` antes de sair. (inferência)
- `game.c`: centralizar `while (input_poll_event(&ev))` e despachar `QUIT`, teclas, mouse e touch. (inferência)
- `hud.c`, `menu.c`, `house_render.c`: consumir `input_get_mouse_pos`, `input_get_touch_pos` e eventos de mouse/touch para hit-test de botões, menus e seleção visual. (inferência)
- `simulation.c`, `autonomy.c`: não devem acessar input diretamente; devem receber comandos de alto nível derivados do input. (inferência)

Strings/mecânicas não foram inventadas; apenas a camada de input já existente foi considerada.

## 3. Patch mínimo sugerido em C

Compatível com `gnu99` e com `-DBBB_SDL_STUB`:

```c
#include "input.h"

static void game_handle_input(void) {
    InputEvent ev;

    while (input_poll_event(&ev)) {
        switch (ev.type) {
            case INPUT_EVENT_QUIT:
                g_running = false;
                break;

            case INPUT_EVENT_KEY_DOWN:
            case INPUT_EVENT_KEY_UP:
                /* despacho existente de teclado */
                break;

            case INPUT_EVENT_MOUSE_DOWN:
            case INPUT_EVENT_MOUSE_UP:
            case INPUT_EVENT_MOUSE_MOVE:
            case INPUT_EVENT_TOUCH_DOWN:
            case INPUT_EVENT_TOUCH_MOVE:
            case INPUT_EVENT_TOUCH_UP:
                /* despacho existente de mouse/toque */
                break;

            default:
                break;
        }
    }
}

void game_frame(void) {
    input_pump_events();   /* no-op seguro em -DBBB_SDL_STUB */
    game_handle_input();
    /* update/render existentes permanecem inalterados */
}
```

## 4. Asserts de selftest nomeados

- `ASSERT_INPUT_INIT_QUEUE_EMPTY`
- `ASSERT_INPUT_TOUCH_COORDS_ROUND_AND_CLAMP`
- `ASSERT_INPUT_KEYCODE_AC_BACK_IS_ESCAPE`
- `ASSERT_INPUT_TOUCH_DOWN_PRIMARY_EMULATES_MOUSE`
- `ASSERT_INPUT_TOUCH_MOVE_PRIMARY_GENERATES_MOUSE_MOVE`
- `ASSERT_INPUT_TOUCH_UP_CLEARS_PRIMARY`
- `ASSERT_INPUT_PUMP_EVENTS_NOOP_IN_STUB`
- `ASSERT_GAME_CALLS_INPUT_PUMP_ONCE_PER_FRAME` (inferência)

## 5. O que falta para build Android e touch portrait

- `jni/Android.mk` ou `CMakeLists.txt` deve compilar `input.c` e `window.c`, com include path para SDL2 e `WINDOW_WIDTH`/`WINDOW_HEIGHT`.
- `jni/Application.mk`: definir ABI, `APP_PLATFORM` e STL compatível.
- `build.gradle`: configurar `externalNativeBuild` para ndk-build/CMake e empacotar `libmain.so`.
- `AndroidManifest.xml`: usar `SDLActivity`, `screenOrientation="portrait"`, `configChanges` para orientação/tamanho, e nome da biblioteca nativa.
- Garantir headers de `stdbool.h`/`stdint.h` via `input.h`/`window.h`.
- Touch portrait: `input_touch_coords_from_normalized` já usa `width`/`height` reais da janela; se a UI original assumir 640x480 em paisagem, será necessário escala/letterbox adicional. (inferência)
- `-DBBB_SDL_STUB`: `input_pump_events` compila sem SDL2; não chamar APIs SDL2 fora de `#ifdef SDL2_AVAILABLE`.