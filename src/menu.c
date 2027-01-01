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
#include "config.h"
#include "simulation.h"

/* External string table from extracted/strings.txt */
/* String IDs: 0=Menu Principal, 1=Créditos, 2=Menu de Escolha, etc. */
#include "original_strings.h"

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

/* Options menu items: STRINGS 337..342 in original order. */
static MenuItem options_menu_items[] = {
    {338, MENU_ACTION_NONE, 320, 155, true},  /* Duração do Dia */
    {340, MENU_ACTION_NONE, 320, 202, true},  /* Volume */
    {341, MENU_ACTION_NONE, 320, 249, true},  /* Exibir Paredes */
    {342, MENU_ACTION_BACK, 320, 296, true}   /* Voltar */
};
#define OPTIONS_MENU_COUNT 4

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

/* Options panel values come from the runtime Config bound by main; headless
 * callers (screenshots/tests) get the same defaults loaded from bbb.cfg. */
static Config g_menu_config;
static bool g_menu_config_loaded;
static Config *g_bound_config;

void menu_bind_config(Config *config) {
    g_bound_config = config;
}

static Config *menu_config(void) {
    if (g_bound_config) return g_bound_config;
    if (!g_menu_config_loaded) {
        config_defaults(&g_menu_config);
        config_load(&g_menu_config, "bbb.cfg");
        g_menu_config_loaded = true;
    }
    return &g_menu_config;
}

static const char *menu_option_value(int item, char *buf, size_t size) {
    Config *c = menu_config();
    switch (item) {
    case 0: snprintf(buf, size, "%d %s", c->day_minutes, menu_get_string(339)); break;
    case 1: snprintf(buf, size, "%d", c->volume); break;
    case 2: snprintf(buf, size, "%s", menu_get_string(c->show_walls ? 335 : 336)); break;
    default: buf[0] = '\0'; break;
    }
    return buf;
}

static void menu_adjust_option(int item, int delta) {
    Config *c = menu_config();
    switch (item) {
    case 0:
        c->day_minutes += delta;
        if (c->day_minutes < 1) c->day_minutes = 1;
        if (c->day_minutes > 10) c->day_minutes = 10;
        simulation_set_day_minutes(c->day_minutes);
        break;
    case 1:
        c->volume += delta * 5;
        if (c->volume < 0) c->volume = 0;
        if (c->volume > 100) c->volume = 100;
        config_apply(c);
        break;
    case 2:
        c->show_walls = !c->show_walls;
        break;
    default:
        break;
    }
}

static void menu_activate_option(int item) {
    if (item == 2) menu_adjust_option(item, 0);
    else if (item >= 0 && item < OPTIONS_MENU_COUNT - 1) menu_adjust_option(item, 1);
}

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
        if (g_menu.state == MENU_STATE_OPTIONS) {
            config_save(menu_config(), "bbb.cfg");
        }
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
    if (g_menu.state != MENU_STATE_OPTIONS) centered("BBB 2002", 97, 0xffff, 2);
    if (main) {
        for (int i = 0; i < g_menu.item_count; i++) {
            MenuItem *item = &g_menu.items[i];
            button(menu_get_string(item->string_id), 246, item->y-4,
                   i == g_menu.selection, item->enabled);
        }
    } else if (g_menu.state == MENU_STATE_HELP) {
        centered("COMO JOGAR", 155, 0xff2c, 2);
        const char *help[] = {
            "Voce controla o participante escolhido.",
            "Depois, clique no chao para caminhar",
            "Clique nas pessoas ou objetos para agir.",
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
    } else if (g_menu.state == MENU_STATE_OPTIONS) {
        centered(menu_get_string(337), 97, 0xffff, 2);
        for (int i = 0; i < g_menu.item_count; i++) {
            MenuItem *item = &g_menu.items[i];
            bool sel = i == g_menu.selection;
            char value[32];
            button(menu_get_string(item->string_id), 210, item->y-4, sel, item->enabled);
            const char *v = menu_option_value(i, value, sizeof value);
            if (v[0]) font_draw_text(v, 368, item->y+4, sel ? 0xff6a : 0xffff, 2);
        }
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
        g_menu.state == MENU_STATE_OPTIONS ? "ESQUERDA/DIREITA: ajustar   ENTER: confirmar   ESC: voltar" :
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
    if (g_menu.state == MENU_STATE_OPTIONS &&
        (keycode == 1073741904 || keycode == 276 || keycode == 'a' || keycode == 'A')) {
        menu_adjust_option(g_menu.selection, -1);
        return;
    }
    if (g_menu.state == MENU_STATE_OPTIONS &&
        (keycode == 1073741903 || keycode == 275 || keycode == 'd' || keycode == 'D')) {
        menu_adjust_option(g_menu.selection, 1);
        return;
    }
    /* Accept SDL2 arrows as well as the old SDL1 key values. */
    if (keycode == 1073741906 || keycode == 273 || keycode == 'w' || keycode == 'W') { /* Up */
        move_selection(-1);
    } else if (keycode == 1073741905 || keycode == 274 || keycode == 's' || keycode == 'S') { /* Down */
        move_selection(1);
    } else if (keycode == 13 || keycode == ' ') { /* Enter/Space */
        if (g_menu.selection < g_menu.item_count) {
            if (g_menu.state == MENU_STATE_OPTIONS &&
                g_menu.items[g_menu.selection].action == MENU_ACTION_NONE) {
                menu_activate_option(g_menu.selection);
            } else {
                execute_item(&g_menu.items[g_menu.selection]);
            }
        }
    } else if (keycode == 27) { /* Escape */
        if (g_menu.state == MENU_STATE_OPTIONS) {
            config_save(menu_config(), "bbb.cfg");
            if (g_menu.prev_state == MENU_STATE_PAUSE)
                menu_set_state(MENU_STATE_PAUSE);
            else
                menu_set_state(MENU_STATE_MAIN);
        } else if (g_menu.state != MENU_STATE_MAIN) {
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
        bool options = g_menu.state == MENU_STATE_OPTIONS;
        int ix = confirm ? 166+i*160 : options ? 210 : 246;
        int iy = main ? item->y-4 : confirm ? 340 : options ? item->y-4 : 223+i*33;
        int width = options ? 250 : 148;
        int height = main || confirm || options ? 37 : 29;
        if (item->enabled && x >= ix && x < ix+width && y >= iy && y < iy+height) {
            g_menu.selection = i;
            if (pressed) {
                if (options) {
                    if (item->action == MENU_ACTION_BACK) execute_item(item);
                    else if (i == 2) menu_activate_option(i);
                    else menu_adjust_option(i, x < ix + width/2 ? -1 : 1);
                } else {
                    execute_item(item);
                }
            }
            break;
        }
    }
}

void menu_handle_click(int x, int y)
{
    menu_handle_mouse(x, y, true);
}
