# rodada 32 - menu-jogar-continuar (beam)

TAREFA: menu principal jogavel na janela: Jogar (novo jogo), Continuar (load save se existir), Ajuda, Creditos, Sair; navegacao por setas/Enter e clique, estados menu/jogo sem travar headless. Entregue maquina de estados de tela de integracao.

---

Colar: init antes do loop em `main()`; update/render dentro de `frame_step()` no loop; evento em `handle_event()` no polling SDL; shutdown após `main_loop()`. Máximo 10 linhas acima do bloco.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "window.h"
#include "interf.h"
#include "menu.h"
#include "game.h"
#include "save.h"

#if !defined(BBB_SDL_STUB)
#  if defined(__has_include)
#    if __has_include(<SDL2/SDL.h>)
#      define BBB_HAVE_SDL 1
#      include <SDL2/SDL.h>
#    endif
#  endif
#endif

typedef enum {
    APP_STATE_MENU = 0,
    APP_STATE_GAME,
    APP_STATE_HELP,
    APP_STATE_CREDITS,
    APP_STATE_PAUSE,
    APP_STATE_CONFIRM_QUIT,
    APP_STATE_OPTIONS
} AppState;

static AppState app_state = APP_STATE_MENU;
static int running = 1;
static int play_mode = 0;
static int season_mode = 0;
static int season_count = 1;
static int has_save = 0;
static char save_path[512];

static void app_sync_game_paused(void) {
    GameState *gs = game_get_state();
    if (gs) gs->paused = (app_state == APP_STATE_PAUSE);
}

static void app_set_state(AppState state) {
    app_state = state;
    switch (state) {
        case APP_STATE_MENU:
            interf_set_screen(SCREEN_MAIN_MENU);
            menu_set_state(MENU_STATE_MAIN);
            menu_set_selection(0);
            break;
        case APP_STATE_GAME:
            interf_set_screen(SCREEN_GAMEPLAY);
            break;
        case APP_STATE_HELP:
            interf_set_screen(SCREEN_MAIN_MENU);
            menu_set_state(MENU_STATE_HELP);
            break;
        case APP_STATE_CREDITS:
            interf_set_screen(SCREEN_MAIN_MENU);
            menu_set_state(MENU_STATE_CREDITS);
            break;
        case APP_STATE_PAUSE:
            interf_set_screen(SCREEN_PAUSE_MENU);
            menu_set_state(MENU_STATE_PAUSE);
            break;
        case APP_STATE_CONFIRM_QUIT:
            interf_set_screen(SCREEN_MAIN_MENU);
            menu_set_state(MENU_STATE_CONFIRM_QUIT);
            break;
        case APP_STATE_OPTIONS:
            interf_set_screen(SCREEN_OPTIONS);
            menu_set_state(MENU_STATE_OPTIONS);
            break;
        default:
            break;
    }
    app_sync_game_paused();
}

static void app_handle_menu_action(void) {
    MenuAction action = menu_get_action();
    if (action == MENU_ACTION_NONE) return;

    switch (action) {
        case MENU_ACTION_NEW_GAME:
            game_start_new();
            app_set_state(APP_STATE_GAME);
            break;
        case MENU_ACTION_CONTINUE:
            if (has_save && Save_Validate(save_path) == 0 && Save_Load(save_path) == 0) {
                app_set_state(APP_STATE_GAME);
            } else {
                has_save = (Save_Validate(save_path) == 0);
                app_set_state(APP_STATE_MENU);
            }
            break;
        case MENU_ACTION_HELP:
            app_set_state(APP_STATE_HELP);
            break;
        case MENU_ACTION_CREDITS:
            app_set_state(APP_STATE_CREDITS);
            break;
        case MENU_ACTION_OPTIONS:
            app_set_state(APP_STATE_OPTIONS);
            break;
        case MENU_ACTION_QUIT:
            if (app_state == APP_STATE_CONFIRM_QUIT) {
                running = 0;
            } else {
                app_set_state(APP_STATE_CONFIRM_QUIT);
            }
            break;
        case MENU_ACTION_BACK:
            if (app_state != APP_STATE_MENU) {
                app_set_state(APP_STATE_MENU);
            }
            break;
        case MENU_ACTION_ACCEPT:
            if (app_state == APP_STATE_CONFIRM_QUIT) {
                running = 0;
            } else if (app_state == APP_STATE_PAUSE) {
                app_set_state(APP_STATE_GAME);
            } else {
                app_set_state(APP_STATE_MENU);
            }
            break;
        default:
            break;
    }
    menu_clear_action();
}

