/*
 * BBB 2002 - Input Abstraction Layer
 * Keyboard, mouse, and touch event queue system
 * Implementation for SDL2 and stub mode
 *
 * Frente 13 (Android/touch): SDL_FINGER* chega normalizado 0..1 (SDL_touch.h);
 * convertemos para pixels da janela, rastreamos o dedo primario e, quando
 * habilitado, emulamos mouse por ele. O original e controlado por mouse
 * (PeekMessageA em decomp/filtered/clean-08.c, GetCursorPos em clean-34.c,
 * cursor g_mouseCursor em analysis/func-FUN_00413b10.md).
 */

#include "input.h"
#include "window.h"
#include <math.h>
#include <string.h>

#ifdef SDL2_AVAILABLE
#include <SDL2/SDL.h>
#else
/* Stub mode - no SDL2 */
#define SDL_GetTicks() 0
#endif

/* Emulacao de toque->mouse: adaptacao de plataforma (inferencia).
 * Ligada por padrao no Android, desligada nos demais builds. */
#ifdef __ANDROID__
#define TOUCH_EMULATES_MOUSE_DEFAULT true
#else
#define TOUCH_EMULATES_MOUSE_DEFAULT false
#endif

/* Event queue */
static InputEvent event_queue[INPUT_QUEUE_SIZE];
static int queue_head = 0;
static int queue_tail = 0;

/* Key state tracking */
static bool key_down[512];  /* Track key states */
static bool mouse_down[4];  /* Track mouse button states */
static int mouse_x = 0;
static int mouse_y = 0;

/* Touch state tracking (max 10 fingers) */
#define MAX_TOUCHES 10
static struct {
    int finger_id;
    int x;
    int y;
    bool active;
} touch_states[MAX_TOUCHES];

/* Frente 13: dedo primario (primeiro a tocar) e opcao de emulacao */
static int32_t primary_finger_id = -1;
static bool has_primary_touch = false;
static bool touch_emulates_mouse = TOUCH_EMULATES_MOUSE_DEFAULT;

/* Initialize input system */
bool input_init(void) {
    queue_head = 0;
    queue_tail = 0;
    memset(key_down, 0, sizeof(key_down));
    memset(mouse_down, 0, sizeof(mouse_down));
    memset(touch_states, 0, sizeof(touch_states));
    primary_finger_id = -1;
    has_primary_touch = false;
    touch_emulates_mouse = TOUCH_EMULATES_MOUSE_DEFAULT;
    mouse_x = 0;
    mouse_y = 0;
    return true;
}

/* Shutdown input system */
void input_shutdown(void) {
    /* Nothing to clean up in stub mode */
}

/* Frente 13: SDL_FINGER* normalizado (float 0..1) -> pixel da janela.
 * lroundf evita o truncamento que prendia o toque em (0,0); clamp garante
 * 0..width-1 / 0..height-1. Fallback 640x480 = framebuffer original
 * (WINDOW_WIDTH/WINDOW_HEIGHT em window.h). */
void input_touch_coords_from_normalized(float nx, float ny, int width, int height,
                                        int32_t *x, int32_t *y) {
    long px, py;
    if (!isfinite(nx) || !isfinite(ny)) { if (x) *x = 0; if (y) *y = 0; return; }
    if (width <= 0) width = WINDOW_WIDTH;
    if (height <= 0) height = WINDOW_HEIGHT;
    px = lroundf(nx * (float)width);
    py = lroundf(ny * (float)height);
    if (px < 0) px = 0;
    if (py < 0) py = 0;
    if (px > width - 1) px = width - 1;
    if (py > height - 1) py = height - 1;
    if (x) *x = (int32_t)px;
    if (y) *y = (int32_t)py;
}

/* Frente 13: mapeia keycode SDL2 (valores de SDL_keycode.h) para KeyCode.
 * Fora do #ifdef SDL2_AVAILABLE para ser testavel no build headless.
 * SDLK_AC_BACK (270) vira KEY_ESCAPE (inferencia: botao voltar do Android). */
