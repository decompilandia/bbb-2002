#include "bug_selftest.h"
#include "artwork.h"
#include "dat.h"
#include "daycycle.h"
#include "eventlog.h"
#include "font.h"
#include "game.h"
#include "house_render.h"
#include "house_input.h"
#include "house_view.h"
#include "hud.h"
#include "menu.h"
#include "relations.h"
#include "simulation.h"
#include "walk.h"
#include "window.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static uint16_t saved[640*480], expected[640*480];
static const char *shot_dir;
static int house_shots;
static int shot(const char *name) {
    char path[1024];
    snprintf(path,sizeof path,"%s/%s.ppm",shot_dir,name);
    if (house_shots) hud_render(game_get_state()->active_participant_id);
    return window_present_ppm_binary(path);
}
static int same_rect(const uint16_t *a, const uint16_t *b, int x, int y, int w, int h) {
    for (int j = y; j < y+h; j++)
        if (memcmp(a+j*640+x,b+j*640+x,(size_t)w*sizeof *a)) return 0;
    return 1;
}
static void isolate_player(int x, int y) {
    GameState *g = game_get_state();
    for (int i = 0; i < g->participant_count; i++) g->participants[i].state = PARTICIPANT_STATE_ELIMINATED;
    g->active_participant_id = 0; g->paused = false; g->current_phase = DAY_PHASE_MORNING;
    g->participants[0].state = PARTICIPANT_STATE_ALIVE;
    g->participants[0].x = x; g->participants[0].y = y;
    walk_reset();
}

static void menus(void (*check)(int, const char *)) {
    int bounded = 1, captures = 1, scrolls = 1;
    menu_init();
    /* Golden background from original assets. Only documented text rectangles
     * may differ; this catches text overflow, extra buttons and repeated art. */
    window_clear(0x1088);
    artwork_region(2,0,0,128,96,0,0,640,480);
    memcpy(saved,window_get_framebuffer(),sizeof saved);
    artwork_overlay(3,2,0,0);
    memcpy(expected,window_get_framebuffer(),sizeof expected);
    check(same_rect(saved,expected,0,0,640,70) && same_rect(saved,expected,0,410,640,70) &&
          same_rect(saved,expected,0,0,30,480) && same_rect(saved,expected,610,0,30,480),
          "bug 1: recorte do painel nao reintroduz a grade nem o dither do fundo original");
    for (int kind = 0; kind < 2; kind++) {
        menu_set_state(kind ? MENU_STATE_CREDITS : MENU_STATE_HELP);
        for (int section = 0; section < (kind ? 1 : 4); section++) {
            menu_render();
            memcpy(saved,window_get_framebuffer(),sizeof saved);
            menu_handle_key(1073741902); menu_render(); /* PageDown */
            int changed = memcmp(saved,window_get_framebuffer(),sizeof saved) != 0;
            if (kind || section == 0) scrolls &= changed;
            menu_handle_key(1073741899); menu_render(); /* PageUp */
            scrolls &= memcmp(saved,window_get_framebuffer(),sizeof saved) == 0;
            /* Visit every scroll position, including clamping at both ends. */
            for (int page = 0; page < (kind ? 9 : 5); page++) {
                menu_render();
                uint16_t *fb = window_get_framebuffer();
                for (int y = 0; y < 480; y++) for (int x = 0; x < 640; x++) {
                    int text = (x >= 232 && x < 408 && y >= 96 && y < 138) ||
                               (x >= 112 && x < 528 && y >= 142 && y < 328) ||
                               (x >= 246 && x < 394 && y >= 340 && y < 377) ||
                               (x >= 170 && x < 195 && y >= 340 && y < 377) ||
                               (x >= 448 && x < 475 && y >= 340 && y < 377) ||
                               (x >= 270 && x < 370 && y >= 382 && y < 393);
                    if (!text && fb[y*640+x] != expected[y*640+x]) bounded = 0;
                }
                char name[80];
                if (kind) snprintf(name,sizeof name,"creditos-%02d",page);
                else snprintf(name,sizeof name,"ajuda-%d-%02d",section+1,page);
                captures &= shot(name);
                menu_handle_key(1073741902);
            }
            if (!kind) menu_handle_key(1073741903);
        }
        menu_handle_click(320,440);
        check(menu_get_state() == (kind ? MENU_STATE_CREDITS : MENU_STATE_HELP),
              "bug 1: clique na posicao do botao fantasma nao fecha a tela");
        menu_handle_click(320,355);
        check(menu_get_state() == MENU_STATE_MAIN,"bug 1: unico botao visivel responde ao clique");
    }
    check(bounded && scrolls && captures,
          "bug 1: ajuda/creditos limitados ao painel, UTF-8, paginacao reversivel, fundo unico e capturas");
    menu_shutdown();
}

