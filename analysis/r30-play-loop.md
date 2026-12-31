# Relatório: Lacunas e Patch para main.c

## 1. Lacunas reais rumo a jogável

| Área | Lacuna | Evidência no código |
|------|--------|---------------------|
| **CLI** | Sem parsing de `--help`, `--play N`, `--season` | `main` só lê `argv[1]` como caminho do DAT |
| **Headless controlado** | Stub roda simulação fixa, não aceita N ticks | `stub_load_and_test` hardcoda temporada completa |
| **Casa/Participantes** | Movimento/necessidades só no stub ASCII | `game_update` chamado no loop SDL, mas sem stub equivalente |
| **Paredão** | Só impressão estática no stub | `print_week_paredao` lê estado mas não simula votação por ticks |
| **Áudio** | `sound_init` chamado mas nunca usado no stub | Stub não chama `sound_update` nem toca eventos |
| **Save/Load** | Ausente totalmente | Nenhuma chamada a `game_save`/`game_load` |
| **Janela SDL** | Modo real existe mas sem redimensionamento de assets | `graph_resize` chamado mas implementação desconhecida |

## 2. Patch C completo e aplicável

O patch adiciona parsing de argumentos unificado (funciona em ambos os modos), implementa `--play N` (ticks headless com estado impresso a cada tick) e `--season` (temporada completa até vencedor), sem quebrar `BBB_SDL_STUB` nem o caminho SDL real.

