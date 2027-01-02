/*
 * BBB 2002 Interface/UI Implementation
 * Screens and UI flow skeleton from interf.cpp/menu.cpp analysis
 *
 * Note: Analysis indicates interf.cpp references cluster around assert/validation
 * blocks and resource setup checks. Full screen state machine not yet recovered.
 * This implementation provides a working skeleton based on typical game UI patterns.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "interf.h"

/* Screen state structure */
struct Screen {
    ScreenID id;
    const char *name;
    bool active;
    bool initialized;
    /* Future: screen-specific data pointers */
};

/* Menu state structure */
struct Menu {
    MenuID id;
    bool visible;
    int selection;
    int item_count;
    /* Future: menu item arrays */
};

/* Main interface state */
struct Interface {
    bool initialized;
    ScreenID current_screen;
    ScreenID previous_screen;
    bool transitioning;
    MenuID active_menu;
    
    Screen screens[SCREEN_COUNT];
    Menu menus[MENU_COUNT];
};

/* Global interface state */
static Interface g_interface = {0};

/* Screen names for debugging */
static const char *screen_names[SCREEN_COUNT] = {
    "NONE",
    "TITLE",
    "MAIN_MENU",
    "GAMEPLAY",
    "PAUSE_MENU",
    "OPTIONS",
    "CHARACTER_SELECT",
    "LOADING"
};

/* Forward declarations - internal helpers */
static void init_screens(void);
static void init_menus(void);
static void update_screen(ScreenID screen_id, float dt);
static void render_screen(ScreenID screen_id);
static void handle_screen_input(ScreenID screen_id, int keycode);

/*
 * Initialization (corresponds to interf.cpp init/assert blocks)
 */
bool interf_init(void)
{
    if (g_interface.initialized) {
        fprintf(stderr, "interf_init: already initialized\n");
        return false;
    }
    
    memset(&g_interface, 0, sizeof(Interface));
    
    init_screens();
    init_menus();
    
    /* Start at title screen */
    g_interface.current_screen = SCREEN_TITLE;
    g_interface.screens[SCREEN_TITLE].active = true;
    
    g_interface.initialized = true;
    
    /* Validation check (interf.cpp assert pattern) */
    interf_assert_valid();
    
    return true;
}

static void init_screens(void)
{
    for (int i = 0; i < SCREEN_COUNT; i++) {
        g_interface.screens[i].id = (ScreenID)i;
        g_interface.screens[i].name = screen_names[i];
        g_interface.screens[i].active = false;
        g_interface.screens[i].initialized = false;
    }
}

static void init_menus(void)
{
    for (int i = 0; i < MENU_COUNT; i++) {
        g_interface.menus[i].id = (MenuID)i;
        g_interface.menus[i].visible = false;
        g_interface.menus[i].selection = 0;
        g_interface.menus[i].item_count = 0;
    }
    
    /* Initialize main menu item count (placeholder) */
    g_interface.menus[MENU_MAIN].item_count = 4;
}

/*
 * Shutdown
 */
void interf_shutdown(void)
{
    if (!g_interface.initialized) {
        return;
    }
    
    /* Cleanup resources (CRT unwind pattern from 0x76f, 0x777, 0x779) */
    for (int i = 0; i < SCREEN_COUNT; i++) {
        g_interface.screens[i].active = false;
        g_interface.screens[i].initialized = false;
    }
    
    for (int i = 0; i < MENU_COUNT; i++) {
        g_interface.menus[i].visible = false;
    }
    
    g_interface.active_menu = MENU_NONE;
    g_interface.transitioning = false;
    g_interface.current_screen = SCREEN_NONE;
    g_interface.previous_screen = SCREEN_NONE;
    g_interface.initialized = false;
}

/*
 * Main update and render
 */
void interf_update(float dt)
{
    if (!g_interface.initialized || !isfinite(dt) || dt < 0.0f) {
        return;
    }
    
    /* Handle screen transition */
    if (g_interface.transitioning) {
        /* Placeholder transition logic */
        g_interface.transitioning = false;
    }
    
    update_screen(g_interface.current_screen, dt);
}

static void update_screen(ScreenID screen_id, float dt)
{
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        return;
    }
    
    Screen *screen = &g_interface.screens[screen_id];
    
    switch (screen_id) {
    case SCREEN_TITLE:
        /* Title screen logic (intro animation, etc.) */
        break;
        
    case SCREEN_MAIN_MENU:
        /* Main menu updates */
        break;
        
    case SCREEN_GAMEPLAY:
        /* Gameplay screen - delegates to FSM */
        break;
        
    case SCREEN_PAUSE_MENU:
        /* Pause menu updates */
        break;
        
    case SCREEN_OPTIONS:
        /* Options screen logic */
        break;
        
    case SCREEN_CHARACTER_SELECT:
        /* Character selection logic */
        break;
        
    case SCREEN_LOADING:
        /* Loading screen updates */
        break;
        
    default:
        break;
    }
    
    (void)screen; /* Suppress unused warning */
    (void)dt;
}

void interf_render(void)
{
    if (!g_interface.initialized) {
        return;
    }
    
    render_screen(g_interface.current_screen);
    
    /* Render active menu on top */
    if (g_interface.active_menu != MENU_NONE) {
        /* Menu rendering placeholder */
    }
}

