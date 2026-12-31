/*
 * BBB 2002 Menu System Implementation
 * Main menu flow from decomp/strings.txt and analysis
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "menu.h"
#include "graph.h"

/* External string table from extracted/strings.txt */
/* String IDs: 0=Menu Principal, 1=Créditos, 2=Menu de Escolha, etc. */
static const struct {
    int id;
    const char *text;
} STRING_TABLE[] = {
    {0, "Menu Principal"},
    {1, "Créditos"},
    {2, "Menu de Escolha"},
    {3, "Selecione um participante"},
    {20, "Jogar"},
    {21, "Continuar Jogo"},
    {22, "Ajuda"},
    {23, "Créditos"},
    {24, "Sair do Jogo"},
    {25, "Voltar"},
    {26, "Aceitar"},
    {30, "Prova do Líder"},
    {40, "Voto do Líder"},
    {50, "Voto do Grupo"},
    {60, "Votação do Público"},
    {70, "OK"},
    {311, "Jogo Pausado"},
    {328, "Menu"},
    {329, "Opções"},
    {330, "Abandonar Jogo"},
    {331, "Sair do Jogo"},
    {332, "Continuar Jogo"},
    {333, "Deseja realmente abandonar o jogo?"},
    {334, "Deseja realmente sair do jogo?"},
    {335, "Sim"},
    {336, "Não"},
    {337, "Opções"},
    {338, "Duração do Dia"},
    {340, "Volume"},
    {342, "Voltar"},
    {349, "Ajuda"},
    {350, "Menu"},
    {-1, NULL}
};

/* Main menu items (ids 20-24) */
static MenuItem main_menu_items[] = {
    {20, MENU_ACTION_NEW_GAME, 320, 200, true},   /* Jogar */
    {21, MENU_ACTION_CONTINUE, 320, 240, false},  /* Continuar Jogo */
    {22, MENU_ACTION_HELP, 320, 280, true},       /* Ajuda */
    {23, MENU_ACTION_CREDITS, 320, 320, true},    /* Créditos */
    {24, MENU_ACTION_QUIT, 320, 360, true}        /* Sair do Jogo */
};
#define MAIN_MENU_COUNT 5

/* Pause menu items (ids 328-332, 331) */
static MenuItem pause_menu_items[] = {
    {328, MENU_ACTION_NONE, 320, 180, true},    /* Menu */
    {329, MENU_ACTION_OPTIONS, 320, 220, true}, /* Opções */
    {332, MENU_ACTION_CONTINUE, 320, 260, true},/* Continuar Jogo */
    {331, MENU_ACTION_QUIT, 320, 300, true}     /* Sair do Jogo */
};
#define PAUSE_MENU_COUNT 4

/* Options menu items */
static MenuItem options_menu_items[] = {
    {338, MENU_ACTION_NONE, 320, 200, true},  /* Duração do Dia */
    {340, MENU_ACTION_NONE, 320, 240, true},  /* Volume */
    {342, MENU_ACTION_BACK, 320, 280, true}   /* Voltar */
};
#define OPTIONS_MENU_COUNT 3

/* Confirm quit dialog */
static MenuItem confirm_quit_items[] = {
    {335, MENU_ACTION_QUIT, 280, 260, true},  /* Sim */
    {336, MENU_ACTION_BACK, 360, 260, true}   /* Não */
};
#define CONFIRM_QUIT_COUNT 2

/* Global menu state */
static struct {
    bool initialized;
    MenuState state;
    MenuState prev_state;
    MenuAction last_action;
    int selection;
    int item_count;
    MenuItem *items;
    float scroll_offset;
    bool active;
} g_menu;

/* Find string by ID */
const char *menu_get_string(int string_id)
{
    for (int i = 0; STRING_TABLE[i].id >= 0; i++) {
        if (STRING_TABLE[i].id == string_id) {
            return STRING_TABLE[i].text;
        }
    }
    return "???";
}

/* Set menu items based on state */
static void setup_menu_items(void)
{
    switch (g_menu.state) {
    case MENU_STATE_MAIN:
        g_menu.items = main_menu_items;
        g_menu.item_count = MAIN_MENU_COUNT;
        break;
    case MENU_STATE_PAUSE:
        g_menu.items = pause_menu_items;
        g_menu.item_count = PAUSE_MENU_COUNT;
        break;
    case MENU_STATE_OPTIONS:
        g_menu.items = options_menu_items;
        g_menu.item_count = OPTIONS_MENU_COUNT;
        break;
    case MENU_STATE_CONFIRM_QUIT:
        g_menu.items = confirm_quit_items;
        g_menu.item_count = CONFIRM_QUIT_COUNT;
        break;
    default:
        g_menu.items = NULL;
        g_menu.item_count = 0;
        break;
    }
    g_menu.selection = 0;
}

bool menu_init(void)
{
    memset(&g_menu, 0, sizeof(g_menu));
    g_menu.initialized = true;
    g_menu.state = MENU_STATE_MAIN;
    g_menu.active = true;
    setup_menu_items();
    return true;
}

void menu_shutdown(void)
{
    g_menu.initialized = false;
}

