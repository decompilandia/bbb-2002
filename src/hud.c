#include "hud.h"
#include "game.h"
#include "needs.h"
#include "window.h"
#include "font.h"
#include "artwork.h"
#include "daycycle.h"
#include "eventlog.h"
#include "relations.h"
#include "autonomy.h"
#include "rooms.h"
#include "house_view.h"
#include <stdio.h>
#include <string.h>

static bool initialized;
static const Needs *live_needs;
static int leader = -1, speed = 1;
static bool show_relations;
void hud_toggle_relations(void) { show_relations = !show_relations; }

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
             (int)(daycycle_get_time()/10+6)%24, (int)(daycycle_get_time()*6)%60);
    font_draw_text(text, 112, 8, 0xffff, 1);
    snprintf(text, sizeof text, "%s  |  %d na casa", phases[gs->current_phase < DAY_PHASE_COUNT ? gs->current_phase : 0], game_get_alive_count());
    font_draw_text(text, 112, 23, 0xbdf7, 1);
    font_draw_text("LIDER DA SEMANA", 441, 5, 0xbdf7, 1);
    const char *name = leader >= 0 && leader < gs->participant_count &&
                       game_is_participant_active(leader) ? gs->participants[leader].name : "A definir";
    font_draw_text(name, 441, 20, 0xff6a, 1);
    snprintf(text, sizeof text, gs->paused ? "PAUSADO" : "%dx  +/-", speed);
    font_draw_text(text, 320, 8, 0xff6a, 1);
    font_draw_text(house_view_overview() ? "M: voltar | clique: selecionar" : "M: casa | TAB: pessoa | setas", 274, 24, 0xbdf7, 1);

    artwork_region(27, 0, 0, 640, 128, 0, 368, 640, 112);
    window_draw_rect(115, 375, 196, 100, 0x0868);
    window_draw_rect(315, 375, 317, 100, 0x0868);
    font_draw_text("AO VIVO", 33, 451, 0xff6a, 1);
    if (selected >= 0) {
        Participant *p = &gs->participants[selected];
        window_draw_rect(120, 380, 35, 35, 0xff6a);
        artwork_portrait(selected%12, 121, 381, 33, 33);
        font_draw_text(p->name, 161, 381, 0xff6a, 1);
        font_draw_text(autonomy_activity_name(selected), 161, 398, 0xffff, 1);
        int friend = -1, rival = -1;
        for (int i = 0; i < gs->participant_count; i++) {
            if (i == selected || !game_is_participant_active(i)) continue;
            if (friend < 0 || relations_get_affinity(selected, i) > relations_get_affinity(selected, friend)) friend = i;
            if (rival < 0 || relations_get_affinity(selected, i) < relations_get_affinity(selected, rival)) rival = i;
        }
        if (friend >= 0 && rival >= 0) {
            snprintf(text, sizeof text, "+ %.8s %d / - %.8s %d", gs->participants[friend].name,
                     relations_get_affinity(selected, friend), gs->participants[rival].name,
                     relations_get_affinity(selected, rival));
            font_draw_text(text, 120, 416, 0xbdf7, 1);
        }
        const char *buttons[] = {"Comer", "Dormir", "Banho", "Papo", "Pisc."};
        for (int i = 0; i < 5; i++) {
            window_draw_rect(120+i*38, 431, 36, 15, 0x294b);
            font_draw_text(buttons[i], 121+i*38, 434, 0xffff, 1);
        }
        if (live_needs) {
            need_bar("Alimentacao", live_needs[selected].hunger, 379);
            need_bar("Descanso", live_needs[selected].sleep, 397);
            need_bar("Higiene", live_needs[selected].hygiene, 415);
            need_bar("Diversao", live_needs[selected].fun, 433);
        }
    }
    /* Latest event stays inside its own line, away from the need bars. */
    window_draw_rect(115, 449, 517, 29, 0x0868);
    const char *event = eventlog_get_text(eventlog_count()-2);
    snprintf(text, sizeof text, "%s", event ? event : "Clique no participante; chao: andar; C/D/B/T/A: ordens");
    if (font_measure_text(text) > 502) {
        size_t len = strlen(text);
        do {
            do { len--; } while (len && ((unsigned char)text[len] & 0xc0) == 0x80);
            text[len] = '\0';
        } while (len && font_measure_text(text) + font_measure_text("...") > 502);
        strcat(text, "...");
    }
    font_draw_text(text, 120, 450, 0xbdf7, 1);
    event = eventlog_get_text(eventlog_count()-1);
    snprintf(text, sizeof text, "%.78s", event ? event : "F5/F9: salvar/carregar | P: foto | ESC: menu");
    while (font_measure_text(text) > 500 && strlen(text)) text[strlen(text)-1] = 0;
    font_draw_text(text, 120, 465, 0xffff, 1);
    if (show_relations && selected >= 0) {
        window_draw_rect(150, 70, 340, 268, 0x0868);
        font_draw_text("RELACOES  (-100 a +100)   R: fechar", 166, 80, 0xff6a, 1);
        int row = 0;
        for (int i = 0; i < gs->participant_count; i++) {
            if (i == selected || !game_is_participant_active(i)) continue;
            snprintf(text, sizeof text, "%s  %+d  %s", gs->participants[i].name,
                     relations_get_affinity(selected, i), relations_are_allied(selected, i) ? "Alianca" : "");
            font_draw_text(text, 166, 106+row++*19, 0xffff, 1);
        }
    }
}
