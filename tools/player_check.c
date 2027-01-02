/* Playable regression through the application's SDL queue and renderer.
 * No direct menu, walk, interaction or participant-position assignments.
 * SDL dummy is used because the sandbox cannot bind X11 listening sockets. */
#define main bbb_application_main
#include "../src/main.c"
#undef main
#include <assert.h>
#include <dlfcn.h>
#include <unistd.h>
#include <math.h>
#include "rooms.h"

/* Test-only view of the production backend, see options_audio_probe.c. */
void sdl_dyn_audio_pause(bool paused); /* sdl_dyn.h redefines stub SDL types */
int options_audio_percent(void);
uint64_t options_audio_energy(void);
static unsigned option_checks;
#define OPTION_CHECK(condition) do { assert(condition); ++option_checks; } while (0)

static int (*push_event)(SDL_Event *);
static int (*read_pixels)(SDL_Renderer *,const void *,uint32_t,void *,int);
static int (*add_timer)(uint32_t,uint32_t (*)(uint32_t,void *),void *);
static const char *shots;
static uint32_t stop_loop(uint32_t interval,void *context) {
    (void)interval;(void)context;
    SDL_Event e;memset(&e,0,sizeof e);e.type=SDL_QUIT;
    assert(push_event(&e)==1);return 0;
}
static void pump(void) {
    run_frame(0);
}
static void mouse(int x,int y,bool pressed) {
    assert(x>=0 && x<640 && y>=0 && y<480);
    int ww,wh; SDL_GetWindowSize(g_window,&ww,&wh);
    SDL_Event e; memset(&e,0,sizeof e);
    e.type=pressed?SDL_MOUSEBUTTONDOWN:SDL_MOUSEBUTTONUP;
    e.button.button=1; e.button.x=(x*ww+639)/640; e.button.y=(y*wh+479)/480;
    assert(push_event(&e)==1); pump();
}
static void click(int x,int y) {
    printf("CLICK %d %d screen=%d\n",x,y,simulation_screen());
    mouse(x,y,true); mouse(x,y,false);
}
static void key(int sym) {
    SDL_Event e;memset(&e,0,sizeof e);e.type=SDL_KEYDOWN;e.key.keysym.sym=sym;
    assert(push_event(&e)==1);pump();
}
static void capture(const char *name) {
    char path[1024];
    int ww,wh; SDL_GetWindowSize(g_window,&ww,&wh);
    uint16_t *pixels=malloc((size_t)ww*wh*2);assert(pixels);
    render_frame();
    assert(read_pixels(g_renderer,NULL,SDL_PIXELFORMAT_RGB565,pixels,ww*2)==0);
    uint16_t *fb=window_get_framebuffer();
    for(int y=0;y<480;y++)for(int x=0;x<640;x++)
        assert(pixels[((2*y+1)*wh/960)*ww+(2*x+1)*ww/1280]==fb[y*640+x]);
    snprintf(path,sizeof path,"%s/%s.ppm",shots,name);
    FILE *f=fopen(path,"wb");assert(f);fprintf(f,"P6\n%d %d\n255\n",ww,wh);
    for(int i=0;i<ww*wh;i++) {
        unsigned c=pixels[i];
        unsigned char rgb[]={((c>>11)*255+15)/31,(((c>>5)&63)*255+31)/63,((c&31)*255+15)/31};
        assert(fwrite(rgb,1,3,f)==3);
    }
    assert(fclose(f)==0);free(pixels);
}
static void advance(float seconds) {
    for(float t=0;t<seconds;t+=.05f) {
        run_frame(.05f);
        if(simulation_screen()!=SIM_HOUSE) {
            /* The first leader event occurs after 60 house seconds. Use the
             * visible controls, just as a player must, then keep playing. */
            assert(simulation_screen()==SIM_PROVA);
            if(simulation_stage()==0)click(320,440);
            if(simulation_stage()==1)click(320,210);
            if(simulation_stage()==2)click(320,440);
            assert(simulation_screen()==SIM_HOUSE);
        }
        Participant *p=game_get_participant(simulation_player());
        assert(!walk_blocked(p->x,p->y));
    }
}
static void autonomy_test(void) {
    int changed[12]={0},effects[12]={0},max_rooms=0;
    int px[12],py[12];
    for(int i=0;i<12;i++){px[i]=game_get_participant(i)->x;py[i]=game_get_participant(i)->y;}
    key('m');assert(house_view_overview());
    for(int second=0;second<120;second++) {
        advance(1);
        bool rooms[ROOM_COUNT]={false};int occupied=0;
        for(int i=0;i<12;i++) {
            Participant *p=game_get_participant(i);
            if(p->x!=px[i] || p->y!=py[i])changed[i]++;
            px[i]=p->x;py[i]=p->y;
            const char *state=autonomy_fsm_state(i);
            if(strcmp(state,"DEFAULT") && strncmp(state,"WALK",4))effects[i]++;
            RoomId r=rooms_at_point(p->x,p->y);if(r>=0 && r<ROOM_COUNT)rooms[r]=true;
        }
        for(int i=0;i<ROOM_COUNT;i++)occupied+=rooms[i];
        if(occupied>max_rooms)max_rooms=occupied;
        if(second==0 || second==39 || second==79 || second==119) {
            char name[80];snprintf(name,sizeof name,"15-autonomia-%03d",second+1);capture(name);
        }
    }
    for(int i=0;i<12;i++)if(i!=simulation_player()) {
        printf("AUTONOMY actor=%d moved_seconds=%d performing_seconds=%d final=(%d,%d) fsm=%s\n",
            i,changed[i],effects[i],px[i],py[i],autonomy_fsm_state(i));
    }
    for(int i=0;i<12;i++)if(i!=simulation_player())
        assert(changed[i]>=5 && effects[i]>=5);
    printf("AUTONOMY maximum simultaneous occupied rooms=%d\n",max_rooms);assert(max_rooms>=4);
    key('m');
}
static void info_test(int y,MenuState expected,const char *name) {
    /* Help's first section has 15 wrapped lines: the final page clamps at 4. */
    int page=expected==MENU_STATE_HELP?4:11;
    click(320,y); assert(menu_get_state()==expected);assert(menu_info_offset()==0);
    capture(name);
    mouse(460,355,true);assert(menu_info_offset()==page);
    uint32_t started=SDL_GetTicks();
    g_running=true;assert(add_timer(1500,stop_loop,NULL));main_loop();
    assert(SDL_GetTicks()-started>=1400 && menu_info_offset()==page);
    g_running=true;
    for(int i=0;i<90;i++) {
        run_frame(1.f/60);
        /* A held-button backend may report its state repeatedly. */
        mouse(460,355,true);assert(menu_info_offset()==page);
    }
    mouse(460,355,false);capture(expected==MENU_STATE_HELP?"00b-ajuda-um-clique":"00d-creditos-um-clique");
    click(184,355);assert(menu_info_offset()==0);
    key(1073741902);assert(menu_info_offset()==page);
    SDL_Event e;memset(&e,0,sizeof e);e.type=SDL_KEYDOWN;e.key.repeat=1;e.key.keysym.sym=1073741902;
    for(int i=0;i<20;i++){assert(push_event(&e)==1);pump();assert(menu_info_offset()==page);}
    key(1073741899);assert(menu_info_offset()==0);
    if(expected==MENU_STATE_HELP) {
        key(1073741905);assert(menu_info_offset()==1);
        key(1073741906);assert(menu_info_offset()==0);
    }
    click(320,355);assert(menu_get_state()==MENU_STATE_MAIN);
    printf("SCROLL state=%d hold90frames=%d repeat20keys=%d release-and-back=0\n",expected,page,page);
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

static void open_options(void) {
    key(SDLK_ESCAPE); OPTION_CHECK(menu_get_state()==MENU_STATE_PAUSE);
    click(320,197); OPTION_CHECK(menu_get_state()==MENU_STATE_OPTIONS);
}

static void resume_options(void) {
    click(270,307); OPTION_CHECK(menu_get_state()==MENU_STATE_PAUSE);
    click(320,271); OPTION_CHECK(!menu_is_active() && simulation_screen()==SIM_HOUSE);
}

static float house_second(void) {
    float before=daycycle_get_time();
    for(int i=0;i<4;i++)run_frame(.25f);
    OPTION_CHECK(simulation_screen()==SIM_HOUSE);
    return daycycle_get_time()-before;
}

static void options_test(void) {
    OPTION_CHECK(audio_events_available() && options_audio_percent()==37);
    /* Keep the real SDL device open, but freeze its callback position so PCM
     * energies at different volumes refer to exactly the same music samples. */
    sdl_dyn_audio_pause(true);
    float frozen=daycycle_get_time();
    int frozen_day=game_get_day();
    Config original=g_config, loaded;
    key(SDLK_ESCAPE); OPTION_CHECK(menu_get_state()==MENU_STATE_PAUSE);
    capture("16-pausa");
    click(320,197); OPTION_CHECK(menu_get_state()==MENU_STATE_OPTIONS);
    OPTION_CHECK(g_config.day_minutes==4 && g_config.volume==37 && !g_config.show_walls);
    capture("17-opcoes-inicial");
    click(500,166); OPTION_CHECK(g_config.day_minutes==4); /* outside the row */
    click(430,166); OPTION_CHECK(g_config.day_minutes==5);
    mouse(430,166,true); /* one extra step even if held/reported for 90 frames */
    for(int i=0;i<90;i++) { run_frame(1.f/60); mouse(430,166,true); }
    mouse(430,166,false);
    OPTION_CHECK(g_config.day_minutes==6 && simulation_day_minutes()==6);
    click(220,166);key(1073741904);
    OPTION_CHECK(g_config.day_minutes==4);
    for(int i=0;i<20;i++)click(220,166);
    OPTION_CHECK(g_config.day_minutes==3 && simulation_day_minutes()==3);
    OPTION_CHECK(daycycle_get_time()==frozen && game_get_day()==frozen_day);
    capture("18-opcoes-minimo");
    resume_options();
    float fast=house_second();
    OPTION_CHECK(fabsf(fast-4.f/3)<.002f);
    open_options();
    for(int i=0;i<20;i++)click(430,166);
    OPTION_CHECK(g_config.day_minutes==10 && simulation_day_minutes()==10);
    capture("19-opcoes-maximo");
    resume_options();
    float slow=house_second();
    OPTION_CHECK(fabsf(slow-.4f)<.002f && fast>slow*3);
    open_options();
    for(int i=0;i<6;i++)click(220,166);
    OPTION_CHECK(g_config.day_minutes==4);

    click(220,213); OPTION_CHECK(g_config.volume==36 && options_audio_percent()==36);
    key(1073741903); OPTION_CHECK(g_config.volume==37 && options_audio_percent()==37);
    for(int i=0;i<40;i++)click(220,213);
    OPTION_CHECK(g_config.volume==0 && options_audio_percent()==0);
    uint64_t mute=options_audio_energy();
    OPTION_CHECK(mute==0);capture("20-opcoes-mudo");
    /* At 1%, the original music index truncates to 0 (1*75/100).
     * Include original UI effect 19 to test the first nonzero effect index. */
    audio_event(AUDIO_EV_CLICK);
    click(430,213); OPTION_CHECK(g_config.volume==1 && options_audio_percent()==1);
    uint64_t one=options_audio_energy();
    OPTION_CHECK(one>0);capture("21-opcoes-volume-1");
    bool exact=true;
    for(int p=2;p<=50;p++) {
        click(430,213);exact &= g_config.volume==p && options_audio_percent()==p;
    }
    uint64_t half=options_audio_energy();
    for(int p=51;p<=99;p++) {
        click(430,213);exact &= g_config.volume==p && options_audio_percent()==p;
    }
    uint64_t almost=options_audio_energy();
    click(430,213); OPTION_CHECK(g_config.volume==100 && options_audio_percent()==100);
    uint64_t full=options_audio_energy();
    OPTION_CHECK(exact && one<half && half<almost && almost<full);
    for(int i=0;i<3;i++)click(430,213);
    OPTION_CHECK(g_config.volume==100 && options_audio_percent()==100);
    capture("22-opcoes-volume-100");
    for(int p=99;p>=0;p--) {
        click(220,213);exact &= g_config.volume==p && options_audio_percent()==p;
    }
    OPTION_CHECK(exact && options_audio_energy()==0);
    for(int i=0;i<63;i++)click(430,213);
    OPTION_CHECK(g_config.volume==63 && options_audio_percent()==63);
    click(220,260); OPTION_CHECK(g_config.show_walls);
    key(' '); OPTION_CHECK(!g_config.show_walls);
    key(' '); OPTION_CHECK(g_config.show_walls);
    key(SDLK_ESCAPE); OPTION_CHECK(menu_get_state()==MENU_STATE_PAUSE);
    OPTION_CHECK(config_load(&loaded,"bbb.cfg") && loaded.volume==63 &&
        loaded.day_minutes==4 && loaded.show_walls);
    click(320,197); OPTION_CHECK(menu_get_state()==MENU_STATE_OPTIONS);
    OPTION_CHECK(g_config.volume==63 && g_config.day_minutes==4 && g_config.show_walls);
    capture("23-opcoes-persistidas");
    resume_options();
    OPTION_CHECK(config_load(&loaded,"bbb.cfg") && loaded.volume==63 &&
        loaded.day_minutes==4 && loaded.show_walls);
    OPTION_CHECK(g_config.fullscreen==original.fullscreen &&
        g_config.difficulty==original.difficulty && g_config.game_speed==original.game_speed);
    capture("24-opcoes-retorno-casa");
    sdl_dyn_audio_pause(false);
    printf("OPTIONS PASS: %u checks; all 101 percent indices preserved; PCM energy "
        "0=%llu 1=%llu 50=%llu 99=%llu 100=%llu; calendar per second 3min=%.6f 10min=%.6f\n",
        option_checks,(unsigned long long)mute,(unsigned long long)one,
        (unsigned long long)half,(unsigned long long)almost,(unsigned long long)full,fast,slow);
}

int main(int argc,char **argv) {
    assert(argc==2); shots=argv[1];
    setvbuf(stdout,NULL,_IONBF,0);
    char *dat=realpath("extracted/BBB.DAT",NULL);
    char temp[1024];
    assert(snprintf(temp,sizeof temp,"%s/.tmp/player-XXXXXX",shots)<(int)sizeof temp);
    assert(dat && mkdtemp(temp) && chdir(temp)==0);
    /* Persisted settings before application startup, in the isolated player
     * directory. Gameplay remains driven only by the application's SDL input. */
    Config initial;config_defaults(&initial);
    initial.volume=37;initial.day_minutes=4;initial.show_walls=false;
    assert(config_save(&initial,"bbb.cfg"));
    setenv("SDL_VIDEODRIVER","dummy",1);setenv("SDL_AUDIODRIVER","dummy",1);
    assert(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)==0);
    void *lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL);assert(lib);
    push_event=dlsym(lib,"SDL_PushEvent");read_pixels=dlsym(lib,"SDL_RenderReadPixels");
    add_timer=dlsym(lib,"SDL_AddTimer");assert(push_event && read_pixels && add_timer);
    g_window=SDL_CreateWindow(WINDOW_TITLE,0,0,DEFAULT_WIDTH,DEFAULT_HEIGHT,SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE);assert(g_window);
    g_renderer=SDL_CreateRenderer(g_window,-1,SDL_RENDERER_SOFTWARE);assert(g_renderer);
    assert(init_systems(dat));free(dat);
    OPTION_CHECK(audio_events_available() && options_audio_percent()==37);
    capture("01-menu");
    info_test(249,MENU_STATE_HELP,"00a-ajuda");
    info_test(296,MENU_STATE_CREDITS,"00c-creditos");
    click(320,155);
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
    /* Click an opaque shoe/leg, not the transparent gap between both feet. */
    int hit_x=-1,hit_y=-1;
    for(int dy=1;dy<=16 && hit_x<0;dy++)for(int dx=-12;dx<=12;dx++)
        if(house_input_at(edge_x+dx,edge_y-dy)==edge) {
            hit_x=edge_x+dx;hit_y=edge_y-dy;break;
        }
    assert(hit_x>=0);click(hit_x,hit_y);
    assert(house_input_target()==6);
    house_input_menu_bounds(&mx,&my,&w,&h);
    assert(mx==640-w && my==480-h);
    printf("EDGE_MENU click=(%d,%d) bounds=(%d,%d,%d,%d)\n",hit_x,hit_y,mx,my,w,h);
    capture("05b-menu-bordas");
    click(mx+230,my+16);assert(!house_input_menu_open());
    /* Floor click from the bedroom, then walking across its diagonal exit. */
    int x,y; house_view_project(222,151,&x,&y);click(x,y);
    assert(!house_input_menu_open() && walk_is_moving(4));
    advance(1);capture("06-passagem");
    for(int phase=0;phase<4;phase++) {
        run_frame(.125f);
        assert(walk_is_moving(4));
        char name[80];snprintf(name,sizeof name,"06b-andar-%d",phase);capture(name);
    }
    for(int t=0;t<800 && walk_is_moving(4);t++)advance(.05f);
    Participant *p=game_get_participant(4);
    printf("ROOM_EXIT position=(%d,%d)\n",p->x,p->y);
    assert(abs(p->x-222)<=3 && abs(p->y-151)<=3);capture("07-fora-quarto");
    house_view_project(240,163,&x,&y);click(x,y);
    assert(!house_input_menu_open());advance(5);
    printf("LIVING_ROOM position=(%d,%d) room=%d\n",p->x,p->y,rooms_at_point(p->x,p->y));
    assert(rooms_at_point(p->x,p->y)==ROOM_SALA);capture("08-sala");
    /* Search the current camera first; autonomous NPCs can all have left
     * the living room. M exposes the actual bodies across the house. */
    int target=-1;bool person_overview=false;
    for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    if(target<0) {
        key('m');assert(house_view_overview());person_overview=true;
        for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    }
    assert(target>=0);capture("09-menu-no-clique");
    int before=relations_get_affinity(4,target);
    action(380);assert(walk_is_moving(4));
    if(person_overview)key('m');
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
    assert(!strcmp(autonomy_fsm_state(4),"SIT"));advance(2);
    printf("OBJECT fsm=%s sleep=%.2f->%.2f\n",autonomy_fsm_state(4),sleep,simulation_needs()[4].sleep);
    assert(simulation_needs()[4].sleep>sleep);
    /* A visible effect: the HUD's 63px energy bar must actually grow. */
    assert((int)(simulation_needs()[4].sleep*63/100)>(int)(sleep*63/100));
    capture("12-sentar-efeito");
    /* A low menu row overlaps HUD: it must reach the same handler. */
    target=-1;person_overview=false;
    for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    if(target<0) {
        key('m');assert(house_view_overview());person_overview=true;
        for(int i=0;i<12 && target<0;i++)if(i!=4 && person_click(i))target=i;
    }
    assert(target>=0);capture("13-menu-completo");
    house_input_menu_bounds(&mx,&my,&w,&h);
    assert(my+34+12*21+8>=368);
    action(392);
    if(person_overview)key('m');
    before=relations_get_affinity(4,target);
    for(int t=0;t<600 && relations_get_affinity(4,target)==before;t++)advance(.05f);
    assert(relations_get_affinity(4,target)!=before);capture("14-ultima-acao-efeito");
    autonomy_test();
    options_test();
    assert(eventlog_dump("events.txt"));
    char path[1024];snprintf(path,sizeof path,"%s/events.txt",shots);assert(eventlog_dump(path));
    shutdown_systems();SDL_DestroyRenderer(g_renderer);SDL_DestroyWindow(g_window);SDL_Quit();dlclose(lib);
    puts("PLAYER PASS: SDL down/up -> menu -> escolha -> quarto -> passagem -> sala -> pessoa -> menu no clique -> efeito social -> objeto -> efeito -> ultima opcao sobre HUD.");
    return 0;
}
