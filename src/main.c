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
/* Keycodes SDL2 ausentes no stub (valores reais do SDL2) */
#ifndef SDLK_SPACE
#define SDLK_SPACE 32
#define SDLK_PLUS 43
#define SDLK_EQUALS 61
#define SDLK_MINUS 45
#define SDLK_p 112
#define SDLK_F5 1073741886
#define SDLK_F9 1073741890
#endif
#else
#include <SDL2/SDL.h>
#endif

#include "dat.h"
#include "graph.h"
#include "sound.h"
#include "fsm.h"
#include "menu.h"
#include "font.h"
#include "game.h"
#include "needs.h"
#include "ppm_render.h"
#include "house_render.h"
#include "house_input.h"
#include "hud.h"
#include "selftest.h"
#include "walk.h"
#include "autonomy.h"
#include "relations.h"
#include "daycycle.h"
#include "prova.h"
#include "eventlog.h"
#include "config.h"
#include "screenshot.h"
#include "audio_events.h"
#include "paredao_screen.h"
#include "save.h"
#include "window.h"
#include "artwork.h"
#include <stdarg.h>

/* Global state equivalents from decomp */
static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static bool g_running = true;

/* ---- Rodada 32: modulos da r31 ligados ao loop jogavel ---- */
static Config g_config;
static int g_leader = -1;              /* lider da semana (prova) */
static bool g_leader_from_prova = false; /* lider veio da prova do daycycle */
static int g_week = 1;
static long g_tick = 0;
static bool g_window_mode = false;      /* true so no loop SDL real */
static Needs g_needs[GAME_MAX_PARTICIPANTS];

static void log_event(const char *fmt, ...)
{
    char buf[192]; va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap); va_end(ap);
    GameState *gs = game_get_state();
    eventlog_add(gs ? gs->current_day : 0,
                 (int)(daycycle_get_time() * 24.0f) % 24, buf);
    printf("[BBB] %s\n", buf);
}

static int run_paredao(int week);

static void on_daycycle_event(DaycycleEvent ev, int day, DayPhase phase, void *ud)
{
    (void)phase; (void)ud;
    GameState *gs = game_get_state();
    switch (ev) {
    case DAYCYCLE_EVENT_LEADER_CHALLENGE: {
        int w = prova_run(2002u + (uint32_t)g_week * 97u, !g_window_mode);
        if (w >= 0 && gs && w < gs->participant_count &&
            game_is_participant_active(w)) {
            g_leader = w; g_leader_from_prova = true;
            log_event("Dia %d: %s venceu a prova do lider",
                      day, gs->participants[w].name);
        }
        break; }
    case DAYCYCLE_EVENT_NOMINATION:
        log_event("Dia %d: indicacao ao paredao", day); break;
    case DAYCYCLE_EVENT_PAREDAO:
        audio_event(AUDIO_EV_PAREDAO_FORMED);
        log_event("Dia %d: paredao formado", day); break;
    case DAYCYCLE_EVENT_ELIMINATION:
        /* Eliminacao real no loop (janela e --play): prova dia 2, indicacao
         * dia 4, paredao dia 7, eliminacao na noite do dia 8, 15, ...
         * day>=7 evita eliminar na primeira noite (dia 1). */
        if (day >= 7 && game_get_alive_count() > 1) {
            run_paredao(g_week++);
            if (game_get_alive_count() == 1 && gs) {
                for (int i = 0; i < gs->participant_count; i++)
                    if (game_is_participant_active(i))
                        log_event("VENCEDOR: %s", gs->participants[i].name);
                audio_event(AUDIO_EV_WINNER);
            }
        } else {
            log_event("Dia %d: eliminacao (semana ainda nao fechou)", day);
        }
        break;
    default: break;
    }
}

/* Afinidades iniciais deterministicas (seed ja semeada pelo chamador). */
static void seed_relations(void)
{
    GameState *gs = game_get_state();
    relations_reset();
    if (!gs) return;
    for (int i = 0; i < gs->participant_count; i++)
        for (int j = i + 1; j < gs->participant_count; j++)
            relations_set_affinity(i, j, (rand() % 61) - 30);
}

