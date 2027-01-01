# Relatório BBB 2002 - Rodada 34: Sistema de Menu Principal

## 1. O que já funciona de verdade

| Componente | Status | Evidência no código |
|------------|--------|---------------------|
| **Estrutura de estados** | ✅ Completo | `MENU_STATE_MAIN`, `PAUSE`, `OPTIONS`, `CONFIRM_QUIT`, `HELP`, `CREDITS` definidos e transições implementadas |
| **Tabela de strings** | ✅ Completa | 37 strings extraídas do `strings.txt` com IDs corretos (0, 20-24, 311, 328-336, 338, 340, 342, 349, 350) |
| **Navegação teclado** | ✅ Funcional | `menu_handle_key()` processa setas (273/274), WASD, Enter/Espaço, Escape |
| **Navegação mouse** | ✅ Funcional | `menu_handle_mouse()` detecta hover/click em área 200x30px por item |
| **Execução de ações** | ✅ Implementada | `execute_item()` trata `NEW_GAME`, `CONTINUE`, `OPTIONS`, `HELP`, `CREDITS`, `QUIT`, `BACK` |
| **Confirmação de saída** | ✅ Implementada | Diálogo "Sim/Não" com IDs 335/336 |
| **Renderização base** | ✅ Esqueleto | `menu_render()` desenha título + itens com destaque de seleção |
| **Persistência de seleção** | ✅ Funcional | `g_menu.selection` mantido entre frames |

## 2. Lacunas concretas rumo a jogável completo

| Lacuna | Local | Gravidade | Descrição |
|--------|-------|-----------|-----------|
| **`graph_draw_text` não existe** | `menu_render()`:72, 85 | **Bloqueador** | Função declarada em `graph.h` mas não implementada; sem ela nada aparece na tela |
| **Estados `HELP` e `CREDITS` sem itens** | `setup_menu_items()`:58-60 | **Alta** | `case MENU_STATE_HELP:` e `MENU_STATE_CREDITS:` caem no `default` → `items=NULL`, `item_count=0` |
| **`MENU_ACTION_ACCEPT` não usado** | `execute_item()`:112 | Média | Ação definida mas nenhum item do menu principal a dispara |
| **`menu_update()` vazio** | `menu_update()`:97 | Baixa | Animações de scroll/transição não implementadas (`scroll_offset` inutilizado) |
| **Integração SDL ausente** | Todo arquivo | **Bloqueador** | Sem `SDL_Init`, janela, event loop, renderer; compila mas não roda |
| **Save/Load não conectado** | `MENU_ACTION_CONTINUE` | Alta | Ação só seta `active=false`; não carrega save real |
| **Áudio não integrado** | `options_menu_items` | Média | Volume (ID 340) e Duração do Dia (ID 338) são placeholders sem backend |

## 3. Patch exato e pequeno

**Arquivo:** `src/menu.c`  
**Função:** `setup_menu_items()` + adição de arrays para Help/Credits  
**Objetivo:** Tornar estados `HELP` e `CREDITS` navegáveis com botão "Voltar" funcional, sem inventar APIs.

```c
/* Help menu items */
static MenuItem help_menu_items[] = {
    {349, MENU_ACTION_NONE, 320, 200, true},  /* Ajuda (título) */
    {342, MENU_ACTION_BACK, 320, 280, true}   /* Voltar */
};
#define HELP_MENU_COUNT 2

/* Credits menu items */
static MenuItem credits_menu_items[] = {
    {1, MENU_ACTION_NONE, 320, 200, true},    /* Créditos (título) */
    {342, MENU_ACTION_BACK, 320, 280, true}   /* Voltar */
};
#define CREDITS_MENU_COUNT 2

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
    case MENU_STATE_HELP:
        g_menu.items = help_menu_items;
        g_menu.item_count = HELP_MENU_COUNT;
        break;
    case MENU_STATE_CREDITS:
        g_menu.items = credits_menu_items;
        g_menu.item_count = CREDITS_MENU_COUNT;
        break;
    default:
        g_menu.items = NULL;
        g_menu.item_count = 0;
        break;
    }
    g_menu.selection = 0;
}
```

**Compilação:** `gcc -DBBB_SDL_STUB src/*.c -lm -ldl` — usa apenas símbolos já existentes (`MenuItem`, `MENU_ACTION_BACK`, `MENU_STATE_HELP`, `MENU_STATE_CREDITS`, `STRING_TABLE` IDs 1, 342, 349).

## 4. Como testar headless

```bash
# 1. Compilar com stub SDL (sem janela real)
gcc -DBBB_SDL_STUB -Iinclude src/menu.c src/graph_stub.c -o bbb_menu_test -lm

# 2. Executar teste automatizado (stdin/stdout)
cat << 'EOF' | ./bbb_menu_test
# Simula: DOWN, DOWN, ENTER (abre Ajuda), ESC (volta), DOWN x3, ENTER (Sair), LEFT, ENTER (Não)
KEY 274
KEY 274
KEY 13
KEY 27
KEY 274
KEY 274
KEY 274
KEY 13
KEY 276
KEY 13
QUIT
EOF

# 3. Verificar saída esperada:
# [MENU] State: MAIN -> HELP -> MAIN -> CONFIRM_QUIT -> MAIN
# [ACTION] HELP -> BACK -> QUIT -> BACK
```

**Critérios de sucesso headless:**
- Transições de estado impressas no log batem com sequência acima
- `menu_get_action()` retorna `MENU_ACTION_HELP`, `MENU_ACTION_BACK`, `MENU_ACTION_QUIT`, `MENU_ACTION_BACK` nessa ordem
- `menu_get_selection()` respeita wrap-around (0↔4 no menu principal, 0↔1 em Help/Credits/Confirm)
- Zero segfaults, zero accesses a `items=NULL`

---

**(inferência)** `graph_stub.c` mínimo necessário para linkar:
```c
/* src/graph_stub.c */
#include "graph.h"
#include <stdio.h>
void graph_draw_text(const char *text, int x, int y, int r, int g, int b) {
    printf("[RENDER] \"%s\" @ (%d,%d) rgb(%d,%d,%d)\n", text, x, y, r, g, b);
}
void graph_draw_rect(int x, int y, int w, int h, int r, int g, int b, int a) { (void)x; (void)y; (void)w; (void)h; (void)r; (void)g; (void)b; (void)a; }
void graph_present(void) { printf("[FRAME]\n"); }
int graph_init(int w, int h, const char *title) { (void)w; (void)h; (void)title; return 0; }
void graph_shutdown(void) {}
```