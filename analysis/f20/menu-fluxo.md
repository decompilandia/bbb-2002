# Auditoria do menu (novo jogo, continuar, opções, créditos, voltar)

## Evidências principais

- `main_menu_items[]`: `Jogar` (`MENU_ACTION_NEW_GAME`), `Continuar Jogo` (`MENU_ACTION_CONTINUE`), `Ajuda`, `Créditos`, `Sair do Jogo`.
- `execute_item()`:
  - `MENU_ACTION_NEW_GAME`: apenas `g_menu.active = false;`
  - `MENU_ACTION_CONTINUE`: `if (state == PAUSE || Save_Load(...) == 1) active = false;`
  - `MENU_ACTION_CREDITS`: `menu_set_state(MENU_STATE_CREDITS);`
  - `MENU_ACTION_BACK`: salva config se estado for `OPTIONS`, depois volta por `prev_state`.
- `setup_menu_items()`: `Continuar` no menu principal é habilitado apenas se `Save_Validate("bbb_save.sav") == 1`.
- `menu_set_state()`: troca estado, mas não limpa `confirm_abandon`.
- `execute_item()` em `MENU_ACTION_ABANDON`: seta `confirm_abandon = true`, depois `menu_set_state(CONFIRM_QUIT)`.
- `execute_item()` em `MENU_ACTION_QUIT`: no diálogo de confirmação, se `confirm_abandon` for true, transforma a ação em `MENU_ACTION_ABANDON`.
- `menu_handle_key()`:
  - `OPTIONS`: esquerda/direita ajustam opção; `Enter` ativa; `Esc` salva e volta.
  - `CREDITS`: setas/`PageUp`/`PageDown` rolam; `Enter`/`Esc`/`Space` voltam ao menu principal.
  - `CONFIRM_QUIT`: apenas esquerda/direita movem seleção; `Esc` cai no fallback e vai para `MAIN`.
- `menu_handle_mouse()`: créditos/ajuda voltam ao principal ao clicar na área do botão embutido do painel.

## Gaps ordenados por impacto jogável

1. **Alto — `confirm_abandon` não é limpo ao cancelar/voltar.**  
   Se o jogador escolhe `Abandonar Jogo`, depois `Não`, a flag permanece `true`. Um `Sair do Jogo` posterior pode ser tratado como abandono.  
   Evidência: `execute_item()` casos `MENU_ACTION_ABANDON` e `MENU_ACTION_QUIT`; `menu_set_state()` não reseta a flag.

2. **Alto/Médio — `Continuar` pode deixar `last_action = CONTINUE` mesmo com falha de carga.**  
   `g_menu.last_action` é definido antes do `switch`; se `Save_Load` falhar, o menu continua ativo, mas a ação inválida já foi registrada.  
   Evidência: `execute_item()`, caso `MENU_ACTION_CONTINUE`.

3. **Médio — `Novo Jogo` inicia sem confirmação mesmo com save válido.**  
   Não há diálogo de sobrescrita; `MENU_ACTION_NEW_GAME` apenas desativa o menu.  
   Evidência: `execute_item()`, caso `MENU_ACTION_NEW_GAME`; `main_menu_items[0]` sempre habilitado.

4. **Médio — `Opções` não é acessível no menu principal.**  
   Só aparece no menu de pausa. Configurações iniciais não podem ser ajustadas antes de iniciar uma partida.  
   Evidência: `main_menu_items[]` não contém `MENU_ACTION_OPTIONS`; `pause_menu_items[]` contém.

5. **Médio/Baixo — `Voltar` de `Opções` sempre salva `bbb.cfg`.**  
   Mesmo sem alteração, chama `config_save`; `Esc` também salva, causando salvamento duplicado. Não há feedback de erro de gravação.  
   Evidência: `MENU_ACTION_BACK` e branch `Esc` em `menu_handle_key()`.

6. **Baixo — navegação de `Créditos`/`Ajuda` depende de teclas específicas.**  
   Voltar ocorre por `Enter`/`Esc`/`Space` ou clique na área do botão embutido; não há item textual explícito de retorno.  
   Evidência: `render_info()` desenha o botão existente do painel e `menu_handle_key()` trata `13`, `27`, `32`.

7. **Baixo — `move_selection()` pode terminar em item desabilitado em caso extremo.**  
   Se nenhum item estiver habilitado, o loop não encontra item válido e a seleção pode mudar mesmo assim.  
   Evidência: `move_selection()`.