static void modules_init(void)
{
    config_defaults(&g_config);
    config_load(&g_config, "bbb.cfg");   /* defaults se nao existir */
    relations_init();
    daycycle_init();
    daycycle_register_callback(on_daycycle_event, NULL);
    eventlog_init();
#ifndef BBB_SDL_STUB
    audio_events_init();   /* stub: audio_event vira no-op silencioso */
#endif
    audio_events_set_volume(g_config.volume * 128 / 100);
    house_input_init();
    hud_init();
    screenshot_init("");
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&g_needs[i]);
    g_leader = -1; g_leader_from_prova = false; g_week = 1; g_tick = 0;
}

static void modules_shutdown(void)
{
    config_save(&g_config, "bbb.cfg");
    audio_events_shutdown();
    eventlog_shutdown();
    daycycle_shutdown();
    relations_shutdown();
    house_input_shutdown();
    hud_shutdown();
}

/* Conversas do dia: afinidade sobe entre pares vivos sorteados. */
static void daily_conversations(int pairs)
{
    GameState *gs = game_get_state();
    if (!gs) return;
    for (int k = 0; k < pairs; k++) {
        int a = rand() % gs->participant_count;
        int b = rand() % gs->participant_count;
        if (a == b || !game_is_participant_active(a) ||
            !game_is_participant_active(b)) continue;
        relations_conversation(a, b, RELATIONS_CONVERSATION_DELTA);
        if (relations_get_affinity(a, b) >= RELATIONS_ALLIANCE_THRESHOLD)
            relations_form_alliance(a, b);
    }
}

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
    printf("  --screenshot [arquivo]  captura PPM da casa (headless)\n");
    printf("  --screenshot-menu [arquivo]  captura PPM do menu\n");
    printf("  --selftest      testes headless (rc0 se passar)\n");
    printf("  --ajuda         tela de ajuda\n");
    printf("  --creditos      tela de creditos\n");
    printf("Sem opcoes: janela SDL (ou teste headless no build BBB_SDL_STUB).\n");
}

/* Um paredao: lider (prova) indica quem menos gosta, casa vota por
 * afinidade (relations), eliminado sai. Retorna id ou -1. */
static int run_paredao(int week)
{
    GameState *gs = game_get_state();
    int alive[GAME_MAX_PARTICIPANTS], n = 0, nom[3], nn = 0, leader = -1;
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i)) alive[n++] = i;
    if (n < 2) return -1;
    daily_conversations(6);
    if (n == 2) { nom[0] = alive[0]; nom[1] = alive[1]; nn = 2; }
    else {
        /* Lider da prova da semana (daycycle) se houver; senao prova nova
         * (season headless: lider nao fica fixo). */
        if (g_leader_from_prova && g_leader >= 0 &&
            g_leader < gs->participant_count &&
            game_is_participant_active(g_leader)) {
            leader = g_leader;
        } else {
            leader = prova_run(2002u + (uint32_t)week * 7919u, !g_window_mode);
        }
        g_leader_from_prova = false;
        if (leader < 0 || leader >= gs->participant_count ||
            !game_is_participant_active(leader)) leader = alive[rand() % n];
        g_leader = leader;
        /* Indicacao do lider: menor afinidade entre os vivos. */
        int indicado = -1, pior = 1000;
        for (int i = 0; i < n; i++) {
            if (alive[i] == leader) continue;
            int af = relations_get_affinity(leader, alive[i]);
            if (af < pior) { pior = af; indicado = alive[i]; }
        }
        nom[nn++] = indicado;
        while (nn < 3 && nn < n - 1) {
            int c = alive[rand() % n], dup = 0;
            if (c == leader) continue;
            for (int k = 0; k < nn; k++) if (nom[k] == c) dup = 1;
            if (!dup) nom[nn++] = c;
        }
    }
    game_start_voting(nom[0], nom[1], nn > 2 ? nom[2] : -1);
    audio_event(AUDIO_EV_PAREDAO_FORMED);
    for (int i = 0; i < n; i++) {
        int voto = relations_vote_paredao(alive[i], nom, nn);
        int ok = 0;
        for (int k = 0; k < nn; k++) if (voto == nom[k]) ok = 1;
        if (!ok || voto == alive[i]) voto = nom[rand() % nn];
        game_cast_vote(alive[i], voto);
        audio_event(AUDIO_EV_VOTE_CAST);
    }
    int elim = game_resolve_elimination();
    log_event("Semana %d: Lider=%s Paredao=%s/%s%s%s Eliminado=%s", week,
           leader >= 0 ? gs->participants[leader].name : "Final",
           gs->participants[nom[0]].name, gs->participants[nom[1]].name,
           nn > 2 ? "/" : "", nn > 2 ? gs->participants[nom[2]].name : "",
           elim >= 0 ? gs->participants[elim].name : "?");
    if (elim >= 0) {
        audio_event(AUDIO_EV_ELIMINATION);
        game_remove_participant(elim);
        if (elim == g_leader) g_leader = -1;
    }
