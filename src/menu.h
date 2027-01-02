/*
 * BBB 2002 Menu System Header
 * Main menu flow extracted from decomp strings
 */

#ifndef BBB_MENU_H
#define BBB_MENU_H

#include <stdbool.h>
#include "config.h"

/* Menu states from extracted strings */
typedef enum {
    MENU_STATE_MAIN,          /* "Menu Principal" - id 0 */
    MENU_STATE_CREDITS,       /* "Créditos" - id 1 */
    MENU_STATE_CHOICE,        /* "Menu de Escolha" - id 2 */
    MENU_STATE_SELECT_PARTICIPANT, /* "Selecione um participante" - id 3 */
    MENU_STATE_OPTIONS,       /* "Opções" - id 337 */
    MENU_STATE_HELP,          /* "Ajuda" - id 349 */
    MENU_STATE_PAUSE,         /* "Jogo Pausado" - id 311 */
    MENU_STATE_CONFIRM_QUIT,  /* "Deseja realmente sair do jogo?" - id 334 */
    MENU_STATE_LEADER_TEST,   /* "Prova do Líder" - id 30 */
    MENU_STATE_LEADER_VOTE,   /* "Voto do Líder" - id 40 */
    MENU_STATE_GROUP_VOTE,    /* "Voto do Grupo" - id 50 */
    MENU_STATE_PUBLIC_VOTE,   /* "Votação do Público" - id 60 */
    MENU_STATE_WINNER,        /* Winner announcement */
    MENU_STATE_COUNT
} MenuState;

/* Menu action results */
typedef enum {
    MENU_ACTION_NONE,
    MENU_ACTION_NEW_GAME,
    MENU_ACTION_CONTINUE,
    MENU_ACTION_OPTIONS,
    MENU_ACTION_HELP,
    MENU_ACTION_CREDITS,
    MENU_ACTION_QUIT,
    MENU_ACTION_ABANDON,      /* STRING 330 Abandonar Jogo */
    MENU_ACTION_MAIN,         /* STRING 328 Menu: volta ao menu principal */
    MENU_ACTION_BACK,
    MENU_ACTION_ACCEPT
} MenuAction;

/* Menu item structure */
typedef struct {
    int string_id;      /* String ID from strings.txt */
    MenuAction action;  /* Action when selected */
    int x, y;           /* Position on screen */
    bool enabled;       /* Item is selectable */
} MenuItem;

/* Initialize menu system */
bool menu_init(void);

/* Shutdown menu system */
void menu_shutdown(void);

/* Update menu logic (called each frame) */
void menu_update(float dt);

/* Render current menu */
void menu_render(void);

/* Handle input */
void menu_handle_key(int keycode);
void menu_handle_mouse(int x, int y, bool pressed);
void menu_handle_click(int x, int y);

/* Get/set current menu state */
MenuState menu_get_state(void);
void menu_set_state(MenuState state);

/* Get last triggered action */
MenuAction menu_get_action(void);
void menu_clear_action(void);

/* Get selected menu item index */
int menu_get_selection(void);
void menu_set_selection(int index);

/* Check if menu is active */
bool menu_is_active(void);
int menu_info_offset(void);

/* String access */
const char *menu_get_string(int string_id);

/* Options panel persistence uses the runtime Config when bound by main. */
void menu_bind_config(Config *config);

#endif /* BBB_MENU_H */
