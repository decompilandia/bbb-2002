/* Playable regression through the application's SDL queue and renderer.
 * No direct menu, walk, interaction or participant-position assignments.
 * SDL dummy is used because the sandbox cannot bind X11 listening sockets. */
#define main bbb_application_main
#include "../src/main.c"
#undef main
#include <assert.h>
#include <dlfcn.h>
#include <unistd.h>
#include "rooms.h"

static int (*push_event)(SDL_Event *);
static int (*read_pixels)(SDL_Renderer *,const void *,uint32_t,void *,int);
static const char *shots;
static void pump(void) {
    SDL_Event e;
    while(SDL_PollEvent(&e))handle_event(&e);
    render_frame();
}
static void click(int x,int y) {
    assert(x>=0 && x<640 && y>=0 && y<480);
    SDL_Event e; memset(&e,0,sizeof e);
    e.type=SDL_MOUSEBUTTONDOWN; e.button.button=1; e.button.x=x; e.button.y=y;
    printf("CLICK %d %d screen=%d\n",x,y,simulation_screen());
    assert(push_event(&e)==1); pump();
    e.type=SDL_MOUSEBUTTONUP;
    assert(push_event(&e)==1); pump();
}
static void key(int sym) {
    SDL_Event e;memset(&e,0,sizeof e);e.type=SDL_KEYDOWN;e.key.keysym.sym=sym;
    assert(push_event(&e)==1);pump();
}
static void capture(const char *name) {
    char path[1024]; uint16_t pixels[640*480];
    render_frame();
    assert(read_pixels(g_renderer,NULL,SDL_PIXELFORMAT_RGB565,pixels,1280)==0);
    assert(memcmp(pixels,window_get_framebuffer(),sizeof pixels)==0);
    snprintf(path,sizeof path,"%s/%s.ppm",shots,name);
    assert(window_present_ppm_binary(path));
}
static void advance(float seconds) {
    for(float t=0;t<seconds;t+=.05f) {
        simulation_update(.05f); house_render_update(.05f); render_frame();
        assert(simulation_screen()==SIM_HOUSE);
        Participant *p=game_get_participant(simulation_player());
        assert(!walk_blocked(p->x,p->y));
    }
}
static void action(int id) {
    int mx,my,w,h,row=-1;
    house_input_menu_bounds(&mx,&my,&w,&h);
    assert(mx>=0 && my>=0 && mx+w<=640 && my+h<=480);
    for(int i=0;i<house_input_action_count();i++)if(house_input_action_id(i)==id)row=i;
    assert(row>=0);
    click(mx+20,my+34+row*21+8);
    assert(!house_input_menu_open());
}
static int person_click(int target) {
    Participant *p=game_get_participant(target);
    int px,py; house_view_project(p->x,p->y,&px,&py);
    for(int y=py-50;y<py;y+=2)for(int x=px-12;x<=px+12;x+=2) {
        if(x<16 || x>=624 || y<90 || y>=350 || house_input_at(x,y)!=p)continue;
        click(x,y);
        if(house_input_menu_open() && house_input_target()==target) {
            int mx,my,w,h;house_input_menu_bounds(&mx,&my,&w,&h);
            assert(mx==(x>640-w?640-w:x));
            assert(my==(y>480-h?480-h:y));
            printf("MENU click=(%d,%d) bounds=(%d,%d,%d,%d) target=%d\n",x,y,mx,my,w,h,target);
            return 1;
        }
    }
    return 0;
}
int main(int argc,char **argv) {
    assert(argc==2); shots=argv[1];
    setvbuf(stdout,NULL,_IONBF,0);
    char *dat=realpath("extracted/BBB.DAT",NULL);
    char temp[]="/tmp/bbb-player-XXXXXX";
    assert(dat && mkdtemp(temp) && chdir(temp)==0);
    setenv("SDL_VIDEODRIVER","dummy",1);setenv("SDL_AUDIODRIVER","dummy",1);
    assert(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)==0);
    void *lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL);assert(lib);
    push_event=dlsym(lib,"SDL_PushEvent");read_pixels=dlsym(lib,"SDL_RenderReadPixels");
    assert(push_event && read_pixels);
    g_window=SDL_CreateWindow(WINDOW_TITLE,0,0,640,480,SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE);assert(g_window);
    g_renderer=SDL_CreateRenderer(g_window,-1,SDL_RENDERER_SOFTWARE);assert(g_renderer);
    assert(init_systems(dat));free(dat);
    capture("01-menu");click(320,155);
    assert(!menu_is_active() && simulation_screen()==SIM_SELECT);
    click(72,236);assert(simulation_selected()==4);capture("02-escolha");
    click(320,440);assert(simulation_screen()==SIM_PROFILE);capture("03-perfil");
    click(510,145);assert(simulation_stage()==1);capture("04-bola");
    click(320,440);assert(simulation_screen()==SIM_HOUSE && simulation_player()==4);
    assert(rooms_at_point(game_get_participant(4)->x,game_get_participant(4)->y)==ROOM_QUARTO);
    for(int i=0;i<12;i++)assert(!walk_blocked(game_get_participant(i)->x,game_get_participant(i)->y));
    capture("05-quarto");
    /* A real body click near the right/bottom edges clamps both axes. */
    int edge_x,edge_y,mx,my,w,h;
    Participant *edge=game_get_participant(6);
    house_view_project(edge->x,edge->y,&edge_x,&edge_y);
    click(edge_x,edge_y-6);
    assert(house_input_target()==6);
    house_input_menu_bounds(&mx,&my,&w,&h);
    assert(mx==640-w && my==480-h);
    printf("EDGE_MENU click=(%d,%d) bounds=(%d,%d,%d,%d)\n",edge_x,edge_y-6,mx,my,w,h);
    capture("05b-menu-bordas");
    click(mx+230,my+16);assert(!house_input_menu_open());
    /* Floor click from the bedroom, then walking across its diagonal exit. */
    int x,y; house_view_project(222,151,&x,&y);click(x,y);
    assert(!house_input_menu_open() && walk_is_moving(4));
    advance(1);capture("06-passagem");advance(5);
    Participant *p=game_get_participant(4);
    printf("ROOM_EXIT position=(%d,%d)\n",p->x,p->y);
    assert(abs(p->x-222)<=3 && abs(p->y-151)<=3);capture("07-fora-quarto");
    house_view_project(240,163,&x,&y);click(x,y);
    assert(!house_input_menu_open());advance(5);
    printf("LIVING_ROOM position=(%d,%d) room=%d\n",p->x,p->y,rooms_at_point(p->x,p->y));
    assert(rooms_at_point(p->x,p->y)==ROOM_SALA);capture("08-sala");
    /* Find a visible body using the same hit test as application input. */
    int target=-1;
    for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    assert(target>=0);capture("09-menu-no-clique");
    int before=relations_get_affinity(4,target);
    action(380);assert(walk_is_moving(4));
    for(int t=0;t<600 && relations_get_affinity(4,target)==before;t++)advance(.05f);
    printf("SOCIAL target=%d affinity=%d->%d fsm=%s player=(%d,%d) target=(%d,%d) moving=%d\n",target,before,relations_get_affinity(4,target),autonomy_fsm_state(4),p->x,p->y,game_get_participant(target)->x,game_get_participant(target)->y,walk_is_moving(4));
    assert(relations_get_affinity(4,target)!=before);capture("10-conversa-efeito");
    /* Click the visible sofa and execute Sentar. */
    key('m');house_view_project(240,163,&x,&y);click(x,y);
    assert(!house_input_menu_open());
    for(int t=0;t<300 && walk_is_moving(4);t++)advance(.05f);
    key('m');assert(rooms_at_point(p->x,p->y)==ROOM_SALA);
    capture("10b-retorno-sala");
    house_view_project(250,151,&x,&y);click(x,y-15);
    assert(house_input_menu_open());capture("11-objeto-menu");action(399);
    float sleep=simulation_needs()[4].sleep;
    for(int t=0;t<400 && strcmp(autonomy_fsm_state(4),"SIT");t++)advance(.05f);
    printf("OBJECT_WAIT p=(%d,%d) fsm=%s moving=%d\n",p->x,p->y,autonomy_fsm_state(4),walk_is_moving(4));
    assert(!strcmp(autonomy_fsm_state(4),"SIT"));advance(.5f);
    printf("OBJECT fsm=%s sleep=%.2f->%.2f\n",autonomy_fsm_state(4),sleep,simulation_needs()[4].sleep);
    assert(simulation_needs()[4].sleep>sleep);capture("12-sentar-efeito");
    /* A low menu row overlaps HUD: it must reach the same handler. */
    target=-1;
    for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    assert(target>=0);capture("13-menu-completo");
    house_input_menu_bounds(&mx,&my,&w,&h);
    assert(my+34+12*21+8>=368);
    action(392);
    before=relations_get_affinity(4,target);
    for(int t=0;t<600 && relations_get_affinity(4,target)==before;t++)advance(.05f);
    assert(relations_get_affinity(4,target)!=before);capture("14-ultima-acao-efeito");
    assert(eventlog_dump("events.txt"));
    char path[1024];snprintf(path,sizeof path,"%s/events.txt",shots);assert(eventlog_dump(path));
    shutdown_systems();SDL_DestroyRenderer(g_renderer);SDL_DestroyWindow(g_window);SDL_Quit();dlclose(lib);
    puts("PLAYER PASS: SDL down/up -> menu -> escolha -> quarto -> passagem -> sala -> pessoa -> menu no clique -> efeito social -> objeto -> efeito -> ultima opcao sobre HUD.");
    return 0;
}
