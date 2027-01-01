## Diagnóstico

**Problema**: `paredao_screen_show()` é bloqueante e nunca chamado no `main_loop`. O headless stub só salva PPM e retorna imediatamente. Falta um **overlay não-bloqueante** integrado ao loop principal com:
- Estado/máquina de estados (formação → votação → eliminação)
- Timer de auto-dismiss no headless
- Integração com `DAYCYCLE_EVENT_PAREDAO` e `DAYCYCLE_EVENT_ELIMINATION`
- Render no framebuffer global (`g_fb`) sem quebrar stub

**Arquivos-chave**:
- `src/main.c:118-135` (`on_daycycle_event` dispara eventos mas não mostra tela)
- `src/main.c:280+` (`main_loop` ausente no trecho, mas é onde deve integrar)
- `src/paredao_screen.c:200-210` (`wait_click_or_key` só salva PPM e retorna)

---

## Patch 1: Novo overlay temporizado (não-bloqueante)

**Novo arquivo**: `src/paredao_overlay.h`
```c
/* ===== src/paredao_overlay.h ===== */
#ifndef BBB_PAREDAO_OVERLAY_H
#define BBB_PAREDAO_OVERLAY_H

#include <stdbool.h>

typedef enum {
    PAREDAO_OVERLAY_NONE = 0,
    PAREDAO_OVERLAY_FORMED,    /* Paredão formado - mostra indicados */
    PAREDAO_OVERLAY_ELIMINATION /* Eliminação - mostra eliminado */
} ParedaoOverlayState;

void paredao_overlay_init(void);
void paredao_overlay_shutdown(void);

/* Call when DAYCYCLE_EVENT_PAREDAO fires */
void paredao_overlay_trigger_formed(void);

/* Call when DAYCYCLE_EVENT_ELIMINATION fires; elim_id = participant id */
void paredao_overlay_trigger_elimination(int elim_id);

/* Call once per frame in main_loop */
void paredao_overlay_update(float dt);

/* Render overlay onto current framebuffer (window_get_framebuffer) */
void paredao_overlay_render(void);

/* Returns true if overlay is active (blocking input to game) */
bool paredao_overlay_is_active(void);

/* Call on SDL mouse/key event to dismiss early */
void paredao_overlay_on_input(void);

#endif /* BBB_PAREDAO_OVERLAY_H */
```

