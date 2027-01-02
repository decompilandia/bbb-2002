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
#include "house_view.h"
#include "house_input.h"
#include "hud.h"
#include "selftest.h"
#include "walk.h"
#include "autonomy.h"
#include "relations.h"
#include "daycycle.h"
#include "prova.h"
#include "eventlog.h"
#include "diary.h"
#include "config.h"
#include "screenshot.h"
#include "audio_events.h"
#include "paredao_screen.h"
#include "save.h"
#include "window.h"
#include "artwork.h"
#include "simulation.h"
#include "portmaster.h"
#include "credits.h"
#include "audit.h"
#include <stdarg.h>

/* Global state equivalents from decomp */
static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture *g_frame_texture = NULL;
static bool g_running = true;
static bool g_mouse_pressed[6];

/* ---- Rodada 32: modulos da r31 ligados ao loop jogavel ---- */
static Config g_config;
static int g_applied_volume = -1, g_applied_day = -1;
static long g_tick = 0;
static bool g_window_mode = false;
static void log_event(const char *fmt, ...) {
    char buf[192]; va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    eventlog_add(game_get_day(), (int)(daycycle_get_time()/10+6)%24, buf);
    printf("[BBB] %s\n", buf);
}
static void modules_init(void) {
    config_defaults(&g_config); config_load(&g_config, "bbb.cfg");
    menu_bind_config(&g_config);
    simulation_init(2002);
    simulation_set_day_minutes(g_config.day_minutes);
    g_applied_day = g_config.day_minutes;
    hud_init(); screenshot_init("");
    diary_init();
    g_tick = 0;
#ifndef BBB_SDL_STUB
    audio_events_init();
    audio_events_set_volume(g_config.volume*128/100);
    g_applied_volume = g_config.volume;
#else
    config_apply(&g_config);
    g_applied_volume = g_config.volume;
#endif
}
static void modules_shutdown(void) {
    if (g_window_mode) config_save(&g_config, "bbb.cfg");
    audio_events_shutdown();
    simulation_shutdown(); daycycle_shutdown(); relations_shutdown();
    house_input_shutdown(); hud_shutdown(); eventlog_shutdown();
    diary_shutdown();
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
    printf("  --verify-dat [arquivo]  valida SHA-256/tamanho do DAT original\n");
    printf("  --audit         auditoria de fidelidade tela a tela\n");
    printf("  --ajuda         tela de ajuda\n");
    printf("  --creditos      tela de creditos\n");
    printf("Sem opcoes: janela SDL2 (runtime instalado ou make WINDOW=1).\n");
}

/* Both headless commands execute exactly the window simulation step.
 * Only acknowledgment of the modal screens is automatic. */
static int run_headless(int ticks, unsigned seed, bool season) {
    modules_init(); simulation_init(seed);
    GameState *gs = game_get_state();
    printf("[BBB] %s: seed %u, %d participantes, mesmo loop da janela\n",
           season ? "TEMPORADA COMPLETA" : "PLAY", seed, game_get_alive_count());
    int t;
    for (t = 1; t <= ticks && game_get_alive_count() > 1; t++) {
        simulation_update(4.8f);
        while (simulation_screen() != SIM_HOUSE && simulation_screen() != SIM_WINNER)
            simulation_auto();
        if (t % 100 == 0) {
            Needs *n = simulation_needs();
            printf("[BBB] tick %d dia %d (%s) vivos %d pos0=(%d,%d) H=%.1f S=%.1f Hy=%.1f F=%.1f\n",
                   t, gs->current_day, game_get_phase_name(gs->current_phase), game_get_alive_count(),
                   gs->participants[0].x, gs->participants[0].y,
                   n[0].hunger, n[0].sleep, n[0].hygiene, n[0].fun);
        }
    }
    printf("[BBB] PLAY fim: dia %d, %d vivos, eventos %d\n", gs->current_day,
           game_get_alive_count(), eventlog_count());
    eventlog_dump(season ? "eventos-temporada.txt" : "eventos-play.txt");
    int ok = !season || game_get_alive_count() == 1;
    modules_shutdown(); game_shutdown(); fsm_shutdown();
    return ok ? 0 : 1;
}
static int run_play(int ticks) { return run_headless(ticks > 0 ? ticks : 700, 2002, false); }
static int run_season(unsigned seed) { return run_headless(10000, seed, true); }

