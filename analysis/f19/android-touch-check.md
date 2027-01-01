# frente 19 - android-touch-check (beam)

TAREFA: auditar input/touch Android: coordenadas normalizadas, dedo primario, volta=Esc; patch do que estiver inconsistente com o clique de mouse + teste de conversao de coordenadas.

---

## 1. Auditoria curta (segundo os headers)

- Os headers já declaram toda a API de touch, mas **não fixam semântica operacional**:
  - `input_touch_coords_from_normalized()` exige conversão `0..1 -> pixels`, arredondamento e clamp `[0, w-1] x [0, h-1]`, mas não diz se o fator é `width` ou `width-1`. Inference adotada: `round(nx * width)` com clamp superior, que é a conversão usual de coordenada normalizada para coluna de pixel.
  - Não existe constante/ID explícito de “dedo primário”; a única inferência possível é: **primeiro dedo ativo**.
  - `input_touch_down/move/up()` processam toque em pixels, e o dedo primário deve gerar também `MOUSE_DOWN/MOVE/UP` quando `input_get_touch_emulates_mouse()` for verdadeiro, para ficar consistente com clique de mouse.
  - `input_keycode_from_sdl()` deve mapear `SDLK_AC_BACK`/valor 270 para `KEY_ESCAPE` (botão voltar do Android).
  - Faltam nos headers: política de overflow da fila, número máximo de toques, ordem exata entre evento de toque e evento de mouse emulado, e arredondamento exato (half-up vs. floor). O patch abaixo documenta as inferências adotadas.
- Inconsistência principal com clique de mouse: toque primário precisa atualizar posição do mouse, marcar botão esquerdo pressionado/solto e enfileirar `MOUSE_DOWN`/`MOUSE_UP`, além do evento de toque.

## 2. Patch C completo (substituir/criar `src/input.c`)

