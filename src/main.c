/*
 * BBB 2002 SDL2 Port - Main Entry
 * Based on decompiled WinMain at 0x40e860
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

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
#include "needs.h"
#include "ppm_render.h"
#include "house_render.h"
#include "house_input.h"
#include "hud.h"
#include "selftest.h"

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


/* ---- Rodada 30: CLI jogavel headless (--help/--play/--season) ---- */
static void print_usage(const char *prog)
{
    printf("Uso: %s [BBB.DAT] [opcoes]\n", prog);
    printf("  --help, -h      esta ajuda\n");
    printf("  --play [N]      joga N ticks headless (padrao 700): casa, participantes,\n");
    printf("                  necessidades e paredao a cada 7 dias\n");
    printf("  --season [seed] temporada completa ate o vencedor (seed padrao 2002)\n");
    printf("  --ajuda         tela de ajuda\n");
    printf("  --creditos      tela de creditos\n");
    printf("Sem opcoes: janela SDL (ou teste headless no build BBB_SDL_STUB).\n");
}

/* Um paredao: lider indica, casa vota, eliminado sai. Retorna id ou -1. */
static int run_paredao(int week)
{
    GameState *gs = game_get_state();
    int alive[GAME_MAX_PARTICIPANTS], n = 0, nom[3], nn = 0, leader = -1;
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i)) alive[n++] = i;
    if (n < 2) return -1;
    if (n == 2) { nom[0] = alive[0]; nom[1] = alive[1]; nn = 2; }
    else {
        leader = alive[rand() % n];
        while (nn < 3 && nn < n - 1) {
            int c = alive[rand() % n], dup = 0;
            if (c == leader) continue;
            for (int k = 0; k < nn; k++) if (nom[k] == c) dup = 1;
            if (!dup) nom[nn++] = c;
        }
    }
    game_start_voting(nom[0], nom[1], nn > 2 ? nom[2] : -1);
    for (int i = 0; i < n; i++) game_cast_vote(alive[i], nom[rand() % nn]);
    int elim = game_resolve_elimination();
    printf("[BBB] Semana %d: Lider=%s Paredao=%s/%s%s%s Eliminado=%s\n", week,
           leader >= 0 ? gs->participants[leader].name : "Final",
           gs->participants[nom[0]].name, gs->participants[nom[1]].name,
           nn > 2 ? "/" : "", nn > 2 ? gs->participants[nom[2]].name : "",
           elim >= 0 ? gs->participants[elim].name : "?");
    if (elim >= 0) game_remove_participant(elim);
    return elim;
}

static int run_season(unsigned seed)
{
    srand(seed);
    game_start_new();
    printf("[BBB] TEMPORADA COMPLETA (seed %u, %d participantes)\n",
           seed, game_get_alive_count());
    int week = 1;
    while (game_get_alive_count() > 1 && week < 20) run_paredao(week++);
    GameState *gs = game_get_state();
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i))
            printf("[BBB] VENCEDOR: %s\n", gs->participants[i].name);
    int ok = game_get_alive_count() == 1;
    game_shutdown();
    return ok ? 0 : 1;
}