KeyCode input_keycode_from_sdl(int32_t sdl_key) {
    /* Direct mapping for most keys */
    if (sdl_key >= 'a' && sdl_key <= 'z') {
        return (KeyCode)sdl_key;
    }
    if (sdl_key >= 'A' && sdl_key <= 'Z') {
        return (KeyCode)(sdl_key + 32);  /* Convert to lowercase */
    }
    if (sdl_key >= '0' && sdl_key <= '9') {
        return (KeyCode)sdl_key;
    }

    /* Special keys mapping */
    switch (sdl_key) {
        case 27: return KEY_ESCAPE;          /* SDLK_ESCAPE */
        case 270: return KEY_ESCAPE;         /* SDLK_AC_BACK */
        case 13: return KEY_ENTER;           /* SDLK_RETURN */
        case 32: return KEY_SPACE;           /* SDLK_SPACE */
        case 1073741906: return KEY_UP;      /* SDLK_UP */
        case 1073741905: return KEY_DOWN;    /* SDLK_DOWN */
        case 1073741904: return KEY_LEFT;    /* SDLK_LEFT */
        case 1073741903: return KEY_RIGHT;   /* SDLK_RIGHT */
        case 1073741882: return KEY_F1;      /* SDLK_F1 */
        case 1073741883: return KEY_F2;      /* SDLK_F2 */
        case 1073741884: return KEY_F3;      /* SDLK_F3 */
        case 1073741885: return KEY_F4;      /* SDLK_F4 */
        case 1073741886: return KEY_F5;      /* SDLK_F5 */
        case 1073741887: return KEY_F6;      /* SDLK_F6 */
        case 1073741888: return KEY_F7;      /* SDLK_F7 */
        case 1073741889: return KEY_F8;      /* SDLK_F8 */
        case 1073741890: return KEY_F9;      /* SDLK_F9 */
        case 1073741891: return KEY_F10;     /* SDLK_F10 */
        case 1073741892: return KEY_F11;     /* SDLK_F11 */
        case 1073741893: return KEY_F12;     /* SDLK_F12 */
        default: return KEY_UNKNOWN;
    }
}

#ifdef SDL2_AVAILABLE
/* Convert SDL modifiers to our modifier flags */
static uint16_t sdl_to_mods(Uint16 sdl_mods) {
    uint16_t mods = 0;
    if (sdl_mods & KMOD_SHIFT) mods |= MOD_SHIFT;
    if (sdl_mods & KMOD_CTRL) mods |= MOD_CTRL;
    if (sdl_mods & KMOD_ALT) mods |= MOD_ALT;
    if (sdl_mods & KMOD_GUI) mods |= MOD_GUI;
    return mods;
}

/* Convert SDL mouse button to our MouseButton */
static MouseButton sdl_to_mousebtn(Uint8 btn) {
    switch (btn) {
        case SDL_BUTTON_LEFT: return MOUSE_BUTTON_LEFT;
        case SDL_BUTTON_RIGHT: return MOUSE_BUTTON_RIGHT;
        case SDL_BUTTON_MIDDLE: return MOUSE_BUTTON_MIDDLE;
        default: return MOUSE_BUTTON_LEFT;
    }
}
#endif

/* Frente 13: opcao de emulacao toque->mouse */
void input_set_touch_emulates_mouse(bool enabled) {
    touch_emulates_mouse = enabled;
}

bool input_get_touch_emulates_mouse(void) {
    return touch_emulates_mouse;
}

/* Add event to queue */
static void push_event(const InputEvent *event) {
    /* Check if queue is full */
    int next = (queue_head + 1) % INPUT_QUEUE_SIZE;
    if (next != queue_tail) {
        event_queue[queue_head] = *event;
        queue_head = next;
    }
}

/* Frente 13: helpers de estado de toque */
static int touch_find_slot(int32_t finger_id) {
    for (int i = 0; i < MAX_TOUCHES; i++) {
        if (touch_states[i].active && touch_states[i].finger_id == finger_id)
            return i;
    }
    return -1;
}

/* Frente 13: FINGERDOWN em pixels. Rastreia o dedo, marca como primario se
 * for o primeiro e, com emulacao ligada, gera MOUSE_DOWN do primario. */