```c
#include "input.h"
#include "window.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifndef BBB_SDL_STUB
#include <SDL2/SDL.h>
#endif

#define INPUT_MAX_KEYS     1024
#define INPUT_MAX_TOUCHES 16

typedef struct {
    bool active;
    int32_t id;
    int32_t x;
    int32_t y;
} TouchSlot;

static InputEvent input_queue[INPUT_QUEUE_SIZE];
static int input_queue_head;
static int input_queue_tail;
static int input_queue_count;

static bool key_state[INPUT_MAX_KEYS];
static bool mouse_state[8];
static int mouse_x;
static int mouse_y;

static TouchSlot touch_slots[INPUT_MAX_TOUCHES];
static bool has_primary_touch;
static int32_t primary_touch_id;
static bool touch_emulates_mouse_flag;

static void queue_push(const InputEvent *event)
{
    if (event == NULL || input_queue_count >= INPUT_QUEUE_SIZE) {
        return;
    }
    input_queue[input_queue_tail] = *event;
    input_queue_tail = (input_queue_tail + 1) % INPUT_QUEUE_SIZE;
    ++input_queue_count;
}

static TouchSlot *find_touch_slot(int32_t finger_id, bool create)
{
    int i;

    for (i = 0; i < INPUT_MAX_TOUCHES; ++i) {
        if (touch_slots[i].active && touch_slots[i].id == finger_id) {
            return &touch_slots[i];
        }
    }

    if (!create) {
        return NULL;
    }

    for (i = 0; i < INPUT_MAX_TOUCHES; ++i) {
        if (!touch_slots[i].active) {
            touch_slots[i].active = false;
            touch_slots[i].id = finger_id;
            touch_slots[i].x = 0;
            touch_slots[i].y = 0;
            return &touch_slots[i];
        }
    }

    return NULL;
}

static void remove_touch_slot(int32_t finger_id)
{
    int i;

    for (i = 0; i < INPUT_MAX_TOUCHES; ++i) {
        if (touch_slots[i].active && touch_slots[i].id == finger_id) {
            touch_slots[i].active = false;
            touch_slots[i].id = 0;
            touch_slots[i].x = 0;
            touch_slots[i].y = 0;
        }
    }
}

static void choose_next_primary_touch(void)
{
    int i;

    has_primary_touch = false;
    primary_touch_id = 0;

    for (i = 0; i < INPUT_MAX_TOUCHES; ++i) {
        if (touch_slots[i].active) {
            has_primary_touch = true;
            primary_touch_id = touch_slots[i].id;
            return;
        }
    }
}

bool input_init(void)
{
    memset(key_state, 0, sizeof(key_state));
    memset(mouse_state, 0, sizeof(mouse_state));
    memset(touch_slots, 0, sizeof(touch_slots));

    input_queue_head = 0;
    input_queue_tail = 0;
    input_queue_count = 0;

    mouse_x = 0;
    mouse_y = 0;
    has_primary_touch = false;
    primary_touch_id = 0;

#ifdef __ANDROID__
    touch_emulates_mouse_flag = true;
#else
    touch_emulates_mouse_flag = false;
#endif

    return true;
}

void input_shutdown(void)
{
    input_clear_queue();
    memset(key_state, 0, sizeof(key_state));
    memset(mouse_state, 0, sizeof(mouse_state));
    memset(touch_slots, 0, sizeof(touch_slots));
    has_primary_touch = false;
    primary_touch_id = 0;
}

void input_pump_events(void)
{
#ifndef BBB_SDL_STUB
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT: {
                InputEvent out;
                memset(&out, 0, sizeof(out));
                out.type = INPUT_EVENT_QUIT;
                queue_push(&out);
                break;
            }

            case SDL_KEYDOWN: {
                KeyCode key = input_keycode_from_sdl((int32_t)event.key.keysym.sym);
                InputEvent out;
                memset(&out, 0, sizeof(out));
                if (key != KEY_UNKNOWN && key >= 0 && key < INPUT_MAX_KEYS) {
                    key_state[key] = true;
                }
                out.type = INPUT_EVENT_KEY_DOWN;
                out.data.key_event.key = key;
                out.data.key_event.modifiers = (uint16_t)event.key.keysym.mod;
                queue_push(&out);
                break;
            }

            case SDL_KEYUP: {
                KeyCode key = input_keycode_from_sdl((int32_t)event.key.keysym.sym);
                InputEvent out;
                memset(&out, 0, sizeof(out));
                if (key != KEY_UNKNOWN && key >= 0 && key < INPUT_MAX_KEYS) {
                    key_state[key] = false;
                }
                out.type = INPUT_EVENT_KEY_UP;
                out.data.key_event.key = key;
                out.data.key_event.modifiers = (uint16_t)event.key.keysym.mod;
                queue_push(&out);
                break;
            }

            case SDL_MOUSEBUTTONDOWN: {
                MouseButton button = (MouseButton)event.button.button;
                InputEvent out;
                memset(&out, 0, sizeof(out));
                if (button >= MOUSE_BUTTON_LEFT && button <= MOUSE_BUTTON_MIDDLE) {
                    mouse_state[button] = true;
                }
                mouse_x = event.button.x;
                mouse_y = event.button.y;
                out.type = INPUT_EVENT_MOUSE_DOWN;
                out.data.mouse_event.x = mouse_x;
                out.data.mouse_event.y = mouse_y;
                out.data.mouse_event.button = button;
                queue_push(&out);
                break;
            }

            case SDL_MOUSEBUTTONUP: {
                MouseButton button = (MouseButton)event.button.button;
                InputEvent out;
                memset(&out, 0, sizeof(out));
                if (button >= MOUSE_BUTTON_LEFT && button <= MOUSE_BUTTON_MIDDLE) {
                    mouse_state[button] = false;
                }
                mouse_x = event.button.x;
                mouse_y = event.button.y;
                out.type = INPUT_EVENT_MOUSE_UP;
                out.data.mouse_event.x = mouse_x;
                out.data.mouse_event.y = mouse_y;
                out.data.mouse_event.button = button;
                queue_push(&out);
                break;
            }

            case SDL_MOUSEMOTION: {
                InputEvent out;
                memset(&out, 0, sizeof(out));
                mouse_x = event.motion.x;
                mouse_y = event.motion.y;
                out.type = INPUT_EVENT_MOUSE_MOVE;
                out.data.mouse_event.x = mouse_x;
                out.data.mouse_event.y = mouse_y;
                out.data.mouse_event.button = 0;
                queue_push(&out);
                break;
            }

            case SDL_FINGERDOWN: {
                int width = window_get_width();
                int height = window_get_height();
                int32_t x;
                int32_t y;

                if (width <= 0) {
                    width = WINDOW_WIDTH;
                }
                if (height <= 0) {
                    height = WINDOW_HEIGHT;
                }

                input_touch_coords_from_normalized(event.tfinger.x,
                                                  event.tfinger.y,
                                                  width,
                                                  height,
                                                  &x,
                                                  &y);
                input_touch_down((int32_t)event.tfinger.fingerId, x, y);
                break;
            }

            case SDL_FINGERMOTION: {
                int width = window_get_width();
                int height = window_get_height();
                int32_t x;
                int32_t y;

                if (width <= 0) {
                    width = WINDOW_WIDTH;
                }
                if (height <= 0) {
                    height = WINDOW_HEIGHT;
                }

                input_touch_coords_from_normalized(event.tfinger.x,
                                                  event.tfinger.y,
                                                  width,
                                                  height,
                                                  &x,
                                                  &y);
                input_touch_move((int32_t)event.tfinger.fingerId, x, y);
                break;
            }

            case SDL_FINGERUP: {
                int width = window_get_width();
                int height = window_get_height();
                int32_t x;
                int32_t y;

                if (width <= 0) {
                    width = WINDOW_WIDTH;
                }
                if (height <= 0) {
                    height = WINDOW_HEIGHT;
                }

                input_touch_coords_from_normalized(event.tfinger.x,
                                                  event.tfinger.y,
                                                  width,
                                                  height,
                                                  &x,
                                                  &y);
                input_touch_up((int32_t)event.tfinger.fingerId, x, y);
                break;
            }

            default:
                break;
        }
    }
#endif
}

bool input_poll_event(InputEvent *event)
{
    if (event == NULL || input_queue_count <= 0) {
        return false;
    }

    *event = input_queue[input_queue_head];
    input_queue_head = (input_queue_head + 1) % INPUT_QUEUE_SIZE;
    --input_queue_count;
    return true;
}

bool input_is_key_down(KeyCode key)
{
    if (key < 0 || key >= INPUT_MAX_KEYS) {
        return false;
    }
    return key_state[key];
}

bool input_is_mouse_down(MouseButton button)
{
    if (button < MOUSE_BUTTON_LEFT || button > MOUSE_BUTTON_MIDDLE) {
        return false;
    }
    return mouse_state[button];
}

void input_get_mouse_pos(int *x, int *y)
{
    if (x != NULL) {
        *x = mouse_x;
    }
    if (y != NULL) {
        *y = mouse_y;
    }
}

bool input_get_touch_pos(int finger_id, int *x, int *y)
{
    TouchSlot *slot = find_touch_slot(finger_id, false);

    if (slot == NULL) {
        return false;
    }

    if (x != NULL) {
        *x = slot->x;
    }
    if (y != NULL) {
        *y = slot->y;
    }
    return true;
}

void input_touch_coords_from_normalized(float nx, float ny,
                                       int width, int height,
                                       int32_t *x, int32_t *y)
{
    float fx;
    float fy;
    long rx;
    long ry;

    if (width <= 0) {
        width = 1;
    }
    if (height <= 0) {
        height = 1;
    }

    fx = nx * (float)width;
    fy = ny * (float)height;

    rx = lroundf(fx);
    ry = lroundf(fy);

    if (rx < 0) {
        rx = 0;
    }
    if (rx > width - 1) {
        rx = width - 1;
    }
    if (ry < 0) {
        ry = 0;
    }
    if (ry > height - 1) {
        ry = height - 1;
    }

    if (x != NULL) {
        *x = (int32_t)rx;
    }
    if (y != NULL) {
        *y = (int32_t)ry;
    }
}

KeyCode input_keycode_from_sdl(int32_t sdl_key)
{
    if (sdl_key >= 'a' && sdl_key <= 'z') {
        return (KeyCode)sdl_key;
    }
    if (sdl_key >= 'A' && sdl_key <= 'Z') {
        return (KeyCode)(sdl_key + 32);
    }
    if (sdl_key >= '0' && sdl_key <= '9') {
        return (KeyCode)sdl_key;
    }

    if (sdl_key >= 1073741882 && sdl_key <= 1073741893) {
        return (KeyCode)(KEY_F1 + (sdl_key - 1073741882));
    }

    switch (sdl_key) {
        case 27:
            return KEY_ESCAPE;
        case 270:
            return KEY_ESCAPE;
        case 1073742094:
            return KEY_ESCAPE;
        case 13:
            return KEY_ENTER;
        case 32:
            return KEY_SPACE;
        case 1073741903:
            return KEY_RIGHT;
        case 1073741904:
            return KEY_LEFT;
        case 1073741905:
            return KEY_DOWN;
        case 1073741906:
            return KEY_UP;
        default:
            return KEY_UNKNOWN;
    }
}

void input_set_touch_emulates_mouse(bool enabled)
{
    touch_emulates_mouse_flag = enabled;
}

bool input_get_touch_emulates_mouse(void)
{
    return touch_emulates_mouse_flag;
}

void input_touch_down(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot = find_touch_slot(finger_id, true);
    InputEvent touch_event;

    if (slot != NULL) {
        slot->active = true;
        slot->id = finger_id;
        slot->x = x;
        slot->y = y;
    }

    if (!has_primary_touch) {
        has_primary_touch = true;
        primary_touch_id = finger_id;
    }

    memset(&touch_event, 0, sizeof(touch_event));
    touch_event.type = INPUT_EVENT_TOUCH_DOWN;
    touch_event.data.touch_event.x = x;
    touch_event.data.touch_event.y = y;
    touch_event.data.touch_event.finger_id = finger_id;
    queue_push(&touch_event);

    if (touch_emulates_mouse_flag &&
        has_primary_touch &&
        finger_id == primary_touch_id) {
        InputEvent mouse_event;

        mouse_x = x;
        mouse_y = y;
        mouse_state[MOUSE_BUTTON_LEFT] = true;

        memset(&mouse_event, 0, sizeof(mouse_event));
        mouse_event.type = INPUT_EVENT_MOUSE_DOWN;
        mouse_event.data.mouse_event.x = x;
        mouse_event.data.mouse_event.y = y;
        mouse_event.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        queue_push(&mouse_event);
    }
}

void input_touch_move(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot = find_touch_slot(finger_id, true);
    InputEvent touch_event;

    if (slot != NULL) {
        slot->active = true;
        slot->id = finger_id;
        slot->x = x;
        slot->y = y;
    }

    if (!has_primary_touch) {
        has_primary_touch = true;
        primary_touch_id = finger_id;
    }

    memset(&touch_event, 0, sizeof(touch_event));
    touch_event.type = INPUT_EVENT_TOUCH_MOVE;
    touch_event.data.touch_event.x = x;
    touch_event.data.touch_event.y = y;
    touch_event.data.touch_event.finger_id = finger_id;
    queue_push(&touch_event);

    if (touch_emulates_mouse_flag &&
        has_primary_touch &&
        finger_id == primary_touch_id) {
        InputEvent mouse_event;

        mouse_x = x;
        mouse_y = y;

        memset(&mouse_event, 0, sizeof(mouse_event));
        mouse_event.type = INPUT_EVENT_MOUSE_MOVE;
        mouse_event.data.mouse_event.x = x;
        mouse_event.data.mouse_event.y = y;
        mouse_event.data.mouse_event.button = 0;
        queue_push(&mouse_event);
    }
}

void input_touch_up(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot = find_touch_slot(finger_id, false);
    InputEvent touch_event;

    if (slot != NULL) {
        slot->active = false;
        slot->x = x;
        slot->y = y;
    }

    memset(&touch_event, 0, sizeof(touch_event));
    touch_event.type = INPUT_EVENT_TOUCH_UP;
    touch_event.data.touch_event.x = x;
    touch_event.data.touch_event.y = y;
    touch_event.data.touch_event.finger_id = finger_id;
    queue_push(&touch_event);

    if (touch_emulates_mouse_flag &&
        has_primary_touch &&
        finger_id == primary_touch_id) {
        InputEvent mouse_event;

        mouse_x = x;
        mouse_y = y;
        mouse_state[MOUSE_BUTTON_LEFT] = false;

        memset(&mouse_event, 0, sizeof(mouse_event));
        mouse_event.type = INPUT_EVENT_MOUSE_UP;
        mouse_event.data.mouse_event.x = x;
        mouse_event.data.mouse_event.y = y;
        mouse_event.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        queue_push(&mouse_event);
    }

    if (finger_id == primary_touch_id) {
        remove_touch_slot(finger_id);
        choose_next_primary_touch();
    } else {
        remove_touch_slot(finger_id);
    }
}

void input_clear_queue(void)
{
    input_queue_head = 0;
    input_queue_tail = 0;
    input_queue_count = 0;
}

void input_post_event(const InputEvent *event)
{
    if (event != NULL) {
        queue_push(event);
    }
}

int input_get_queue_count(void)
{
    return input_queue_count;
}
```