#ifndef BBB_SDL_STUB
    if (g_window_mode) paredao_screen_show();  /* clique/tecla avanca */
#endif
    return elim;
}

static int run_season(unsigned seed)
{
    srand(seed);
    modules_init();
    game_start_new();
    seed_relations();
    printf("[BBB] TEMPORADA COMPLETA (seed %u, %d participantes)\n",
           seed, game_get_alive_count());
    int week = 1;
    while (game_get_alive_count() > 1 && week < 20) run_paredao(week++);
    GameState *gs = game_get_state();
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i))
            printf("[BBB] VENCEDOR: %s\n", gs->participants[i].name);
    int ok = game_get_alive_count() == 1;
    if (ok) audio_event(AUDIO_EV_WINNER);
    eventlog_dump("eventos-temporada.txt");
    modules_shutdown();
    game_shutdown();
    return ok ? 0 : 1;
}

static int run_play(int ticks)
{
    if (ticks <= 0) ticks = 700;
    srand(2002);
    fsm_init();
    modules_init();
    game_start_new();
    seed_relations();
    GameState *gs = game_get_state();
    Needs needs[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < gs->participant_count; i++) {
        needs_init(&needs[i]);
        gs->participants[i].x = 80 + (i % 4) * 140;
        gs->participants[i].y = 80 + (i / 4) * 120;
    }
    printf("[BBB] PLAY headless: %d ticks, %d participantes na casa\n",
           ticks, game_get_alive_count());
    int step = ticks / 10; if (step < 1) step = 1;
    for (int t = 1; t <= ticks && game_get_alive_count() > 1; t++) {
        fsm_update(1.0f / 60.0f);
        /* daycycle e o relogio unico (game_update brigaria pelo day_tick):
         * 4.8s/tick => 1 dia a cada 50 ticks, como o relogio antigo. */
        daycycle_update(4.8f);
        g_tick++;
        if (t % 60 == 0) {              /* ordens de passeio + conversas */
            daily_conversations(3);
            for (int i = 0; i < gs->participant_count; i++)
                if (game_is_participant_active(i))
                    walk_order(i, 40 + rand() % 560, 60 + rand() % 380);
        }
        walk_update(1.0f / 10.0f);
        if (gs->active_participant_id >= 0 &&
            gs->active_participant_id < gs->participant_count)
            autonomy_update(&g_needs[gs->active_participant_id], 0.05f);
        for (int i = 0; i < gs->participant_count; i++) {
            if (!game_is_participant_active(i)) continue;
            needs_update(&needs[i], 0.05f);
            g_needs[i] = needs[i];
            if (needs[i].hunger < NEED_LOW) needs_apply_eat(&needs[i], 40.0f);
            if (needs[i].sleep < NEED_LOW) needs_apply_sleep(&needs[i], 50.0f);
        }
        /* Paredao/eliminacao: callback do daycycle (noite dia 8, 15, ...). */
        if (t % step == 0 || t == ticks)
            printf("[BBB] tick %d dia %d (%s) fase %s vivos %d pos0=(%d,%d)\n",
                   t, gs->current_day, game_get_day_name(),
                   game_get_phase_name(gs->current_phase),
                   game_get_alive_count(),
                   gs->participants[0].x, gs->participants[0].y);
    }
    printf("[BBB] PLAY fim: dia %d, %d vivos, lider %s, eventos %d\n",
           gs->current_day, game_get_alive_count(),
           g_leader >= 0 ? gs->participants[g_leader].name : "-",
           eventlog_count());
    eventlog_dump("eventos-play.txt");
    modules_shutdown();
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
        } else if (!strcmp(argv[i], "--screenshot") || !strcmp(argv[i], "--screenshot-menu")) {
            bool menu_photo = !strcmp(argv[i], "--screenshot-menu");
            const char *path = (i + 1 < argc && argv[i+1][0] != '-')
                             ? argv[++i] : "bbb-casa.ppm";
            if (!dat_init(dat_path)) return 1;
            modules_init();
            game_start_new();
            seed_relations();
            window_init(); font_init();
            if (!font_load() || !house_render_init()) {
                fprintf(stderr, "Falha ao carregar fonte/cenario de %s\n", dat_path);
                modules_shutdown(); dat_shutdown(); return 1;
            }
            hud_set_status(g_needs, g_leader, g_config.game_speed);
            if (menu_photo) { menu_init(); menu_render(); }
            else { house_render_frame(); hud_render(-1); }
            int ok = screenshot_capture_path(path);
            printf("[BBB] screenshot %s: %s\n", path, ok ? "ok" : "falhou");
            menu_shutdown(); house_render_shutdown();
            modules_shutdown(); window_shutdown();
            font_shutdown(); artwork_shutdown(); dat_shutdown();
            game_shutdown();
            return ok ? 0 : 1;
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

    printf("[JANELA] criada, driver de video: %s\n", SDL_GetCurrentVideoDriver());
    fflush(stdout);
    SDL_RaiseWindow(g_window);
    g_renderer = SDL_CreateRenderer(g_window, -1,
                                     SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_renderer) {
        fprintf(stderr, "[JANELA] renderer acelerado falhou (%s), tentando software\n", SDL_GetError());
        g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_SOFTWARE);
    }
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
    modules_init();
    seed_relations();
    window_init();
    house_render_init();
    font_init(); font_load();
    g_window_mode = true;

    printf("[INIT] All systems ready, entering main loop\n");
    return true;
}

