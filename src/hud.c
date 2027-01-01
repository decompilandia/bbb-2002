#include "hud.h"
#include <math.h>
#include "game.h"
#include "needs.h"
#include "window.h"
#include "font.h"
#include "artwork.h"
#include "daycycle.h"
#include "eventlog.h"
#include "relations.h"
#include "relations_status.h"
#include "roster.h"
#include "status_lines.h"
#include "autonomy.h"
#include "rooms.h"
#include "house_view.h"
#include "simulation.h"
#include "menu.h"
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

int hud_get_speed(void) { return speed; }

/* The 1:1 original HUD artwork is GRAPH image 27, 640x128, drawn in the
 * bottom 112 rows (y=368..480).  Its fixed columns are used below instead of
 * overdrawing the art with opaque panels. */
#define HUD_Y 368
#define HUD_SY(ay) (HUD_Y + ((ay) * 112) / 128)

const char *hud_day_name(int weekday) {
    if (weekday < 0 || weekday > 6) weekday = 0;
    return menu_get_string(301 + weekday); /* STRINGS 301..307 */
}

/* Original help strings for the five characteristics (355/357/359/361/363). */
const char *hud_need_label(int row) {
    static const int ids[5] = { 355, 357, 359, 361, 363 };
    if (row < 0 || row >= 5) return menu_get_string(350);
    return menu_get_string(ids[row]);
}

/* Portrait atlas raw 31 holds the 12 original faces in roster order. */
int hud_portrait_index(int selected) {
    return selected >= 0 && selected < 12 ? selected : -1;
}

const char *hud_status_label(bool paused) {
    return menu_get_string(paused ? 311 : 312); /* Jogo Pausado/Despausado */
}

static void fit_text(char *dst, size_t cap, const char *src, int max_width) {
    if (!dst || cap == 0) return;
    snprintf(dst, cap, "%s", src ? src : "");
    if (font_measure_text(dst) <= max_width) return;
    size_t len = strlen(dst);
    while (len > 0) {
        do { len--; } while (len && ((unsigned char)dst[len] & 0xc0) == 0x80);
        dst[len] = '\0';
        if (font_measure_text(dst) + font_measure_text("...") <= max_width) break;
    }
    snprintf(dst + len, cap - len, "...");
}

/* Five original characteristic slots: inner rects x=212..274, 13 px high. */
static void need_bar(float value, int row) {
    if (!isfinite(value) || value < 0) value = 0; /* NaN escapava dos clamps */
    if (value > 100) value = 100;
    int y = HUD_SY(20 + row * 22);
    int w = (int)(value * 63.0f / 100.0f);
    uint16_t color = value < 25 ? 0xfac8 : value < 50 ? 0xfe6a : 0x5e9a;
    if (w > 0) window_draw_rect(212, y, w, 11, color);
}

static void portrait_cell(int participant, int cell) {
    int portrait = hud_portrait_index(participant);
    if (portrait < 0) return;
    int col = cell % 6, row = cell / 6;
    int x = 285 + col * 37;
    int y = HUD_SY(32) + row * 35;
    artwork_portrait(portrait, x + 1, y + 1, 30, 29);
}