static void actors(void (*check)(int, const char *)) {
    int grounded=1,hit_matches=1;
    for(int actor=0;actor<12;actor++)for(int frame=0;frame<72;frame++) {
        /* Every DAT pose must put its last opaque shoe row on the anchor.
         * The click mask must agree with those same rendered pixels. */
        window_clear(0xf81f);
        artwork_actor_scaled(actor,frame,320,250,false,1.f);
        int shoe=0;
        for(int yy=130;yy<275;yy++)for(int xx=270;xx<370;xx++) {
            int opaque=window_get_pixel(xx,yy)!=0xf81f;
            if(yy==250 && opaque)shoe=1;
            if(yy>250 && opaque)grounded=0;
            if(opaque!=artwork_actor_hit(actor,frame,320,250,false,1.f,xx,yy))hit_matches=0;
        }
        grounded &= shoe;
    }
    check(grounded,"jogador: pes no piso nos 864 sprites originais, sem pixels abaixo da ancora");
    check(hit_matches,"jogador: clique coincide com pixels opacos dos 864 sprites");
    isolate_player(270,350);
    house_render_shutdown(); house_render_init();
    walk_order(0,310,360);
    int stable = 1, captures = 1;
    float time = 0;
    for (int tick = 0; tick < 60; tick++) {
        /* Avoid sampling exactly on a cycle boundary: the reference clock
         * and accumulated floating point distance round independently. */
        float dt = 1.f/241;
        walk_update(dt); house_render_update(dt); time += dt;
        house_render_frame();
        memcpy(saved,window_get_framebuffer(),sizeof saved);
        house_render_frame();
        stable &= memcmp(saved,window_get_framebuffer(),sizeof saved) == 0;
        Participant *p = &game_get_state()->participants[0];
        int sx,sy;
        house_view_project(p->x,p->y,&sx,&sy);
        house_view_background();
        /* GRAPH row 36..71, heading 5 for dx:dy=4:1 (DAT contact sheet).
         * Rounded positions alternate between zero and one pixel per redraw. */
        artwork_actor_scaled(0,36+((int)(time*8)%4)*9+5,sx,sy,false,house_view_scale());
        stable &= same_rect(saved,window_get_framebuffer(),sx-20,sy-65,40,54);
        if (tick%15 == 0) {
            memcpy(window_get_framebuffer(),saved,sizeof saved);
            char name[40]; snprintf(name,sizeof name,"pessoa-%02d",tick);
            captures &= shot(name);
        }
    }
    check(stable && captures,"bug 2: 241 FPS conserva identidade/direcao, frames DAT e redraw identico");
    /* Stopping preserves the last heading and mirror. */
    walk_stop(0);
    house_render_frame(); memcpy(saved,window_get_framebuffer(),sizeof saved);
    Participant *p = &game_get_state()->participants[0];
    int sx,sy; house_view_project(p->x,p->y,&sx,&sy);
    house_view_background(); artwork_actor_scaled(0,5,sx,sy,false,house_view_scale());
    check(same_rect(saved,window_get_framebuffer(),sx-20,sy-65,40,54),
          "bug 2: parar nao troca direcao nem espelha o sprite");
    isolate_player(270,350);
    walk_order(0,230,360); walk_update(.01f); house_render_update(.01f);
    walk_stop(0);
    house_render_frame(); memcpy(saved,window_get_framebuffer(),sizeof saved);
    house_view_project(p->x,p->y,&sx,&sy);
    house_view_background(); artwork_actor_scaled(0,5,sx,sy,true,house_view_scale());
    check(same_rect(saved,window_get_framebuffer(),sx-20,sy-65,40,54),
          "bug 2: espelhamento para a esquerda persiste ao parar");
    float stopped_phase=walk_animation_time(0);
    for(int t=0;t<120;t++) { walk_update(1.f/60);house_render_update(1.f/60); }
    check(stopped_phase>0 && walk_animation_time(0)==stopped_phase,
          "jogador: animacao avanca com deslocamento e congela ao parar");
}