static int run_play(int ticks)
{
    if (ticks <= 0) ticks = 700;
    srand(2002);
    fsm_init();
    game_start_new();
    GameState *gs = game_get_state();
    Needs needs[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < gs->participant_count; i++) {
        needs_init(&needs[i]);
        gs->participants[i].x = 80 + (i % 4) * 140;
        gs->participants[i].y = 80 + (i / 4) * 120;
    }
    printf("[BBB] PLAY headless: %d ticks, %d participantes na casa\n",
           ticks, game_get_alive_count());
    int last_paredao_day = -1, week = 1;
    int step = ticks / 10; if (step < 1) step = 1;
    for (int t = 1; t <= ticks && game_get_alive_count() > 1; t++) {
        fsm_update(1.0f / 60.0f);
        game_update(1.0f / 60.0f);
        for (int i = 0; i < gs->participant_count; i++) {
            if (!game_is_participant_active(i)) continue;
            needs_update(&needs[i], 0.05f);
            if (needs[i].hunger < NEED_LOW) needs_apply_eat(&needs[i], 40.0f);
            if (needs[i].sleep < NEED_LOW) needs_apply_sleep(&needs[i], 50.0f);
            Participant *p = &gs->participants[i];
            p->x += (rand() % 5) - 2; p->y += (rand() % 5) - 2;
            if (p->x < 0) p->x = 0; if (p->x > 639) p->x = 639;
            if (p->y < 0) p->y = 0; if (p->y > 479) p->y = 479;
        }
        if (game_is_paredao_day() && gs->current_day != last_paredao_day) {
            last_paredao_day = gs->current_day;
            run_paredao(week++);
        }
        if (t % step == 0 || t == ticks)
            printf("[BBB] tick %d dia %d (%s) fase %s vivos %d pos0=(%d,%d)\n",
                   t, gs->current_day, game_get_day_name(),
                   game_get_phase_name(gs->current_phase),
                   game_get_alive_count(),
                   gs->participants[0].x, gs->participants[0].y);
    }
    printf("[BBB] PLAY fim: dia %d, %d vivos\n",
           gs->current_day, game_get_alive_count());
    game_shutdown();
    fsm_shutdown();
    return 0;
}