int main(int argc, char *argv[])
{
    const char *dat_path = "extracted/BBB.DAT";
    int result = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
            print_usage(argv[0]); return 0;
        } else if (!strcmp(argv[i], "--ajuda")) {
            printf("%s\n", menu_get_string(349));
            for (int id = 351; id <= 372; id++)
                printf("%s\n", menu_get_string(id));
            return 0;
        } else if (!strcmp(argv[i], "--creditos")) {
            if (!dat_init("extracted/BBB.DAT")) dat_init("BBB.DAT");
            credits_load();
            if (credits_count() > 0) {
                for (int k = 0; k < credits_count(); k++)
                    printf("%s\n", credits_line(k));
            } else {
                printf("%s\n", credits_copyright());
            }
            credits_shutdown();
            dat_shutdown();
            return 0;
        } else if (!strcmp(argv[i], "--audit")) {
            if (!dat_init("extracted/BBB.DAT")) dat_init("BBB.DAT");
            credits_load();
            int failures = audit_run(true);
            printf("%s\n", audit_report());
            credits_shutdown();
            dat_shutdown();
            return failures == 0 ? 0 : 1;
        } else if (!strcmp(argv[i], "--play")) {
            int n = (i + 1 < argc && argv[i+1][0] != '-') ? atoi(argv[++i]) : 700;
            return run_play(n);
        } else if (!strcmp(argv[i], "--screenshot") || !strcmp(argv[i], "--screenshot-menu")) {
            bool menu_photo = !strcmp(argv[i], "--screenshot-menu");
            const char *path = (i + 1 < argc && argv[i+1][0] != '-')
                             ? argv[++i] : "bbb-casa.ppm";
            if (!dat_init(dat_path)) return 1;
            modules_init();
            window_init(); font_init();
            if (!font_load() || !house_render_init()) {
                fprintf(stderr, "Falha ao carregar fonte/cenario de %s\n", dat_path);
                modules_shutdown(); dat_shutdown(); return 1;
            }
            hud_set_status(simulation_needs(), simulation_leader(), g_config.game_speed);
            if (menu_photo) { menu_init(); menu_render(); }
            else { simulation_dismiss(); simulation_profile(3); simulation_dismiss(); house_render_frame(); hud_render(simulation_player()); }
            int ok = screenshot_capture_path(path);
            printf("[BBB] screenshot %s: %s\n", path, ok ? "ok" : "falhou");
            menu_shutdown(); house_render_shutdown();
            modules_shutdown(); window_shutdown();
            font_shutdown(); artwork_shutdown(); dat_shutdown();
            game_shutdown();
            return ok ? 0 : 1;
        } else if (!strcmp(argv[i], "--selftest")) {
            return selftest_run();
        } else if (!strcmp(argv[i], "--verify-dat")) {
            const char *check = (i + 1 < argc && argv[i+1][0] != '-')
                              ? argv[++i] : dat_path;
            /* Frente 18: --verify-dat valida qualquer um dos 3 DATs
             * originais, despachando pelo nome do arquivo. */
            const char *base = strrchr(check, '/');
            base = base ? base + 1 : check;
            int status; const char *sha;
            if (!strcmp(base, "BBBSOUND.DAT")) {
                status = portmaster_verify_sound(check);
                sha = PORTMASTER_SOUND_DAT_SHA256;
            } else if (!strcmp(base, "BBBMUSIC.DAT")) {
                status = portmaster_verify_music(check);
                sha = PORTMASTER_MUSIC_DAT_SHA256;
            } else {
                status = portmaster_verify_dat(check);
                sha = PORTMASTER_BBB_DAT_SHA256;
            }
            if (status == PORTMASTER_OK)
                printf("[BBB] DAT original: %s (SHA-256 %s)\n", check, sha);
            else
                fprintf(stderr, "[BBB] DAT invalido: %s (%s)\n", check,
                        portmaster_verify_strerror(status));
            return status == PORTMASTER_OK ? 0 : 1;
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
    /* Default build loads the installed SDL2 runtime on demand. */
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
    window_init();
    if (!house_render_init()) {
        fprintf(stderr, "Falha ao carregar o cenario original TERRAIN/MAPS\n");
        return false;
    }
    font_init(); font_load();
    g_window_mode = true;

    printf("[INIT] All systems ready, entering main loop\n");
    return true;
}

