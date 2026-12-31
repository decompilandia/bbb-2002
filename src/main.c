/*
 * BBB 2002 SDL2 Port - Main Entry
 * Based on decompiled WinMain at 0x40e860
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef BBB_SDL_STUB
#include "sdl_stub.h"
#else
#include <SDL2/SDL.h>
#endif

#include "dat.h"
#include "graph.h"
#include "sound.h"
#include "fsm.h"

/* Global state equivalents from decomp */
static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static bool g_running = true;

/* Config constants from [CONST] section */
#define WINDOW_TITLE "Big Brother Brasil"
#define DEFAULT_WIDTH 800
#define DEFAULT_HEIGHT 600

/* Forward declarations */
static bool init_systems(const char *dat_path);
static void shutdown_systems(void);
static void main_loop(void);
static void handle_event(const SDL_Event *event);

int main(int argc, char *argv[])
{
    const char *dat_path = "BBB.DAT";
    int result = 0;

    if (argc > 1) {
        dat_path = argv[1];
    }

    printf("BBB 2002 SDL2 Port\n");
    printf("Data path: %s\n", dat_path);

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    g_window = SDL_CreateWindow(WINDOW_TITLE,
                                 SDL_WINDOWPOS_CENTERED,
                                 SDL_WINDOWPOS_CENTERED,
                                 DEFAULT_WIDTH, DEFAULT_HEIGHT,
                                 SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!g_window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    g_renderer = SDL_CreateRenderer(g_window, -1,
                                     SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_window);
        SDL_Quit();
        return 1;
    }

    if (!init_systems(dat_path)) {
        fprintf(stderr, "System initialization failed\n");
        result = 1;
        goto cleanup;
    }

    main_loop();

cleanup:
    shutdown_systems();
    if (g_renderer) SDL_DestroyRenderer(g_renderer);
    if (g_window) SDL_DestroyWindow(g_window);
    SDL_Quit();

    return result;
}

static bool init_systems(const char *dat_path)
{
    /* Initialize DAT loader (BBB.DAT path validation at 0x423fe0) */
    if (!dat_init(dat_path)) {
        fprintf(stderr, "Failed to initialize DAT loader\n");
        return false;
    }

    /* Initialize graphics system (GRAPH section at 0xe9be9) */
    if (!graph_init(g_renderer)) {
        fprintf(stderr, "Failed to initialize graphics\n");
        dat_shutdown();
        return false;
    }

    /* Initialize sound system (DirectSound replacement) */
    if (!sound_init()) {
        fprintf(stderr, "Failed to initialize sound\n");
        graph_shutdown();
        dat_shutdown();
        return false;
    }

    /* Initialize FSM (states from fsm.cpp) */
    if (!fsm_init()) {
        fprintf(stderr, "Failed to initialize FSM\n");
        sound_shutdown();
        graph_shutdown();
        dat_shutdown();
        return false;
    }

    return true;
}

static void shutdown_systems(void)
{
    fsm_shutdown();
    sound_shutdown();
    graph_shutdown();
    dat_shutdown();
}

static void main_loop(void)
{
    /* Equivalent to frame loop at 0x40f270 */
    SDL_Event event;
    uint32_t last_time = SDL_GetTicks();

    while (g_running) {
        uint32_t current_time = SDL_GetTicks();
        float dt = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        while (SDL_PollEvent(&event)) {
            handle_event(&event);
        }

        /* FSM update (equivalent to FSM dispatch) */
        fsm_update(dt);

        /* Render frame */
        SDL_RenderClear(g_renderer);
        graph_render();
        SDL_RenderPresent(g_renderer);

        /* Cap frame rate */
        uint32_t elapsed = SDL_GetTicks() - current_time;
        if (elapsed < 16) {
            SDL_Delay(16 - elapsed);
        }
    }
}

static void handle_event(const SDL_Event *event)
{
    /* Equivalent to WNDPROC at 0x40fe50 */
    switch (event->type) {
    case SDL_QUIT:
        g_running = false;
        break;

    case SDL_KEYDOWN:
        switch (event->key.keysym.sym) {
        case SDLK_ESCAPE:
            g_running = false;
            break;
        default:
            fsm_handle_key(event->key.keysym.sym);
            break;
        }
        break;

    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:
        fsm_handle_mouse(event->button.x, event->button.y,
                         event->type == SDL_MOUSEBUTTONDOWN);
        break;

    case SDL_WINDOWEVENT:
        if (event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
            graph_resize(event->window.data1, event->window.data2);
        }
        break;
    }
}