static void shutdown_systems(void)
{
    printf("[SHUTDOWN] Cleaning up systems\n");
    house_render_shutdown();
    modules_shutdown();
    window_shutdown();
    font_shutdown(); artwork_shutdown();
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

        float gdt = dt * (float)g_config.game_speed;
        GameState *gs = game_get_state();
        if ((!gs || !gs->paused) && !menu_is_active()) {
            fsm_update(gdt);
            menu_update(gdt);
            daycycle_update(gdt);   /* relogio unico: dia de 240s x velocidade */
            walk_update(gdt);   /* movimento real; house_input so seleciona/conversa */
            if (gs) {
                for (int i = 0; i < gs->participant_count; i++) {
                    if (!game_is_participant_active(i)) continue;
                    needs_update(&g_needs[i], gdt * 0.05f);
                    autonomy_update(&g_needs[i], gdt);
                }
            }
            g_tick++;
            if (g_tick % 600 == 0) daily_conversations(2);
        }

        /* Render frame: casa/HUD desenham no framebuffer RGB565,
           apresenta via textura SDL */
        if (gs && !gs->paused && !menu_is_active()) house_render_update(gdt);
        house_render_frame();
        hud_set_status(g_needs, g_leader, g_config.game_speed);
        hud_render(gs ? gs->active_participant_id : -1);
        menu_render();
        {
            static SDL_Texture *tex = NULL;
            if (!tex) tex = SDL_CreateTexture(g_renderer,
                SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, 640, 480);
            uint16_t *fb = window_get_framebuffer();
            if (tex && fb) {
                SDL_UpdateTexture(tex, NULL, fb, 640 * 2);
                SDL_RenderClear(g_renderer);
                SDL_RenderCopy(g_renderer, tex, NULL, NULL);
            }
        }
        SDL_RenderPresent(g_renderer);

        /* Cap frame rate */
        uint32_t elapsed = SDL_GetTicks() - current_time;
        if (elapsed < 16) {
            SDL_Delay(16 - elapsed);
        }
    }
}

