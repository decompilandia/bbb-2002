#include "hud.h"
#include "game.h"
#include "needs.h"
#include "window.h"
#include "font.h"
#include "artwork.h"
#include "daycycle.h"
#include "eventlog.h"
#include <stdio.h>
#include <string.h>

static bool initialized;
static const Needs *live_needs;
static int leader = -1, speed = 1;

bool hud_init(void) { initialized = window_init(); return initialized; }
void hud_shutdown(void) { initialized = false; live_needs = NULL; }
void hud_set_status(const Needs *needs, int leader_id, int game_speed) {
    live_needs = needs; leader = leader_id; speed = game_speed;
}

static void need_bar(const char *label, float value, int y) {
    if (value < 0) value = 0;
    if (value > 100) value = 100;
    font_draw_text(label, 320, y, 0xffff, 1);
    window_draw_rect(397, y, 162, 12, 0x8cdb);
    window_draw_rect(398, y+1, 160, 10, 0x0845);
    uint16_t color = value < 25 ? 0xfac8 : value < 50 ? 0xfe6a : 0x5e9a;
    window_draw_rect(398, y+1, (int)(value*1.6f), 10, color);
    char num[12]; snprintf(num, sizeof num, "%d%%", (int)value);
    font_draw_text(num, 567, y+1, 0xffff, 1);
}

void hud_render(int selected) {
    GameState *gs = game_get_state();
    if (!initialized || !gs) return;
    if (selected < 0 || selected >= gs->participant_count ||
        !game_is_participant_active(selected)) selected = gs->active_participant_id;
    if (selected < 0 || selected >= gs->participant_count ||
        !game_is_participant_active(selected)) {
        selected = -1;
        for (int i = 0; i < gs->participant_count; i++)
            if (game_is_participant_active(i)) { selected = i; break; }
    }
    window_draw_rect(0, 0, 640, 37, 0x0846);
    window_draw_rect(0, 36, 640, 2, 0x6c9b);
    char text[EVENTLOG_TEXT_MAX + 4];
    static const char *days[] = {"Domingo", "Segunda", "Terca", "Quarta", "Quinta", "Sexta", "Sabado"};
    static const char *phases[] = {"Manha", "Tarde", "Entardecer", "Noite", "Eliminacao"};
    snprintf(text, sizeof text, "DIA %02d", gs->current_day);
    font_draw_text(text, 12, 8, 0xff6a, 2);
    snprintf(text, sizeof text, "%s  %02d:%02d", days[game_get_day_of_week()],
             (int)(daycycle_get_time()*24)%24, (int)(daycycle_get_time()*1440)%60);
    font_draw_text(text, 112, 8, 0xffff, 1);
    snprintf(text, sizeof text, "%s  |  %d na casa", phases[gs->current_phase < DAY_PHASE_COUNT ? gs->current_phase : 0], game_get_alive_count());
    font_draw_text(text, 112, 23, 0xbdf7, 1);
    font_draw_text("LIDER DA SEMANA", 441, 5, 0xbdf7, 1);
    const char *name = leader >= 0 && leader < gs->participant_count &&
                       game_is_participant_active(leader) ? gs->participants[leader].name : "A definir";
    font_draw_text(name, 441, 20, 0xff6a, 1);
    if (gs->paused) font_draw_text("PAUSADO", 296, 12, 0xff6a, 2);

    artwork_region(27, 0, 0, 640, 128, 0, 368, 640, 112);
    window_draw_rect(115, 375, 196, 100, 0x0868);
    window_draw_rect(315, 375, 317, 100, 0x0868);
    font_draw_text("AO VIVO", 33, 451, 0xff6a, 1);
    if (selected >= 0) {
        Participant *p = &gs->participants[selected];
        window_draw_rect(120, 380, 58, 58, 0xff6a);
        artwork_portrait(selected%12, 121, 381, 56, 56);
        font_draw_text(p->name, 186, 381, 0xff6a, 1);
        font_draw_text(p->state == PARTICIPANT_STATE_WALKING ? "Caminhando" :
                       p->state == PARTICIPANT_STATE_TALKING ? "Conversando" : "Na casa",
                       186, 401, 0xffff, 1);
        snprintf(text, sizeof text, "Velocidade %dx", speed);
        font_draw_text(text, 186, 421, 0xbdf7, 1);
        if (live_needs) {
            need_bar("Alimentacao", live_needs[selected].hunger, 379);
            need_bar("Descanso", live_needs[selected].sleep, 397);
            need_bar("Higiene", live_needs[selected].hygiene, 415);
            need_bar("Diversao", live_needs[selected].fun, 433);
        }
    }
    /* Latest event stays inside its own line, away from the need bars. */
    window_draw_rect(115, 449, 517, 29, 0x0868);
    const char *event = eventlog_get_text(eventlog_count()-1);
    snprintf(text, sizeof text, "%s", event ? event : "Selecione e clique para caminhar");
    if (font_measure_text(text) > 502) {
        size_t len = strlen(text);
        do {
            do { len--; } while (len && ((unsigned char)text[len] & 0xc0) == 0x80);
            text[len] = '\0';
        } while (len && font_measure_text(text) + font_measure_text("...") > 502);
        strcat(text, "...");
    }
    font_draw_text(text, 120, 450, 0xbdf7, 1);
    font_draw_text("ESPACO: pausa   F5/F9: salvar/carregar   P: foto", 120, 465, 0xffff, 1);
    font_draw_text("100% = bem", 562, 465, 0xbdf7, 1);
}