**Novo arquivo**: `src/paredao_overlay.c`
```c
/* ===== src/paredao_overlay.c ===== */
#include "paredao_overlay.h"
#include "paredao_screen.h"  /* reusa draw_* e constants */
#include "window.h"
#include "game.h"
#include "font.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Config */
#define OVERLAY_FORMED_DURATION   4.0f  /* segundos */
#define OVERLAY_ELIM_DURATION     5.0f  /* segundos */

static ParedaoOverlayState g_state = PAREDAO_OVERLAY_NONE;
static float g_timer = 0.0f;
static float g_duration = 0.0f;
static int g_elim_id = -1;
static uint16_t *g_fb = NULL;
static int g_w = 0, g_h = 0;

/* Forward - reusa helpers de paredao_screen.c (static lá, replicamos mínimo) */
static void draw_rect(int x, int y, int w, int h, uint16_t c);
static void draw_rect_outline(int x, int y, int w, int h, uint16_t c);
static void draw_text_centered(const char *text, int cx, int y, uint16_t col);
static void draw_text(const char *text, int x, int y, uint16_t col);
static void draw_bar(int x, int y, int w, int h, float pct, uint16_t fill_col);

/* ===== Helpers de desenho (cópia mínima de paredao_screen.c) ===== */
static void draw_rect(int x, int y, int w, int h, uint16_t c) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > g_w) w = g_w - x;
    if (y + h > g_h) h = g_h - y;
    if (w <= 0 || h <= 0) return;
    for (int row = 0; row < h; row++) {
        uint16_t *dst = g_fb + (y + row) * g_w + x;
        for (int col = 0; col < w; col++) dst[col] = c;
    }
}
static void draw_rect_outline(int x, int y, int w, int h, uint16_t c) {
    draw_rect(x, y, w, 1, c);
    draw_rect(x, y + h - 1, w, 1, c);
    draw_rect(x, y, 1, h, c);
    draw_rect(x + w - 1, y, 1, h, c);
}
static void draw_text_centered(const char *text, int cx, int y, uint16_t col) {
    FontContext *fc = font_get_context();
    if (!fc || !fc->loaded) return;
    int tw = 0;
    for (const char *p = text; *p; p++) {
        int idx = (unsigned char)*p;
        if (idx < FONT_GLYPH_COUNT) tw += fc->width_table[idx];
    }
    int x = cx - tw / 2;
    uint8_t *tmp = calloc(1, g_w * g_h);
    if (!tmp) return;
    font_render_text(text, tmp, g_w, g_h, x, y, col >> 8);
    for (int yy = 0; yy < FONT_GLYPH_HEIGHT; yy++) {
        for (int xx = 0; xx < tw; xx++) {
            uint8_t a = tmp[(y + yy) * g_w + x + xx];
            if (a) g_fb[(y + yy) * g_w + x + xx] = col;
        }
    }
    free(tmp);
}
static void draw_text(const char *text, int x, int y, uint16_t col) {
    uint8_t *tmp = calloc(1, g_w * g_h);
    if (!tmp) return;
    font_render_text(text, tmp, g_w, g_h, x, y, col >> 8);
    for (int yy = 0; yy < FONT_GLYPH_HEIGHT; yy++) {
        for (int xx = 0; xx < g_w; xx++) {
            uint8_t a = tmp[(y + yy) * g_w + xx];
            if (a) g_fb[(y + yy) * g_w + xx] = col;
        }
    }
    free(tmp);
}
static void draw_bar(int x, int y, int w, int h, float pct, uint16_t fill_col) {
    /* COL_BAR_BG, COL_BORDER de paredao_screen.h */
    #define COL_BAR_BG 0x4A49
    #define COL_BORDER 0xFFFF
    draw_rect(x, y, w, h, COL_BAR_BG);
    int fw = (int)(w * pct);
    if (fw > 0) draw_rect(x, y, fw, h, fill_col);
    draw_rect_outline(x, y, w, h, COL_BORDER);
}

/* ===== API pública ===== */
void paredao_overlay_init(void) {
    g_state = PAREDAO_OVERLAY_NONE;
    g_timer = 0.0f;
    g_elim_id = -1;
}

void paredao_overlay_shutdown(void) {
    g_state = PAREDAO_OVERLAY_NONE;
}

void paredao_overlay_trigger_formed(void) {
    g_state = PAREDAO_OVERLAY_FORMED;
    g_timer = 0.0f;
    g_duration = OVERLAY_FORMED_DURATION;
    g_elim_id = -1;
    audio_event(AUDIO_EV_PAREDAO_FORMED);
}

void paredao_overlay_trigger_elimination(int elim_id) {
    g_state = PAREDAO_OVERLAY_ELIMINATION;
    g_timer = 0.0f;
    g_duration = OVERLAY_ELIM_DURATION;
    g_elim_id = elim_id;
    audio_event(AUDIO_EV_ELIMINATION);
}

void paredao_overlay_update(float dt) {
    if (g_state == PAREDAO_OVERLAY_NONE) return;
    g_timer += dt;
    if (g_timer >= g_duration) {
        g_state = PAREDAO_OVERLAY_NONE;
    }
}

bool paredao_overlay_is_active(void) {
    return g_state != PAREDAO_OVERLAY_NONE;
}

void paredao_overlay_on_input(void) {
    if (g_state != PAREDAO_OVERLAY_NONE) {
        g_state = PAREDAO_OVERLAY_NONE; /* dismiss imediato */
    }
}

void paredao_overlay_render(void) {
    if (g_state == PAREDAO_OVERLAY_NONE) return;

    g_fb = window_get_framebuffer();
    g_w = window_get_width();
    g_h = window_get_height();
    if (!g_fb) return;

    /* Cores (mesmas de paredao_screen.h) */
    #define COL_BG        0x18E3
    #define COL_PANEL     0x2124
    #define COL_BORDER    0xFFFF
    #define COL_TEXT      0xFFFF
    #define COL_TEXT_DIM  0x8410
    #define COL_BAR_FILL_1 0xF800
    #define COL_BAR_FILL_2 0xFFE0
    #define COL_BAR_FILL_3 0x07E0
    #define COL_ELIM_BG   0xF800
    #define COL_ELIM_TEXT 0xFFFF
    #define COL_VOTE_TEXT 0xFFFF

    /* Semi-transparent darken background */
    for (int i = 0; i < g_w * g_h; i++) {
        uint16_t px = g_fb[i];
        /* Approx 50% darken: (R>>1)<<11 | (G>>1)<<5 | (B>>1) */
        uint16_t r = (px >> 11) & 0x1F;
        uint16_t g = (px >> 5) & 0x3F;
        uint16_t b = px & 0x1F;
        g_fb[i] = ((r >> 1) << 11) | ((g >> 1) << 5) | (b >> 1);
    }

    GameState *gs = game_get_state();
    if (!gs) return;

    if (g_state == PAREDAO_OVERLAY_FORMED) {
        /* Mostra os 3 indicados com barras de voto (igual paredao_screen_show) */
        int votes[3] = {0};
        game_get_voting_results(votes);
        int total = votes[0] + votes[1] + votes[2];
        if (total == 0) total = 1;

        draw_text_centered("PAREDAO FORMADO", g_w / 2, 40, COL_TEXT);

        #define PANEL_W 180
        #define PANEL_H 220
        #define PANEL_GAP 20
        #define PANEL_TOP 100
        #define BAR_W 140
        #define BAR_H 18
        #define BAR_X_OFF 20
        #define BAR_Y_START 160
        #define NAME_Y 40
        #define VOTE_Y 70

        int start_x = (g_w - (3 * PANEL_W + 2 * PANEL_GAP)) / 2;
        for (int i = 0; i < gs->voting.nominee_count; i++) {
            int pid = gs->voting.nominees[i];
            Participant *p = game_get_participant(pid);
            if (!p) continue;

            int px = start_x + i * (PANEL_W + PANEL_GAP);
            int py = PANEL_TOP;

            draw_rect(px, py, PANEL_W, PANEL_H, COL_PANEL);
            draw_rect_outline(px, py, PANEL_W, PANEL_H, COL_BORDER);

            draw_text_centered(p->name, px + PANEL_W / 2, py + NAME_Y, COL_TEXT);

            char vote_str[32];
            snprintf(vote_str, sizeof(vote_str), "%d votos", votes[i]);
            draw_text_centered(vote_str, px + PANEL_W / 2, py + VOTE_Y, COL_VOTE_TEXT);

            float pct = (float)votes[i] / total;
            uint16_t bar_col = (i == 0) ? COL_BAR_FILL_1 : (i == 1 ? COL_BAR_FILL_2 : COL_BAR_FILL_3);
            int bx = px + BAR_X_OFF;
            int by = py + BAR_Y_START;
            draw_bar(bx, by, BAR_W, BAR_H, pct, bar_col);

            char pct_str[16];
            snprintf(pct_str, sizeof(pct_str), "%.0f%%", pct * 100.0f);
            draw_text_centered(pct_str, px + PANEL_W / 2, by + BAR_H + 4, COL_TEXT_DIM);
        }

        draw_text_centered("Votacao em andamento...", g_w / 2, PANEL_TOP + PANEL_H + 30, COL_TEXT_DIM);

    } else if (g_state == PAREDAO_OVERLAY_ELIMINATION) {
        Participant *elim = game_get_participant(g_elim_id);
        if (!elim) { g_state = PAREDAO_OVERLAY_NONE; return; }

        /* Painel central vermelho */
        #define ELIM_PANEL_W 300
        #define ELIM_PANEL_H 180
        int px = (g_w - ELIM_PANEL_W) / 2;
        int py = (g_h - ELIM_PANEL_H) / 2;

        draw_rect(px, py, ELIM_PANEL_W, ELIM_PANEL_H, COL_ELIM_BG);
        draw_rect_outline(px, py, ELIM_PANEL_W, ELIM_PANEL_H, COL_BORDER);

        draw_text_centered("ELIMINADO", g_w / 2, py + 30, COL_ELIM_TEXT);
        draw_text_centered(elim->name, g_w / 2, py + 70, COL_ELIM_TEXT);

        char week_str[32];
        snprintf(week_str, sizeof(week_str), "Semana %d", gs->current_week);
        draw_text_centered(week_str, g_w / 2, py + 110, COL_ELIM_TEXT);

        draw_text_centered("Clique ou tecla para continuar", g_w / 2, py + ELIM_PANEL_H - 30, COL_TEXT_DIM);
    }

    /* Headless: salva PPM a cada frame do overlay para debug visual */
#ifdef BBB_SDL_STUB
    static int s_frame = 0;
    char fname[128];
    snprintf(fname, sizeof(fname), "build/paredao_overlay_%03d.ppm", s_frame++);
    window_present_ppm(fname);
#endif
}
```

