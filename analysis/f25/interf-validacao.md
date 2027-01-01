# frente 25 - interf-validacao (beam)

TAREFA: auditar interf: hotspot invalido, clique fora, NULL.

---

| Bug concreto | Cenário | Correção mínima em C |
|---|---|---|
| `interf_set_screen` indexa `screens[current_screen]` sem validar `current_screen` | Estado corrompido (`current_screen = -1` ou `SCREEN_COUNT`) + chamada `interf_set_screen(SCREEN_TITLE)` causa acesso fora do buffer | Validar `current_screen` antes de desativar a tela anterior |
| `interf_hide_menu` indexa `menus[active_menu]` sem validar `active_menu` | Estado corrompido (`active_menu = MENU_COUNT` ou valor inválido) + chamada `interf_hide_menu()` causa acesso fora do buffer | Validar `active_menu` antes de limpar `visible` |

Observação: no código atual, `interf_handle_click` é placeholder e não acessa hotspot/buffer/ponteiro; não há bug concreto demonstrável para “clique fora” ou NULL além dos índices acima.

Correções para colar em `src/interf.c`:

```c
void interf_set_screen(ScreenID screen_id)
{
    if (screen_id <= SCREEN_NONE || screen_id >= SCREEN_COUNT) {
        fprintf(stderr, "interf_set_screen: invalid screen %d\n", screen_id);
        return;
    }

    if (g_interface.current_screen >= 0 &&
        g_interface.current_screen < SCREEN_COUNT) {
        g_interface.screens[g_interface.current_screen].active = false;
        g_interface.previous_screen = g_interface.current_screen;
    } else {
        g_interface.previous_screen = SCREEN_NONE;
    }

    g_interface.current_screen = screen_id;
    g_interface.screens[screen_id].active = true;
}

void interf_hide_menu(void)
{
    if (g_interface.active_menu >= 0 &&
        g_interface.active_menu < MENU_COUNT) {
        g_interface.menus[g_interface.active_menu].visible = false;
    }
    g_interface.active_menu = MENU_NONE;
}
```

Adicionar em `src/interf.h`:

```c
int interf_selftest(void);
```

Implementação headless em `src/interf.c`:

```c
int interf_selftest(void)
{
    if (strcmp(interf_get_screen_name((ScreenID)-1), "UNKNOWN") != 0)
        return 1;
    if (strcmp(interf_get_screen_name((ScreenID)SCREEN_COUNT), "UNKNOWN") != 0)
        return 2;

    if (!interf_init())
        return 3;

    /* current_screen corrompido: nao deve acessar fora do buffer */
    g_interface.current_screen = (ScreenID)-1;
    interf_set_screen(SCREEN_TITLE);
    if (g_interface.current_screen != SCREEN_TITLE)
        return 4;

    /* active_menu corrompido: nao deve acessar fora do buffer */
    g_interface.active_menu = (MenuID)MENU_COUNT;
    interf_hide_menu();
    if (g_interface.active_menu != MENU_NONE)
        return 5;

    interf_shutdown();
    return 0;
}
```
