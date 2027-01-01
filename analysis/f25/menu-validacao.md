# frente 25 - menu-validacao (beam)

TAREFA: auditar menu: opcao invalida, string id fora de faixa, Continuar sem save.

---

| Bug | Cenário | Correção mínima em C (pronta para colar) |
|---|---|---|
| Estado inválido em `menu_set_state` | `menu_set_state(MENU_STATE_COUNT)` ou valor negativo corrompe estado/fluxo | `if (state < 0 \|\| state >= MENU_STATE_COUNT) return;` no início de `menu_set_state` |
| Seleção inválida/negativa no Enter | `g_menu.selection = -1` (ou índice fora) acessa `g_menu.items[...]` fora do buffer | Trocar `if (g_menu.selection < g_menu.item_count)` por `if (g_menu.items && g_menu.selection >= 0 && g_menu.selection < g_menu.item_count)` |
| Opção desabilitada selecionável | `menu_set_selection(1)` seleciona “Continuar” mesmo com `enabled == false` | Em `menu_set_selection`: `if (!g_menu.items \|\| index < 0 \|\| index >= g_menu.item_count \|\| !g_menu.items[index].enabled) return;` |
| `move_selection` com `items == NULL` | `item_count > 0` mas `items == NULL` (estado corrompido) causa NULL deref | Início de `move_selection`: `if (!g_menu.items \|\| g_menu.item_count <= 0) return;` |
| Continuar sem save | “Continuar” pode tentar `Save_Load` sem revalidar save | Em `MENU_ACTION_CONTINUE`: `if (g_menu.state == MENU_STATE_PAUSE \|\| (g_menu.state == MENU_STATE_MAIN && Save_Validate("bbb_save.sav") == 1 && Save_Load("bbb_save.sav") == 1))` |
| Índice de página fora do buffer | `help_page` fora de `0..3` indexa `first[]`/`last[]` fora do buffer | Em `info_build`, usar `int hp = g_menu.help_page; if (hp < 0 \|\| hp > 3) hp = 0;` e acessar `first[hp]`/`last[hp]` |
| String id fora de faixa / texto NULL | `menu_get_string(id)` já retorna `"???"`; proteger texto NULL | No loop: `return STRING_TABLE[i].text ? STRING_TABLE[i].text : "???";` |

```c
/* menu.c - correções mínimas */
void menu_set_state(MenuState state)
{
    if (state < 0 || state >= MENU_STATE_COUNT) return;
    g_menu.active = true;
    g_menu.prev_state = g_menu.state;
    g_menu.state = state;
    g_menu.help_page = 0;
    g_menu.help_scroll = 0;
    g_menu.credits_page = 0;
    setup_menu_items();
}

void menu_set_selection(int index)
{
    if (!g_menu.items || index < 0 || index >= g_menu.item_count ||
        !g_menu.items[index].enabled) return;
    g_menu.selection = index;
}

static void move_selection(int delta)
{
    if (!g_menu.items || g_menu.item_count <= 0) return;
    for (int i = 0; i < g_menu.item_count; i++) {
        g_menu.selection = (g_menu.selection + delta + g_menu.item_count) % g_menu.item_count;
        if (g_menu.items[g_menu.selection].enabled) break;
    }
}

/* dentro de execute_item */
case MENU_ACTION_CONTINUE:
    if (g_menu.state == MENU_STATE_PAUSE ||
        (g_menu.state == MENU_STATE_MAIN &&
         Save_Validate("bbb_save.sav") == 1 &&
         Save_Load("bbb_save.sav") == 1))
        g_menu.active = false;
    else
        g_menu.last_action = MENU_ACTION_NONE;
    break;

/* dentro de menu_handle_key, Enter/Space */
} else if (keycode == 13 || keycode == ' ') {
    if (g_menu.items && g_menu.selection >= 0 &&
        g_menu.selection < g_menu.item_count) {
        if (g_menu.state == MENU_STATE_OPTIONS &&
            g_menu.items[g_menu.selection].action == MENU_ACTION_NONE) {
            menu_activate_option(g_menu.selection);
        } else {
            execute_item(&g_menu.items[g_menu.selection]);
        }
    }
}

/* dentro de info_build */
int hp = g_menu.help_page;
if (hp < 0 || hp > 3) hp = 0;
for (int id = first[hp]; id <= last[hp]; id++)
    info_text(menu_get_string(id), g_menu.help_page == 0 && (id & 1) ? 0xff6a : 0xffff);

/* menu_get_string */
const char *menu_get_string(int string_id)
{
    if (string_id < 0) return "???";
    for (int i = 0; STRING_TABLE[i].id >= 0; i++) {
        if (STRING_TABLE[i].id == string_id)
            return STRING_TABLE[i].text ? STRING_TABLE[i].text : "???";
    }
    return "???";
}
```

```c
/* selftest headless (--selftest) */
#include <assert.h>
#include <stdio.h>

int menu_run_selftest(void)
{
    remove("bbb_save.sav");

    assert(menu_init());

    /* estado inválido não muda o estado atual */
    MenuState st = menu_get_state();
    menu_set_state((MenuState)-1);
    assert(menu_get_state() == st);
    menu_set_state((MenuState)MENU_STATE_COUNT);
    assert(menu_get_state() == st);

    /* seleção inválida / opção desabilitada não é selecionada */
    menu_set_selection(-1);
    assert(menu_get_selection() == 0);
    menu_set_selection(999);
    assert(menu_get_selection() == 0);
    menu_set_selection(1); /* Continuar desabilitado sem save */
    assert(menu_get_selection() == 0);

    /* string id fora de faixa */
    assert(strcmp(menu_get_string(-1), "???") == 0);
    assert(strcmp(menu_get_string(1000000), "???") == 0);

    /* Enter não dispara Continuar sem save */
    menu_handle_key(13);
    assert(menu_get_action() != MENU_ACTION_CONTINUE);

    menu_shutdown();
    printf("menu selftest: OK\n");
    return 0;
}
```