void input_touch_down(int32_t finger_id, int32_t x, int32_t y) {
    InputEvent event;
    int slot;

    memset(&event, 0, sizeof(event));
    event.type = INPUT_EVENT_TOUCH_DOWN;
    event.data.touch_event.x = x;
    event.data.touch_event.y = y;
    event.data.touch_event.finger_id = finger_id;

    slot = touch_find_slot(finger_id);
    if (slot < 0) {
        for (int i = 0; i < MAX_TOUCHES; i++) {
            if (!touch_states[i].active) {
                slot = i;
                break;
            }
        }
    }
    if (slot >= 0) {
        touch_states[slot].finger_id = finger_id;
        touch_states[slot].x = x;
        touch_states[slot].y = y;
        touch_states[slot].active = true;
    }

    push_event(&event);

    if (!has_primary_touch) {
        has_primary_touch = true;
        primary_finger_id = finger_id;
    }
    if (touch_emulates_mouse && has_primary_touch &&
        primary_finger_id == finger_id) {
        InputEvent mouse;
        memset(&mouse, 0, sizeof(mouse));
        mouse.type = INPUT_EVENT_MOUSE_DOWN;
        mouse.data.mouse_event.x = x;
        mouse.data.mouse_event.y = y;
        mouse.data.mouse_event.button = MOUSE_BUTTON_LEFT;
        mouse_x = x;
        mouse_y = y;
        mouse_down[MOUSE_BUTTON_LEFT] = true;
        push_event(&mouse);
    }
}

/* Frente 13: FINGERMOTION em pixels. Atualiza o dedo e, se primario com
 * emulacao ligada, gera MOUSE_MOVE. Dedos secundarios nao mexem no mouse. */
void input_touch_move(int32_t finger_id, int32_t x, int32_t y) {
    InputEvent event;
    int slot;

    memset(&event, 0, sizeof(event));
    event.type = INPUT_EVENT_TOUCH_MOVE;
    event.data.touch_event.x = x;
    event.data.touch_event.y = y;
    event.data.touch_event.finger_id = finger_id;

    slot = touch_find_slot(finger_id);
    if (slot >= 0) {
        touch_states[slot].x = x;
        touch_states[slot].y = y;
    }

    push_event(&event);

    if (touch_emulates_mouse && has_primary_touch &&
        primary_finger_id == finger_id) {
        InputEvent mouse;
        memset(&mouse, 0, sizeof(mouse));
        mouse.type = INPUT_EVENT_MOUSE_MOVE;
        mouse.data.mouse_event.x = x;
        mouse.data.mouse_event.y = y;
        mouse_x = x;
        mouse_y = y;
        push_event(&mouse);
    }
}

/* Frente 13: FINGERUP em pixels. Limpa o dedo e, se era o primario com
 * emulacao ligada, gera MOUSE_UP. Nao promove dedo secundario a primario. */
void input_touch_up(int32_t finger_id, int32_t x, int32_t y) {
    InputEvent event;
    int slot;

    memset(&event, 0, sizeof(event));
    event.type = INPUT_EVENT_TOUCH_UP;
    event.data.touch_event.x = x;
    event.data.touch_event.y = y;
    event.data.touch_event.finger_id = finger_id;

    slot = touch_find_slot(finger_id);
    if (slot >= 0) {
        touch_states[slot].active = false;
        touch_states[slot].finger_id = 0;
        touch_states[slot].x = 0;
        touch_states[slot].y = 0;
    }

    push_event(&event);

    if (has_primary_touch && primary_finger_id == finger_id) {
        if (touch_emulates_mouse) {
            InputEvent mouse;
            memset(&mouse, 0, sizeof(mouse));
            mouse.type = INPUT_EVENT_MOUSE_UP;
            mouse.data.mouse_event.x = x;
            mouse.data.mouse_event.y = y;
            mouse.data.mouse_event.button = MOUSE_BUTTON_LEFT;
            mouse_x = x;
            mouse_y = y;
            mouse_down[MOUSE_BUTTON_LEFT] = false;
            push_event(&mouse);
        }
        has_primary_touch = false;
        primary_finger_id = -1;
    }
}

