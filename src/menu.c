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
#include "window.h"
#include "font.h"
#include "artwork.h"
#include "save.h"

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
    {21, "Continuar"},
    {22, "Ajuda"},
    {23, "Créditos"},
    {24, "Sair"},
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
    {20, MENU_ACTION_NEW_GAME, 320, 155, true},   /* Jogar */
    {21, MENU_ACTION_CONTINUE, 320, 202, false},  /* Continuar Jogo */
    {22, MENU_ACTION_HELP, 320, 249, true},       /* Ajuda */
    {23, MENU_ACTION_CREDITS, 320, 296, true},    /* Créditos */
    {24, MENU_ACTION_QUIT, 320, 343, true}        /* Sair do Jogo */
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
    {338, MENU_ACTION_NONE, 320, 155, true},  /* Duração do Dia */
    {340, MENU_ACTION_NONE, 320, 202, true},  /* Volume */
    {342, MENU_ACTION_BACK, 320, 249, true}   /* Voltar */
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
    FILE *saved = fopen("bbb_save.sav", "rb");
    main_menu_items[1].enabled = saved != NULL;
    if (saved) fclose(saved);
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
    g_menu.active = true;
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
    
    for (int i = 0; i < g_menu.item_count; i++) {
        g_menu.selection = (g_menu.selection+delta+g_menu.item_count)%g_menu.item_count;
        if (g_menu.items[g_menu.selection].enabled) break;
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
        if (g_menu.state == MENU_STATE_PAUSE || Save_Load("bbb_save.sav") == 1)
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
        if (g_menu.state == MENU_STATE_CONFIRM_QUIT) g_menu.active = false;
        else {
            menu_set_state(MENU_STATE_CONFIRM_QUIT);
            g_menu.last_action = MENU_ACTION_NONE;
        }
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

static void centered(const char *text, int y, uint16_t color, int scale)
{
    font_draw_text(text, 320-font_measure_text(text)*scale/2, y, color, scale);
}

static void button(const char *text, int x, int y, bool selected, bool enabled)
{
    artwork_region(11, 0, enabled ? (selected ? 37 : 0) : 74,
                   148, 37, x, y, 148, 37);
    if (selected && enabled) {
        window_draw_rect(x+1, y+1, 146, 2, 0xff2c);
        window_draw_rect(x+1, y+34, 146, 2, 0xff2c);
    }
    font_draw_text(text, x+74-font_measure_text(text), y+7,
                   enabled ? 0xffff : 0xad55, 2);
}

void menu_render(void)
{
    if (!g_menu.initialized || !g_menu.active) return;
    window_clear(0x1088);
    bool main = g_menu.state == MENU_STATE_MAIN;
    bool info = g_menu.state == MENU_STATE_HELP || g_menu.state == MENU_STATE_CREDITS;
    artwork_image(main ? 0 : info ? 3 : 1, 0, 0);
    centered("BBB 2002", 97, 0xffff, 2);
    if (main) {
        for (int i = 0; i < g_menu.item_count; i++) {
            MenuItem *item = &g_menu.items[i];
            button(menu_get_string(item->string_id), 246, item->y-4,
                   i == g_menu.selection, item->enabled);
        }
    } else if (g_menu.state == MENU_STATE_HELP) {
        centered("COMO JOGAR", 155, 0xff2c, 2);
        const char *help[] = {
            "Clique em um participante para selecionar.",
            "Depois, clique no chao para caminhar",
            "Outro participante: seleciona. T: conversar.",
            "C: comer  D: dormir  B: banho  A: piscina",
            "Espaco: pausa   + / -: velocidade",
            "F5: salvar   F9: carregar   P: foto",
            "R: relacoes   ESC: menu   Enter: continuar telas"
        };
        for (int i = 0; i < 7; i++) centered(help[i], 193+i*20, 0xffff, 1);
    } else if (g_menu.state == MENU_STATE_CREDITS) {
        centered("CREDITOS", 160, 0xff2c, 2);
        centered("Big Brother Brasil - 2002", 211, 0xffff, 2);
        centered("Assets e fonte originais de BBB.DAT", 253, 0xffff, 1);
        centered("Decompilacao e port", 291, 0xffff, 1);
        centered("Palhaco Cosquinha", 307, 0xffff, 2);
    } else if (g_menu.state == MENU_STATE_CONFIRM_QUIT) {
        centered("Sair do jogo?", 200, 0xffff, 2);
        centered("Confirme para encerrar a partida.", 243, 0xffff, 1);
        for (int i = 0; i < g_menu.item_count; i++)
            button(menu_get_string(g_menu.items[i].string_id), 166+i*160, 340,
                   i == g_menu.selection, true);
    } else {
        centered("Menu", 179, 0xffff, 2);
        for (int i = 0; i < g_menu.item_count; i++) {
            int y = 226+i*33;
            window_draw_rect(245, y-3, 150, 29,
                             i == g_menu.selection ? 0x4296 : 0x210c);
            centered(menu_get_string(g_menu.items[i].string_id), y,
                     i == g_menu.selection ? 0xff2c : 0xffff, 2);
        }
    }
    if (info) button("Voltar", 246, 340, true, true);
    window_draw_rect(154, 416, 332, 44, 0x0846);
    const char *hint = main ? "SETAS: escolher   ENTER: confirmar" :
        g_menu.state == MENU_STATE_CONFIRM_QUIT ? "SETAS: Sim/Nao   ENTER: confirmar   ESC: voltar" :
                                                "ENTER ou ESC: voltar";
    centered(hint, 423, 0xffff, 1);
    centered(main && !main_menu_items[1].enabled ?
             "Continuar disponivel depois de salvar com F5" :
             "Big Brother Brasil", 442, 0xadba, 1);
}

void menu_handle_key(int keycode)
{
    if (!g_menu.initialized) return;
    
    if ((g_menu.state == MENU_STATE_HELP || g_menu.state == MENU_STATE_CREDITS) &&
        (keycode == 13 || keycode == 27 || keycode == ' ')) {
        menu_set_state(MENU_STATE_MAIN); return;
    }
    if (g_menu.state == MENU_STATE_CONFIRM_QUIT &&
        (keycode == 1073741904 || keycode == 276 ||
         keycode == 1073741903 || keycode == 275)) {
        move_selection(keycode == 1073741904 || keycode == 276 ? -1 : 1);
        return;
    }
    /* Accept SDL2 arrows as well as the old SDL1 key values. */
    if (keycode == 1073741906 || keycode == 273 || keycode == 'w' || keycode == 'W') { /* Up */
        move_selection(-1);
    } else if (keycode == 1073741905 || keycode == 274 || keycode == 's' || keycode == 'S') { /* Down */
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
    
    if (pressed && g_menu.item_count == 0 &&
        ((x >= 246 && x < 394 && y >= 340 && y < 377) ||
         (x >= 154 && x < 486 && y >= 416 && y < 460))) {
        menu_set_state(MENU_STATE_MAIN); return;
    }
    /* Check hover over menu items */
    for (int i = 0; i < g_menu.item_count; i++) {
        MenuItem *item = &g_menu.items[i];
        bool main = g_menu.state == MENU_STATE_MAIN;
        bool confirm = g_menu.state == MENU_STATE_CONFIRM_QUIT;
        int ix = confirm ? 166+i*160 : 246;
        int iy = main ? item->y-4 : confirm ? 340 : 223+i*33;
        int height = main || confirm ? 37 : 29;
        if (item->enabled && x >= ix && x < ix+148 && y >= iy && y < iy+height) {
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