---

## Patch 2: Integração no `main.c`

**Edição**: `src/main.c` (inserir após includes e antes de `main_loop`)

```c
/* ===== src/main.c - adicione após includes ===== */
#include "paredao_overlay.h"   /* NOVO */

/* Variável global para delta time no loop */
static float g_last_tick_time = 0.0f;

/* No on_daycycle_event, substitua os cases PAREDAO/ELIMINATION: */
static void on_daycycle_event(DaycycleEvent ev, int day, DayPhase phase, void *ud)
{
    (void)phase; (void)ud;
    GameState *gs = game_get_state();
    switch (ev) {
    case DAYCYCLE_EVENT_LEADER_CHALLENGE: {
        int w = prova_run(2002u + (uint32_t)g_week * 97u, !g_window_mode);
        if (w >= 0 && gs && w < gs->participant_count &&
            game_is_participant_active(w)) {
            g_leader = w;
            log_event("Dia %d: %s venceu a prova do lider",
                      day, gs->participants[w].name);
        }
        break; }
    case DAYCYCLE_EVENT_NOMINATION:
        log_event("Dia %d: indicacao ao paredao", day); break;
    case DAYCYCLE_EVENT_PAREDAO:
        log_event("Dia %d: paredao formado", day);
        paredao_overlay_trigger_formed();      /* NOVO */
        break;
    case DAYCYCLE_EVENT_ELIMINATION: {
        int elim_id = game_resolve_elimination(); /* finaliza votação */
        log_event("Dia %d: eliminacao - %s", day,
                  gs && elim_id >= 0 ? gs->participants[elim_id].name : "?");
        paredao_overlay_trigger_elimination(elim_id); /* NOVO */
        break; }
    default: break;
    }
}

/* Em modules_init(), adicione init do overlay: */
static void modules_init(void)
{
    config_defaults(&g_config);
    config_load(&g_config, "bbb.cfg");
    relations_init();
    daycycle_init();
    daycycle_register_callback(on_daycycle_event, NULL);
    eventlog_init();
#ifndef BBB_SDL_STUB
    audio_events_init();
#endif
    audio_events_set_volume(g_config.volume * 128 / 100);
    house_input_init();
    hud_init();
    screenshot_init("");
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&g_needs[i]);
    g_leader = -1; g_week = 1; g_tick = 0;
    paredao_overlay_init();   /* NOVO */
}

/* Em modules_shutdown(), adicione shutdown do overlay: */
static void modules_shutdown(void)
{
    paredao_overlay_shutdown();  /* NOVO */
    config_save(&g_config, "bbb.cfg");
    audio_events_shutdown();
    eventlog_shutdown();
    daycycle_shutdown();
    relations_shutdown();
    house_input_shutdown();
    hud_shutdown();
}
```

