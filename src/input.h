/*
 * BBB 2002 - Input Abstraction Layer
 * Keyboard, mouse, and touch event queue system
 * Abstracts SDL2 events into a simple polled queue
 */

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum events in queue */
#define INPUT_QUEUE_SIZE 64

/* Input event types */
typedef enum {
    INPUT_EVENT_KEY_DOWN,
    INPUT_EVENT_KEY_UP,
    INPUT_EVENT_MOUSE_DOWN,
    INPUT_EVENT_MOUSE_UP,
    INPUT_EVENT_MOUSE_MOVE,
    INPUT_EVENT_TOUCH_DOWN,
    INPUT_EVENT_TOUCH_UP,
    INPUT_EVENT_TOUCH_MOVE,
    INPUT_EVENT_QUIT
} InputEventType;

/* Key codes (abstracted from SDL) */
typedef enum {
    KEY_UNKNOWN = 0,
    KEY_ESCAPE = 27,
    KEY_ENTER = 13,
    KEY_SPACE = 32,
    KEY_UP = 256,
    KEY_DOWN = 257,
    KEY_LEFT = 258,
    KEY_RIGHT = 259,
    KEY_A = 97,
    KEY_B = 98,
    KEY_C = 99,
    KEY_D = 100,
    KEY_E = 101,
    KEY_F = 102,
    KEY_G = 103,
    KEY_H = 104,
    KEY_I = 105,
    KEY_J = 106,
    KEY_K = 107,
    KEY_L = 108,
    KEY_M = 109,
    KEY_N = 110,
    KEY_O = 111,
    KEY_P = 112,
    KEY_Q = 113,
    KEY_R = 114,
    KEY_S = 115,
    KEY_T = 116,
    KEY_U = 117,
    KEY_V = 118,
    KEY_W = 119,
    KEY_X = 120,
    KEY_Y = 121,
    KEY_Z = 122,
    KEY_0 = 48,
    KEY_1 = 49,
    KEY_2 = 50,
    KEY_3 = 51,
    KEY_4 = 52,
    KEY_5 = 53,
    KEY_6 = 54,
    KEY_7 = 55,
    KEY_8 = 56,
    KEY_9 = 57,
    KEY_F1 = 290,
    KEY_F2 = 291,
    KEY_F3 = 292,
    KEY_F4 = 293,
    KEY_F5 = 294,
    KEY_F6 = 295,
    KEY_F7 = 296,
    KEY_F8 = 297,
    KEY_F9 = 298,
    KEY_F10 = 299,
    KEY_F11 = 300,
    KEY_F12 = 301
} KeyCode;

/* Mouse buttons */
typedef enum {
    MOUSE_BUTTON_LEFT = 1,
    MOUSE_BUTTON_RIGHT = 2,
    MOUSE_BUTTON_MIDDLE = 3
} MouseButton;

/* Input event structure */
typedef struct {
    InputEventType type;
    
    union {
        /* Keyboard event data */
        struct {
            KeyCode key;
            uint16_t modifiers;  /* Shift, Ctrl, Alt flags */
        } key_event;
        
        /* Mouse event data */
        struct {
            int32_t x;
            int32_t y;
            MouseButton button;
        } mouse_event;
        
        /* Touch event data */
        struct {
            int32_t x;
            int32_t y;
            int32_t finger_id;
        } touch_event;
    } data;
} InputEvent;

/* Modifier key flags */
#define MOD_SHIFT   0x01
#define MOD_CTRL    0x02
#define MOD_ALT     0x04
#define MOD_GUI     0x08

/* Initialize input system */
bool input_init(void);

/* Shutdown input system */
void input_shutdown(void);

/* Pump events from platform (call once per frame) */
void input_pump_events(void);

/* Get next event from queue (returns false if queue empty) */
bool input_poll_event(InputEvent *event);

/* Check if key is currently held down */
bool input_is_key_down(KeyCode key);

/* Check if mouse button is currently held down */
bool input_is_mouse_down(MouseButton button);

/* Get current mouse position */
void input_get_mouse_pos(int *x, int *y);

/* Get touch position by finger ID (returns false if not active) */
bool input_get_touch_pos(int finger_id, int *x, int *y);

/* Frente 13: SDL_FINGER* entrega coordenadas normalizadas 0..1; converter
 * para pixels da janela com arredondamento e clamp em [0, w-1] x [0, h-1]. */
void input_touch_coords_from_normalized(float nx, float ny,
                                        int width, int height,
                                        int32_t *x, int32_t *y);

/* Frente 13: mapeia keycode SDL2 (SDLK_*) para KeyCode; SDLK_AC_BACK (270,
 * botao voltar do Android) vira KEY_ESCAPE (inferencia). */
KeyCode input_keycode_from_sdl(int32_t sdl_key);

/* Frente 13: emular mouse pelo dedo primario no Android. Padrao: true em
 * __ANDROID__, false nos demais builds (inferencia). */
void input_set_touch_emulates_mouse(bool enabled);
bool input_get_touch_emulates_mouse(void);

/* Frente 13: processa toque ja em pixels (usado pelo pump SDL e por testes).
 * O dedo primario gera MOUSE_DOWN/MOVE/UP quando input_touch_emulates_mouse(). */
void input_touch_down(int32_t finger_id, int32_t x, int32_t y);
void input_touch_move(int32_t finger_id, int32_t x, int32_t y);
void input_touch_up(int32_t finger_id, int32_t x, int32_t y);

/* Clear all pending events */
void input_clear_queue(void);

/* Post synthetic event (for testing) */
void input_post_event(const InputEvent *event);

/* Get number of events currently in queue */
int input_get_queue_count(void);

#ifdef __cplusplus
}
#endif

#endif /* INPUT_H */
