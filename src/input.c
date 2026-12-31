/*
 * BBB 2002 - Input Abstraction Layer
 * Keyboard, mouse, and touch event queue system
 * Implementation for SDL2 and stub mode
 */

#include "input.h"
#include <string.h>

#ifdef SDL2_AVAILABLE
#include <SDL2/SDL.h>
#else
/* Stub mode - no SDL2 */
#define SDL_GetTicks() 0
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

/* Initialize input system */
bool input_init(void) {
    queue_head = 0;
    queue_tail = 0;
    memset(key_down, 0, sizeof(key_down));
    memset(mouse_down, 0, sizeof(mouse_down));
    memset(touch_states, 0, sizeof(touch_states));
    mouse_x = 0;
    mouse_y = 0;
    return true;
}

/* Shutdown input system */
void input_shutdown(void) {
    /* Nothing to clean up in stub mode */
}

#ifdef SDL2_AVAILABLE
/* Convert SDL key code to our KeyCode */
static KeyCode sdl_to_keycode(int sdl_key) {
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
        default: return KEY_UNKNOWN;
    }
}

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

/* Add event to queue */
static void push_event(const InputEvent *event) {
    /* Check if queue is full */
    int next = (queue_head + 1) % INPUT_QUEUE_SIZE;
    if (next != queue_tail) {
        event_queue[queue_head] = *event;
        queue_head = next;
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
                event.data.key_event.key = sdl_to_keycode(sdl_event.key.keysym.sym);
                event.data.key_event.modifiers = sdl_to_mods(sdl_event.key.keysym.mod);
                key_down[event.data.key_event.key & 511] = true;
                push_event(&event);
                break;
                
            case SDL_KEYUP:
                event.type = INPUT_EVENT_KEY_UP;
                event.data.key_event.key = sdl_to_keycode(sdl_event.key.keysym.sym);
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
                event.type = INPUT_EVENT_TOUCH_DOWN;
                event.data.touch_event.x = (int32_t)(sdl_event.tfinger.x);
                event.data.touch_event.y = (int32_t)(sdl_event.tfinger.y);
                event.data.touch_event.finger_id = (int32_t)sdl_event.tfinger.fingerId;
                /* Track touch state */
                for (int i = 0; i < MAX_TOUCHES; i++) {
                    if (!touch_states[i].active) {
                        touch_states[i].finger_id = event.data.touch_event.finger_id;
                        touch_states[i].x = event.data.touch_event.x;
                        touch_states[i].y = event.data.touch_event.y;
                        touch_states[i].active = true;
                        break;
                    }
                }
                push_event(&event);
                break;
                
            case SDL_FINGERUP:
                event.type = INPUT_EVENT_TOUCH_UP;
                event.data.touch_event.x = (int32_t)(sdl_event.tfinger.x);
                event.data.touch_event.y = (int32_t)(sdl_event.tfinger.y);
                event.data.touch_event.finger_id = (int32_t)sdl_event.tfinger.fingerId;
                /* Clear touch state */
                for (int i = 0; i < MAX_TOUCHES; i++) {
                    if (touch_states[i].active && 
                        touch_states[i].finger_id == event.data.touch_event.finger_id) {
                        touch_states[i].active = false;
                        break;
                    }
                }
                push_event(&event);
                break;
                
            case SDL_FINGERMOTION:
                event.type = INPUT_EVENT_TOUCH_MOVE;
                event.data.touch_event.x = (int32_t)(sdl_event.tfinger.x);
                event.data.touch_event.y = (int32_t)(sdl_event.tfinger.y);
                event.data.touch_event.finger_id = (int32_t)sdl_event.tfinger.fingerId;
                /* Update touch state */
                for (int i = 0; i < MAX_TOUCHES; i++) {
                    if (touch_states[i].active && 
                        touch_states[i].finger_id == event.data.touch_event.finger_id) {
                        touch_states[i].x = event.data.touch_event.x;
                        touch_states[i].y = event.data.touch_event.y;
                        break;
                    }
                }
                push_event(&event);
                break;
        }
    }
#endif
}

/* Get next event from queue (returns false if queue empty) */
bool input_poll_event(InputEvent *event) {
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