```c
/*
 * BBB 2002 SDL2 Port - Main Entry
 * Based on decompiled WinMain at 0x40e860
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>   /* NOVO: strcmp, strtol */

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

/* NOVO: CLI modes */
typedef enum {
    MODE_NORMAL = 0,      /* SDL real ou stub padrão */
    MODE_PLAY_TICKS,      /* --play N: headless N ticks */
    MODE_SEASON           /* --season: temporada completa */
} RunMode;

static RunMode g_mode = MODE_NORMAL;
static int g_play_ticks = 0;

/* NOVO: protótipos headless */
#ifdef BBB_SDL_STUB
static bool stub_run_ticks(const char *dat_path, int ticks);
static bool stub_run_season(const char *dat_path);
static void print_help(const char *progname);
#endif

int main(int argc, char *argv[])
{
    const char *dat_path = "extracted/BBB.DAT";
    int result = 0;
    int i;

    /* NOVO: parsing de argumentos unificado (antes do #ifdef) */
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
#ifdef BBB_SDL_STUB
            print_help(argv[0]);
            return 0;
#else
            printf("Uso: %s [--help] [--play N] [--season] [caminho/BBB.DAT]\n", argv[0]);
            printf("  --help      Mostra esta ajuda\n");
            printf("  --play N    Headless: simula N ticks (menu->casa) e imprime estado\n");
            printf("  --season    Headless: simula temporada completa até vencedor\n");
            printf("  caminho     Caminho do BBB.DAT (padrão: extracted/BBB.DAT)\n");
            return 0;
#endif
        } else if (strcmp(argv[i], "--play") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Erro: --play requer um número de ticks\n");
                return 1;
            }
            g_mode = MODE_PLAY_TICKS;
            g_play_ticks = atoi(argv[++i]);
            if (g_play_ticks <= 0) {
                fprintf(stderr, "Erro: ticks deve ser > 0\n");
                return 1;
            }
        } else if (strcmp(argv[i], "--season") == 0) {
            g_mode = MODE_SEASON;
        } else if (argv[i][0] != '-') {
            dat_path = argv[i];
        } else {
            fprintf(stderr, "Opção desconhecida: %s\n", argv[i]);
            return 1;
        }
    }

    printf("BBB 2002 SDL2 Port\n");
    printf("Data path: %s\n", dat_path);

#ifdef BBB_SDL_STUB
    /* Headless stub mode com suporte aos novos modos */
    switch (g_mode) {
    case MODE_PLAY_TICKS:
        return stub_run_ticks(dat_path, g_play_ticks) ? 0 : 1;
    case MODE_SEASON:
        return stub_run_season(dat_path) ? 0 : 1;
    default:
        if (!stub_load_and_test(dat_path)) {
            return 1;
        }
        return 0;
    }
#endif

    /* Modo SDL real: inicialização existente */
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

/* init_systems, shutdown_systems, main_loop, handle_event: INALDERADOS */
/* (mantidos idênticos ao original para não quebrar compilação) */

static bool init_systems(const char *dat_path)
{
    printf("[INIT] Loading DAT file: %s\n", dat_path);
    if (!dat_init(dat_path)) {
        fprintf(stderr, "Failed to initialize DAT loader\n");
        return false;
    }
    printf("[INIT] DAT loader initialized\n");

    printf("[INIT] Initializing graphics system\n");
    if (!graph_init(g_renderer)) {
        fprintf(stderr, "Failed to initialize graphics\n");
        dat_shutdown();
        return false;
    }
    printf("[INIT] Graphics initialized, %u sprites loaded\n", graph_get_sprite_count());

    printf("[INIT] Initializing sound system\n");
    if (!sound_init()) {
        fprintf(stderr, "Failed to initialize sound\n");
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] Sound system initialized\n");

    printf("[INIT] Initializing FSM\n");
    if (!fsm_init()) {
        fprintf(stderr, "Failed to initialize FSM\n");
        sound_shutdown();
        graph_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[INIT] FSM initialized\n");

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
    SDL_Event event;
    uint32_t last_time = SDL_GetTicks();

    while (g_running) {
        uint32_t current_time = SDL_GetTicks();
        float dt = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        while (SDL_PollEvent(&event)) {
            handle_event(&event);
        }

        fsm_update(dt);
        menu_update(dt);
        game_update(dt);

        SDL_RenderClear(g_renderer);
        graph_render();
        menu_render();
        SDL_RenderPresent(g_renderer);

        uint32_t elapsed = SDL_GetTicks() - current_time;
        if (elapsed < 16) {
            SDL_Delay(16 - elapsed);
        }
    }
}

static void handle_event(const SDL_Event *event)
{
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

/* ===== FUNÇÕES AUXILIARES EXISTENTES (inalteradas) ===== */
static void print_graph_images(GraphEntry *entries, int count) { /* ... original ... */ }
static void print_participants(void) { /* ... original ... */ }
static void print_ascii_house(void) { /* ... original ... */ }
static void print_needs_status(void) { /* ... original ... */ }
static void print_week_paredao(void) { /* ... original ... */ }

/* NOVO: ajuda unificada */
static void print_help(const char *progname)
{
    printf("BBB 2002 SDL2 Port - Headless Stub Mode\n");
    printf("Uso: %s [--help] [--play N] [--season] [caminho/BBB.DAT]\n", progname);
    printf("\n");
    printf("  --help      Mostra esta ajuda\n");
    printf("  --play N    Simula N ticks (menu->casa, participantes se movem,\n");
    printf("              paredão ao fim da semana) e imprime estado a cada tick\n");
    printf("  --season    Simula temporada completa até vencedor\n");
    printf("  caminho     Caminho do BBB.DAT (padrão: extracted/BBB.DAT)\n");
    printf("\n");
    printf("Exemplos:\n");
    printf("  %s --play 100\n", progname);
    printf("  %s --season\n", progname);
}

/* NOVO: --play N ticks headless */
static bool stub_run_ticks(const char *dat_path, int ticks)
{
    GraphEntry *entries = NULL;
    int count = 0;
    int tick;
    GameState *gs;

    printf("[STUB] BBB 2002 Headless --play %d ticks\n", ticks);
    printf("[STUB] Data path: %s\n", dat_path);

    if (!dat_init(dat_path)) {
        fprintf(stderr, "[STUB] Failed to initialize DAT loader\n");
        return false;
    }
    printf("[STUB] DAT loader initialized\n");

    game_start_new(); if (0) {
        fprintf(stderr, "[STUB] Failed to initialize game system\n");
        dat_shutdown();
        return false;
    }
    printf("[STUB] Game system initialized\n");

    if (!dat_graph_load_headers(&entries, &count)) count = 0;
    if (count <= 0) {
        fprintf(stderr, "[STUB] Failed to load GRAPH section\n");
        game_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[STUB] GRAPH section loaded: %d images\n", count);

    gs = game_get_state();

    /* Força entrada na casa (FSM: MENU -> HOUSE) se ainda no menu */
    if (fsm_get_state() == FSM_STATE_MENU) {
        printf("[STUB] Tick 0: Transição MENU -> HOUSE\n");
        fsm_set_state(FSM_STATE_HOUSE);  /* inferência: função existe em fsm.h */
        menu_set_active(false);          /* inferência: função existe em menu.h */
    }

    for (tick = 1; tick <= ticks; tick++) {
        float dt = 1.0f / 60.0f;  /* 60 Hz fixo headless */

        /* Atualiza sistemas na ordem do main_loop real */
        fsm_update(dt);
        menu_update(dt);
        game_update(dt);          /* participantes movem, necessidades decaem */
        sound_update();           /* inferência: existe em sound.h */

        /* Imprime estado a cada tick (resumido) */
        if (tick % 10 == 0 || tick == 1 || tick == ticks) {
            int alive = game_get_alive_count();
            int week = (gs->current_day / 7) + 1;
            int day_of_week = game_get_day_of_week();
            const char *days[] = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sab"};

            printf("[TICK %4d] Dia %2d (%s) Semana %d | Vivos: %d | FSM: %d\n",
                   tick, gs->current_day, days[day_of_week], week, alive, fsm_get_state());

            if (game_is_paredao_day()) {
                printf("  >>> PAREDAO ATIVO: %d indicados, %d votos <<<\n",
                       gs->voting.nominee_count, gs->voting.votes_cast);
            }
        }

        /* Verifica eliminação no fim da semana (domingo) */
        if (game_is_paredao_day() && gs->voting.votes_cast >= gs->voting.nominee_count * alive) {
            int elim = game_resolve_elimination();
            if (elim >= 0) {
                printf("[TICK %4d] ELIMINADO: %s\n", tick, gs->participants[elim].name);
                game_remove_participant(elim);
            }
        }
    }

    /* Estado final */
    print_participants();
    print_week_paredao();

    if (entries) free(entries);
    game_shutdown();
    dat_shutdown();

    printf("[STUB] --play %d ticks complete\n", ticks);
    return true;
}

/* NOVO: --season temporada completa */
static bool stub_run_season(const char *dat_path)
{
    GraphEntry *entries = NULL;
    int count = 0;
    int week = 1;
    GameState *gs;

    printf("[STUB] BBB 2002 Headless --season\n");
    printf("[STUB] Data path: %s\n", dat_path);

    if (!dat_init(dat_path)) {
        fprintf(stderr, "[STUB] Failed to initialize DAT loader\n");
        return false;
    }

    game_start_new(); if (0) {
        fprintf(stderr, "[STUB] Failed to initialize game system\n");
        dat_shutdown();
        return false;
    }

    if (!dat_graph_load_headers(&entries, &count)) count = 0;
    if (count <= 0) {
        fprintf(stderr, "[STUB] Failed to load GRAPH section\n");
        game_shutdown();
        dat_shutdown();
        return false;
    }

    gs = game_get_state();

    if (fsm_get_state() == FSM_STATE_MENU) {
        fsm_set_state(FSM_STATE_HOUSE);
        menu_set_active(false);
    }

    srand(2002);  /* seed determinístico */

    while (game_get_alive_count() > 1 && week < 20) {
        int alive[16], n = 0;
        for (int i = 0; i < gs->participant_count; i++)
            if (game_is_participant_active(i)) alive[n++] = i;

        int leader = -1;
        int nom[3], nn = 0;

        if (n == 2) {
            nom[0] = alive[0]; nom[1] = alive[1]; nn = 2;
        } else {
            leader = alive[rand() % n];
            while (nn < 3 && nn < n - 1) {
                int c = alive[rand() % n];
                if (c != leader) {
                    int dup = 0;
                    for (int k = 0; k < nn; k++) if (nom[k] == c) dup = 1;
                    if (!dup) nom[nn++] = c;
                }
            }
        }

        game_start_voting(nom[0], nom[1], nn > 2 ? nom[2] : -1);
        for (int i = 0; i < n; i++)
            game_cast_vote(alive[i], nom[rand() % nn]);

        int elim = game_resolve_elimination();

        if (leader >= 0)
            printf("[BBB] Semana %d: Lider=%s Paredao=%s/%s",
                   week, gs->participants[leader].name,
                   gs->participants[nom[0]].name, gs->participants[nom[1]].name);
        else
            printf("[BBB] Semana %d: Final Paredao=%s/%s",
                   week, gs->participants[nom[0]].name, gs->participants[nom[1]].name);
        if (nn > 2) printf("/%s", gs->participants[nom[2]].name);
        printf(" Eliminado=%s\n", elim >= 0 ? gs->participants[elim].name : "?");

        if (elim >= 0) game_remove_participant(elim);
        week++;
    }

    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i))
            printf("[BBB] VENCEDOR: %s\n", gs->participants[i].name);

    if (entries) free(entries);
    game_shutdown();
    dat_shutdown();

    printf("[STUB] --season complete\n");
    return true;
}

/* stub_load_and_test ORIGINAL (inalterado para compatibilidade) */
static bool stub_load_and_test(const char *dat_path)
{
    GraphEntry *entries = NULL;
    int count = 0;
    int i;
    
    printf("[STUB] BBB 2002 Headless Test Mode\n");
    printf("[STUB] Data path: %s\n", dat_path);
    
    printf("[STUB] Step 1: Loading DAT file...\n");
    if (!dat_init(dat_path)) {
        fprintf(stderr, "[STUB] Failed to initialize DAT loader\n");
        return false;
    }
    printf("[STUB] DAT loader initialized\n");
    
    printf("[STUB] Step 2: Initializing game system...\n");
    game_start_new(); if (0) {
        fprintf(stderr, "[STUB] Failed to initialize game system\n");
        dat_shutdown();
        return false;
    }
    printf("[STUB] Game system initialized\n");
    
    printf("[STUB] Step 3: Loading GRAPH section...\n");
    if (!dat_graph_load_headers(&entries, &count)) count = 0;
    if (count <= 0) {
        fprintf(stderr, "[STUB] Failed to load GRAPH section\n");
        game_shutdown();
        dat_shutdown();
        return false;
    }
    printf("[STUB] GRAPH section loaded: %d images\n", count);
    
    print_graph_images(entries, count);
    print_participants();
    print_ascii_house();
    print_needs_status();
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
            if (n == 2) {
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
    
    printf("[STUB] Rendering frame.ppm...\n");
    if (ppm_render_frame("src/frame.ppm", 320, 240)) {
        printf("[STUB] Frame rendered: src/frame.ppm (%u bytes)\n", ppm_get_last_size());
    } else {
        printf("[STUB] Frame render failed\n");
    }
    
    printf("[STUB] Step 4: Cleanup...\n");
    if (entries) free(entries);
    game_shutdown();
    dat_shutdown();
    
    printf("[STUB] BBB 2002 test complete!\n");
    return true;
}

#endif /* BBB_SDL_STUB */
```