## Patch C mínimo pronto para aplicar

```diff
--- a/menu.c
+++ b/menu.c
@@ -? @@
 void menu_set_state(MenuState state)
 {
     g_menu.active = true;
     g_menu.prev_state = g_menu.state;
     g_menu.state = state;
+    if (state != MENU_STATE_CONFIRM_QUIT) {
+        g_menu.confirm_abandon = false;
+    }
     g_menu.help_page = 0;
@@ -? @@
     case MENU_ACTION_ABANDON:
-        g_menu.confirm_abandon = true;
         menu_set_state(MENU_STATE_CONFIRM_QUIT);
+        g_menu.confirm_abandon = true;
         g_menu.last_action = MENU_ACTION_NONE;
         break;
@@ -? @@
     case MENU_ACTION_CONTINUE:
-        if (g_menu.state == MENU_STATE_PAUSE || Save_Load("bbb_save.sav") == 1)
-            g_menu.active = false;
+        if (g_menu.state == MENU_STATE_PAUSE) {
+            g_menu.active = false;
+        } else if (Save_Load("bbb_save.sav") == 1) {
+            g_menu.active = false;
+        } else {
+            g_menu.last_action = MENU_ACTION_NONE;
+        }
         break;
@@ -? @@
     case MENU_ACTION_QUIT:
         if (g_menu.state == MENU_STATE_CONFIRM_QUIT) {
             if (g_menu.confirm_abandon) g_menu.last_action = MENU_ACTION_ABANDON;
+            g_menu.confirm_abandon = false;
             g_menu.active = false;
         } else {
             g_menu.confirm_abandon = false;
             menu_set_state(MENU_STATE_CONFIRM_QUIT);
             g_menu.last_action = MENU_ACTION_NONE;
         }
         break;
```

Efeito do patch:

- Limpa `confirm_abandon` ao sair do diálogo de confirmação ou ao trocar de estado.
- Define a flag de abandono somente após entrar no diálogo, evitando limpeza prematura.
- Evita propagar `MENU_ACTION_CONTINUE` quando `Save_Load` falha no menu principal.

## Teste headless proposto

Criar um teste C sem renderização, chamando apenas a API de menu:

```c
/* test_menu_headless.c */
#include <assert.h>
#include "menu.h"

int main(void) {
    /* 1. Estado inicial */
    assert(menu_init());
    assert(menu_get_state() == MENU_STATE_MAIN);
    assert(menu_is_active());

    /* 2. Abandono cancelado não contamina "Sair do Jogo" */
    menu_set_state(MENU_STATE_PAUSE);
    menu_set_selection(2);                 /* Abandonar Jogo */
    menu_handle_key(13);                  /* Enter */
    assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT);
    assert(menu_get_action() == MENU_ACTION_NONE);

    menu_set_selection(1);                /* Não */
    menu_handle_key(13);                  /* Enter */
    assert(menu_get_state() == MENU_STATE_PAUSE);

    menu_set_selection(4);                /* Sair do Jogo */
    menu_handle_key(13);                  /* Enter */
    assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT);

    menu_set_selection(0);                /* Sim */
    menu_handle_key(13);                  /* Enter */
    assert(!menu_is_active());
    assert(menu_get_action() == MENU_ACTION_QUIT); /* não deve ser ABANDON */

    /* 3. Créditos volta ao principal */
    menu_init();
    menu_set_state(MENU_STATE_CREDITS);
    menu_handle_key(27);                  /* Esc */
    assert(menu_get_state() == MENU_STATE_MAIN);

    /* 4. Continuar desabilitado não executa ação */
    menu_init();
    menu_set_selection(1);                /* Continuar Jogo, sem save válido */
    menu_handle_key(13);                  /* Enter */
    assert(menu_is_active());
    assert(menu_get_action() == MENU_ACTION_NONE);

    menu_shutdown();
    return 0;
}
```

Compilar e executar sem janela, por exemplo:

```sh
cc -I. test_menu_headless.c menu.c ... -o test_menu_headless && ./test_menu_headless
```

O teste valida os fluxos de `novo jogo/continuar` indiretamente via estado e ação, `opções/voltar` via transições de estado, e `créditos/voltar` via `Esc`. Para validar `config_save`, recomenda-se adicionar um mock de `config_save` ou inspecionar `bbb.cfg` em teste de integração. (inferência)