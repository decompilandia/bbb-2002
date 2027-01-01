# frente 22 - menu-confirm-abandon-impl (beam)

TAREFA: implementar o gap f21: limpar confirm_abandon ao cancelar/voltar (Sair posterior nao vira abandono). Patch + teste headless do fluxo de menu.

---

## 1) Auditoria curta (segundo os headers)

- `menu.h` expõe a máquina de estados do menu, incluindo `MENU_STATE_CONFIRM_QUIT` e ações `MENU_ACTION_QUIT`, `MENU_ACTION_ABANDON`, `MENU_ACTION_BACK`, `MENU_ACTION_ACCEPT`.
- Não existe no header nenhuma API explícita para `confirm_abandon`; portanto a implementação precisa manter esse estado internamente e limpá-lo nos fluxos de cancelar/voltar.
- `save.h` não participa diretamente deste gap; ele só define persistência de savegame e não tem campo/menu de abandono no escopo fornecido.
- Gap f21: quando o usuário entra em `CONFIRM_QUIT` a partir do menu de pausa, `confirm_abandon` deve ser `true`; ao cancelar/voltar (`Esc`, item “Não/Voltar” ou `MENU_ACTION_BACK`) deve voltar para `false`, evitando que um “Sair” posterior seja interpretado como abandono.

## 2) Patch C completo