static void render_screen(ScreenID screen_id)
{
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        return;
    }
    
    /* Placeholder rendering */
    switch (screen_id) {
    case SCREEN_TITLE:
        /* Title screen render */
        break;
        
    case SCREEN_MAIN_MENU:
        /* Main menu render */
        break;
        
    case SCREEN_GAMEPLAY:
        /* Gameplay screen render */
        break;
        
    case SCREEN_PAUSE_MENU:
        /* Pause menu render */
        break;
        
    default:
        break;
    }
}

/*
 * Screen management
 */
void interf_set_screen(ScreenID screen_id)
{
    if (!g_interface.initialized) return;
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        fprintf(stderr, "interf_set_screen: invalid screen %d\n", screen_id);
        return;
    }
    
    if (g_interface.current_screen > SCREEN_NONE &&
        g_interface.current_screen < SCREEN_COUNT)
        g_interface.screens[g_interface.current_screen].active = false;
    g_interface.previous_screen = g_interface.current_screen;
    g_interface.current_screen = screen_id;
    g_interface.screens[screen_id].active = true;
}

ScreenID interf_get_screen(void)
{
    return g_interface.current_screen;
}

const char *interf_get_screen_name(ScreenID screen_id)
{
    if (screen_id < SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        return "UNKNOWN";
    }
    return screen_names[screen_id];
}

/*
 * Menu management
 */
void interf_show_menu(MenuID menu_id)
{
    if (!g_interface.initialized) return;
    if (menu_id <= MENU_NONE || menu_id >= MENU_COUNT) {
        return;
    }
    
    g_interface.menus[menu_id].visible = true;
    g_interface.active_menu = menu_id;
}

void interf_hide_menu(void)
{
    if (!g_interface.initialized) return;
    if (g_interface.active_menu > MENU_NONE &&
        g_interface.active_menu < MENU_COUNT) {
        g_interface.menus[g_interface.active_menu].visible = false;
        g_interface.active_menu = MENU_NONE;
    }
}

MenuID interf_get_active_menu(void)
{
    return g_interface.active_menu;
}

/*
 * Input handling
 */
void interf_handle_key(int keycode)
{
    if (!g_interface.initialized) {
        return;
    }
    
    /* Route to active menu first */
    if (g_interface.active_menu != MENU_NONE) {
        /* Menu navigation placeholder */
        (void)keycode;
        return;
    }
    
    handle_screen_input(g_interface.current_screen, keycode);
}

static void handle_screen_input(ScreenID screen_id, int keycode)
{
    switch (screen_id) {
    case SCREEN_TITLE:
        /* Title screen input - press any key to continue */
        interf_set_screen(SCREEN_MAIN_MENU);
        break;
        
    case SCREEN_MAIN_MENU:
        /* Main menu navigation */
        break;
        
    case SCREEN_GAMEPLAY:
        /* Gameplay input - handled by FSM */
        break;
        
    case SCREEN_PAUSE_MENU:
        /* Pause menu navigation */
        break;
        
    default:
        break;
    }
    
    (void)keycode;
}

void interf_handle_mouse(int x, int y, bool pressed)
{
    if (!g_interface.initialized) {
        return;
    }
    
    if (pressed) {
        interf_handle_click(x, y);
    }
}

void interf_handle_click(int x, int y)
{
    /* Click handling placeholder */
    (void)x;
    (void)y;
}

/*
 * Screen transitions
 */
void interf_transition_to(ScreenID screen_id)
{
    if (!g_interface.initialized) return;
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        return;
    }
    
    g_interface.transitioning = true;
    interf_set_screen(screen_id);
}

bool interf_is_transitioning(void)
{
    return g_interface.transitioning;
}

/*
 * Query functions
 */
bool interf_is_menu_visible(void)
{
    return g_interface.active_menu != MENU_NONE;
}

bool interf_is_screen_active(ScreenID screen_id)
{
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        return false;
    }
    return g_interface.screens[screen_id].active;
}

/*
 * Debug/diagnostic functions (interf.cpp assert sites at FUN_00429a40)
 */
void interf_assert_valid(void)
{
    /* Runtime validation of interface state */
    if (!g_interface.initialized) {
        fprintf(stderr, "interf_assert_valid: not initialized\n");
        return;
    }
    
    if (g_interface.current_screen <= SCREEN_NONE || 
        g_interface.current_screen >= SCREEN_COUNT) {
        fprintf(stderr, "interf_assert_valid: invalid current screen\n");
        return;
    }
    
    if (!g_interface.screens[g_interface.current_screen].active) {
        fprintf(stderr, "interf_assert_valid: current screen not active\n");
    }
}

bool interf_validate_resources(void)
{
    if (!g_interface.initialized) return false;
    for (int i = 0; i < SCREEN_COUNT; i++) {
        if (g_interface.screens[i].id != (ScreenID)i) {
            fprintf(stderr, "interf_validate_resources: screen %d ID mismatch\n", i);
            return false;
        }
        if (g_interface.screens[i].name == NULL) {
            fprintf(stderr, "interf_validate_resources: screen %d missing name\n", i);
            return false;
        }
    }
    
    return true;
}