static void collisions(void (*check)(int, const char *)) {
    isolate_player(210,180);
    uint32_t off = 0,size = 0;
    unsigned char flags[56*80];
    int ok = dat_find_section(DAT_TYPE_PRIMARY,"[MAPS]",&off,&size) && size == 13456 &&
             dat_read(DAT_TYPE_PRIMARY,off+8976,flags,sizeof flags) == sizeof flags;
    int blocked = 0;
    if (ok) for (int x = 0; x < 56; x++) for (int y = 0; y < 80; y++)
        if (!(flags[x*80+y]&4)) { blocked++; ok &= walk_blocked(x*12+6,y*6+3); }
    check(ok && blocked == 2990 && walk_blocked(183,65) && walk_blocked(145,119) &&
          walk_blocked(346,148) && walk_blocked(378,125) && !walk_blocked(270,350),
          "bug 3: 2990 celulas bloqueadas MAPS, armario/cama/mesa/frigobar solidos e jardim livre");
    /* From the open bedroom floor towards the fixed cupboard in TERRAIN. */
    isolate_player(195,85);
    if (walk_blocked(195,85)) isolate_player(201,87);
    walk_order(0,183,65);
    int solid = 0;
    for (int t = 0; t < 250; t++) {
        walk_update(t == 0 ? .8f : .02f);
        Participant *p = &game_get_state()->participants[0];
        solid |= walk_blocked(p->x,p->y);
    }
    check(!solid && !walk_is_moving(0),"bug 3: chega a borda do armario sem atravessar, inclusive com frame longo");
    house_render_frame(); check(shot("armario"),"bug 3: captura do armario com jogador na borda");
    /* Route around the table. */
    isolate_player(320,175);
    walk_order(0,378,145);
    solid = 0;
    for (int t = 0; t < 500; t++) {
        walk_update(.02f);
        Participant *p = &game_get_state()->participants[0]; solid |= walk_blocked(p->x,p->y);
    }
    check(!solid && !walk_is_moving(0),"bug 3: percurso contorna moveis e termina em ponto acessivel");
    isolate_player(316,148);
    GameState *g = game_get_state();
    g->participants[1].state = PARTICIPANT_STATE_ALIVE;
    g->participants[1].x = 321; g->participants[1].y = 148;
    walk_reset(); solid = 0;
    for (int t = 0; t < 60; t++) {
        walk_update(.02f);
        solid |= walk_blocked(g->participants[0].x,g->participants[0].y) ||
                 walk_blocked(g->participants[1].x,g->participants[1].y);
    }
    check(!solid,"bug 3: separacao de pessoas nao empurra ninguem para dentro da mesa");
}

