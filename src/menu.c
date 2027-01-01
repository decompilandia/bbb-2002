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
#include "credits.h"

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

/* Pause menu items (STRINGS 328-332 in original order). */
static MenuItem pause_menu_items[] = {
    {328, MENU_ACTION_MAIN, 320, 160, true},        /* Menu */
    {329, MENU_ACTION_OPTIONS, 320, 197, true},     /* Opções */
    {330, MENU_ACTION_ABANDON, 320, 234, true},     /* Abandonar Jogo */
    {332, MENU_ACTION_CONTINUE, 320, 271, true},    /* Continuar Jogo */
    {331, MENU_ACTION_QUIT, 320, 308, true}         /* Sair do Jogo */
};
#define PAUSE_MENU_COUNT 5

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
    bool confirm_abandon;   /* 333 vs 334 */
    int help_page;          /* 351..354 */
    int credits_page;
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
    credits_load();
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
    g_menu.help_page = 0;
    g_menu.credits_page = 0;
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
        if (g_menu.state == MENU_STATE_CONFIRM_QUIT) {
            if (g_menu.confirm_abandon) g_menu.last_action = MENU_ACTION_ABANDON;
            g_menu.active = false;
        } else {
            g_menu.confirm_abandon = false;
            menu_set_state(MENU_STATE_CONFIRM_QUIT);
            g_menu.last_action = MENU_ACTION_NONE;
        }
        break;
    case MENU_ACTION_ABANDON:
        g_menu.confirm_abandon = true;
        menu_set_state(MENU_STATE_CONFIRM_QUIT);
        g_menu.last_action = MENU_ACTION_NONE;
        break;
    case MENU_ACTION_MAIN:
        menu_set_state(MENU_STATE_MAIN);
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

/* Word-wrap for the original help strings; returns the y after the last line. */
static int wrap_text(const char *text, int x, int y, int line_h,
                     int max_w, uint16_t color) {
    if (!text) return y;
    char line[256];
    size_t len = 0;
    const char *p = text;
    while (*p) {
        const char *word = p;
        while (*p && *p != ' ') p++;
        size_t wlen = (size_t)(p - word);
        size_t need = len + (len ? 1 : 0) + wlen;
        if (need >= sizeof line) need = sizeof line - 1;
        memcpy(line + len, word, wlen > sizeof line - 1 - len ? sizeof line - 1 - len : wlen);
        len += wlen > sizeof line - 1 - len ? sizeof line - 1 - len : wlen;
        line[len] = '\0';
        if (font_measure_text(line) > max_w && len > wlen) {
            line[len - wlen - 1] = '\0';
            font_draw_text(line, x, y, color, 1);
            y += line_h;
            snprintf(line, sizeof line, "%.*s", (int)wlen, word);
            len = wlen;
        }
        while (*p == ' ') p++;
        if (*p) {
            line[len++] = ' ';
            line[len] = '\0';
        }
    }
    if (len) {
        font_draw_text(line, x, y, color, 1);
        y += line_h;
    }
    return y;
}

static void render_help(void) {
    static const int pair_ids[5][2] = {
        {355, 356}, {357, 358}, {359, 360}, {361, 362}, {363, 364}
    };
    int page = g_menu.help_page % 4;
    centered(menu_get_string(349), 58, 0xff6a, 2);
    centered(menu_get_string(351 + page), 92, 0x5e9a, 1);
    int y = 118;
    if (page == 0) {
        for (int i = 0; i < 5; i++) {
            font_draw_text(menu_get_string(pair_ids[i][0]), 32, y, 0xff6a, 1);
            y = wrap_text(menu_get_string(pair_ids[i][1]), 32, y + 14, 15, 576, 0xffff);
            y += 4;
        }
    } else if (page == 1) {
        y = wrap_text(menu_get_string(365), 32, y, 16, 576, 0xffff);
        y = wrap_text(menu_get_string(366), 32, y + 6, 16, 576, 0xffff);
    } else if (page == 2) {
        y = wrap_text(menu_get_string(367), 32, y, 16, 576, 0xffff);
        y = wrap_text(menu_get_string(368), 32, y + 6, 16, 576, 0xffff);
    } else {
        for (int id = 369; id <= 372; id++) {
            font_draw_text(menu_get_string(id), 32, y, 0xffff, 1);
            y += 18;
        }
    }
    button(menu_get_string(374), 246, 423, true, true);
}