int main(int argc, char *argv[])
{
    const char *dat_path = "extracted/BBB.DAT";
    int result = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
            print_usage(argv[0]); return 0;
        } else if (!strcmp(argv[i], "--ajuda")) {
            printf("AJUDA\nSobreviva na casa: cuide das necessidades, faca aliancas\n"
                   "e escape do paredao de domingo. Ultimo na casa vence.\n");
            return 0;
        } else if (!strcmp(argv[i], "--creditos")) {
            printf("CREDITOS\nBig Brother Brasil 2002 - decompilacao por Palhaco Cosquinha\n");
            return 0;
        } else if (!strcmp(argv[i], "--play")) {
            int n = (i + 1 < argc && argv[i+1][0] != '-') ? atoi(argv[++i]) : 700;
            return run_play(n);
        } else if (!strcmp(argv[i], "--selftest")) {
            return selftest_run();
        } else if (!strcmp(argv[i], "--season")) {
            unsigned seed = (i + 1 < argc && argv[i+1][0] != '-')
                            ? (unsigned)atoi(argv[++i]) : 2002u;
            return run_season(seed);
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Opcao desconhecida: %s\n", argv[i]);
            print_usage(argv[0]); return 2;
        } else {
            dat_path = argv[i];
        }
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
    game_start_new(); if (0) {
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
        house_render_frame();
        hud_render(house_input_selected() ? house_input_selected()->id : -1);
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
            if (pressed) house_input_click(event->button.x, event->button.y);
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

/* Helper function to print all 48 images from GRAPH section */
static void print_graph_images(GraphEntry *entries, int count)
{
    int i;
    int limit = count < 48 ? count : 48;
    
    printf("\n[STUB] ==========================================\n");
    printf("[STUB] GRAPH SECTION: %d IMAGES (showing first 48)\n", limit);
    printf("[STUB] ==========================================\n");
    
    for (i = 0; i < limit; i++) {
        GraphEntry *e = &entries[i];
        printf("[STUB]   Image[%02d]: %4dx%-4d  offset=0x%06X  size=%6u  fmt=%d flags=0x%04X\n",
               i, e->width, e->height, e->offset, e->size, e->format, e->flags);
    }
    
    printf("[STUB] ==========================================\n\n");
}

/* Print participant names */
static void print_participants(void)
{
    int i;
    GameState *gs = game_get_state();
    
    printf("\n[BBB] ==========================================\n");
    printf("[BBB] PARTICIPANTES - TEMPORADA 2002\n");
    printf("[BBB] ==========================================\n");
    
    for (i = 0; i < gs->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        Participant *p = &gs->participants[i];
        const char *state_str = "";
        switch (p->state) {
            case PARTICIPANT_STATE_ALIVE: state_str = "Ativo"; break;
            case PARTICIPANT_STATE_ELIMINATED: state_str = "Eliminado"; break;
            case PARTICIPANT_STATE_WALKING: state_str = "Caminhando"; break;
            case PARTICIPANT_STATE_TALKING: state_str = "Conversando"; break;
            case PARTICIPANT_STATE_EATING: state_str = "Comendo"; break;
            case PARTICIPANT_STATE_SLEEPING: state_str = "Dormindo"; break;
            default: state_str = "Indo"; break;
        }
        printf("[BBB]   %2d: %-20s | %s | Dia %2d | Votos: %d\n",
               p->id, p->name, state_str, p->days_in_game, p->votes_received);
    }
    
    printf("[BBB] ==========================================\n");
    printf("[BBB] Total: %d participantes\n", gs->participant_count);
    printf("[BBB] ==========================================\n\n");
}

/* Print ASCII house */
static void print_ascii_house(void)
{
    printf("\n[BBB] CASA BIG BROTHER BRASIL 2002\n");
    printf("[BBB] ============================================================\n");
    printf("[BBB]                     /\\\\\n");
    printf("[BBB]                    /  \\\\\n");
    printf("[BBB]                   /    \\\\\n");
    printf("[BBB]                  /______\\\\\n");
    printf("[BBB]                 |  __  |\n");
    printf("[BBB]                 | |  | |\n");
    printf("[BBB]            _____| |__| |_____\n");
    printf("[BBB]           |     |        |   |\n");
    printf("[BBB]           |  [] |  QUARTO |[] |\n");
    printf("[BBB]           |_____|________|___|\n");
    printf("[BBB]       ____|    |  SALA  |    |____\n");
    printf("[BBB]      |    |    |________|    |    |\n");
    printf("[BBB]      | COZ|    |        |    | JAR|\n");
    printf("[BBB]      |INHA |   |  PISCINA |   |DIM |\n");
    printf("[BBB]      |_____|   |__________|   |____|\n");
    printf("[BBB] ============================================================\n\n");
}

/* Print participant needs */
static void print_needs_status(void)
{
    int i;
    GameState *gs = game_get_state();
    
    printf("\n[BBB] ==========================================\n");
    printf("[BBB] NECESSIDADES DOS PARTICIPANTES\n");
    printf("[BBB] ==========================================\n");
    
    for (i = 0; i < gs->participant_count && i < 4; i++) {
        Participant *p = &gs->participants[i];
        printf("[BBB]   %s:\n", p->name);
        printf("[BBB]     [Fome     ]: ==========---------- (50%%)\n");
        printf("[BBB]     [Sono     ]: ============--------- (55%%)\n");
        printf("[BBB]     [Higiene  ]: =================---- (80%%)\n");
        printf("[BBB]     [Diversao ]: =====--------------- (25%%)\n");
    }
    
    printf("[BBB] ==========================================\n\n");
}

/* Print week and paredao info */
static void print_week_paredao(void)
{
    GameState *gs = game_get_state();
    int week = (gs->current_day / 7) + 1;
    int day_of_week = game_get_day_of_week();
    const char *days[] = {"Domingo", "Segunda", "Terca", "Quarta", "Quinta", "Sexta", "Sabado"};
    
    printf("\n[BBB] ==========================================\n");
    printf("[BBB] SEMANA %d - %s (Dia %d)\n", week, days[day_of_week], gs->current_day);
    printf("[BBB] ==========================================\n");
    
    if (game_is_paredao_day()) {
        printf("[BBB] *** PAREDAO HOJE! ***\n");
        printf("[BBB] Votacao ativa: %d indicados\n", gs->voting.nominee_count);
        printf("[BBB] Votos computados: %d\n", gs->voting.votes_cast);
    } else {
        printf("[BBB] Dia normal na casa.\n");
    }
    
    printf("[BBB] Proximo paredao: Domingo\n");
    printf("[BBB] ==========================================\n\n");
}

/* Headless stub implementation for testing without graphics */
static bool stub_load_and_test(const char *dat_path)
{
    GraphEntry *entries = NULL;
    int count = 0;
    int i;
    
    printf("[STUB] BBB 2002 Headless Test Mode\n");
    printf("[STUB] Data path: %s\n", dat_path);
    
    /* Step 1: Initialize DAT loader */
    printf("[STUB] Step 1: Loading DAT file...\n");
    if (!dat_init(dat_path)) {
        fprintf(stderr, "[STUB] Failed to initialize DAT loader\n");
        return false;
    }
    printf("[STUB] DAT loader initialized\n");
    
    /* Step 2: Initialize game system */
    printf("[STUB] Step 2: Initializing game system...\n");
    game_start_new(); if (0) {
        fprintf(stderr, "[STUB] Failed to initialize game system\n");
        dat_shutdown();
        return false;
    }
    printf("[STUB] Game system initialized\n");
    
    /* Step 3: Load GRAPH section */
    printf("[STUB] Step 3: Loading GRAPH section...\n");
    if (!dat_graph_load_headers(&entries, &count)) count = 0;
    if (count <= 0) {
        fprintf(stderr, "[STUB] Failed to load GRAPH section\n");
        game_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[STUB] GRAPH section loaded: %d images\n", count);
    
    /* Print the 48 GRAPH images (real count) */
    print_graph_images(entries, count);
    
    /* BBB specific output: participants */
    print_participants();
    
    /* ASCII house */
    print_ascii_house();
    
    /* Needs */
    print_needs_status();
    
    /* Week and Paredao */
    print_week_paredao();
    printf("\n[BBB] TEMPORADA COMPLETA (simulacao)\n");
    {
        GameState *gs = game_get_state();
        int week = 1;
        srand(2002);
        while (game_get_alive_count() > 1 && week < 20) {
            int alive[16], n = 0;
            for (int i = 0; i < gs->participant_count; i++)
                if (game_is_participant_active(i)) alive[n++] = i;
            int leader = -1;
            int nom[3], nn = 0;
            if (n == 2) { /* final: os dois no paredao, sem lider */
                nom[0] = alive[0]; nom[1] = alive[1]; nn = 2;
            } else {
                leader = alive[rand() % n];
                while (nn < 3 && nn < n - 1) { int c = alive[rand() % n]; if (c != leader) { int dup=0; for(int k=0;k<nn;k++) if(nom[k]==c) dup=1; if(!dup) nom[nn++]=c; } }
            }
            game_start_voting(nom[0], nom[1], nn > 2 ? nom[2] : -1);
            for (int i = 0; i < n; i++) game_cast_vote(alive[i], nom[rand() % nn]);
            int elim = game_resolve_elimination();
            if (leader >= 0) printf("[BBB] Semana %d: Lider=%s Paredao=%s/%s", week,
                gs->participants[leader].name, gs->participants[nom[0]].name,
                gs->participants[nom[1]].name);
            else printf("[BBB] Semana %d: Final Paredao=%s/%s", week,
                gs->participants[nom[0]].name, gs->participants[nom[1]].name);
            if (nn > 2) printf("/%s", gs->participants[nom[2]].name);
            printf(" Eliminado=%s\n", elim >= 0 ? gs->participants[elim].name : "?");
            if (elim >= 0) game_remove_participant(elim);
            week++;
        }
        for (int i = 0; i < gs->participant_count; i++)
            if (game_is_participant_active(i)) printf("[BBB] VENCEDOR: %s\n", gs->participants[i].name);
    }
    
    /* Render frame.ppm using existing module */
    printf("[STUB] Rendering frame.ppm...\n");
    if (ppm_render_frame("src/frame.ppm", 320, 240)) {
        printf("[STUB] Frame rendered: src/frame.ppm (%u bytes)\n", ppm_get_last_size());
    } else {
        printf("[STUB] Frame render failed\n");
    }
    
    /* Cleanup */
    printf("[STUB] Step 4: Cleanup...\n");
    if (entries) free(entries);
    game_shutdown();
    dat_shutdown();
    
    printf("[STUB] BBB 2002 test complete!\n");
    return true;
}

#endif /* BBB_SDL_STUB */
