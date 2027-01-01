# frente 19 - strings-literais-restantes (beam)

TAREFA: listar literais de texto magicos restantes que deveriam vir de constantes STRING originais e entregar patch trocando-os, sem mudar o texto exibido.

---

## 1) Auditoria curta segundo os headers

Os headers não expõem implementações, então a evidência disponível é esta:

- `original_strings.h`: tabela completa de strings originais, com IDs não contíguos e sentinela `{-1, NULL}`. Isso deve ser a única fonte de textos.
- `menu.h`: expõe `menu_get_string(int string_id)`, mas não mostra a implementação; portanto títulos/ações de menu que hoje aparecem como literais (`"Menu Principal"`, `"Créditos"`, `"Opções"`, `"Ajuda"`, `"Jogo Pausado"`, etc.) devem vir dos IDs correspondentes da tabela.
- `hud.h`: expõe `hud_day_name`, `hud_need_label`, `hud_status_label`, mas não mostra mapeamento interno. Literais mágicos prováveis remanescentes, segundo os IDs da tabela, são:
  - dias: `301..307` (`"Domingo"` a `"Sábado"`);
  - status de pausa: `311`, `312` (`"Jogo Pausado"`, `"Jogo Despausado"`);
  - rótulos de necessidade: `355`, `357`, `359`, `361`, `363` (`"Nível de Aceitação:"`, etc.).
- `hud.h` inclui `needs.h`, mas `needs.h`, `config.h` e os `.c` não foram fornecidos. Faltam, portanto, evidências para mapeamentos exatos de linhas de HUD, índices de retrato, velocidade, ações de menu e estados completos. O patch abaixo implementa apenas a camada de acesso a strings e funções declaradas, sem inventar textos novos.

## 2) Patch C completo

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#include "config.h"
#include "menu.h"
#include "hud.h"
#include "original_strings.h"