## 3. Teste headless curto para `--selftest`

```c
#include "input.h"

#include <stdio.h>

static int selftest_input_touch(void)
{
    InputEvent event;
    int32_t x;
    int32_t y;
    int seen_touch_down = 0;
    int seen_mouse_down = 0;
    int seen_touch_up = 0;
    int seen_mouse_up = 0;

    if (!input_init()) {
        return 1;
    }

    input_set_touch_emulates_mouse(true);
    input_clear_queue();

    input_touch_coords_from_normalized(0.0f, 0.0f, 640, 480, &x, &y);
    if (x != 0 || y != 0) {
        input_shutdown();
        return 2;
    }

    input_touch_coords_from_normalized(1.0f, 1.0f, 640, 480, &x, &y);
    if (x != 639 || y != 479) {
        input_shutdown();
        return 3;
    }

    input_touch_coords_from_normalized(0.5f, 0.5f, 640, 480, &x, &y);
    if (x != 320 || y != 240) {
        input_shutdown();
        return 4;
    }

    input_touch_coords_from_normalized(2.0f, -1.0f, 640, 480, &x, &y);
    if (x != 639 || y != 0) {
        input_shutdown();
        return 5;
    }

    if (input_keycode_from_sdl(270) != KEY_ESCAPE) {
        input_shutdown();
        return 6;
    }

    input_touch_down(7, 320, 240);
    while (input_poll_event(&event)) {
        if (event.type == INPUT_EVENT_TOUCH_DOWN &&
            event.data.touch_event.finger_id == 7 &&
            event.data.touch_event.x == 320 &&
            event.data.touch_event.y == 240) {
            ++seen_touch_down;
        }
        if (event.type == INPUT_EVENT_MOUSE_DOWN &&
            event.data.mouse_event.button == MOUSE_BUTTON_LEFT &&
            event.data.mouse_event.x == 320 &&
            event.data.mouse_event.y == 240) {
            ++seen_mouse_down;
        }
    }
    if (seen_touch_down != 1 || seen_mouse_down != 1 || !input_is_mouse_down(MOUSE_BUTTON_LEFT)) {
        input_shutdown();
        return 7;
    }

    input_touch_up(7, 320, 240);
    while (input_poll_event(&event)) {
        if (event.type == INPUT_EVENT_TOUCH_UP &&
            event.data.touch_event.finger_id == 7) {
            ++seen_touch_up;
        }
        if (event.type == INPUT_EVENT_MOUSE_UP &&
            event.data.mouse_event.button == MOUSE_BUTTON_LEFT) {
            ++seen_mouse_up;
        }
    }
    if (seen_touch_up != 1 || seen_mouse_up != 1 || input_is_mouse_down(MOUSE_BUTTON_LEFT)) {
        input_shutdown();
        return 8;
    }

    input_shutdown();
    return 0;
}

int main(int argc, char **argv)
{
    if (argc > 1 && argv[1] != NULL && strcmp(argv[1], "--selftest") == 0) {
        int result = selftest_input_touch();
        if (result == 0) {
            printf("selftest_input_touch: OK\n");
            return 0;
        }
        printf("selftest_input_touch: FAIL %d\n", result);
        return result;
    }

    return 0;
}
```

Observação: o teste acima assume que `input_init()`/`input_shutdown()` da implementação fornecida estão disponíveis; se o projeto já tiver `main.c`, basta chamar `selftest_input_touch()` no ramo `--selftest` em vez de redefinir `main()`.
