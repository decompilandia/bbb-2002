/* Real SDL2 software-window integration, without an X11 server/socket.
 * This includes the application to exercise its actual event handlers,
 * render/present path, menu dispatch and simulation clock. */
#define main bbb_application_main
#include "../src/main.c"
#undef main
#include <assert.h>
#include "rooms.h"
#include <dlfcn.h>
#include <unistd.h>

static int (*push_event)(SDL_Event *);
static int (*read_pixels)(SDL_Renderer *, const void *, uint32_t, void *, int);
static void pump(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) handle_event(&e);
}
static void key(int sym) {
    SDL_Event e; memset(&e, 0, sizeof e); e.type = SDL_KEYDOWN; e.key.keysym.sym = sym;
    assert(push_event(&e) == 1); pump(); render_frame();
}
static void click(int x, int y) {
    SDL_Event e; memset(&e, 0, sizeof e); e.type = SDL_MOUSEBUTTONDOWN;
    e.button.x = x; e.button.y = y;
    assert(push_event(&e) == 1); pump(); render_frame();
}
static void capture(const char *path) {
    render_frame();
    uint16_t pixels[640*480];
    assert(read_pixels(g_renderer, NULL, SDL_PIXELFORMAT_RGB565, pixels, 1280) == 0);
    /* Renderer output must equal the game framebuffer, including modal screens. */
    assert(memcmp(pixels, window_get_framebuffer(), sizeof pixels) == 0);
    assert(window_present_ppm_binary(path));
}
int main(void) {
    char *dat = realpath("extracted/BBB.DAT", NULL);
    char temp[] = "/tmp/bbb-window-XXXXXX";
    assert(dat && mkdtemp(temp) && chdir(temp) == 0);
    setenv("SDL_VIDEODRIVER", "dummy", 1); setenv("SDL_AUDIODRIVER", "dummy", 1);
    assert(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER) == 0);
    void *lib = dlopen("libSDL2-2.0.so.0", RTLD_NOW|RTLD_LOCAL); assert(lib);
    push_event = dlsym(lib, "SDL_PushEvent"); read_pixels = dlsym(lib, "SDL_RenderReadPixels");
    assert(push_event && read_pixels);
    g_window = SDL_CreateWindow(WINDOW_TITLE, 0, 0, 640, 480, SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE);
    assert(g_window);
    g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_SOFTWARE); assert(g_renderer);
    assert(init_systems(dat)); free(dat);
    capture("/tmp/bbb-fiel-menu.ppm");
    key(13); assert(!menu_is_active() && simulation_screen()==SIM_SELECT);
    click(130,240); assert(simulation_selected()==5);
    capture("/tmp/bbb-fiel-escolha.ppm");
    click(5,5); assert(simulation_screen()==SIM_SELECT);
    click(320,440); assert(simulation_screen()==SIM_PROFILE);
    key(13); assert(simulation_screen()==SIM_PROFILE && simulation_stage()==0);
    capture("/tmp/bbb-fiel-perfil.ppm");
    click(510,145); assert(simulation_stage()==1 && simulation_trait(5)==3);
    capture("/tmp/bbb-fiel-traco.ppm");
    click(320,440); assert(simulation_screen()==SIM_HOUSE && simulation_player()==5);
    GameState *g=game_get_state();
    key(SDLK_SPACE); int tick=g->day_tick;
    simulation_update(20); assert(g->day_tick==tick);
    key(9); assert(g->active_participant_id==5);
    /* Click a body: open social actions, preserve the human participant. */
    Participant *p=&g->participants[1];
    int sx=-1,sy=-1,px,py;
    house_view_project(p->x,p->y,&px,&py);
    for(int y=py-60;y<py && sx<0;y++) for(int x=px-15;x<px+15;x++)
        if(house_input_at(x,y)==p) { sx=x; sy=y;break; }
    assert(sx>=0); click(sx,sy);
    assert(house_input_menu_open() && house_input_target()==1 && g->active_participant_id==5);
    capture("/tmp/bbb-fiel-acoes.ppm");
    int menu_x,menu_y;
    house_input_menu_bounds(&menu_x,&menu_y,NULL,NULL);
    click(menu_x+20,menu_y+42); assert(!house_input_menu_open() && walk_is_moving(5));
    /* Floor orders share the rendering projection; they never select another actor. */
    house_input_close();
    bool floor_order=false;
    for(int y=310;y<345 && !floor_order;y+=8) for(int x=20;x<360 && !floor_order;x+=20) {
        if(house_input_at(x,y))continue;
        int wx,wy; if(!house_view_unproject(x,y,&wx,&wy))continue;
        click(x,y);
        if(!house_input_menu_open())floor_order=true;
        else house_input_close();
    }
    assert(floor_order && g->active_participant_id==5);
    key(SDLK_SPACE); simulation_update(3);
    key('t'); simulation_update(2); capture("/tmp/bbb-fiel-casa.ppm");
    key('r'); capture("/tmp/bbb-fiel-relacoes.ppm"); key('r');
    key('m'); assert(house_view_overview());
    capture("/tmp/bbb-fiel-planta.ppm"); key('m');
    /* First week: only the envelope hit box can reveal the leader. */
    while(simulation_screen()==SIM_HOUSE)simulation_update(4.8f);
    assert(simulation_screen()==SIM_PROVA && game_get_day()==1);
    capture("/tmp/bbb-fiel-aguarde.ppm");
    click(320,440); assert(simulation_stage()==1);
    capture("/tmp/bbb-fiel-envelope.ppm");
    click(30,300); assert(simulation_stage()==1);
    click(320,210); assert(simulation_stage()==2 && simulation_leader()==5);
    capture("/tmp/bbb-fiel-lider.ppm"); click(320,440);
    while(simulation_screen()==SIM_HOUSE)simulation_update(4.8f);
    assert(simulation_screen()==SIM_NOMINATION && game_get_day_of_week()==6);
    capture("/tmp/bbb-fiel-voto-lider.ppm");
    key(13); assert(simulation_stage()==0); /* human must actually choose */
    click(70,140); assert(simulation_stage()==1 && simulation_indicated()==0);
    capture("/tmp/bbb-fiel-indicacao.ppm"); click(320,440);
    while(simulation_screen()==SIM_HOUSE)simulation_update(4.8f);
    assert(simulation_screen()==SIM_GROUP && game_get_day_of_week()==0);
    capture("/tmp/bbb-fiel-voto.ppm");
    click(70,140); assert(simulation_stage()==0); /* indicated cannot be chosen again */
    click(214,140); assert(simulation_stage()==1); /* Henrique */
    key(SDLK_F5); int saved_tick=g->day_tick;
    click(320,440); assert(simulation_stage()==2);
    key(SDLK_F9); assert(simulation_screen()==SIM_GROUP && simulation_stage()==1 && g->day_tick==saved_tick);
    click(320,440); assert(simulation_stage()==2);
    capture("/tmp/bbb-fiel-votos-computados.ppm"); click(320,440);
    assert(simulation_screen()==SIM_PAREDAO && g->voting.nominee_count==2);
    int old_votes=g->voting.votes_cast;
    key('1'); assert(g->voting.votes_cast==old_votes); /* no extra public vote */
    capture("/tmp/bbb-fiel-publico.ppm"); click(320,440);
    int events[SIM_SCREEN_COUNT]={0},iterations=0;
    while(simulation_screen()!=SIM_WINNER && iterations++<20000) {
        simulation_update(4.8f);
        SimulationScreen s=simulation_screen();
        if(s==SIM_HOUSE)continue;
        if(s==SIM_WINNER)break;
        if(simulation_stage()==0)events[s]++;
        int day_tick=g->day_tick;simulation_update(20);assert(g->day_tick==day_tick);
        if(s==SIM_RESULT && events[s]==1)capture("/tmp/bbb-fiel-eliminacao.ppm");
        if(s==SIM_PAREDAO && simulation_final()) {
            assert(game_get_alive_count()==3); capture("/tmp/bbb-fiel-final.ppm");
        }
        /* Exercise actual SDL click handlers for every remaining ballot. */
        if((s==SIM_NOMINATION || s==SIM_GROUP) && simulation_stage()==0) {
            bool chose=false;
            for(int i=0;i<12;i++)if(simulation_eligible(i)) {
                click(32+i%4*144+40,107+i/4*99+30);chose=true;break;
            }
            if(!chose)click(320,440);
        } else if(s==SIM_PROFILE && simulation_stage()==0)click(90,140);
        else if(s==SIM_PROVA && simulation_stage()==1)click(320,210);
        else click(320,440);
        assert(simulation_player()==5 && g->active_participant_id==5);
    }
    assert(simulation_screen()==SIM_WINNER && game_get_alive_count()==1);
    assert(events[SIM_RESULT]==9 && events[SIM_GROUP]==8 && events[SIM_PAREDAO]==9);
    capture("/tmp/bbb-fiel-vencedor.ppm");
    key(SDLK_ESCAPE);assert(menu_is_active());
    /* Pausa: 328 Menu, 329 Opcoes, 330 Abandonar, 332 Continuar (indice 3), 331 Sair. */
    menu_set_selection(3);key(13);assert(!menu_is_active() && simulation_screen()==SIM_WINNER);
    click(320,440);assert(simulation_screen()==SIM_SELECT && game_get_alive_count()==12);
    click(320,440);click(90,140);click(320,440);
    while(simulation_screen()==SIM_HOUSE)simulation_update(4.8f);
    assert(simulation_screen()==SIM_PROVA);
    shutdown_systems(); SDL_DestroyRenderer(g_renderer); SDL_DestroyWindow(g_window); SDL_Quit();
    dlclose(lib);
    puts("SDL window checks passed: real SDL events, RGB565 presentation readback, participant selection, profile, locked player, social menu, floor, clickable envelope, player leader ballot, group ballot, save/load, 9 evictions, final three and restart.");
    return 0;
}