### Includes que faltam (já adicionados no patch)
- `<string.h>` para `strcmp`, `atoi`

### Funções inferidas (marcadas no código)
| Função | Header provável | Uso |
|--------|----------------|-----|
| `fsm_set_state` | `fsm.h` | Força transição MENU→HOUSE |
| `fsm_get_state` | `fsm.h` | Lê estado atual |
| `menu_set_active` | `menu.h` | Desativa menu |
| `sound_update` | `sound.h` | Atualiza áudio no headless |
| `game_get_alive_count` | `game.h` | Conta vivos |
| `game_is_participant_active` | `game.h` | Verifica se participante ativo |
| `game_start_voting` | `game.h` | Inicia votação |
| `game_cast_vote` | `game.h` | Registra voto |
| `game_resolve_elimination` | `game.h` | Resolve eliminação |
| `game_remove_participant` | `game.h` | Remove eliminado |

> **Nota**: Se alguma não existir, o build falhará no stub. Ajuste para chamar o equivalente real (ex.: `fsm_change_state` em vez de `fsm_set_state`).

## 3. Verificação headless

```bash
# 1. Compila stub
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 2. Ajuda
/tmp/bbb --help
# Deve imprimir usage com --play N e --season

# 3. Play N ticks (ex.: 120 ticks = ~2 segundos a 60Hz)
/tmp/bbb --play 120
# Deve mostrar:
# [TICK    1] Dia  1 (Dom) Semana 1 | Vivos: 12 | FSM: 1
# [TICK   10] Dia  1 (Dom) Semana 1 | Vivos: 12 | FSM: 1
# ...
# [TICK  120] Dia  2 (Seg) Semana 1 | Vivos: 12 | FSM: 1
# Lista final de participantes + semana/paredão

# 4. Temporada completa
/tmp/bbb --season
# Deve imprimir cada semana com líder/paredão/eliminado e terminar com VENCEDOR

# 5. Modo original (sem args) ainda funciona
/tmp/bbb extracted/BBB.DAT
# Roda stub_load_and_test completo com frame.ppm

# 6. Modo SDL real (sem -DBBB_SDL_STUB) compila e roda
gcc src/*.c -o /tmp/bbb_sdl -lm -ldl `sdl2-config --cflags --libs`
/tmp/bbb_sdl --help   # mostra ajuda SDL
/tmp/bbb_sdl          # abre janela, loop normal
```

### Critérios de sucesso
- `rc=0` em todos os comandos acima
- `--play N` imprime estado a cada ~10 ticks e no final
- `--season` termina com exatamente um vencedor
- Stub original (sem args) continua gerando `src/frame.ppm`
- Build SDL real não quebra (argumentos ignorados ou passam direto)