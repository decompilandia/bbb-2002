# rodada 32 - ligar-walk-autonomy (nemotron)

TAREFA: ligue walk+autonomy no loop: walk_update(dt) e autonomy_update(needs,dt) por participante vivo a cada frame/tick, ordens do mouse viram walk_order, participante eliminado nao anda. Entregue trecho de integracao + ordem de chamada vs fsm/game_update.

---

### Onde colar (máx 10 linhas)
```text
1. INIT:     após game_init() → alocar needs[GAME_MAX_PARTICIPANTS] e needs_init() cada
2. EVENT:    clique botão esquerdo → house_input_click(x,y); p = house_input_selected(); se p e vivo → walk_order(p->id, x, y)
3. UPDATE:   dt → walk_update(dt); para cada participante vivo: autonomy_update(&needs[id], dt)
4. RENDER:   (nada extra)
5. SHUTDOWN: free(needs)
```

### Bloco de integração (cole em `main.c` nas marcações acima)
```c
/* ===== INTEGRATION: walk + autonomy ===== */
#include "walk.h"
#include "autonomy.h"
#include "needs.h"
#include "game.h"
#include "house_input.h"

static Needs *g_needs = NULL;          /* alocado no init, indexado por participant->id */

/* --- INIT (após game_init() ok) --- */
g_needs = calloc(GAME_MAX_PARTICIPANTS, sizeof(Needs));
for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) needs_init(&g_needs[i]);

/* --- EVENT LOOP (dentro de handle_event/SDL_MOUSEBUTTONDOWN) --- */
if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
    house_input_click(event.button.x, event.button.y);
    Participant *sel = house_input_selected();
    GameState *gs = game_get_state();
    if (sel && gs && sel->state == PARTICIPANT_STATE_ALIVE)
        walk_order(sel->id, event.button.x, event.button.y);
}

/* --- UPDATE (main_loop, a cada frame/tick) --- */
float dt = get_frame_dt();             /* sua função existente de delta-time */
walk_update(dt);
GameState *gs = game_get_state();
if (gs) {
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ALIVE)
            autonomy_update(&g_needs[p->id], dt);
    }
}

/* --- SHUTDOWN (antes de game_shutdown()) --- */
free(g_needs);
g_needs = NULL;
/* ===== FIM INTEGRATION ===== */
```

**Ordem de chamada vs `game_update`:**  
`walk_update(dt)` → `autonomy_update()` por participante → `game_update(dt)` (se `game_update` avançar fase/dia, necessidades já decaíram neste tick).
