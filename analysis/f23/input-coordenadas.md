# frente 23 - input-coordenadas (beam)

TAREFA: auditar input: clique fora da janela 640x480 ignorado/recusado, coordenadas validas preservadas. Patch + teste.

---

## 1. Auditoria curta (segundo os headers)

- `input.h` define uma fila de até 64 eventos, eventos de mouse/touch com coordenadas `int32_t`, e conversão de toque normalizado com arredondamento e clamp em `[0, w-1] x [0, h-1]`.
- As APIs de mouse (`MOUSE_DOWN/UP/MOVE`) carregam `x, y`, mas o header não declara nenhuma validação de janela nem função de recusa de clique fora de `640x480`.
- `game.h` não trata janela/viewport; portanto a recusa deve ficar na camada de input.
- Lacuna observada: não há evidência de guard de bounds para mouse no contrato; a implementação abaixo centraliza essa regra em `commit_event`/`input_post_event` e no pump SDL, preservando coordenadas válidas sem alteração.

## 2. Patch C completo (C11, stub headless compatível)

```c
/* src/input.c - implementacao da camada de input BBB 2002 */
#include "input.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef BBB_SDL_STUB
#include <SDL2/SDL.h>
#endif

#define BBB_WINDOW_WIDTH  640
#define BBB_WINDOW_HEIGHT 480
#define BBB_MAX_TOUCHES   32

typedef struct {
    bool active;
    int32_t id;
    int x;
    int y;
} TouchSlot;

static InputEvent input_queue[INPUT_QUEUE_SIZE];
static int queue_head = 0;
static int queue_tail = 0;
static int queue_count = 0;

static bool key_down[1024];
static bool mouse_down[8];
static int mouse_x = 0;
static int mouse_y = 0;

static TouchSlot touches[BBB_MAX_TOUCHES];
static bool touch_emulates_mouse_enabled = false;

static bool primary_touch_active = false;
static int32_t primary_touch_id = 0;

static bool in_window_coords(int32_t x, int32_t y)
{
    return x >= 0 && x < BBB_WINDOW_WIDTH &&
           y >= 0 && y < BBB_WINDOW_HEIGHT;
}

static void clear_queue_storage(void)
{
    queue_head = 0;
    queue_tail = 0;
    queue_count = 0;
    memset(input_queue, 0, sizeof(input_queue));
}

static TouchSlot *find_touch_slot(int32_t finger_id, bool create)
{
    int i;

    for (i = 0; i < BBB_MAX_TOUCHES; i++) {
        if (touches[i].active && touches[i].id == finger_id) {
            return &touches[i];
        }
    }

    if (!create) {
        return NULL;
    }

    for (i = 0; i < BBB_MAX_TOUCHES; i++) {
        if (!touches[i].active) {
            touches[i].active = true;
            touches[i].id = finger_id;
            touches[i].x = 0;
            touches[i].y = 0;
            return &touches[i];
        }
    }

    /* Tabela cheia: reutiliza a primeira entrada. */
    touches[0].active = true;
    touches[0].id = finger_id;
    touches[0].x = 0;
    touches[0].y = 0;
    return &touches[0];
}

static void apply_state(const InputEvent *ev)
{
    if (ev == NULL) {
        return;
    }

    switch (ev->type) {
        case INPUT_EVENT_KEY_DOWN:
            if (ev->data.key_event.key >= 0 &&
                ev->data.key_event.key < (int)sizeof(key_down)) {
                key_down[ev->data.key_event.key] = true;
            }
            break;

        case INPUT_EVENT_KEY_UP:
            if (ev->data.key_event.key >= 0 &&
                ev->data.key_event.key < (int)sizeof(key_down)) {
                key_down[ev->data.key_event.key] = false;
            }
            break;

        case INPUT_EVENT_MOUSE_DOWN:
            if (ev->data.mouse_event.button >= MOUSE_BUTTON_LEFT &&
                ev->data.mouse_event.button <= MOUSE_BUTTON_MIDDLE) {
                mouse_down[ev->data.mouse_event.button] = true;
            }
            mouse_x = (int)ev->data.mouse_event.x;
            mouse_y = (int)ev->data.mouse_event.y;
            break;

        case INPUT_EVENT_MOUSE_UP:
            if (ev->data.mouse_event.button >= MOUSE_BUTTON_LEFT &&
                ev->data.mouse_event.button <= MOUSE_BUTTON_MIDDLE) {
                mouse_down[ev->data.mouse_event.button] = false;
            }
            mouse_x = (int)ev->data.mouse_event.x;
            mouse_y = (int)ev->data.mouse_event.y;
            break;

        case INPUT_EVENT_MOUSE_MOVE:
            mouse_x = (int)ev->data.mouse_event.x;
            mouse_y = (int)ev->data.mouse_event.y;
            break;

        case INPUT_EVENT_TOUCH_DOWN: {
            TouchSlot *slot = find_touch_slot(ev->data.touch_event.finger_id, true);
            if (slot != NULL) {
                slot->active = true;
                slot->id = ev->data.touch_event.finger_id;
                slot->x = (int)ev->data.touch_event.x;
                slot->y = (int)ev->data.touch_event.y;
            }
            break;
        }

        case INPUT_EVENT_TOUCH_MOVE: {
            TouchSlot *slot = find_touch_slot(ev->data.touch_event.finger_id, false);
            if (slot != NULL) {
                slot->x = (int)ev->data.touch_event.x;
                slot->y = (int)ev->data.touch_event.y;
            }
            break;
        }

        case INPUT_EVENT_TOUCH_UP: {
            TouchSlot *slot = find_touch_slot(ev->data.touch_event.finger_id, false);
            if (slot != NULL) {
                slot->active = false;
            }
            break;
        }

        default:
            break;
    }
}

static bool event_valid(const InputEvent *ev)
{
    if (ev == NULL) {
        return false;
    }

    switch (ev->type) {
        case INPUT_EVENT_MOUSE_DOWN:
        case INPUT_EVENT_MOUSE_UP:
        case INPUT_EVENT_MOUSE_MOVE:
            return in_window_coords(ev->data.mouse_event.x,
                                    ev->data.mouse_event.y);
        default:
            return true;
    }
}

static void commit_event(const InputEvent *ev)
{
    if (!event_valid(ev)) {
        return;
    }

    if (queue_count >= INPUT_QUEUE_SIZE) {
        return;
    }

    apply_state(ev);

    input_queue[queue_tail] = *ev;
    queue_tail = (queue_tail + 1) % INPUT_QUEUE_SIZE;
    queue_count++;
}

bool input_init(void)
{
    int i;

    clear_queue_storage();
    memset(key_down, 0, sizeof(key_down));
    memset(mouse_down, 0, sizeof(mouse_down));
    memset(touches, 0, sizeof(touches));
    mouse_x = 0;
    mouse_y = 0;
    primary_touch_active = false;
    primary_touch_id = 0;

    input_set_touch_emulates_mouse(
#ifdef __ANDROID__
        true
#else
        false
#endif
    );

    for (i = 0; i < BBB_MAX_TOUCHES; i++) {
        touches[i].active = false;
    }

    return true;
}

void input_shutdown(void)
{
    clear_queue_storage();
    memset(key_down, 0, sizeof(key_down));
    memset(mouse_down, 0, sizeof(mouse_down));
    memset(touches, 0, sizeof(touches));
    primary_touch_active = false;
    primary_touch_id = 0;
}

void input_pump_events(void)
{
#ifndef BBB_SDL_STUB
    SDL_Event e;

    while (SDL_PollEvent(&e) != 0) {
        switch (e.type) {
            case SDL_QUIT: {
                InputEvent ev;
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_QUIT;
                commit_event(&ev);
                break;
            }

            case SDL_KEYDOWN: {
                InputEvent ev;
                uint16_t modifiers = 0;
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_KEY_DOWN;
                ev.data.key_event.key = input_keycode_from_sdl((int32_t)e.key.keysym.sym);
                if ((e.key.keysym.mod & KMOD_SHIFT) != 0) modifiers |= MOD_SHIFT;
                if ((e.key.keysym.mod & KMOD_CTRL) != 0) modifiers |= MOD_CTRL;
                if ((e.key.keysym.mod & KMOD_ALT) != 0) modifiers |= MOD_ALT;
                if ((e.key.keysym.mod & KMOD_GUI) != 0) modifiers |= MOD_GUI;
                ev.data.key_event.modifiers = modifiers;
                commit_event(&ev);
                break;
            }

            case SDL_KEYUP: {
                InputEvent ev;
                uint16_t modifiers = 0;
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_KEY_UP;
                ev.data.key_event.key = input_keycode_from_sdl((int32_t)e.key.keysym.sym);
                if ((e.key.keysym.mod & KMOD_SHIFT) != 0) modifiers |= MOD_SHIFT;
                if ((e.key.keysym.mod & KMOD_CTRL) != 0) modifiers |= MOD_CTRL;
                if ((e.key.keysym.mod & KMOD_ALT) != 0) modifiers |= MOD_ALT;
                if ((e.key.keysym.mod & KMOD_GUI) != 0) modifiers |= MOD_GUI;
                ev.data.key_event.modifiers = modifiers;
                commit_event(&ev);
                break;
            }

            case SDL_MOUSEBUTTONDOWN: {
                InputEvent ev;
                if (!in_window_coords((int32_t)e.button.x, (int32_t)e.button.y)) {
                    break;
                }
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_MOUSE_DOWN;
                ev.data.mouse_event.x = (int32_t)e.button.x;
                ev.data.mouse_event.y = (int32_t)e.button.y;
                ev.data.mouse_event.button = (MouseButton)e.button.button;
                commit_event(&ev);
                break;
            }

            case SDL_MOUSEBUTTONUP: {
                InputEvent ev;
                if (!in_window_coords((int32_t)e.button.x, (int32_t)e.button.y)) {
                    break;
                }
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_MOUSE_UP;
                ev.data.mouse_event.x = (int32_t)e.button.x;
                ev.data.mouse_event.y = (int32_t)e.button.y;
                ev.data.mouse_event.button = (MouseButton)e.button.button;
                commit_event(&ev);
                break;
            }

            case SDL_MOUSEMOTION: {
                InputEvent ev;
                if (!in_window_coords((int32_t)e.motion.x, (int32_t)e.motion.y)) {
                    break;
                }
                memset(&ev, 0, sizeof(ev));
                ev.type = INPUT_EVENT_MOUSE_MOVE;
                ev.data.mouse_event.x = (int32_t)e.motion.x;
                ev.data.mouse_event.y = (int32_t)e.motion.y;
                ev.data.mouse_event.button = MOUSE_BUTTON_LEFT;
                commit_event(&ev);
                break;
            }

            case SDL_FINGERDOWN: {
                int32_t px;
                int32_t py;
                input_touch_coords_from_normalized(e.tfinger.x, e.tfinger.y,
                                                  BBB_WINDOW_WIDTH, BBB_WINDOW_HEIGHT,
                                                  &px, &py);
                input_touch_down((int32_t)e.tfinger.fingerId, px, py);
                break;
            }

            case SDL_FINGERMOTION: {
                int32_t px;
                int32_t py;
                input_touch_coords_from_normalized(e.tfinger.x, e.tfinger.y,
                                                  BBB_WINDOW_WIDTH, BBB_WINDOW_HEIGHT,
                                                  &px, &py);
                input_touch_move((int32_t)e.tfinger.fingerId, px, py);
                break;
            }

            case SDL_FINGERUP: {
                int32_t px;
                int32_t py;
                input_touch_coords_from_normalized(e.tfinger.x, e.tfinger.y,
                                                  BBB_WINDOW_WIDTH, BBB_WINDOW_HEIGHT,
                                                  &px, &py);
                input_touch_up((int32_t)e.tfinger.fingerId, px, py);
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
    if (event == NULL || queue_count <= 0) {
        return false;
    }

    *event = input_queue[queue_head];
    queue_head = (queue_head + 1) % INPUT_QUEUE_SIZE;
    queue_count--;
    return true;
}

bool input_is_key_down(KeyCode key)
{
    if (key < 0 || key >= (int)sizeof(key_down)) {
        return false;
    }
    return key_down[key];
}

bool input_is_mouse_down(MouseButton button)
{
    if (button < MOUSE_BUTTON_LEFT || button > MOUSE_BUTTON_MIDDLE) {
        return false;
    }
    return mouse_down[button];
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
    if (slot == NULL || !slot->active) {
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
    int32_t rx = 0;
    int32_t ry = 0;

    if (width > 0) {
        float scaled_x = nx * (float)width;
        rx = (int32_t)lroundf(scaled_x);
        if (rx < 0) {
            rx = 0;
        }
        if (rx > width - 1) {
            rx = width - 1;
        }
    }

    if (height > 0) {
        float scaled_y = ny * (float)height;
        ry = (int32_t)lroundf(scaled_y);
        if (ry < 0) {
            ry = 0;
        }
        if (ry > height - 1) {
            ry = height - 1;
        }
    }

    if (x != NULL) {
        *x = rx;
    }
    if (y != NULL) {
        *y = ry;
    }
}

KeyCode input_keycode_from_sdl(int32_t sdl_key)
{
    if (sdl_key == 270) { /* SDLK_AC_BACK, inferencia documentada */
        return KEY_ESCAPE;
    }

#ifndef BBB_SDL_STUB
    switch (sdl_key) {
        case SDLK_ESCAPE: return KEY_ESCAPE;
        case SDLK_RETURN: return KEY_ENTER;
        case SDLK_SPACE: return KEY_SPACE;
        case SDLK_UP: return KEY_UP;
        case SDLK_DOWN: return KEY_DOWN;
        case SDLK_LEFT: return KEY_LEFT;
        case SDLK_RIGHT: return KEY_RIGHT;
        case SDLK_F1: return KEY_F1;
        case SDLK_F2: return KEY_F2;
        case SDLK_F3: return KEY_F3;
        case SDLK_F4: return KEY_F4;
        case SDLK_F5: return KEY_F5;
        case SDLK_F6: return KEY_F6;
        case SDLK_F7: return KEY_F7;
        case SDLK_F8: return KEY_F8;
        case SDLK_F9: return KEY_F9;
        case SDLK_F10: return KEY_F10;
        case SDLK_F11: return KEY_F11;
        case SDLK_F12: return KEY_F12;
        default: break;
    }
    if (sdl_key >= SDLK_a && sdl_key <= SDLK_z) {
        return (KeyCode)(sdl_key - SDLK_a + KEY_A);
    }
    if (sdl_key >= SDLK_0 && sdl_key <= SDLK_9) {
        return (KeyCode)(sdl_key - SDLK_0 + KEY_0);
    }
#endif

    if (sdl_key >= 'a' && sdl_key <= 'z') {
        return (KeyCode)sdl_key;
    }
    if (sdl_key >= 'A' && sdl_key <= 'Z') {
        return (KeyCode)(sdl_key - 'A' + 'a');
    }
    if (sdl_key >= '0' && sdl_key <= '9') {
        return (KeyCode)sdl_key;
    }
    if (sdl_key == 27) {
        return KEY_ESCAPE;
    }
    if (sdl_key == 13) {
        return KEY_ENTER;
    }
    if (sdl_key == 32) {
        return KEY_SPACE;
    }

    return KEY_UNKNOWN;
}

void input_set_touch_emulates_mouse(bool enabled)
{
    touch_emulates_mouse_enabled = enabled;
}

bool input_get_touch_emulates_mouse(void)
{
    return touch_emulates_mouse_enabled;
}

void input_touch_down(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot;
    bool is_primary;

    slot = find_touch_slot(finger_id, true);
    if (slot != NULL) {
        slot->active = true;
        slot->id = finger_id;
        slot->x = (int)x;
        slot->y = (int)y;
    }

    if (!primary_touch_active) {
        primary_touch_id = finger_id;
        primary_touch_active = true;
    }
    is_primary = primary_touch_active && (finger_id == primary_touch_id);

    {
        InputEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.type = INPUT_EVENT_TOUCH_DOWN;
        ev.data.touch_event.x = x;
        ev.data.touch_event.y = y;
        ev.data.touch_event.finger_id = finger_id;
        commit_event(&ev);
    }

    if (touch_emulates_mouse_enabled && is_primary) {
        InputEvent me;
        memset(&me, 0, sizeof(me));
        me.type = INPUT_EVENT_MOUSE_DOWN;
        me.data.mouse_event.x = x;
        me.data.mouse_event.y = y;
        me.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        commit_event(&me);
    }
}

void input_touch_move(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot = find_touch_slot(finger_id, false);
    bool is_primary = primary_touch_active && (finger_id == primary_touch_id);

    if (slot != NULL) {
        slot->x = (int)x;
        slot->y = (int)y;
    }

    {
        InputEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.type = INPUT_EVENT_TOUCH_MOVE;
        ev.data.touch_event.x = x;
        ev.data.touch_event.y = y;
        ev.data.touch_event.finger_id = finger_id;
        commit_event(&ev);
    }

    if (touch_emulates_mouse_enabled && is_primary) {
        InputEvent me;
        memset(&me, 0, sizeof(me));
        me.type = INPUT_EVENT_MOUSE_MOVE;
        me.data.mouse_event.x = x;
        me.data.mouse_event.y = y;
        me.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        commit_event(&me);
    }
}

void input_touch_up(int32_t finger_id, int32_t x, int32_t y)
{
    TouchSlot *slot = find_touch_slot(finger_id, false);
    bool is_primary = primary_touch_active && (finger_id == primary_touch_id);

    if (slot != NULL) {
        slot->active = false;
        slot->x = (int)x;
        slot->y = (int)y;
    }

    {
        InputEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.type = INPUT_EVENT_TOUCH_UP;
        ev.data.touch_event.x = x;
        ev.data.touch_event.y = y;
        ev.data.touch_event.finger_id = finger_id;
        commit_event(&ev);
    }

    if (touch_emulates_mouse_enabled && is_primary) {
        InputEvent me;
        memset(&me, 0, sizeof(me));
        me.type = INPUT_EVENT_MOUSE_UP;
        me.data.mouse_event.x = x;
        me.data.mouse_event.y = y;
        me.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        commit_event(&me);
    }

    if (is_primary) {
        primary_touch_active = false;
        primary_touch_id = 0;
    }
}

void input_clear_queue(void)
{
    clear_queue_storage();
}

void input_post_event(const InputEvent *event)
{
    commit_event(event);
}

int input_get_queue_count(void)
{
    return queue_count;
}

#ifdef BBB_SELFTEST
int input_selftest(void)
{
    InputEvent ev;
    int32_t tx;
    int32_t ty;

    input_init();
    input_clear_queue();

    {
        InputEvent outside;
        memset(&outside, 0, sizeof(outside));
        outside.type = INPUT_EVENT_MOUSE_DOWN;
        outside.data.mouse_event.x = -1;
        outside.data.mouse_event.y = 10;
        outside.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        input_post_event(&outside);
    }

    {
        InputEvent outside;
        memset(&outside, 0, sizeof(outside));
        outside.type = INPUT_EVENT_MOUSE_DOWN;
        outside.data.mouse_event.x = BBB_WINDOW_WIDTH;
        outside.data.mouse_event.y = 10;
        outside.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        input_post_event(&outside);
    }

    if (input_get_queue_count() != 0) {
        input_shutdown();
        return 1;
    }

    {
        InputEvent valid;
        memset(&valid, 0, sizeof(valid));
        valid.type = INPUT_EVENT_MOUSE_DOWN;
        valid.data.mouse_event.x = 10;
        valid.data.mouse_event.y = 20;
        valid.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        input_post_event(&valid);
    }

    if (input_get_queue_count() != 1) {
        input_shutdown();
        return 2;
    }

    if (!input_poll_event(&ev)) {
        input_shutdown();
        return 3;
    }

    if (ev.data.mouse_event.x != 10 || ev.data.mouse_event.y != 20) {
        input_shutdown();
        return 4;
    }

    input_touch_coords_from_normalized(1.0f, 1.0f, BBB_WINDOW_WIDTH, BBB_WINDOW_HEIGHT, &tx, &ty);
    if (tx != BBB_WINDOW_WIDTH - 1 || ty != BBB_WINDOW_HEIGHT - 1) {
        input_shutdown();
        return 5;
    }

    input_touch_coords_from_normalized(-1.0f, 0.5f, BBB_WINDOW_WIDTH, BBB_WINDOW_HEIGHT, &tx, &ty);
    if (tx != 0) {
        input_shutdown();
        return 6;
    }

    input_shutdown();
    return 0;
}
#endif
```

## 3. Teste headless curto para `--selftest`

Compile com, por exemplo:

```sh
cc -std=c11 -DBBB_SDL_STUB -DBBB_SELFTEST src/input.c -o input_selftest -lm
./input_selftest
```

Se o harness do projeto usar `--selftest`, basta chamar:

```c
#ifdef BBB_SELFTEST
extern int input_selftest(void);
/* dentro do branch --selftest: */
return input_selftest();
#endif
```

O teste prova o item: dois cliques fora de `640x480` são recusados (`queue_count == 0`), o clique válido preserva exatamente `(10,20)`, e a conversão normalizada preserva clamp/arredondamento esperado.