static void player_passages(void (*check)(int, const char *)) {
    simulation_init(2002);
    int spawn_ok=1;
    GameState *g=game_get_state();
    for(int i=0;i<g->participant_count;i++)
        spawn_ok &= !walk_blocked(g->participants[i].x,g->participants[i].y);
    check(spawn_ok,"jogador: todos os 12 spawns ficam no piso livre");
    const int starts[][2]={{165,115},{200,103}};
    int routes=1;
    for(int k=0;k<2;k++) {
        isolate_player(starts[k][0],starts[k][1]);
        for(int back=0;back<2;back++) {
            int x=back?starts[k][0]:240,y=back?starts[k][1]:163;
            walk_order(0,x,y);
            for(int t=0;t<1500 && walk_is_moving(0);t++) {
                walk_update(.02f);
                routes &= !walk_blocked(g->participants[0].x,g->participants[0].y);
            }
            routes &= !walk_is_moving(0) && abs(g->participants[0].x-x)<=2 && abs(g->participants[0].y-y)<=2;
        }
    }
    check(routes,"jogador: sai e volta aos dois quartos pelas soleiras MAPS sem atravessar solidos");
    /* Bounds and hit boxes use the same click anchor, including bottom rows. */
    simulation_init(2002); simulation_choose(4); simulation_dismiss();
    simulation_profile(3); simulation_dismiss();
    house_render_frame();
    int px,py; Participant *other=&g->participants[6];
    house_view_project(other->x,other->y,&px,&py);
    house_input_click(px,py-25);
    int mx,my,w,h; house_input_menu_bounds(&mx,&my,&w,&h);
    check(house_input_target()==6 && house_input_action_count()==13 && mx>=0 && my>=0 &&
          mx+w<=640 && my+h<=480 && mx==(px>640-w?640-w:px) &&
          my==(py-25>480-h?480-h:py-25),
          "jogador: menu abre no clique, ajusta bordas e preserva as 13 acoes");
    house_input_close();
}

static void camera(void (*check)(int, const char *)) {
    isolate_player(270,180); house_view_follow(); house_view_prepare();
    int sx,sy; house_view_project(270,180,&sx,&sy);
    int x0 = sx,y0 = sy;
    house_view_pan(1,-1); house_view_prepare(); house_view_project(270,180,&sx,&sy);
    int follows = sx == x0 && sy == y0;
    house_render_frame(); int captures = shot("camera-antes");
    GameState *g = game_get_state();
    for (int i = 0; i < 80; i++) {
        g->participants[0].x = 270+i; g->participants[0].y = 180+i;
        house_view_pan(i%3-1,1-i%3); house_view_prepare();
        house_view_project(g->participants[0].x,g->participants[0].y,&sx,&sy);
        follows &= abs(sx-x0) <= 1 && abs(sy-y0) <= 1;
    }
    house_view_toggle(); house_view_prepare();
    follows &= house_view_overview();
    house_view_toggle(); house_view_prepare();
    house_view_project(g->participants[0].x,g->participants[0].y,&sx,&sy);
    follows &= !house_view_overview() && abs(sx-x0) <= 1 && abs(sy-y0) <= 1;
    house_render_frame(); captures &= shot("camera-depois");
    for (int corner = 0; corner < 4; corner++) {
        g->participants[0].x = corner&1 ? 671 : 0;
        g->participants[0].y = corner&2 ? 479 : 0;
        house_view_prepare();
        g->participants[0].x = 300; g->participants[0].y = 200;
        house_view_prepare(); house_view_project(300,200,&sx,&sy);
        follows &= abs(sx-x0) <= 1 && abs(sy-y0) <= 1;
    }
    check(follows && captures,"bug 4: camera segue 80 movimentos apos setas, overview e limites sem travar");
}

void bug_selftest_run(void (*check)(int, const char *)) {
    shot_dir = getenv("BBB_BUG_SHOTS_DIR");
    if (!shot_dir) shot_dir = "analysis/.selftest/bugs";
    mkdir(shot_dir,0755);
    int initialized = window_init() && font_init() && font_load();
    check(initialized,"bugs: framebuffer e fonte originais inicializados");
    if (!initialized) return;
    menus(check);
    simulation_init(2002); simulation_dismiss(); simulation_profile(3); simulation_dismiss();
    hud_init(); hud_set_status(simulation_needs(),0,0); house_shots = 1;
    check(house_render_init(),"bugs: casa original carregada");
    actors(check); collisions(check); player_passages(check); camera(check);
    house_render_shutdown(); artwork_shutdown(); window_shutdown(); font_shutdown();
    hud_shutdown(); house_shots = 0;
    simulation_shutdown(); daycycle_shutdown(); eventlog_shutdown(); relations_shutdown();
}
