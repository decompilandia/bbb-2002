# rodada 32 - ligar-config-teclas (nemotron)

TAREFA: ligue config + teclas de jogo: config_load no inicio (bbb.cfg, defaults se nao existir), config_save ao sair, velocidade do jogo multiplica dt, volume aplicado; teclas: espaco pausa, +/- velocidade, F5 salva, F9 carrega, P screenshot, Esc sai. Entregue handle de teclas de integracao (sem reescrever main inteiro).

---

```c
/* ===== main.c - INTEGRACAO (cole nas secoes indicadas) ===== */

#include "config.h"
#include "save.h"
#include "screenshot.h"
#include "game.h"
#include "window.h"   /* para window_get_renderer() se necessario */

static Config g_config;
static bool   g_running = true;
static float  g_dt_accum = 0.0f;

/* ---------- INIT (apos SDL_init/window_create, antes do loop) ---------- */
config_defaults(&g_config);
config_load(&g_config, "bbb.cfg");          /* cria defaults se nao existir */
config_apply(&g_config);                    /* volume/fullscreen/etc */
game_init();
screenshot_init(SCREENSHOT_DEFAULT_DIR);

/* ---------- EVENT HANDLER (dentro de handle_event(SDL_Event *e)) ---------- */
if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
        case SDLK_ESCAPE: g_running = false; break;
        case SDLK_SPACE:  game_get_state()->paused = !game_get_state()->paused; break;
        case SDLK_PLUS:
        case SDLK_EQUALS: g_config.game_speed = SDL_min(8, g_config.game_speed + 1); config_apply(&g_config); break;
        case SDLK_MINUS:  g_config.game_speed = SDL_max(1, g_config.game_speed - 1); config_apply(&g_config); break;
        case SDLK_F5:     Save_Save("savegame.dat"); break;
        case SDLK_F9:     Save_Load("savegame.dat"); break;
        case SDLK_p:      screenshot_capture(game_get_state()->current_day, game_get_state()->day_tick); break;
    }
}

/* ---------- UPDATE (inicio do loop, recebe dt bruto em segundos) ---------- */
if (!game_get_state()->paused) {
    float scaled_dt = g_dt * g_config.game_speed;   /* velocidade do jogo */
    game_update(scaled_dt);
}

/* ---------- RENDER (apos game_render, antes de SDL_RenderPresent) ---------- */
/* nada extra necessario; screenshot usa framebuffer interno */

/* ---------- SHUTDOWN (antes de SDL_Quit) ---------- */
config_save(&g_config, "bbb.cfg");
game_shutdown();```