static void render_credits(void) {
    centered(menu_get_string(1), 58, 0xff6a, 2);
    if (credits_count() <= 0) {
        centered(credits_copyright(), 200, 0xffff, 1);
    } else {
        int first = g_menu.credits_page;
        for (int i = 0; i < 15 && first + i < credits_count(); i++) {
            int idx = first + i;
            uint16_t color = credits_color(idx) == 7 ? 0xff6a : 0xffff;
            centered(credits_line(idx), 92 + i * 20, color, 1);
        }
    }
    button(menu_get_string(25), 246, 423, true, true);
}

void menu_render(void)
{
    if (!g_menu.initialized || !g_menu.active) return;
    window_clear(0x1088);
    bool main = g_menu.state == MENU_STATE_MAIN;
    bool info = g_menu.state == MENU_STATE_HELP || g_menu.state == MENU_STATE_CREDITS;
    artwork_image(main ? 0 : info ? 3 : 1, 0, 0);
    if (main) {
        centered(menu_get_string(0), 97, 0xffff, 2);
        for (int i = 0; i < g_menu.item_count; i++) {
            MenuItem *item = &g_menu.items[i];
            button(menu_get_string(item->string_id), 246, item->y-4,
                   i == g_menu.selection, item->enabled);
        }
    } else if (g_menu.state == MENU_STATE_HELP) {
        render_help();
    } else if (g_menu.state == MENU_STATE_CREDITS) {
        render_credits();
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
        centered(menu_get_string(g_menu.confirm_abandon ? 333 : 334),
                 210, 0xffff, 1);
        for (int i = 0; i < g_menu.item_count; i++)
            button(menu_get_string(g_menu.items[i].string_id), 166+i*160, 340,
                   i == g_menu.selection, true);
    } else {
        centered(menu_get_string(328), 97, 0xffff, 2);
        for (int i = 0; i < g_menu.item_count; i++) {
            int y = g_menu.items[i].y;
            window_draw_rect(245, y-3, 150, 29,
                             i == g_menu.selection ? 0x4296 : 0x210c);
            centered(menu_get_string(g_menu.items[i].string_id), y,
                     i == g_menu.selection ? 0xff2c : 0xffff, 2);
        }
    }
}

void menu_handle_key(int keycode)
{
    if (!g_menu.initialized) return;
    
    if (g_menu.state == MENU_STATE_HELP) {
        bool left = keycode == 1073741904 || keycode == 276 || keycode == 'a' || keycode == 'A';
        bool right = keycode == 1073741903 || keycode == 275 || keycode == 'd' || keycode == 'D';
        if (left || right) {
            g_menu.help_page = (g_menu.help_page + (right ? 1 : 3)) % 4;
            return;
        }
        if (keycode == 13 || keycode == 27 || keycode == ' ') {
            menu_set_state(MENU_STATE_MAIN); return;
        }
    }
    if (g_menu.state == MENU_STATE_CREDITS) {
        bool left = keycode == 1073741904 || keycode == 276 || keycode == 'a' || keycode == 'A';
        bool right = keycode == 1073741903 || keycode == 275 || keycode == 'd' || keycode == 'D';
        bool up = keycode == 1073741906 || keycode == 273 || keycode == 'w' || keycode == 'W';
        bool down = keycode == 1073741905 || keycode == 274 || keycode == 's' || keycode == 'S';
        if (left || right || up || down) {
            int step = (down || right) ? 15 : -15;
            int page = g_menu.credits_page + step;
            if (page < 0) page = 0;
            if (page > credits_count() - 1) page = credits_count() > 15 ? credits_count() - 15 : 0;
            g_menu.credits_page = credits_count() > 15 ? page : 0;
            return;
        }
        if (keycode == 13 || keycode == 27 || keycode == ' ') {
            menu_set_state(MENU_STATE_MAIN); return;
        }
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
        ((x >= 246 && x < 394 && y >= 423 && y < 460) ||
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
        int iy = main ? item->y-4 : confirm ? 340 : options ? item->y-4 : item->y-3;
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
