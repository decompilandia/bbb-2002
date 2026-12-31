/*
 * BBB 2002 Interface/UI Header
 * Screens and UI flow skeleton from interf.cpp/menu.cpp analysis
 */

#ifndef BBB_INTERF_H
#define BBB_INTERF_H

#include <stdbool.h>

/* Screen identifiers - main game screens */
typedef enum {
    SCREEN_NONE = 0,
    SCREEN_TITLE,
    SCREEN_MAIN_MENU,
    SCREEN_GAMEPLAY,
    SCREEN_PAUSE_MENU,
    SCREEN_OPTIONS,
    SCREEN_CHARACTER_SELECT,
    SCREEN_LOADING,
    SCREEN_COUNT
} ScreenID;

/* Menu identifiers - sub-menus within screens */
typedef enum {
    MENU_NONE = 0,
    MENU_MAIN,
    MENU_PAUSE,
    MENU_OPTIONS,
    MENU_CHARACTER,
    MENU_CONFIRM_QUIT,
    MENU_COUNT
} MenuID;

/* Button states for UI interaction */
typedef enum {
    BUTTON_STATE_NORMAL,
    BUTTON_STATE_HOVER,
    BUTTON_STATE_PRESSED,
    BUTTON_STATE_DISABLED
} ButtonState;

/* Forward declarations - opaque types for UI elements */
typedef struct Interface Interface;
typedef struct Screen Screen;
typedef struct Menu Menu;
typedef struct Button Button;

/* Initialization and shutdown (corresponds to interf.cpp init sites) */
bool interf_init(void);
void interf_shutdown(void);

/* Main update and render (called from frame loop) */
void interf_update(float dt);
void interf_render(void);

/* Screen management */
void interf_set_screen(ScreenID screen_id);
ScreenID interf_get_screen(void);
const char *interf_get_screen_name(ScreenID screen_id);

/* Menu management */
void interf_show_menu(MenuID menu_id);
void interf_hide_menu(void);
MenuID interf_get_active_menu(void);

/* Input handling (routes to current screen/menu) */
void interf_handle_key(int keycode);
void interf_handle_mouse(int x, int y, bool pressed);
void interf_handle_click(int x, int y);

/* Screen transitions */
void interf_transition_to(ScreenID screen_id);
bool interf_is_transitioning(void);

/* Query functions */
bool interf_is_menu_visible(void);
bool interf_is_screen_active(ScreenID screen_id);

/* Debug/diagnostic functions (for assert sites) */
void interf_assert_valid(void);
bool interf_validate_resources(void);

#endif /* BBB_INTERF_H */