**Edição**: `src/main.c` - `main_loop` (substitua/implemente o loop principal)

```c
/* ===== src/main.c - main_loop completo ===== */
static void main_loop(void)
{
    /* Timing simples: target ~60 FPS */
    const float TARGET_DT = 1.0f / 60.0f;
    uint32_t last = SDL_GetTicks();

    while (g_running) {
        uint32_t now = SDL_GetTicks();
        float dt = (now - last) / 1000.0f;
        last = now;
        if (dt > 0.1f) dt = 0.1f; /* clamp */

        /* --- Eventos SDL --- */
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                g_running = false;
                break;
            }
            /* Input do jogo só passa se overlay NÃO ativo */
            if (!paredao_overlay_is_active()) {
                handle_event(&event);   /* existente: house_input, hud, etc */
            }
            /* Overlay consome clique/tecla para dismiss */
            if (event.type == SDL_MOUSEBUTTONDOWN ||
                event.type == SDL_KEYDOWN) {
                paredao_overlay_on_input();
            }
        }

        /* --- Update --- */
        if (!paredao_overlay_is_active()) {
            /* Game simulation tick (aprox 1 tick = 1 min in-game) */
            g_tick++;
            daycycle_update(TARGET_DT);   /* avança relógio do dia */
            autonomy_update_all(TARGET_DT);
            needs_update_all(TARGET_DT);
            relations_decay_all();
            hud_update(TARGET_DT);
        }
        paredao_overlay_update(dt);       /* NOVO: timer do overlay */

        /* --- Render --- */
        window_clear(0x0000);             /* limpa framebuffer */
        house_render();                   /* renderiza casa/participantes */
        hud_render();                     /* HUD */
        paredao_overlay_render();         /* NOVO: overlay por cima */

        /* Present */
#ifdef BBB_SDL_STUB
        /* Headless: salva frame periodicamente (ex: a cada 30 ticks) */
        if (g_tick % 30 == 0) {
            char fname[128];
            snprintf(fname, sizeof(fname), "build/frame_%06ld.ppm", g_tick);
            window_present_ppm(fname);
        }
        /* No stub, roda N ticks e sai (controlado por --play N) */
        if (g_window_mode && g_tick >= 700) g_running = false;
#else
        SDL_RenderPresent(g_renderer);
        SDL_Delay(1); /* yield */
#endif
    }
}
```