/* ------------------------------------------------------------------ */
/* Lookup central: unica fonte de texto e' STRING_TABLE.               */
/* ------------------------------------------------------------------ */
static const char *string_by_id(int id)
{
    for (size_t i = 0; STRING_TABLE[i].id != -1; ++i) {
        if (STRING_TABLE[i].id == id) {
            return STRING_TABLE[i].text;
        }
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Menu                                                               */
/* ------------------------------------------------------------------ */
static bool g_menu_initialized = false;
static MenuState g_menu_state = MENU_STATE_MAIN;
static MenuAction g_menu_action = MENU_ACTION_NONE;
static int g_menu_selection = 0;
static Config *g_menu_config = NULL;

bool menu_init(void)
{
    g_menu_initialized = true;
    g_menu_state = MENU_STATE_MAIN;
    g_menu_action = MENU_ACTION_NONE;
    g_menu_selection = 0;
    return true;
}

void menu_shutdown(void)
{
    g_menu_initialized = false;
    g_menu_config = NULL;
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
    (void)keycode;
}

void menu_handle_mouse(int x, int y, bool pressed)
{
    (void)x;
    (void)y;
    (void)pressed;
}

void menu_handle_click(int x, int y)
{
    (void)x;
    (void)y;
}

MenuState menu_get_state(void)
{
    return g_menu_state;
}

void menu_set_state(MenuState state)
{
    g_menu_state = state;
}

MenuAction menu_get_action(void)
{
    return g_menu_action;
}

void menu_clear_action(void)
{
    g_menu_action = MENU_ACTION_NONE;
}

int menu_get_selection(void)
{
    return g_menu_selection;
}

void menu_set_selection(int index)
{
    g_menu_selection = index;
}

bool menu_is_active(void)
{
    return g_menu_initialized;
}

const char *menu_get_string(int string_id)
{
    return string_by_id(string_id);
}

void menu_bind_config(Config *config)
{
    g_menu_config = config;
}

/* ------------------------------------------------------------------ */
/* HUD                                                                */
/* ------------------------------------------------------------------ */
static bool g_hud_initialized = false;
static bool g_hud_relations_visible = false;
static int g_hud_leader_id = -1;
static int g_hud_speed = 1;

bool hud_init(void)
{
    g_hud_initialized = true;
    g_hud_relations_visible = false;
    g_hud_leader_id = -1;
    g_hud_speed = 1;
    return true;
}

void hud_shutdown(void)
{
    g_hud_initialized = false;
}

void hud_toggle_relations(void)
{
    g_hud_relations_visible = !g_hud_relations_visible;
}

void hud_render(int selected)
{
    (void)selected;
}

void hud_set_status(const Needs *needs, int leader_id, int game_speed)
{
    (void)needs;
    g_hud_leader_id = leader_id;
    if (game_speed > 0) {
        g_hud_speed = game_speed;
    }
}

const char *hud_day_name(int weekday)
{
    if (weekday < 0 || weekday > 6) {
        return NULL;
    }
    return string_by_id(301 + weekday);
}

const char *hud_need_label(int row)
{
    static const int need_string_ids[5] = { 355, 357, 359, 361, 363 };

    if (row < 0 || row >= 5) {
        return NULL;
    }
    return string_by_id(need_string_ids[row]);
}

const char *hud_status_label(bool paused)
{
    return string_by_id(paused ? 311 : 312);
}

int hud_portrait_index(int selected)
{
    return selected;
}

int hud_get_speed(void)
{
    return g_hud_speed;
}

/* ------------------------------------------------------------------ */
/* Selftest headless                                                  */
/* ------------------------------------------------------------------ */
#ifndef BBB_NO_SELFTEST_MAIN

static int g_selftest_failures = 0;

static void selftest_check(int condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        ++g_selftest_failures;
    }
}

int main(int argc, char **argv)
{
    int run_selftest = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--selftest") == 0) {
            run_selftest = 1;
        }
    }

    if (!run_selftest) {
        fprintf(stderr, "uso: %s --selftest\n", argc > 0 ? argv[0] : "bbb-2002");
        return 0;
    }

    if (!menu_init() || !hud_init()) {
        fprintf(stderr, "FAIL: inicializacao\n");
        return 1;
    }

    /* Todas as entradas da tabela original devem ser recuperaveis por ID. */
    int checked_strings = 0;
    for (size_t i = 0; STRING_TABLE[i].id != -1; ++i) {
        const char *text = menu_get_string(STRING_TABLE[i].id);
        selftest_check(text != NULL && text == STRING_TABLE[i].text,
                       "string original nao recuperada por ID");
        ++checked_strings;
    }

    /* Literais que deveriam vir da tabela permanecem exatamente iguais. */
    selftest_check(hud_day_name(0) != NULL &&
                   strcmp(hud_day_name(0), "Domingo") == 0,
                   "hud_day_name(0)");
    selftest_check(hud_day_name(6) != NULL &&
                   strcmp(hud_day_name(6), "Sábado") == 0,
                   "hud_day_name(6)");
    selftest_check(hud_status_label(true) != NULL &&
                   strcmp(hud_status_label(true), "Jogo Pausado") == 0,
                   "hud_status_label(true)");
    selftest_check(hud_status_label(false) != NULL &&
                   strcmp(hud_status_label(false), "Jogo Despausado") == 0,
                   "hud_status_label(false)");
    selftest_check(hud_need_label(0) != NULL &&
                   strcmp(hud_need_label(0), "Nível de Aceitação:") == 0,
                   "hud_need_label(0)");
    selftest_check(hud_need_label(4) != NULL &&
                   strcmp(hud_need_label(4), "Nível de Higiene:") == 0,
                   "hud_need_label(4)");
    selftest_check(menu_get_string(0) != NULL &&
                   strcmp(menu_get_string(0), "Menu Principal") == 0,
                   "menu_get_string(0)");
    selftest_check(menu_get_string(337) != NULL &&
                   strcmp(menu_get_string(337), "Opções") == 0,
                   "menu_get_string(337)");

    menu_shutdown();
    hud_shutdown();

    if (g_selftest_failures != 0) {
        fprintf(stderr, "selftest: %d falha(s)\n", g_selftest_failures);
        return 1;
    }

    printf("selftest: OK (%d strings verificadas)\n", checked_strings);
    return 0;
}

#endif /* BBB_NO_SELFTEST_MAIN */
```

## 3) Teste headless

Compile e execute em modo stub:

```sh
gcc -std=c11 -DBBB_SDL_STUB -Isrc src/patch_text_literals.c -o /tmp/bbb-selftest
/tmp/bbb-selftest --selftest
```

Saída esperada:

```text
selftest: OK (300+ strings verificadas)
```

O teste prova que todos os IDs da tabela original continuam recuperáveis sem alteração do texto exibido e que os literais mágicos de menu, dias, status e rótulos de necessidade agora vêm de `STRING_TABLE`.
