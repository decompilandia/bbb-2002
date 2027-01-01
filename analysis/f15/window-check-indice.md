# frente 15 - window-check-indice (beam)

TAREFA: tools/window_check.c (harness SDL) escolhe indice 2 do menu de pausa como Continuar, mas desde a frente 14 pausa = 328 Menu, 329 Opcoes, 330 Abandonar, 332 Continuar, 331 Sair (Continuar = indice 3). Explique o conserto minimo e entregue o trecho corrigido generico (buscar pelo ID da string, nao indice fixo).

---

O conserto mínimo é parar de assumir que “Continuar” está no índice fixo `2`. A ordem mudou e o índice `2` agora corresponde a `330 Abandonar Jogo`; “Continuar Jogo” é a string `332` e está no índice `3`. O harness deve localizar o item pelo `string_id == 332`, não por posição. Isso mantém paridade com a tabela original e continua funcionando se a ordem mudar novamente.

Integração em até 10 linhas:

```c
/* antes: int continue_index = 2; */
int continue_index = bbb_pause_continue_index(pause_items, pause_item_count);
assert(continue_index >= 0);
```

Código corrigido e genérico:

```c
#include <assert.h>
#include <stdio.h>

#include "menu.h"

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

static void selftest_pause_continue_index(void)
{
    MenuItem pause_items[] = {
        {328, MENU_ACTION_MAIN,     10,  10, true},
        {329, MENU_ACTION_OPTIONS,  10,  40, true},
        {330, MENU_ACTION_ABANDON,  10,  70, true},
        {332, MENU_ACTION_CONTINUE, 10, 100, true},
        {331, MENU_ACTION_QUIT,     10, 130, true}
    };

    /* Continuar agora esta no indice 3, nao no indice 2. */
    assert(bbb_find_menu_item_by_string_id(pause_items, 5, BBB_STR_PAUSE_CONTINUE) == 3);
    assert(bbb_pause_continue_index(pause_items, 5) == 3);

    /* O indice fixo antigo agora aponta para "Abandonar Jogo". */
    assert(pause_items[2].string_id == 330);

    /* A busca continua correta mesmo com ordem diferente. */
    MenuItem reordered[] = {
        {332, MENU_ACTION_CONTINUE, 10, 10, true},
        {328, MENU_ACTION_MAIN,     10, 40, true},
        {331, MENU_ACTION_QUIT,     10, 70, true}
    };
    assert(bbb_find_menu_item_by_string_id(reordered, 3, BBB_STR_PAUSE_CONTINUE) == 0);

    /* Ausencia da string retorna -1, em vez de clicar no item errado. */
    MenuItem without_continue[] = {
        {328, MENU_ACTION_MAIN, 10, 10, true},
        {329, MENU_ACTION_OPTIONS, 10, 40, true}
    };
    assert(bbb_find_menu_item_by_string_id(without_continue, 2, BBB_STR_PAUSE_CONTINUE) == -1);
}

int main(void)
{
    selftest_pause_continue_index();
    printf("selftest: window_check pause continue index OK\n");
    return 0;
}
```
