# rodada 31 - menu-jogar-ligar (nemotron)

TAREFA: ligue o menu principal ao jogo: opcoes Jogar/Continuar/Ajuda/Creditos/Sair chamando game_start_new, load de save, telas de ajuda/creditos e saida. Entregue o trecho de integracao (funcoes novas + onde chamar em main/menu) sem reescrever menu.c inteiro.

---

### Integração Menu ↔ Jogo

**Arquivo novo:** `src/menu_integration.c` — conecta ações do menu ao jogo/save/interface.

```c
/* ===== src/menu_integration.c ===== */
#include "menu.h"
#include "game.h"
#include "save.h"
#include "interf.h"
#include <stdlib.h>

/* Processa a ação disparada pelo menu principal */
void menu_integration_process_action(void)
{
    MenuAction action = menu_get_action();
    if (action == MENU_ACTION_NONE) return;

    switch (action) {
    case MENU_ACTION_NEW_GAME:
        game_start_new();
        interf_set_screen(SCREEN_GAMEPLAY);
        menu_set_state(MENU_STATE_CHOICE); /* ou SELECT_PARTICIPANT se houver seleção */
        break;

    case MENU_ACTION_CONTINUE: {
        char fname[256];
        Save_MakeFilename(fname, sizeof(fname), "saves");
        if (Save_Validate(fname) == 0 && Save_Load(fname) == 0) {
            interf_set_screen(SCREEN_GAMEPLAY);
        } else {
            /* fallback: novo jogo se save inválido */
            game_start_new();
            interf_set_screen(SCREEN_GAMEPLAY);
        }
        menu_set_state(MENU_STATE_CHOICE);
        break;
    }

    case MENU_ACTION_HELP:
        interf_set_screen(SCREEN_OPTIONS);  /* ou tela dedicada de ajuda se existir */
        menu_set_state(MENU_STATE_HELP);
        break;

    case MENU_ACTION_CREDITS:
        interf_set_screen(SCREEN_OPTIONS);  /* idem créditos */
        menu_set_state(MENU_STATE_CREDITS);
        break;

    case MENU_ACTION_QUIT:
        exit(0);
        break;

    default:
        break;
    }

    menu_clear_action();
}

/* Chamar uma vez por frame no loop principal (após menu_update) */
void menu_integration_update(float dt)
{
    (void)dt;
    if (menu_is_active() && menu_get_action() != MENU_ACTION_NONE) {
        menu_integration_process_action();
    }
}
```

**Onde chamar no `main.c` (loop principal):**

```c
/* Dentro do loop principal, após menu_update(dt) e antes de interf_render() */
menu_integration_update(dt);
```

**Integração resumida (≤10 linhas):**
1. Inclua `menu_integration.c` no build (CMake/Makefile).  
2. No `main.c`, após `menu_update(dt)` chame `menu_integration_update(dt)`.  
3. Certifique-se de que `menu.c` define `MENU_ACTION_NEW_GAME` etc. nos itens do menu principal (Jogar/Continuar/Ajuda/Créditos/Sair).  
4. `game_start_new()` já inicializa `GameState`; `Save_Load()` restaura `global_state` + blocos dinâmicos.  
5. `interf_set_screen(SCREEN_GAMEPLAY)` troca para a tela de jogo; `menu_set_state` ajusta o submenu ativo.  
6. `exit(0)` encerra limpo (SDL stub/headless trata `atexit`).  
7. Não são necessárias novas APIs — só as já expostas em `menu.h`, `game.h`, `save.h`, `interf.h`.