/* Pump events from platform (call once per frame) */
void input_pump_events(void) {
#ifdef SDL2_AVAILABLE
    SDL_Event sdl_event;
    InputEvent event;

    while (SDL_PollEvent(&sdl_event)) {
        memset(&event, 0, sizeof(event));

        switch (sdl_event.type) {
            case SDL_QUIT:
                event.type = INPUT_EVENT_QUIT;
                push_event(&event);
                break;

            case SDL_KEYDOWN:
                event.type = INPUT_EVENT_KEY_DOWN;
                event.data.key_event.key =
                    input_keycode_from_sdl(sdl_event.key.keysym.sym);
                event.data.key_event.modifiers = sdl_to_mods(sdl_event.key.keysym.mod);
                key_down[event.data.key_event.key & 511] = true;
                push_event(&event);
                break;

            case SDL_KEYUP:
                event.type = INPUT_EVENT_KEY_UP;
                event.data.key_event.key =
                    input_keycode_from_sdl(sdl_event.key.keysym.sym);
                event.data.key_event.modifiers = sdl_to_mods(sdl_event.key.keysym.mod);
                key_down[event.data.key_event.key & 511] = false;
                push_event(&event);
                break;

            case SDL_MOUSEBUTTONDOWN:
                event.type = INPUT_EVENT_MOUSE_DOWN;
                event.data.mouse_event.x = sdl_event.button.x;
                event.data.mouse_event.y = sdl_event.button.y;
                event.data.mouse_event.button = sdl_to_mousebtn(sdl_event.button.button);
                mouse_down[event.data.mouse_event.button] = true;
                push_event(&event);
                break;

            case SDL_MOUSEBUTTONUP:
                event.type = INPUT_EVENT_MOUSE_UP;
                event.data.mouse_event.x = sdl_event.button.x;
                event.data.mouse_event.y = sdl_event.button.y;
                event.data.mouse_event.button = sdl_to_mousebtn(sdl_event.button.button);
                mouse_down[event.data.mouse_event.button] = false;
                push_event(&event);
                break;

            case SDL_MOUSEMOTION:
                event.type = INPUT_EVENT_MOUSE_MOVE;
                event.data.mouse_event.x = sdl_event.motion.x;
                event.data.mouse_event.y = sdl_event.motion.y;
                mouse_x = event.data.mouse_event.x;
                mouse_y = event.data.mouse_event.y;
                push_event(&event);
                break;

            case SDL_FINGERDOWN:
            case SDL_FINGERUP:
            case SDL_FINGERMOTION: {
                /* Frente 13: tfinger.x/y sao float 0..1 (SDL_touch.h);
                 * converter com o tamanho real da janela. */
                SDL_Window *win =
                    SDL_GetWindowFromID(sdl_event.tfinger.windowID);
                int ww = WINDOW_WIDTH, wh = WINDOW_HEIGHT;
                int32_t tx = 0, ty = 0;
                if (win) {
                    SDL_GetWindowSize(win, &ww, &wh);
                    if (ww <= 0) ww = WINDOW_WIDTH;
                    if (wh <= 0) wh = WINDOW_HEIGHT;
                }
                input_touch_coords_from_normalized(sdl_event.tfinger.x,
                                                   sdl_event.tfinger.y,
                                                   ww, wh, &tx, &ty);
                {
                    int32_t fid = (int32_t)sdl_event.tfinger.fingerId;
                    if (sdl_event.type == SDL_FINGERDOWN)
                        input_touch_down(fid, tx, ty);
                    else if (sdl_event.type == SDL_FINGERUP)
                        input_touch_up(fid, tx, ty);
                    else
                        input_touch_move(fid, tx, ty);
                }
                break;
            }
        }
    }
#endif
}

/* Get next event from queue (returns false if queue empty) */
bool input_poll_event(InputEvent *event) {
    if (!event) return false;
    if (queue_tail == queue_head) {
        return false;
    }
    *event = event_queue[queue_tail];
    queue_tail = (queue_tail + 1) % INPUT_QUEUE_SIZE;
    return true;
}

/* Check if key is currently held down */
bool input_is_key_down(KeyCode key) {
    return key_down[key & 511];
}

/* Check if mouse button is currently held down */
bool input_is_mouse_down(MouseButton button) {
    if ((int)button < 0 || button >= 4) return false;
    return mouse_down[button];
}

/* Get current mouse position */
void input_get_mouse_pos(int *x, int *y) {
    if (x) *x = mouse_x;
    if (y) *y = mouse_y;
}

/* Get touch position by finger ID (returns false if not active) */
bool input_get_touch_pos(int finger_id, int *x, int *y) {
    for (int i = 0; i < MAX_TOUCHES; i++) {
        if (touch_states[i].active && touch_states[i].finger_id == finger_id) {
            if (x) *x = touch_states[i].x;
            if (y) *y = touch_states[i].y;
            return true;
        }
    }
    return false;
}

/* Clear all pending events */
void input_clear_queue(void) {
    queue_tail = queue_head;
}

/* Post synthetic event (for testing) */
void input_post_event(const InputEvent *event) {
    if (!event) return;
    push_event(event);
}

/* Get number of events currently in queue */
int input_get_queue_count(void) {
    if (queue_head >= queue_tail) {
        return queue_head - queue_tail;
    } else {
        return INPUT_QUEUE_SIZE - queue_tail + queue_head;
    }
}