static void shutdown_systems(void)
{
    printf("[SHUTDOWN] Cleaning up systems\n");
    if (g_frame_texture) { SDL_DestroyTexture(g_frame_texture); g_frame_texture = NULL; }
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

static void render_frame(void)
{
        house_render_frame();
        hud_set_status(simulation_needs(), simulation_leader(), g_config.game_speed);
        hud_render(game_get_state()->active_participant_id);
        if (!menu_is_active()) {
            if(simulation_screen()==SIM_HOUSE)house_input_render();
            else paredao_screen_render();
        }
        menu_render();
        {
            if (!g_frame_texture) g_frame_texture = SDL_CreateTexture(g_renderer,
                SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, 640, 480);
            uint16_t *fb = window_get_framebuffer();
            if (g_frame_texture && fb) {
                SDL_UpdateTexture(g_frame_texture, NULL, fb, 640 * 2);
                SDL_RenderClear(g_renderer);
                SDL_RenderCopy(g_renderer, g_frame_texture, NULL, NULL);
            }
        }
        SDL_RenderPresent(g_renderer);
}

/* One production frame, also exercised by the SDL integration test. */
static void run_frame(float dt)
{
    SDL_Event event;
        while (SDL_PollEvent(&event)) {
            handle_event(&event);
        }

        menu_update(dt);
        if (g_config.volume != g_applied_volume) {
            config_apply(&g_config);
#ifndef BBB_SDL_STUB
            audio_events_set_volume(g_config.volume*128/100);
#endif
            g_applied_volume = g_config.volume;
        }
        if (g_config.day_minutes != g_applied_day) {
            simulation_set_day_minutes(g_config.day_minutes);
            g_applied_day = g_config.day_minutes;
        }
        if (dt > .25f) dt = .25f;
        float gdt = dt * (float)g_config.game_speed;
        GameState *gs = game_get_state();
        if (!menu_is_active()) {
            simulation_update(gdt);
            if (!gs->paused && simulation_screen() == SIM_HOUSE) house_render_update(gdt);
            g_tick++;
        }
        render_frame();
}

static void main_loop(void)
{
    uint32_t last_time = SDL_GetTicks();
    while (g_running) {
        uint32_t current_time = SDL_GetTicks();
        float dt = (current_time - last_time) / 1000.0f;
        last_time = current_time;
        run_frame(dt);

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
        simulation_init(2002); g_tick = 0;
    }
    /* Abandonar Jogo (STRING 330/333) reinicia a temporada no menu principal;
     * the original behavior is not evidenced in the available decomp, marked
     * as inference in analysis/next2-f14-auditoria.md. */
    if (menu_get_action() == MENU_ACTION_ABANDON && !menu_is_active()) {
        simulation_init(2002); g_tick = 0;
        menu_set_state(MENU_STATE_MAIN);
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
        /* SDL repeats KEYDOWN while held. Discrete UI commands consume edges. */
        if (event->key.repeat) break;
        if (menu_is_active()) {
            menu_handle_key(event->key.keysym.sym);
            dispatch_menu_action();
            break;
        }
        if (simulation_screen() != SIM_HOUSE && event->key.keysym.sym != SDLK_p &&
            event->key.keysym.sym != SDLK_ESCAPE && event->key.keysym.sym != SDLK_F5 &&
            event->key.keysym.sym != SDLK_F9) {
            int key = event->key.keysym.sym;
            paredao_screen_key(key);
            break;
        }
        switch (event->key.keysym.sym) {
        case SDLK_ESCAPE:
            menu_set_state(MENU_STATE_PAUSE);
            break;
        case SDLK_SPACE: {
            GameState *gs = game_get_state();
            if (gs) gs->paused = !gs->paused;
            log_event(gs && gs->paused ? "Pausado" : "Retomado");
            break; }
        case SDLK_PLUS: case SDLK_EQUALS:
            if (g_config.game_speed < 64) g_config.game_speed *= 2;
            log_event("Velocidade %dx", g_config.game_speed);
            break;
        case SDLK_MINUS:
            if (g_config.game_speed > 1) g_config.game_speed /= 2;
            log_event("Velocidade %dx", g_config.game_speed);
            break;
        case 'r': hud_toggle_relations(); break;
        case 'm': house_view_toggle(); break;
        case 1073741904: house_view_pan(-1,0); break;
        case 1073741903: house_view_pan(1,0); break;
        case 1073741906: house_view_pan(0,-1); break;
        case 1073741905: house_view_pan(0,1); break;
        case 9: house_view_follow(); break;
        case 'c': case 'd': case 'b': case 't': case 'a': {
            if(simulation_watching())break;
            int id = simulation_player();
            int key = event->key.keysym.sym;
            autonomy_order(id, key == 'c' ? 0 : key == 'd' ? 1 : key == 'b' ? 2 : key == 't' ? 3 : 4);
            log_event("Ordem para %s", game_get_state()->participants[id].name);
            break; }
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
            unsigned button = event->button.button;
            if (button >= sizeof g_mouse_pressed / sizeof g_mouse_pressed[0]) break;
            bool was_pressed = g_mouse_pressed[button];
            g_mouse_pressed[button] = pressed;
            if (pressed && was_pressed) break;
            if (button != 1 && button != 3) break;
            int mx = event->button.x, my = event->button.y;
            int ww, wh;
            SDL_GetWindowSize(g_window, &ww, &wh);
            /* Presentation fills the window; map clicks back into the framebuffer. */
            if (ww > 0 && wh > 0) { mx = mx*640/ww; my = my*480/wh; }
            if (menu_is_active()) {
                if (button != 1) break;
                menu_handle_mouse(mx, my, pressed);
                dispatch_menu_action();
                break;
            }
            if (!pressed) break;
            if (simulation_screen() != SIM_HOUSE) {
                paredao_screen_click(mx,my);
                break;
            }
            if (my >= 368 && !house_input_menu_open()) break;
            audio_event(AUDIO_EV_CLICK);
            if(event->button.button==3)house_input_close();
            else house_input_click(mx,my);

        }
        break;

    case SDL_WINDOWEVENT:
        if (event->window.event == SDL_WINDOWEVENT_FOCUS_LOST)
            memset(g_mouse_pressed, 0, sizeof g_mouse_pressed);
        if (event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
            graph_resize(event->window.data1, event->window.data2);
        }
        break;
    }
}
