/* Integration checks against real DAT assets. Run with make visual-test. */
#include "dat.h"
#include "window.h"
#include "artwork.h"
#include "font.h"
#include "menu.h"
#include "game.h"
#include "house_render.h"
#include "house_view.h"
#include "house_input.h"
#include "hud.h"
#include "needs.h"
#include "daycycle.h"
#include "save.h"
#include "simulation.h"
#include "paredao_screen.h"
#include "eventlog.h"
#include "relations.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    char *path = realpath("extracted/BBB.DAT", NULL);
    char temp[] = "/tmp/bbb-visual-XXXXXX";
    assert(path && mkdtemp(temp) && chdir(temp) == 0);
    assert(dat_init(path)); free(path);
    assert(dat_graph_get_count() == 48);
    for (int i = 0; i < 13416; i++) {
        uint16_t w = 0, h = 0;
        uint16_t *pixels = dat_graph_load_packed(i, &w, &h);
        if (!pixels) fprintf(stderr, "Failed decoding packed sprite %d\n", i);
        assert(pixels && w > 0 && h > 0); free(pixels);
    }
    assert(!dat_graph_load_packed(-1, NULL, NULL));
    assert(!dat_graph_load_packed(13416, NULL, NULL));
    assert(window_init() && font_init() && font_load());
    uint8_t glyph[9*11] = {0};
    assert(font_render_glyph(0, glyph, 9, 11, 0, 0, 255) > 0);
    for (int i = 0; i < 99; i++) assert(glyph[i] == 0);
    assert(font_render_glyph('A'-32, glyph, 9, 11, 0, 0, 255) > 0);
    int lit = 0; for (int i = 0; i < 99; i++) lit += glyph[i] > 0;
    assert(lit > 10 && lit < 70);
    assert(font_measure_text("Créditos") > 0);
    simulation_init(2002); simulation_dismiss(); simulation_profile(3); simulation_dismiss();
    house_input_init();
    assert(house_render_init() && hud_init());
    /* Preserve the original scenery where the old opaque room panels sat. */
    house_view_prepare(); house_view_background();
    uint16_t scenery[640*480];
    memcpy(scenery,window_get_framebuffer(),sizeof scenery);
    house_render_frame();
    int preserved = 0, sampled = 0;
    for (int y = 44; y < 178; y++) for (int x = 6; x < 634; x++) {
        sampled++; preserved += scenery[y*640+x] == window_get_pixel(x,y);
    }
    assert(preserved > sampled*3/4);
    assert(!house_view_floor(0,0) && house_view_floor(267,145));
    Needs needs[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&needs[i]);
    hud_set_status(needs, 3, 2);
    house_render_frame(); hud_render(0);
    assert(window_present_ppm_binary("/tmp/bbb-hud-lider.ppm"));
    uint16_t healthy = window_get_pixel(230, 447);
    needs[0].hunger = 5;
    game_get_state()->participants[0].state = PARTICIPANT_STATE_WALKING;
    house_render_update(.25f); house_render_frame(); hud_render(0);
    assert(window_get_pixel(230, 447) != healthy);
    assert(window_present_ppm_binary("/tmp/bbb-hud-baixo.ppm"));
    Participant *a = &game_get_state()->participants[0];
    Participant *b = &game_get_state()->participants[1];
    /* Redrawing the same animation instant must not change facing. */
    a->x--;
    house_render_frame(); hud_render(0);
    uint16_t *frame = malloc(640*480*sizeof *frame);
    assert(frame);
    memcpy(frame, window_get_framebuffer(), 640*480*sizeof *frame);
    house_render_frame(); hud_render(0);
    assert(memcmp(frame, window_get_framebuffer(), 640*480*sizeof *frame) == 0);
    free(frame);
    int bx = b->x, by = b->y, sx, sy;
    b->x = a->x; b->y = a->y+2;
    house_view_project(a->x,a->y,&sx,&sy);
    assert(house_input_at(sx, sy-35) == b); /* frontmost visible body */
    b->x = bx; b->y = by;
    house_input_click(sx,sy-35);
    assert(game_get_state()->active_participant_id == 0);
    house_input_close();
    house_view_project(b->x,b->y,&sx,&sy);
    house_input_click(sx,sy-35);
    assert(house_input_selected() == b && game_get_state()->active_participant_id == 0);
    house_input_click(300, 330); assert(house_input_selected() == b);
    assert(menu_init());
    menu_handle_key(1073741905); assert(menu_get_selection() == 2); /* skips unavailable save */
    menu_handle_key(13); assert(menu_get_state() == MENU_STATE_HELP);
    menu_render(); assert(window_present_ppm_binary("/tmp/bbb-ajuda.ppm"));
    menu_handle_key(13); assert(menu_get_state() == MENU_STATE_MAIN);
    menu_handle_key(1073741906); assert(menu_get_selection() == 4);
    menu_handle_key(13); assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT && menu_is_active());
    menu_render(); assert(window_present_ppm_binary("/tmp/bbb-sair.ppm"));
    menu_handle_key(1073741903); assert(menu_get_selection() == 1);
    menu_handle_key(1073741904); assert(menu_get_selection() == 0);
    menu_handle_key(1073741905); menu_handle_key(13); assert(menu_get_state() == MENU_STATE_MAIN);
    menu_set_selection(3); menu_handle_key(13); assert(menu_get_state() == MENU_STATE_CREDITS);
    menu_render(); assert(window_present_ppm_binary("/tmp/bbb-creditos.ppm"));
    menu_handle_click(20, 440); assert(menu_get_state() == MENU_STATE_CREDITS);
    menu_handle_click(320, 440); assert(menu_get_state() == MENU_STATE_CREDITS);
    menu_handle_click(320, 355); assert(menu_get_state() == MENU_STATE_MAIN);
    menu_handle_click(320, 350); assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT);
    menu_handle_click(400, 356); assert(menu_get_state() == MENU_STATE_MAIN);
    menu_handle_click(320, 350); assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT);
    menu_handle_click(240, 356); assert(!menu_is_active() && menu_get_action() == MENU_ACTION_QUIT);
    assert(Save_Save("bbb_save.sav") == 1);
    game_get_state()->current_day = 99;
    assert(menu_init()); menu_handle_key(1073741905); assert(menu_get_selection() == 1);
    menu_handle_key(13); assert(!menu_is_active() && game_get_day() == 1);
    assert(menu_init()); menu_handle_key(13); assert(!menu_is_active() && menu_get_action() == MENU_ACTION_NEW_GAME);
    /* Modal rendering is read-only: redraws never resolve another elimination. */
    simulation_init(2002);
    for (int t = 0; t < 600 && simulation_screen() != SIM_PAREDAO; t++) {
        simulation_update(4.8f);
        if (simulation_screen() != SIM_HOUSE && simulation_screen() != SIM_PAREDAO) simulation_auto();
    }
    assert(simulation_screen() == SIM_PAREDAO);
    int alive = game_get_alive_count();
    for (int i = 0; i < 3; i++) paredao_screen_render();
    assert(game_get_alive_count() == alive && game_is_voting_active());
    assert(window_present_ppm_binary("/tmp/bbb-paredao.ppm"));
    simulation_shutdown(); daycycle_shutdown(); eventlog_shutdown(); relations_shutdown();
    menu_shutdown(); house_render_shutdown(); house_input_shutdown(); hud_shutdown();
    window_shutdown(); font_shutdown(); artwork_shutdown(); dat_shutdown();
    unlink("bbb_save.sav"); assert(chdir("/tmp") == 0); rmdir(temp);
    puts("Visual checks passed: 13416 RLE sprites, font, menu keyboard/mouse, save/continue, live HUD, sprite selection and stable animation.");
    return 0;
}