void hud_render(int selected) {
    GameState *gs = game_get_state();
    if (!initialized || !gs) return;

    int player = simulation_player();
    if (!(player >= 0 && player < gs->participant_count))
        player = selected;
    if (player < 0 || player >= gs->participant_count) {
        player = -1;
        for (int i = 0; i < gs->participant_count; i++)
            if (game_is_participant_active(i)) { player = i; break; }
    }

    char text[EVENTLOG_TEXT_MAX + 8];
    char fit[EVENTLOG_TEXT_MAX + 8];
    int weekday = game_get_day_of_week();
    int hour = (int)(daycycle_get_time() / 10 + 6) % 24;
    int minute = (int)(daycycle_get_time() * 6) % 60;

    /* Top status strip: STRING 300 "Dia", 301..307 weekday, 450 leader label,
     * 311/312 pause state.  Frente 14: the event line shows the last modal
     * message, which is always an original STRING (42/43/51..64/349..); the
     * free-form eventlog text is not rendered on screen. */
    window_draw_rect(0, 0, 640, 37, 0x0846);
    window_draw_rect(0, 36, 640, 2, 0x6c9b);
    snprintf(text, sizeof text, "%s %d", menu_get_string(300), gs->current_day);
    font_draw_text(text, 12, 8, 0xff6a, 2);
    snprintf(text, sizeof text, "%s  %02d:%02d", hud_day_name(weekday), hour, minute);
    font_draw_text(text, 112, 8, 0xffff, 1);
    const char *event = simulation_message();
    fit_text(fit, sizeof fit, event, 300);
    font_draw_text(fit, 112, 23, 0xbdf7, 1);
    snprintf(text, sizeof text, menu_get_string(450), "");
    font_draw_text(text, 441, 5, 0xbdf7, 1);
    const char *name = leader >= 0 && leader < gs->participant_count &&
                       game_is_participant_active(leader)
                       ? gs->participants[leader].name : "";
    font_draw_text(name, 441, 20, 0xff6a, 1);
    if (gs->paused)
        font_draw_text(hud_status_label(true), 320, 8, 0xff6a, 1);

    /* Bottom HUD: original GRAPH 27 background with dynamic columns. */
    artwork_region(27, 0, 0, 640, 128, 0, HUD_Y, 640, 112);

    /* Day box and duration bar under the logo. */
    snprintf(text, sizeof text, "%s %d", menu_get_string(300), gs->current_day);
    font_draw_text(text, 10, HUD_Y + 79, 0xffff, 1);
    float progress = daycycle_get_day_time() / 240.0f; /* DAY_SECONDS */
    if (progress < 0) progress = 0;
    if (progress > 1) progress = 1;
    int pw = (int)(progress * 59.0f);
    if (pw > 0) window_draw_rect(30, HUD_Y + 96, pw, 5, 0xff6a);

    /* Headers and buttons from the original string table. */
    font_draw_text(menu_get_string(309), 196, HUD_Y + 2, 0xbdf7, 1);
    font_draw_text(menu_get_string(310), 285, HUD_Y + 2, 0xbdf7, 1);
    font_draw_text(menu_get_string(349), 524, HUD_Y + 4, 0xffff, 1);
    font_draw_text(menu_get_string(350), 585, HUD_Y + 4, 0xffff, 1);

    if (player >= 0) {
        Participant *p = &gs->participants[player];
        int portrait = hud_portrait_index(player);
        if (portrait >= 0)
            artwork_portrait(portrait, 126, HUD_SY(5), 56, 56);
        snprintf(text, sizeof text, "%d%%", simulation_popularity(player));
        int pop_x = 188 - font_measure_text(text);
        fit_text(fit, sizeof fit, p->name, pop_x - 122 - 4);
        font_draw_text(fit, 122, HUD_SY(90), 0xff6a, 1);
        font_draw_text(text, pop_x, HUD_SY(90), 0x5e9a, 1);
        fit_text(fit, sizeof fit, menu_get_string(308), 72);
        font_draw_text(fit, 122, HUD_SY(103), 0x5e9a, 1);

        if (live_needs) {
            need_bar(live_needs[player].acceptance, 0);
            need_bar(live_needs[player].fun, 1);
            need_bar(live_needs[player].sleep, 2);
            need_bar(live_needs[player].hunger, 3);
            need_bar(live_needs[player].hygiene, 4);
        }

        int cell = 0;
        for (int i = 0; i < gs->participant_count && cell < 12; i++) {
            if (i == player || !game_is_participant_active(i)) continue;
            portrait_cell(i, cell++);
        }
    }

    if (show_relations && player >= 0) {
        window_draw_rect(150, 44, 340, 320, 0x0868);
        font_draw_text(menu_get_string(310), 166, 54, 0xff6a, 1);
        int row = 0;
        for (int i = 0; i < gs->participant_count; i++) {
            if (i == player || !game_is_participant_active(i)) continue;
            char rel[64];
            snprintf(rel, sizeof rel, menu_get_string(RELATIONS_STRING_RELACIONAMENTO), "",
                     relations_get_affinity(player, i));
            /* Frente 17: apaixonado/a (455/456) e brigados (458) pelo
             * modulo relations_status, genero do roster (frente 15). */
            int st = relations_pair_string_id(player, i,
                                              roster_is_female(i) != 0);
            if (st == RELATIONS_STRING_APAIXONADO || st == RELATIONS_STRING_APAIXONADA || st == RELATIONS_STRING_BRIGADOS)
                snprintf(text, sizeof text, "%s  %s  %s",
                         gs->participants[i].name, rel, menu_get_string(st));
            else
                snprintf(text, sizeof text, "%s  %s", gs->participants[i].name, rel);
            font_draw_text(text, 166, 80 + row++ * 19, 0xffff, 1);
        }
        /* Frente 17: linhas de status do jogador (STRINGS 459-464)
         * pelo modulo status_lines, a partir dos needs vivos. */
        if (live_needs) {
            StatusLines sl;
            int remain = (int)(240.0f - daycycle_get_day_time());
            status_lines_format(&sl, &live_needs[player], remain);
            for (int i = 0; i < STATUS_LINES_COUNT; i++)
                font_draw_text(sl.line[i], 166, 292 + i * 12, 0xbdf7, 1);
        }
    }
}
