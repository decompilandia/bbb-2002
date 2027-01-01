# rodada 32 - ligar-daycycle-prova (nemotron)

TAREFA: ligue daycycle+prova: daycycle_init/reset no inicio, callback que na prova do lider chama prova_run(seed por semana, headless conforme build), guarda lider atual, na indicacao/paredao usa o lider, daycycle_update(dt) no loop e no --play. Entregue o trecho de integracao completo (estado estatico + callback + chamadas).

---

**Onde colar no `main.c`:**
1. **Início do `main()` (após `game_init`)**: bloco INIT
2. **Loop principal (`while (!quit)`)**: bloco UPDATE (antes/Depois de `game_update`)
3. **`handle_event()`**: bloco EVENT (se houver tecla de teste)
4. **Fim do `main()` (antes de `game_shutdown`)**: bloco SHUTDOWN
5. **Modo `--play`/`--season` headless**: mesmo UPDATE do loop

```c
/* ===== INTEGRAÇÃO DAYCYCLE + PROVA (colar em main.c) ===== */
#include "daycycle.h"
#include "prova.h"
#include "game.h"

#ifndef BBB_SDL_STUB
#define IS_HEADLESS 0
#else
#define IS_HEADLESS 1
#endif

static int s_current_leader = -1;
static int s_callback_id = -1;

static void daycycle_event_cb(DaycycleEvent event, int day, DayPhase phase, void *ud)
{
    (void)ud;
    if (event == DAYCYCLE_EVENT_LEADER_CHALLENGE) {
        uint32_t seed = (uint32_t)(day * 1103515245u + 12345u); /* seed por semana/dia */
        int winner = prova_run_leader_challenge(seed, IS_HEADLESS);
        if (winner >= 0) {
            s_current_leader = winner;
            GameState *gs = game_get_state();
            if (gs) gs->game_flags |= (1u << 0); /* flag: leader defined */
        }
    }
    else if (event == DAYCYCLE_EVENT_NOMINATION && s_current_leader >= 0) {
        /* Exemplo: líder indica um participante (lógica real no game.c) */
        game_start_voting(s_current_leader, -1, -1);
    }
}

static void integration_init(void)
{
    daycycle_init();
    daycycle_reset();
    s_callback_id = daycycle_register_callback(daycycle_event_cb, NULL);
}

static void integration_update(float dt)
{
    daycycle_update(dt);
}

static void integration_shutdown(void)
{
    if (s_callback_id >= 0) daycycle_unregister_callback(daycycle_event_cb, NULL);
    daycycle_shutdown();
}

/* No main(): chame integration_init() após game_init();
 * No loop: chame integration_update(dt) junto com game_update(dt);
 * No shutdown: chame integration_shutdown() antes de game_shutdown();
 * No modo --play/--season headless: mesmo integration_update(dt) no loop de simulação. */
```