MenuState menu_get_state(void)
{
    return g_menu.state;
}

void menu_set_state(MenuState state)
{
    g_menu.prev_state = g_menu.state;
    g_menu.state = state;
    setup_menu_items();
}

MenuAction menu_get_action(void)
{
    return g_menu.last_action;
}

void menu_clear_action(void)
{
    g_menu.last_action = MENU_ACTION_NONE;
}

int menu_get_selection(void)
{
    return g_menu.selection;
}

void menu_set_selection(int index)
{
    if (index >= 0 && index < g_menu.item_count) {
        g_menu.selection = index;
    }
}

bool menu_is_active(void)
{
    return g_menu.active;
}

/* Update menu selection */
static void move_selection(int delta)
{
    if (g_menu.item_count == 0) return;
    
    g_menu.selection += delta;
    if (g_menu.selection < 0) {
        g_menu.selection = g_menu.item_count - 1;
    } else if (g_menu.selection >= g_menu.item_count) {
        g_menu.selection = 0;
    }
}

/* Execute menu item action */
static void execute_item(MenuItem *item)
{
    if (!item || !item->enabled) return;
    
    g_menu.last_action = item->action;
    
    switch (item->action) {
    case MENU_ACTION_NEW_GAME:
        g_menu.active = false;
        break;
    case MENU_ACTION_CONTINUE:
        g_menu.active = false;
        break;
    case MENU_ACTION_OPTIONS:
        menu_set_state(MENU_STATE_OPTIONS);
        break;
    case MENU_ACTION_HELP:
        menu_set_state(MENU_STATE_HELP);
        break;
    case MENU_ACTION_CREDITS:
        menu_set_state(MENU_STATE_CREDITS);
        break;
    case MENU_ACTION_QUIT:
        menu_set_state(MENU_STATE_CONFIRM_QUIT);
        break;
    case MENU_ACTION_BACK:
        if (g_menu.prev_state == MENU_STATE_MAIN) {
            menu_set_state(MENU_STATE_MAIN);
        } else if (g_menu.prev_state == MENU_STATE_PAUSE) {
            menu_set_state(MENU_STATE_PAUSE);
        } else {
            menu_set_state(MENU_STATE_MAIN);
        }
        break;
    case MENU_ACTION_ACCEPT:
        break;
    default:
        break;
    }
}

void menu_update(float dt)
{
    if (!g_menu.initialized) return;
    
    /* Update animations, scroll, etc */
    (void)dt;
}

void menu_render(void)
{
    if (!g_menu.initialized || !g_menu.items) return;
    
    /* Render title */
    const char *title = "";
    switch (g_menu.state) {
    case MENU_STATE_MAIN:
        title = menu_get_string(0); /* Menu Principal */
        break;
    case MENU_STATE_PAUSE:
        title = menu_get_string(311); /* Jogo Pausado */
        break;
    case MENU_STATE_OPTIONS:
        title = menu_get_string(337); /* Opções */
        break;
    case MENU_STATE_CONFIRM_QUIT:
        title = menu_get_string(334); /* Deseja realmente sair? */
        break;
    default:
        break;
    }
    
    /* Draw title (placeholder - would use graph.h functions) */
    graph_draw_text(title, 320, 120, 255,255,255);
    
    /* Draw menu items */
    for (int i = 0; i < g_menu.item_count; i++) {
        MenuItem *item = &g_menu.items[i];
        const char *text = menu_get_string(item->string_id);
        
        /* Highlight selected item */
        float color = (i == g_menu.selection) ? 1.0f : 0.7f;
        
        if (item->enabled) {
            graph_draw_text(text, item->x, item->y, 255,255,255);
        } else {
            graph_draw_text(text, item->x, item->y, 128,128,128);
        }
    }
}

void menu_handle_key(int keycode)
{
    if (!g_menu.initialized) return;
    
    /* Arrow keys for navigation */
    if (keycode == 273 || keycode == 'w' || keycode == 'W') { /* Up */
        move_selection(-1);
    } else if (keycode == 274 || keycode == 's' || keycode == 'S') { /* Down */
        move_selection(1);
    } else if (keycode == 13 || keycode == ' ') { /* Enter/Space */
        if (g_menu.selection < g_menu.item_count) {
            execute_item(&g_menu.items[g_menu.selection]);
        }
    } else if (keycode == 27) { /* Escape */
        if (g_menu.state != MENU_STATE_MAIN) {
            menu_set_state(MENU_STATE_MAIN);
        }
    }
}

void menu_handle_mouse(int x, int y, bool pressed)
{
    if (!g_menu.initialized) return;
    
    /* Check hover over menu items */
    for (int i = 0; i < g_menu.item_count; i++) {
        MenuItem *item = &g_menu.items[i];
        if (x >= item->x - 50 && x <= item->x + 150 &&
            y >= item->y - 10 && y <= item->y + 20) {
            g_menu.selection = i;
            if (pressed) {
                execute_item(item);
            }
            break;
        }
    }
}

void menu_handle_click(int x, int y)
{
    menu_handle_mouse(x, y, true);
}
