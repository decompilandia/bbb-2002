#include "paredao_screen.h"
#include "simulation.h"
#include "game.h"
#include "prova.h"
#include "window.h"
#include "font.h"
#include "artwork.h"
#include <stdio.h>
static void center(const char *text, int y, unsigned color, int scale) {
    font_draw_text(text, 320-font_measure_text(text)*scale/2, y, color, scale);
}
void paredao_screen_render(void) {
    SimulationScreen screen = simulation_screen();
    if (screen == SIM_HOUSE) return;
    GameState *g = game_get_state();
    window_clear(0x0846);
    artwork_region(2, 0, 0, 640, 480, 0, 0, 640, 480);
    window_draw_rect(16, 22, 608, 426, 0x0868);
    const char *title = screen == SIM_PROVA ? "PROVA DO LIDER" :
        screen == SIM_NOMINATION ? "INDICACAO DO LIDER" :
        screen == SIM_WINNER ? "CAMPEAO BBB 2002" :
        screen == SIM_RESULT ? "RESULTADO DO PAREDAO" : "PAREDAO - VOTACAO";
    center(title, 38, 0xff6a, 2);
    if (screen == SIM_PAREDAO || screen == SIM_RESULT) {
        int votes[3] = {0}; game_get_voting_results(votes);
        int count = g->voting.nominee_count, total = 0;
        for (int i = 0; i < count; i++) total += votes[i];
        int width = 180, gap = 16, left = (640-(count*width+(count-1)*gap))/2;
        for (int i = 0; i < count; i++) {
            int id = g->voting.nominees[i], x = left+i*(width+gap);
            bool eliminated = screen == SIM_RESULT && id == simulation_eliminated();
            window_draw_rect(x, 95, width, 258, eliminated ? 0x800a : 0x10c7);
            artwork_portrait(id%12, x+40, 112, 100, 100);
            const char *name = g->participants[id].name;
            font_draw_text(name, x+(width-font_measure_text(name))/2, 229, 0xffff, 1);
            char text[64];
            snprintf(text, sizeof text, "%d votos - %d%%", votes[i], total ? votes[i]*100/total : 0);
            font_draw_text(text, x+18, 258, 0xbdf7, 1);
            window_draw_rect(x+18, 282, 144, 12, 0x318a);
            window_draw_rect(x+18, 282, total ? 144*votes[i]/total : 0, 12, 0xff6a);
            snprintf(text, sizeof text, eliminated ? "ELIMINADO" : screen == SIM_RESULT ? "CONTINUA" : "[%d] Votar", i+1);
            font_draw_text(text, x+40, 322, eliminated ? 0xfd30 : 0xffff, 1);
        }
        center(screen == SIM_PAREDAO ? "1/2/3: um voto extra do publico nesta semana" : simulation_message(), 377, 0xffff, 1);
    } else {
        int id = screen == SIM_WINNER ? simulation_winner() : simulation_leader();
        if (id >= 0) artwork_portrait(id%12, 260, 108, 120, 120);
        center(simulation_message(), 250, 0xffff, 1);
        if (screen == SIM_PROVA) {
            const ProvaContext *p = prova_get_context();
            /* Show actual scores so care and social needs have visible stakes. */
            for (int i = 0; i < p->participant_count && i < 12; i++) {
                char line[80]; snprintf(line, sizeof line, "%s: %d", p->entries[i].name, p->entries[i].score);
                font_draw_text(line, 65+(i/6)*270, 283+(i%6)*18, 0xbdf7, 1);
            }
        } else if (screen == SIM_WINNER) center("Ultimo participante na casa. Temporada encerrada!", 306, 0xff6a, 1);
        else center("A casa completa o paredao no dia 7, ao entardecer.", 310, 0xbdf7, 1);
    }
    center(screen == SIM_WINNER ? "Enter: nova temporada   |   ESC: menu   |   P: foto" :
           "Enter ou clique: continuar   |   P: foto   |   ESC: menu", 424, 0xffff, 1);
}
int paredao_screen_show(void) { paredao_screen_render(); return simulation_eliminated(); }