static void dispatch_menu_action(void)
{
    if (menu_get_action() == MENU_ACTION_QUIT && !menu_is_active())
        g_running = false;
    if (menu_get_action() == MENU_ACTION_NEW_GAME) {
        game_start_new(); seed_relations(); daycycle_reset();
        g_leader = -1; g_leader_from_prova = false; g_week = 1;
        house_input_init();
        for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&g_needs[i]);
    }
    menu_clear_action();
}

static void handle_event(const SDL_Event *event)
{
    /* Equivalent to WNDPROC at 0x40fe50 */
    switch (event->type) {
    case SDL_QUIT:
        g_running = false;
        break;

    case SDL_KEYDOWN:
        if (menu_is_active()) {
            menu_handle_key(event->key.keysym.sym);
            dispatch_menu_action();
            break;
        }
        switch (event->key.keysym.sym) {
        case SDLK_ESCAPE:
            g_running = false;
            break;
        case SDLK_SPACE: {
            GameState *gs = game_get_state();
            if (gs) gs->paused = !gs->paused;
            log_event(gs && gs->paused ? "Pausado" : "Retomado");
            break; }
        case SDLK_PLUS: case SDLK_EQUALS:
            if (g_config.game_speed < 10) g_config.game_speed++;
            log_event("Velocidade %dx", g_config.game_speed);
            break;
        case SDLK_MINUS:
            if (g_config.game_speed > 1) g_config.game_speed--;
            log_event("Velocidade %dx", g_config.game_speed);
            break;
        case SDLK_F5:
            log_event(Save_Save("bbb_save.sav") == 1
                      ? "Jogo salvo (F5)" : "Falha ao salvar");
            break;
        case SDLK_F9:
            log_event(Save_Load("bbb_save.sav") == 1
                      ? "Jogo carregado (F9)" : "Sem save para carregar");
            break;
        case SDLK_p: {
            GameState *gs = game_get_state();
            int ok = screenshot_capture(gs ? gs->current_day : 0, (int)g_tick);
            log_event(ok ? "Screenshot salvo" : "Screenshot falhou");
            break; }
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
            int mx = event->button.x, my = event->button.y;
#ifndef BBB_SDL_STUB
            int ww, wh;
            SDL_GetWindowSize(g_window, &ww, &wh);
            /* Presentation fills the window; map clicks back into the framebuffer. */
            if (ww > 0 && wh > 0) { mx = mx*640/ww; my = my*480/wh; }
#endif
            if (menu_is_active()) {
                menu_handle_mouse(mx, my, pressed);
                dispatch_menu_action();
                break;
            }
            if (my < 38 || my >= 368) break;
            fsm_handle_mouse(mx, my, pressed);
            if (pressed) {
                audio_event(AUDIO_EV_CLICK);
                Participant *sel = house_input_selected();
                house_input_click(mx, my);
                /* Segundo clique no chao: ordem de andar via walk;
                 * em outro participante: conversa sobe afinidade. */
                Participant *now = house_input_selected();
                if (sel && !now) {
                    GameState *gs = game_get_state();
                    Participant *clicked = house_input_at(mx, my);
                    int near = clicked && clicked != sel ?
                               (int)(clicked-gs->participants) : -1;
                    if (near >= 0) {
                        relations_conversation(sel->id, near,
                                               RELATIONS_CONVERSATION_DELTA);
                        log_event("%s conversa com %s", sel->name,
                                  gs->participants[near].name);
                    } else {
                        if (my < 130) my = 130;
                        if (my > 350) my = 350;
                        if (mx < 30) mx = 30;
                        if (mx > 610) mx = 610;
                        walk_order(sel->id, mx, my);
                        log_event("%s vai para (%d,%d)", sel->name,
                                  mx, my);
                    }
                }
            }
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
            int nom[3] = {-1, -1, -1}, nn = 0;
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
