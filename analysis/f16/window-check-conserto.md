```markdown
# Conserto de `tools/window_check.c`

## Trecho genérico corrigido

```c
#include <assert.h>
#include <stdio.h>

#include "../src/menu.h"

#define BBB_STR_PAUSE_CONTINUE 332 /* "Continuar Jogo" */

/* Busca generica por ID da string original. Nao assume ordem do menu. */
int bbb_find_menu_item_by_string_id(const MenuItem *items, int count, int string_id)
{
    if (items == NULL || count <= 0) {
        return -1;
    }

    for (int i = 0; i < count; ++i) {
        if (items[i].string_id == string_id) {
            return i;
        }
    }

    return -1;
}

/* Indice de "Continuar" no menu de pausa, localizado pela string 332. */
int bbb_pause_continue_index(const MenuItem *items, int count)
{
    return bbb_find_menu_item_by_string_id(items, count, BBB_STR_PAUSE_CONTINUE);
}

/* Ordem real do menu de pausa; a busca acima nao depende dela. */
static const MenuItem bbb_pause_menu_items[] = {
    {328, MENU_ACTION_MAIN,     10,  10, true},
    {329, MENU_ACTION_OPTIONS,  10,  40, true},
    {330, MENU_ACTION_ABANDON,  10,  70, true},
    {332, MENU_ACTION_CONTINUE, 10, 100, true},
    {331, MENU_ACTION_QUIT,     10, 130, true}
};

static const int bbb_pause_menu_item_count =
    (int)(sizeof(bbb_pause_menu_items) / sizeof(bbb_pause_menu_items[0]));

static int bbb_check_int(const char *name, int got, int expected)
{
    if (got == expected) {
        printf("PASS: %s\n", name);
        return 0;
    }

    fprintf(stderr, "FAIL: %s (got=%d expected=%d)\n", name, got, expected);
    return 1;
}

int window_check_selftest(void)
{
    int failures = 0;

    MenuItem pause_items[] = {
        {328, MENU_ACTION_MAIN,     10,  10, true},
        {329, MENU_ACTION_OPTIONS,  10,  40, true},
        {330, MENU_ACTION_ABANDON,  10,  70, true},
        {332, MENU_ACTION_CONTINUE, 10, 100, true},
        {331, MENU_ACTION_QUIT,     10, 130, true}
    };

    failures += bbb_check_int("continue index original order",
        bbb_find_menu_item_by_string_id(pause_items, 5, BBB_STR_PAUSE_CONTINUE), 3);
    failures += bbb_check_int("pause continue index",
        bbb_pause_continue_index(pause_items, 5), 3);
    failures += bbb_check_int("old fixed index is abandon",
        pause_items[2].string_id, 330);

    MenuItem reordered[] = {
        {332, MENU_ACTION_CONTINUE, 10,  10, true},
        {328, MENU_ACTION_MAIN,     10,  40, true},
        {331, MENU_ACTION_QUIT,     10,  70, true}
    };
    failures += bbb_check_int("continue index reordered",
        bbb_find_menu_item_by_string_id(reordered, 3, BBB_STR_PAUSE_CONTINUE), 0);

    MenuItem without_continue[] = {
        {328, MENU_ACTION_MAIN,    10, 10, true},
        {329, MENU_ACTION_OPTIONS, 10, 40, true}
    };
    failures += bbb_check_int("missing continue returns -1",
        bbb_find_menu_item_by_string_id(without_continue, 2, BBB_STR_PAUSE_CONTINUE), -1);
    failures += bbb_check_int("null items returns -1",
        bbb_find_menu_item_by_string_id(NULL, 5, BBB_STR_PAUSE_CONTINUE), -1);
    failures += bbb_check_int("non-positive count returns -1",
        bbb_find_menu_item_by_string_id(pause_items, 0, BBB_STR_PAUSE_CONTINUE), -1);

    if (failures == 0) {
        printf("PASS: window_check_selftest\n");
    } else {
        fprintf(stderr, "FAIL: window_check_selftest (%d failures)\n", failures);
    }

    return failures;
}

int bbb_pause_continue_selftest(void)
{
    return window_check_selftest();
}
```

## Aplicação em `tools/window_check.c`

Substituir:

```c
menu_set_selection(2);key(13);assert(!menu_is_active() && simulation_screen()==SIM_WINNER);
```

por:

```c
int continue_index = bbb_pause_continue_index(bbb_pause_menu_items, bbb_pause_menu_item_count);
assert(continue_index >= 0);
menu_set_selection(continue_index);
key(13);
assert(!menu_is_active() && simulation_screen()==SIM_WINNER);
```

## Onde colar

1. Em `tools/window_check.c`, após `#undef main` e os includes existentes, antes de `static int (*push_event)`.
2. Incluir `#include "../src/menu.h"` no bloco colado.
3. Substituir a linha `menu_set_selection(2);...` pelo trecho de aplicação acima.
4. Opcional: chamar `assert(window_check_selftest() == 0);` em `main`, após validar `dat/mkdtemp/chdir`.
5. Manter os demais includes e o fluxo SDL inalterados.
6. Não alterar strings, IDs ou ações do menu.
7. Compilar normalmente com o comando do repositório.
8. A busca usa `string_id == 332`, não posição fixa.
9. Inferência: as coordenadas dos `MenuItem` no array espelham a ordem do menu de pausa; apenas o índice é usado pelo harness.
10. Inferência: `menu_set_selection` usa índice baseado em zero, conforme o código original.
```