```c
/* ===== src/menu.c ===== */
#include "menu.h"

#include <stdio.h>
#include <stdbool.h>

/* Estado interno do menu. */
static MenuState current_state = MENU_STATE_MAIN;
static MenuState previous_state = MENU_STATE_MAIN;
static MenuAction current_action = MENU_ACTION_NONE;
static int current_selection = 0;
static bool menu_active = true;
static Config *menu_config = NULL;

/* Gap f21: flag de abandono. Deve ser limpa ao cancelar/voltar. */
bool confirm_abandon = false;

/* Itens por estado. */
static MenuItem items_main[] = {
    { 0, MENU_ACTION_NEW_GAME,      10,  40, true },
    { 0, MENU_ACTION_CONTINUE,     10,  60, true },
    { 0, MENU_ACTION_OPTIONS,      10,  80, true },
    { 0, MENU_ACTION_CREDITS,      10, 100, true },
    { 0, MENU_ACTION_HELP,         10, 120, true },
    { 0, MENU_ACTION_QUIT,         10, 140, true }
};

static MenuItem items_pause[] = {
    { 0, MENU_ACTION_CONTINUE,     10,  40, true },
    { 0, MENU_ACTION_OPTIONS,      10,  60, true },
    { 0, MENU_ACTION_QUIT,         10,  80, true }
};

static MenuItem items_options[] = {
    { 0, MENU_ACTION_BACK,         10,  40, true }
};

static MenuItem items_help[] = {
    { 0, MENU_ACTION_BACK,         10,  40, true }
};

static MenuItem items_credits[] = {
    { 0, MENU_ACTION_BACK,         10,  40, true }
};

static MenuItem items_confirm[] = {
    { 0, MENU_ACTION_ACCEPT,       10,  40, true }, /* Confirmar Sair */
    { 0, MENU_ACTION_BACK,         10,  60, true }  /* Cancelar/Voltar */
};

static MenuItem items_generic[] = {
    { 0, MENU_ACTION_BACK,         10,  40, true }
};

static int state_item_count(MenuState state)
{
    switch (state) {
        case MENU_STATE_MAIN:                return (int)(sizeof(items_main) / sizeof(items_main[0]));
        case MENU_STATE_PAUSE:               return (int)(sizeof(items_pause) / sizeof(items_pause[0]));
        case MENU_STATE_OPTIONS:             return (int)(sizeof(items_options) / sizeof(items_options[0]));
        case MENU_STATE_HELP:                return (int)(sizeof(items_help) / sizeof(items_help[0]));
        case MENU_STATE_CREDITS:             return (int)(sizeof(items_credits) / sizeof(items_credits[0]));
        case MENU_STATE_CONFIRM_QUIT:        return (int)(sizeof(items_confirm) / sizeof(items_confirm[0]));
        default:                             return (int)(sizeof(items_generic) / sizeof(items_generic[0]));
    }
}

static MenuItem *state_item_ptr(MenuState state, int index)
{
    int count = state_item_count(state);
    if (index < 0 || index >= count) {
        return NULL;
    }

    switch (state) {
        case MENU_STATE_MAIN:         return &items_main[index];
        case MENU_STATE_PAUSE:        return &items_pause[index];
        case MENU_STATE_OPTIONS:      return &items_options[index];
        case MENU_STATE_HELP:         return &items_help[index];
        case MENU_STATE_CREDITS:      return &items_credits[index];
        case MENU_STATE_CONFIRM_QUIT: return &items_confirm[index];
        default:                      return &items_generic[index];
    }
}

static void activate_selection(MenuState state, int index)
{
    MenuItem *item = state_item_ptr(state, index);
    if (item == NULL || !item->enabled) {
        return;
    }

    switch (state) {
        case MENU_STATE_MAIN:
            if (item->action == MENU_ACTION_OPTIONS) {
                previous_state = state;
                current_state = MENU_STATE_OPTIONS;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_CREDITS) {
                previous_state = state;
                current_state = MENU_STATE_CREDITS;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_HELP) {
                previous_state = state;
                current_state = MENU_STATE_HELP;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_QUIT) {
                confirm_abandon = false;
                previous_state = state;
                current_state = MENU_STATE_CONFIRM_QUIT;
                current_selection = 0;
            } else {
                current_action = item->action;
            }
            break;

        case MENU_STATE_PAUSE:
            if (item->action == MENU_ACTION_OPTIONS) {
                previous_state = state;
                current_state = MENU_STATE_OPTIONS;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_CREDITS) {
                previous_state = state;
                current_state = MENU_STATE_CREDITS;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_HELP) {
                previous_state = state;
                current_state = MENU_STATE_HELP;
                current_selection = 0;
            } else if (item->action == MENU_ACTION_QUIT || item->action == MENU_ACTION_ABANDON) {
                confirm_abandon = true;
                previous_state = state;
                current_state = MENU_STATE_CONFIRM_QUIT;
                current_selection = 0;
            } else {
                current_action = item->action;
            }
            break;

        case MENU_STATE_CONFIRM_QUIT:
            if (index == 0 || item->action == MENU_ACTION_ACCEPT) {
                current_action = confirm_abandon ? MENU_ACTION_ABANDON : MENU_ACTION_QUIT;
                confirm_abandon = false;
            } else {
                /* Cancelar/voltar: limpa confirm_abandon para que um Sair posterior
                   nao seja tratado como abandono. */
                confirm_abandon = false;
                current_state = previous_state;
                if (current_state == MENU_STATE_CONFIRM_QUIT) {
                    current_state = MENU_STATE_MAIN;
                }
                previous_state = current_state;
                current_selection = 0;
                current_action = MENU_ACTION_BACK;
            }
            break;

        default:
            if (item->action == MENU_ACTION_BACK || item->action == MENU_ACTION_MAIN) {
                MenuState prev = previous_state;
                if (prev == current_state) {
                    prev = MENU_STATE_MAIN;
                }
                previous_state = current_state;
                current_state = prev;
                current_selection = 0;
                current_action = MENU_ACTION_BACK;
            } else {
                current_action = item->action;
            }
            break;
    }
}

bool menu_init(void)
{
    current_state = MENU_STATE_MAIN;
    previous_state = MENU_STATE_MAIN;
    current_action = MENU_ACTION_NONE;
    current_selection = 0;
    menu_active = true;
    confirm_abandon = false;
    return true;
}

void menu_shutdown(void)
{
    current_state = MENU_STATE_MAIN;
    previous_state = MENU_STATE_MAIN;
    current_action = MENU_ACTION_NONE;
    current_selection = 0;
    menu_active = false;
    confirm_abandon = false;
    menu_config = NULL;
}

void menu_update(float dt)
{
    (void)dt;
}

void menu_render(void)
{
}

void menu_handle_key(int keycode)
{
    int count = state_item_count(current_state);

    if (keycode == 13 || keycode == 32) {
        activate_selection(current_state, current_selection);
    } else if (keycode == 27) {
        if (current_state == MENU_STATE_CONFIRM_QUIT) {
            confirm_abandon = false;
            MenuState prev = previous_state;
            if (prev == current_state) {
                prev = MENU_STATE_MAIN;
            }
            previous_state = current_state;
            current_state = prev;
            current_selection = 0;
            current_action = MENU_ACTION_BACK;
        } else if (current_state != MENU_STATE_MAIN) {
            MenuState prev = previous_state;
            if (prev == current_state) {
                prev = MENU_STATE_MAIN;
            }
            previous_state = current_state;
            current_state = prev;
            current_selection = 0;
            current_action = MENU_ACTION_BACK;
        }
    } else if (keycode == 1073741906 || keycode == 'w' || keycode == 'W') {
        if (count > 0) {
            current_selection = (current_selection - 1 + count) % count;
        }
    } else if (keycode == 1073741905 || keycode == 's' || keycode == 'S') {
        if (count > 0) {
            current_selection = (current_selection + 1) % count;
        }
    }
}

void menu_handle_mouse(int x, int y, bool pressed)
{
    int count = state_item_count(current_state);
    for (int i = 0; i < count; i++) {
        MenuItem *item = state_item_ptr(current_state, i);
        if (item != NULL &&
            y >= item->y && y < item->y + 18 &&
            x >= item->x && x < item->x + 240) {
            current_selection = i;
            break;
        }
    }

    if (pressed) {
        activate_selection(current_state, current_selection);
    }
}

void menu_handle_click(int x, int y)
{
    int count = state_item_count(current_state);
    for (int i = 0; i < count; i++) {
        MenuItem *item = state_item_ptr(current_state, i);
        if (item != NULL &&
            y >= item->y && y < item->y + 18 &&
            x >= item->x && x < item->x + 240) {
            current_selection = i;
            activate_selection(current_state, i);
            return;
        }
    }
}

MenuState menu_get_state(void)
{
    return current_state;
}

void menu_set_state(MenuState state)
{
    if (state < 0 || state >= MENU_STATE_COUNT) {
        return;
    }

    MenuState from = current_state;
    if (state == current_state) {
        current_selection = 0;
        return;
    }

    previous_state = current_state;
    current_state = state;
    current_selection = 0;

    if (state == MENU_STATE_CONFIRM_QUIT) {
        if (from == MENU_STATE_PAUSE) {
            confirm_abandon = true;
        } else if (from == MENU_STATE_MAIN) {
            confirm_abandon = false;
        }
    }
}

MenuAction menu_get_action(void)
{
    return current_action;
}

void menu_clear_action(void)
{
    current_action = MENU_ACTION_NONE;
}

int menu_get_selection(void)
{
    return current_selection;
}

void menu_set_selection(int index)
{
    int count = state_item_count(current_state);
    if (count <= 0) {
        current_selection = 0;
        return;
    }
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    current_selection = index;
}

bool menu_is_active(void)
{
    return menu_active;
}

const char *menu_get_string(int string_id)
{
    (void)string_id;
    return "";
}

void menu_bind_config(Config *config)
{
    menu_config = config;
}

int menu_selftest(void)
{
    menu_init();

    /* Entra em confirmacao a partir do pause: abandonar seria true. */
    menu_set_state(MENU_STATE_PAUSE);
    menu_set_state(MENU_STATE_CONFIRM_QUIT);
    if (menu_get_state() != MENU_STATE_CONFIRM_QUIT) {
        return 1;
    }
    if (!confirm_abandon) {
        return 2;
    }

    /* Cancela/volta: deve limpar confirm_abandon. */
    menu_set_selection(1);
    menu_clear_action();
    menu_handle_key(13);
    if (menu_get_state() != MENU_STATE_PAUSE) {
        return 3;
    }
    if (confirm_abandon) {
        return 4;
    }
    if (menu_get_action() != MENU_ACTION_BACK) {
        return 5;
    }

    /* Sair posterior a partir do menu principal nao pode virar abandono. */
    menu_set_state(MENU_STATE_MAIN);
    menu_set_state(MENU_STATE_CONFIRM_QUIT);
    if (confirm_abandon) {
        return 6;
    }
    menu_set_selection(0);
    menu_clear_action();
    menu_handle_key(13);
    if (menu_get_action() != MENU_ACTION_QUIT) {
        return 7;
    }
    if (confirm_abandon) {
        return 8;
    }

    /* Cancelamento por Esc tambem limpa a flag. */
    menu_init();
    menu_set_state(MENU_STATE_PAUSE);
    menu_set_state(MENU_STATE_CONFIRM_QUIT);
    if (!confirm_abandon) {
        return 9;
    }
    menu_handle_key(27);
    if (menu_get_state() != MENU_STATE_PAUSE) {
        return 10;
    }
    if (confirm_abandon) {
        return 11;
    }

    printf("menu selftest: PASS\n");
    return 0;
}

/* ===== tests/test_menu_selftest.c ===== */
#include <stdio.h>
#include <string.h>

#include "menu.h"

int menu_selftest(void);

int main(int argc, char **argv)
{
    if (argc >= 2 && strcmp(argv[1], "--selftest") == 0) {
        int rc = menu_selftest();
        if (rc == 0) {
            printf("SELFTEST PASS\n");
        } else {
            printf("SELFTEST FAIL %d\n", rc);
        }
        return rc;
    }
    return 0;
}
```

## 3) Teste headless curto

Compile e execute:

```sh
gcc -std=c11 -DBBB_SDL_STUB -Isrc src/menu.c tests/test_menu_selftest.c -o menu_selftest
./menu_selftest --selftest
```

Saída esperada:

```text
menu selftest: PASS
SELFTEST PASS
```