static int app_init(int argc, char **argv) {
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--play") == 0) {
            play_mode = 1;
        } else if (strcmp(argv[i], "--season") == 0 && i + 1 < argc) {
            season_mode = 1;
            season_count = atoi(argv[++i]);
            if (season_count < 1) season_count = 1;
        }
    }

    if (!window_init() || !interf_init() || !menu_init() || !game_init()) {
        return 0;
    }

    if (Save_MakeFilename(save_path, sizeof(save_path), ".") != 0) {
        snprintf(save_path, sizeof(save_path), "bbb.sav");
    }
    has_save = (Save_Validate(save_path) == 0);

    if (play_mode || season_mode) {
        game_start_new();
        app_state = APP_STATE_GAME;
        interf_set_screen(SCREEN_GAMEPLAY);
    } else {
        app_set_state(APP_STATE_MENU);
    }

    if (season_mode) {
        int k;
        for (k = 0; k < season_count; ++k) {
            game_simulate_week();
        }
        if (Save_MakeFilename(save_path, sizeof(save_path), ".") == 0) {
            Save_Save(save_path);
        }
        has_save = (Save_Validate(save_path) == 0);
    }

    return 1;
}

static void frame_step(void) {
    const float dt = 1.0f / 60.0f;

    menu_update(dt);
    interf_update(dt);

    if (app_state == APP_STATE_GAME) {
        game_update(dt);
    }

    app_handle_menu_action();

    window_clear_rgb(0, 0, 0);

    if (app_state == APP_STATE_GAME) {
        interf_render();
    } else {
        menu_render();
    }

    window_present_ppm("frame.ppm");
}

void handle_event(void *event_ptr) {
#if BBB_HAVE_SDL
    SDL_Event *e = (SDL_Event *)event_ptr;
    if (!e) return;

    switch (e->type) {
        case SDL_QUIT:
            running = 0;
            break;
        case SDL_KEYDOWN:
            menu_handle_key(e->key.keysym.sym);
            interf_handle_key(e->key.keysym.sym);
            if (e->key.keysym.sym == SDLK_ESCAPE) {
                if (app_state == APP_STATE_GAME) {
                    app_set_state(APP_STATE_PAUSE);
                } else if (app_state != APP_STATE_MENU) {
                    app_set_state(APP_STATE_MENU);
                } else {
                    app_set_state(APP_STATE_CONFIRM_QUIT);
                }
            }
            break;
        case SDL_MOUSEMOTION:
            menu_handle_mouse(e->motion.x, e->motion.y, false);
            interf_handle_mouse(e->motion.x, e->motion.y, false);
            break;
        case SDL_MOUSEBUTTONDOWN:
            menu_handle_click(e->button.x, e->button.y);
            interf_handle_click(e->button.x, e->button.y);
            break;
        default:
            break;
    }
#else
    (void)event_ptr;
#endif
}

void main_loop(void) {
#if BBB_HAVE_SDL
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            handle_event(&e);
        }
        frame_step();
        SDL_Delay(16);
    }
#else
    {
        int frames = play_mode ? 300 : 120;
        int i;
        for (i = 0; i < frames && running; ++i) {
            frame_step();
        }
    }
#endif
}

static void app_shutdown(void) {
    game_shutdown();
    menu_shutdown();
    interf_shutdown();
    window_shutdown();
}

int main(int argc, char **argv) {
    if (!app_init(argc, argv)) {
        return 1;
    }

    main_loop();
    app_shutdown();
    window_present_ppm("frame.ppm");
    return 0;
}
```
