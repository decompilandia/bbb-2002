# rodada 32 - screenshot-tecla (beam)

TAREFA: screenshot PPM do frame atual ligado a tecla e a opcao CLI --screenshot [arquivo] headless (renderiza casa+HUD no framebuffer e salva), retornando rc0. Entregue integracao CLI+tecla.

---

Onde colar:
- init: `window_init(); screenshot_init(dir); house_render_init(); hud_init(); game_init(); game_start_new();`
- update: `game_update(dt);` e, se pedido, `take_screenshot(path);`
- render: `window_clear(0); house_render_frame(); hud_render(selected);`
- evento: `if (key == 's' || key == 'S') screenshot_requested = true;`
- shutdown: `game_shutdown(); hud_shutdown(); house_render_shutdown(); window_shutdown();`

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "window.h"
#include "screenshot.h"
#include "house_render.h"
#include "hud.h"
#include "game.h"

static int g_selected = 0;
static int g_screenshot_requested = 0;

static void render_frame(void)
{
    window_clear(0);
    house_render_frame();
    hud_render(g_selected);
}

static int take_screenshot(const char *path)
{
    render_frame();

    if (path && path[0] != '\0') {
        if (screenshot_capture_path(path)) {
            return 0;
        }
        if (window_present_ppm(path)) {
            return 0;
        }
        return 1;
    }

    GameState *gs = game_get_state();
    int day = gs ? gs->current_day : 0;
    int tick = gs ? gs->day_tick : 0;

    if (screenshot_capture(day, tick)) {
        return 0;
    }

    char fallback[512];
    snprintf(fallback, sizeof(fallback), "bbb_day%03d_tick%06d.ppm", day, tick);
    if (window_present_ppm(fallback)) {
        return 0;
    }
    return 1;
}

static void init_defaults(void)
{
    g_selected = 0;
    g_screenshot_requested = 0;
}

static int init_all(const char *directory)
{
    if (!window_init()) {
        return 0;
    }
    if (!screenshot_init(directory && directory[0] ? directory : SCREENSHOT_DEFAULT_DIR)) {
        window_shutdown();
        return 0;
    }
    if (!house_render_init()) {
        window_shutdown();
        return 0;
    }
    if (!hud_init()) {
        house_render_shutdown();
        window_shutdown();
        return 0;
    }
    if (!game_init()) {
        hud_shutdown();
        house_render_shutdown();
        window_shutdown();
        return 0;
    }
    game_start_new();

    GameState *gs = game_get_state();
    if (gs) {
        g_selected = gs->active_participant_id;
    }
    if (g_selected < 0) {
        g_selected = 0;
    }
    return 1;
}

static void shutdown_all(void)
{
    game_shutdown();
    hud_shutdown();
    house_render_shutdown();
    window_shutdown();
}

void handle_event(int key)
{
    if (key == 's' || key == 'S') {
        g_screenshot_requested = 1;
    }
}

void main_loop(void)
{
    int guard = 0;
    while (game_get_alive_count() > 1 && guard < 100000) {
        game_update(1.0f / 60.0f);
        render_frame();

        if (g_screenshot_requested) {
            take_screenshot(NULL);
            g_screenshot_requested = 0;
        }
        guard++;
    }
}

static void print_usage(const char *program)
{
    fprintf(stdout,
            "Uso: %s [--play] [--season] [--days N] [--selected ID] "
            "[--screenshot [arquivo]] [--outdir DIR]\n",
            program);
}

int main(int argc, char **argv)
{
    int play = 0;
    int season = 0;
    int screenshot = 0;
    int days = 1;
    int has_selected = 0;
    int selected = 0;
    char screenshot_path[4096];
    char output_dir[4096];

    screenshot_path[0] = '\0';
    output_dir[0] = '\0';
    init_defaults();

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--play") == 0) {
            play = 1;
        } else if (strcmp(argv[i], "--season") == 0) {
            season = 1;
        } else if (strcmp(argv[i], "--screenshot") == 0) {
            screenshot = 1;
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                snprintf(screenshot_path, sizeof(screenshot_path), "%s", argv[++i]);
            }
        } else if (strcmp(argv[i], "--days") == 0) {
            if (i + 1 < argc) {
                days = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "--selected") == 0) {
            if (i + 1 < argc) {
                selected = atoi(argv[++i]);
                has_selected = 1;
            }
        } else if (strcmp(argv[i], "--outdir") == 0) {
            if (i + 1 < argc) {
                snprintf(output_dir, sizeof(output_dir), "%s", argv[++i]);
            }
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    if (days < 1) {
        days = 1;
    }

    if (!init_all(output_dir)) {
        return 1;
    }

    if (has_selected) {
        g_selected = selected;
    }
    if (g_selected < 0) {
        g_selected = 0;
    }

    if (season) {
        int weeks = 0;
        while (game_get_alive_count() > 1 && weeks < 52) {
            game_simulate_week();
            render_frame();
            weeks++;
        }
    } else if (play) {
        int target_day = game_get_day() + days;
        int guard = 0;
        while (game_get_day() < target_day &&
               game_get_alive_count() > 1 &&
               guard < 1000000) {
            game_update(1.0f);
            render_frame();
            guard++;
        }
    }

    if (screenshot) {
        const char *path = screenshot_path[0] ? screenshot_path : NULL;
        int rc = take_screenshot(path);
        const char *last = screenshot_last_path();
        if (last && last[0]) {
            fprintf(stdout, "%s\n", last);
        }
        shutdown_all();
        return rc;
    }

    if (!play && !season) {
        main_loop();
    }

    shutdown_all();
    return 0;
}
```