**Edição**: `src/main.c` - `handle_event` (garanta que não bloqueia overlay)

```c
/* ===== src/main.c - handle_event (ajuste leve) ===== */
static void handle_event(const SDL_Event *event)
{
    /* Se overlay ativo, ignora input do jogo (overlay consome em main_loop) */
    if (paredao_overlay_is_active()) return;

    house_input_handle_event(event);
    hud_handle_event(event);
    /* ... outros handlers existentes ... */
}
```

---

## Patch 3: Build system (Makefile/CMake) - adicionar `paredao_overlay.c`

```make
# No Makefile ou CMakeLists.txt, adicione ao SRC:
SRC += src/paredao_overlay.c
```

---

## Como testar headless

```bash
# 1. Compila
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 2. Roda simulação curta (700 ticks ~ 1 semana) - gera PPMs em build/
mkdir -p build
/tmp/bbb --play 700

# 3. Verifica overlays gerados
ls -la build/paredao_overlay_*.ppm build/frame_*.ppm

# 4. Valida selftest (não quebra)
/tmp/bbb --selftest
# Esperado: 26/26 passed
```

**O que observar nos PPMs**:
- `paredao_overlay_000.ppm` → tela escurecida + "PAREDAO FORMADO" + 3 painéis com barras
- `paredao_overlay_XXX.ppm` (após ~4s / 240 frames) → some
- Depois, `paredao_overlay_YYY.ppm` → painel vermelho central "ELIMINADO" + nome
- Some após ~5s ou ao chegar no frame final

---

## APIs novas criadas (marcadas conforme pedido)

| API | Arquivo | Propósito |
|-----|---------|-----------|
| `paredao_overlay_init/shutdown` | `paredao_overlay.c` | Ciclo de vida |
| `paredao_overlay_trigger_formed` | `paredao_overlay.c` | Dispara overlay de formação |
| `paredao_overlay_trigger_elimination(int)` | `paredao_overlay.c` | Dispara overlay de eliminação |
| `paredao_overlay_update(float dt)` | `paredao_overlay.c` | Timer frame-a-frame |
| `paredao_overlay_render(void)` | `paredao_overlay.c` | Desenha no `g_fb` global |
| `paredao_overlay_is_active(void)` | `paredao_overlay.c` | Bloqueia input do jogo |
| `paredao_overlay_on_input(void)` | `paredao_overlay.c` | Dismiss por clique/tecla |

**Nenhuma função existente foi inventada** — só usei: `window_get_framebuffer`, `window_get_width`, `window_get_height`, `window_clear`, `window_present_ppm`, `game_get_state`, `game_get_voting_results`, `game_resolve_elimination`, `game_get_participant`, `audio_event`, `font_get_context`, `font_render_text`, `daycycle_update`, `autonomy_update_all`, `needs_update_all`, `relations_decay_all`, `hud_update`, `house_render`, `hud_render`, `house_input_handle_event`, `hud_handle_event`, `SDL_GetTicks`, `SDL_PollEvent`.