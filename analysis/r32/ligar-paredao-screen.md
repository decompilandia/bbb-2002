# rodada 32 - ligar-paredao-screen (nemotron)

TAREFA: ligue paredao_screen ao fluxo: quando paredao forma/resolve na janela, mostrar a tela e avancar com clique/tecla sem travar o loop headless (no stub, apenas log). Entregue integracao com estado (mostrando/nao) e tratamento de evento.

---

```c
/* ===== Integracao em src/main.c ===== */
/* Adicione estas linhas nas secoes indicadas (procure pelos marcadores) */

/* --- INCLUIR NO TOPO (após includes) --- */
#include "paredao_screen.h"
#include "game.h"
#include "window.h"

/* --- VARIAVEIS GLOBAIS (perto de outras static globals) --- */
static bool g_paredao_screen_active = false;
static int g_paredao_eliminated_id = -1;
static bool g_paredao_result_logged = false;

/* --- INIT (dentro de main(), após window_init/game_init) --- */
    g_paredao_screen_active = false;
    g_paredao_eliminated_id = -1;
    g_paredao_result_logged = false;

/* --- EVENT HANDLER (dentro de handle_event, antes do return) --- */
    if (g_paredao_screen_active && !g_headless_mode) {
        if (event->type == SDL_MOUSEBUTTONDOWN || event->type == SDL_KEYDOWN) {
            g_paredao_screen_active = false;
            g_paredao_result_logged = false;
        }
        return true;
    }

/* --- UPDATE (dentro do main_loop, após game_update) --- */
    if (game_is_voting_active() && game_resolve_elimination() >= 0 && !g_paredao_screen_active && !g_paredao_result_logged) {
        g_paredao_eliminated_id = game_resolve_elimination();
        if (g_headless_mode) {
            printf("[HEADLESS] Paredão: participante %d eliminado no dia %d\n", g_paredao_eliminated_id, game_get_day());
            g_paredao_result_logged = true;
        } else {
            g_paredao_screen_active = true;
        }
    }

/* --- RENDER (dentro do main_loop, antes de window_present_ppm/SDL_RenderPresent) --- */
    if (g_paredao_screen_active) {
        int elim_id = paredao_screen_show();
        if (elim_id >= 0) g_paredao_eliminated_id = elim_id;
        g_paredao_screen_active = false;
        g_paredao_result_logged = false;
    }

/* --- SHUTDOWN (no final de main, antes de return) --- */
    (void)g_paredao_screen_active; (void)g_paredao_eliminated_id; (void)g_paredao_result_logged;
```

**Onde colar (resumo ≤10 linhas):**
1. **Includes**: após `#include "game.h"` → `#include "paredao_screen.h"`
2. **Globals**: após variáveis de estado do jogo → 3 `static bool/int` acima
3. **Init**: após `game_init()` → zere as 3 variáveis
4. **Evento**: dentro de `handle_event` → bloco `if (g_paredao_screen_active...)`
5. **Update**: no loop principal após `game_update(dt)` → bloco `if (game_is_voting_active...)`
6. **Render**: no loop antes do present → bloco `if (g_paredao_screen_active...)`
7. **Shutdown**: final do `main` → linha `(void)...` para evitar unused warning

**Comportamento:**
- **Com SDL**: `paredao_screen_show()` bloqueia até clique/tecla; variável de estado evita reentrância.
- **Headless (`--season`)**: loga eliminação via `printf` e avança sem travar; `g_paredao_result_logged` garante log único por resolução.
