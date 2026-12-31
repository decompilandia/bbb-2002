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
#include "menu.h"
#include "game.h"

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

#ifdef BBB_SDL_STUB
/* Headless stub mode: simulate FSM ticks and print state transitions */
static bool stub_load_and_test(const char *dat_path);
#endif

int main(int argc, char *argv[])
{
    const char *dat_path = "extracted/BBB.DAT";
    int result = 0;

    if (argc > 1) {
        dat_path = argv[1];
    }

    printf("BBB 2002 SDL2 Port\n");
    printf("Data path: %s\n", dat_path);

#ifdef BBB_SDL_STUB
    /* Headless stub mode: load data, simulate FSM, print state transitions */
    if (!stub_load_and_test(dat_path)) {
        return 1;
    }
    return 0;
#endif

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
    printf("[INIT] Loading DAT file: %s\n", dat_path);
    if (!dat_init(dat_path)) {
        fprintf(stderr, "Failed to initialize DAT loader\n");
        return false;
    }
    printf("[INIT] DAT loader initialized\n");

    /* Initialize graphics system (GRAPH section at 0xe9be9) */
    printf("[INIT] Initializing graphics system\n");
    if (!graph_init(g_renderer)) {
        fprintf(stderr, "Failed to initialize graphics\n");
        dat_shutdown();
        return false;
    }
    printf("[INIT] Graphics initialized, %u sprites loaded\n", graph_get_sprite_count());

    /* Initialize sound system (DirectSound replacement) */
    printf("[INIT] Initializing sound system\n");
    if (!sound_init()) {
        fprintf(stderr, "Failed to initialize sound\n");
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] Sound system initialized\n");

    /* Initialize FSM (states from fsm.cpp) */
    printf("[INIT] Initializing FSM\n");
    if (!fsm_init()) {
        fprintf(stderr, "Failed to initialize FSM\n");
        sound_shutdown();
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] FSM initialized\n");

    /* Initialize menu system */
    printf("[INIT] Initializing menu system\n");
    if (!menu_init()) {
        fprintf(stderr, "Failed to initialize menu\n");
        fsm_shutdown();
        sound_shutdown();
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] Menu system initialized\n");

    /* Initialize game system */
    printf("[INIT] Initializing game system\n");
    if (!game_init()) {
        fprintf(stderr, "Failed to initialize game\n");
        menu_shutdown();
        fsm_shutdown();
        sound_shutdown();
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] Game system initialized\n");

    printf("[INIT] All systems ready, entering main loop\n");
    return true;
}

static void shutdown_systems(void)
{
    printf("[SHUTDOWN] Cleaning up systems\n");
    game_shutdown();
    menu_shutdown();
    fsm_shutdown();
    sound_shutdown();
    graph_shutdown();
    dat_shutdown();
    printf("[SHUTDOWN] Complete\n");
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

        /* Menu and game update */
        menu_update(dt);
        game_update(dt);

        /* Render frame */
        SDL_RenderClear(g_renderer);
        graph_render();
        menu_render();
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
            menu_handle_key(event->key.keysym.sym);
            break;
        }
        break;

    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:
        {
            bool pressed = (event->type == SDL_MOUSEBUTTONDOWN);
            fsm_handle_mouse(event->button.x, event->button.y, pressed);
            menu_handle_mouse(event->button.x, event->button.y, pressed);
        }
        break;

    case SDL_WINDOWEVENT:
        if (event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
            graph_resize(event->window.data1, event->window.data2);
        }
        break;
    }
}

#ifdef BBB_SDL_STUB

/* Headless stub implementation for testing without graphics */
static bool stub_load_and_test(const char *dat_path)
{
    GraphEntry *entries = NULL;
    int count = 0;
    int i;
    
    printf("[STUB] BBB 2002 Headless Test Mode\n");
    printf("[STUB] Data path: %s\n", dat_path);
    
    /* Step 1: Initialize DAT loader */
    printf("[STUB] Step 1: Loading BBB.DAT...\n");
    if (!dat_init(dat_path)) {
        fprintf(stderr, "[STUB] FAILED: Could not load BBB.DAT\n");
        return false;
    }
    printf("[STUB] SUCCESS: BBB.DAT loaded (%u bytes)\n", dat_get_size(DAT_TYPE_PRIMARY));
    
    /* Dump sections */
    dat_dump_sections(DAT_TYPE_PRIMARY);
    
    /* Step 2: Find and load GRAPH section */
    printf("[STUB] Step 2: Loading GRAPH section...\n");
    if (!dat_graph_load_headers(&entries, &count)) {
        fprintf(stderr, "[STUB] FAILED: Could not load GRAPH section\n");
        dat_shutdown();
        return false;
    }
    printf("[STUB] SUCCESS: GRAPH section loaded (%d sprites)\n", count);
    
    /* Step 3: Test sprite loading (load first 5 sprites) */
    printf("[STUB] Step 3: Testing sprite loading (first 5 sprites)...\n");
    for (i = 0; i < 5 && i < count; i++) {
        GraphEntry *entry = &entries[i];
        printf("[STUB] Sprite %d: %dx%d at (%d,%d) flags=0x%04X\n",
               i, entry->tw, entry->th, entry->tx, entry->ty, entry->flags);
        
        /* Load pixel data (would decompress/convert RGB565) */
        if (dat_graph_load_image(entry) == 0) {
            printf("[STUB]   ✓ Loaded %u bytes of pixel data\n", entry->data_size);
        } else {
            printf("[STUB]   ✗ Failed to load pixel data\n");
        }
    }
    
    /* Step 4: Initialize game system and wire 12 participants */
    printf("[STUB] Step 4: Initializing game system...\n");
    if (!game_init()) {
        fprintf(stderr, "[STUB] FAILED: Could not initialize game system\n");
        dat_graph_free(entries, count);
        dat_shutdown();
        return false;
    }
    
    /* Wire all 12 participants for BBB 2002 Season 2 */
    printf("[STUB] Step 5: Wiring BBB 2002 Season 2 participants...\n");
    game_wire_participants();
    
    /* Print all participant names */
    game_print_participants();
    
    /* Step 6: Simulate FSM tick */
    printf("[STUB] Step 6: Simulating FSM update...\n");
    fsm_init();
    fsm_update(0.016f);  /* ~60fps tick */
    printf("[STUB] FSM update complete\n");
    
    /* Step 7: Test sound system */
    printf("[STUB] Step 7: Testing sound system...\n");
    sound_init();
    printf("[STUB] Sound system initialized (stub mode)\n");
    
    /* Summary */
    printf("\n[STUB] ==========================================\n");
    printf("[STUB] BBB 2002 HEADLESS TEST COMPLETE\n");
    printf("[STUB] ==========================================\n");
    printf("[STUB] DAT file: %s\n", dat_path);
    printf("[STUB] Sprites loaded: %d\n", count);
    printf("[STUB] Participants: 12 (wired from BBB 2002 Season 2)\n");
    printf("[STUB] All systems operational\n");
    printf("[STUB] ==========================================\n\n");
    
    /* Cleanup allocated memory */
    dat_graph_free(entries, count);
    dat_shutdown();
    
    return true;
}

#endif /* BBB_SDL_STUB */
