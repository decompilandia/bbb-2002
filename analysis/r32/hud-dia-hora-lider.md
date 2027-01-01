# rodada 32 - hud-dia-hora-lider (beam)

TAREFA: HUD mostrando tambem hora/fase do daycycle, lider atual e emparedados, alem das barras de necessidades do selecionado. Entregue funcao de render complementar (sem reescrever hud.c inteiro) usando window/font.

---

```c
#include "hud.h"
#include "window.h"
#include "font.h"
#include "game.h"
#include "daycycle.h"

#include <stdio.h>
#include <string.h>

/* Adicione em src/hud.h:
 * void hud_render_complement(int selected);
 */

static void hud_complement_draw_text(int x, int y, const char *text, uint16_t color)
{
    if (!text || x < 0 || y < 0 || x >= WINDOW_WIDTH || y >= WINDOW_HEIGHT)
        return;

    size_t len = strlen(text);
    if (len == 0)
        return;

    int text_w = (int)len * FONT_GLYPH_WIDTH;
    if (text_w > WINDOW_WIDTH - x)
        text_w = WINDOW_WIDTH - x;
    if (text_w <= 0)
        return;

    int text_h = FONT_GLYPH_HEIGHT + 1;
    if (y + text_h > WINDOW_HEIGHT)
        text_h = WINDOW_HEIGHT - y;
    if (text_h <= 0)
        return;

    static uint8_t line_buf[WINDOW_WIDTH * (FONT_GLYPH_HEIGHT + 2)];
    size_t buf_size = (size_t)text_w * (size_t)text_h;
    memset(line_buf, 0, buf_size);

    font_render_text(text, line_buf, text_w, text_h, 0, 0, 255);

    for (int yy = 0; yy < text_h; yy++) {
        for (int xx = 0; xx < text_w; xx++) {
            if (line_buf[yy * text_w + xx])
                window_set_pixel(x + xx, y + yy, color);
        }
    }
}

void hud_render_complement(int selected)
{
    (void)selected;

    char line[256];

    float raw_time = daycycle_get_time();
    float hours = raw_time;
    if (raw_time >= 0.0f && raw_time <= 1.0f)
        hours = raw_time * 24.0f;
    else if (raw_time > 24.0f && raw_time <= 86400.0f)
        hours = raw_time / 3600.0f;

    if (hours < 0.0f)
        hours = 0.0f;
    if (hours > 24.0f)
        hours = 24.0f;

    int hour = (int)hours;
    int minute = (int)((hours - (float)hour) * 60.0f);
    if (minute > 59)
        minute = 59;

    DayPhase phase = daycycle_get_phase();
    const char *phase_name = game_get_phase_name(phase);
    int day = daycycle_get_day();

    snprintf(line, sizeof(line), "Dia %d  %s  %02d:%02d",
             day, phase_name ? phase_name : "-", hour, minute);
    hud_complement_draw_text(8, 4, line, HUD_TEXT_COLOR);

    GameState *gs = game_get_state();
    int leader_id = (gs != NULL) ? gs->active_participant_id : -1;
    Participant *leader = (leader_id >= 0) ? game_get_participant(leader_id) : NULL;

    if (leader != NULL)
        snprintf(line, sizeof(line), "Lider: %s", leader->name);
    else
        snprintf(line, sizeof(line), "Lider: -");
    hud_complement_draw_text(8, 16, line, HUD_TEXT_COLOR);

    char emparedados[256];
    if (game_is_voting_active() && gs != NULL && gs->voting.nominee_count > 0) {
        int pos = snprintf(emparedados, sizeof(emparedados), "Emparedados:");
        for (int i = 0; i < gs->voting.nominee_count && i < 3; i++) {
            Participant *nominee = game_get_participant(gs->voting.nominees[i]);
            pos += snprintf(emparedados + pos, sizeof(emparedados) - (size_t)pos,
                            "%s%s", (i == 0) ? " " : ", ",
                            nominee ? nominee->name : "?");
            if (pos >= (int)sizeof(emparedados))
                break;
        }
    } else {
        snprintf(emparedados, sizeof(emparedados), "Emparedados: -");
    }

    hud_complement_draw_text(230, 4, emparedados, HUD_TEXT_COLOR);
}
```

Cole a função ao final de `src/hud.c` e adicione o protótipo em `src/hud.h`.  
Init: após `game_init()`: `hud_init(); daycycle_init();`  
Update: no update do loop: `daycycle_update(dt);`  
Render: após `hud_render(selected);`: `hud_render_complement(selected);`  
Evento: mantenha a seleção de participante em `handle_event`; nenhuma mudança obrigatória.  
Shutdown: antes de `game_shutdown()`: `daycycle_shutdown(); hud_shutdown();`
