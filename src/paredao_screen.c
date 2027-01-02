/* Original STRINGS and GRAPH assets; all mutations are dispatched by input. */
#include "paredao_screen.h"
#include "simulation.h"
#include "game.h"
#include "window.h"
#include "font.h"
#include "artwork.h"
#include "menu.h"
#include "roster.h"
#include "profile.h"
#include <stdio.h>
#include <string.h>
static void center(const char *text, int y, unsigned color, int scale) {
    font_draw_text(text,320-font_measure_text(text)*scale/2,y,color,scale);
}
static void button(int id) {
    window_draw_rect(237,425,166,30,0x32b2);
    center(menu_get_string(id),434,0xffff,1);
}
static int title_id(SimulationScreen s) {
    switch(s) {
    case SIM_SELECT:return 2; case SIM_PROFILE:return 80; case SIM_PROVA:return 30;
    case SIM_NOMINATION:return 40; case SIM_GROUP:return 50;
    case SIM_WINNER:return 64; case SIM_GAMEOVER:return 223;
    default:return 60;
    }
}
static const char *pname(GameState *g, int id) {
    return id >= 0 && id < GAME_MAX_PARTICIPANTS ? g->participants[id].name : "";
}
static void contestants(bool selection) {
    GameState *g=game_get_state();
    int width=selection?78:144, left=selection?30:32;
    for(int i=0;i<12;i++) {
        int x=left+(i%4)*width,y=107+(i/4)*99;
        bool enabled=simulation_eligible(i), active=game_is_participant_active(i);
        bool chosen=selection && i==simulation_selected();
        window_draw_rect(x,y,width-6,94,chosen?0x5bd6:enabled?0x19ad:0x1087);
        artwork_portrait(i,x+(width-6-56)/2,y+4,56,56);
        font_draw_text(g->participants[i].name,x+3,y+66,active?0xffff:0x7bef,1);
        if(!selection) {
            char label[64];
            label[0]='\0';
            if(!active) snprintf(label,sizeof label,menu_get_string(roster_eliminated_string_id(i)),"");
            else if(i==simulation_leader()) snprintf(label,sizeof label,menu_get_string(450),"");
            else if(i==simulation_indicated()) snprintf(label,sizeof label,menu_get_string(451),"");
            char votes[40];
            if(simulation_screen()==SIM_GROUP && simulation_stage()==2) {
                snprintf(votes,sizeof votes,"%d %s",simulation_group_votes(i),menu_get_string(62));
                snprintf(label,sizeof label,"%s",votes);
            }
            font_draw_text(label,x+3,y+81,enabled?0xff6a:0x9cf3,1);
        }
    }
    if(selection) {
        int id=simulation_selected(); const RosterEntry *r=roster_get(id);
        if(!r) return;
        artwork_portrait(id,394,107,96,96);
        char line[100]; snprintf(line,sizeof line,"%s %s",menu_get_string(4),r->name);
        font_draw_text(line,365,210,0xff6a,1);
        snprintf(line,sizeof line,"%s %d %s",menu_get_string(5),r->age,menu_get_string(6));
        font_draw_text(line,365,228,0xffff,1);
        font_draw_text(menu_get_string(7),365,246,0xbdf7,1);
        font_draw_text(r->job,365,262,0xffff,1);
        for(int a=0;a<8;a++) {
            int y=284+a*16;
            font_draw_text(menu_get_string(8+a),365,y,0xffff,1);
            for(int j=0;j<5;j++) window_draw_rect(493+j*22,y,18,10,j<r->attributes[a]?0xff6a:0x318a);
        }
    }
}
void paredao_screen_render(void) {
    SimulationScreen s=simulation_screen(); if(s==SIM_HOUSE)return;
    GameState *g=game_get_state(); int stage=simulation_stage();
    window_clear(0x0846); artwork_image(2,0,0);
    window_draw_rect(16,22,608,442,0x0868);
    center(menu_get_string(title_id(s)),38,0xff6a,s==SIM_GAMEOVER?1:2);
    if(s==SIM_SELECT) {
        center(menu_get_string(3),76,0xffff,1); contestants(true); button(26);
    } else if(s==SIM_PROFILE) {
        int chosen = stage ? simulation_ball(simulation_player()) : -1;
        profile_render(simulation_profile_game(), stage, chosen,
                       simulation_profile_secret());
        if(stage) button(26);
    } else if(s==SIM_NOMINATION || s==SIM_GROUP) {
        center(simulation_message(),78,0xffff,1); contestants(false);
        if(s==SIM_NOMINATION && stage) {
            const char *name=pname(g,simulation_indicated());
            center(name,410,0xff6a,1);
        }
        if(s==SIM_GROUP && stage==2) {
            char line[100];snprintf(line,sizeof line,"%s %s",menu_get_string(54),pname(g,simulation_group()));
            center(line,410,0xff6a,1);
        }
        if(stage || simulation_watching() || (s==SIM_NOMINATION && simulation_leader()!=simulation_player())) button(70);
        else center(menu_get_string(s==SIM_NOMINATION ? 42 : 51),435,0xffff,1);
    } else if(s==SIM_PROVA) {
        center(simulation_message(),91,0xffff,1);
        if(stage<2) {
            artwork_region(15,0,0,60,36,230,165,180,108);
            center(menu_get_string(31),299,0xff6a,1);
            if(stage==0) button(70);
        } else {
            int id=simulation_leader(); artwork_portrait(id,266,135,108,108);
            center(pname(g,id),261,0xff6a,2);
            center(menu_get_string(simulation_prova_result_id()),307,0xffff,1);
            if(simulation_prova_detail_id()>=0)
                center(menu_get_string(simulation_prova_detail_id()),329,0xff6a,1);
            button(70);
        }
    } else if(s==SIM_PAREDAO || s==SIM_RESULT || s==SIM_WINNER) {
        if (strcmp(simulation_message(), menu_get_string(title_id(s))) != 0)
            center(simulation_message(),79,0xffff,1);
        int n=g->voting.nominee_count,w=174,gap=16;
        if(n<0)n=0;
        if(n>3)n=3;
        int left=n>0?(640-(n*w+(n-1)*gap))/2:0;
        for(int i=0;i<n;i++) {
            int id=g->voting.nominees[i],x=left+i*(w+gap);
            if(id<0||id>=GAME_MAX_PARTICIPANTS) continue;
            window_draw_rect(x,115,w,243,id==simulation_eliminated()?0x780b:0x19ad);
            artwork_portrait(id,x+37,128,100,100);
            font_draw_text(g->participants[id].name,x+12,244,0xffff,1);
            if(s!=SIM_PAREDAO) {
                char line[60]; snprintf(line,sizeof line,"%d%% %s",simulation_percent(id),menu_get_string(62));
                font_draw_text(line,x+12,273,0xff6a,1);
                { int pct=simulation_percent(id); if(pct<0)pct=0; if(pct>100)pct=100;
                  window_draw_rect(x+12,295,150*pct/100,10,0xff6a); }
                if(s!=SIM_WINNER && id==simulation_eliminated()) {
                    snprintf(line,sizeof line,menu_get_string(roster_eliminated_string_id(id)),"");
                    font_draw_text(line,x+12,327,0xffff,1);
                }
            }
        }
        if(s==SIM_WINNER) {
            int rank=simulation_position(simulation_player());
            center(menu_get_string(rank>=1 && rank<=3?219+rank:223),387,0xff6a,1);
            center(pname(g,simulation_winner()),407,0xffff,1);
            button(20);
        } else {
            if(s==SIM_RESULT)center(pname(g,simulation_eliminated()),389,0xff6a,1);
            button(70);
        }
    } else if(s==SIM_GAMEOVER) {
        artwork_portrait(simulation_player(),260,130,120,120);
        center(pname(g,simulation_player()),275,0xff6a,2);
        button(70);
    }
}
/* Same hit boxes used by the SDL handler and its integration test. */
void paredao_screen_click(int x,int y) {
    SimulationScreen s=simulation_screen(); int stage=simulation_stage();
    if(s==SIM_SELECT || ((s==SIM_NOMINATION || s==SIM_GROUP) && stage==0)) {
        int width=s==SIM_SELECT?78:144,left=s==SIM_SELECT?30:32;
        if(x>=left && x<left+4*width && y>=107 && y<404) {
            int col=(x-left)/width,row=(y-107)/99;
            if((x-left)%width<width-6 && (y-107)%99<94)simulation_choose(row*4+col);
            return;
        }
    }
    if(s==SIM_PROFILE && stage==0) {
        int cell=profile_cell_at(x,y);
        if(cell>=0)simulation_profile(cell);
        return;
    }
    if(s==SIM_PROVA && stage==1) {
        if(x>=230 && x<410 && y>=165 && y<273)simulation_dismiss();
        return;
    }
    if(x>=237 && x<403 && y>=425 && y<455) {
        if(s==SIM_WINNER)simulation_init(2002); else simulation_dismiss();
    }
}
void paredao_screen_key(int key) {
    SimulationScreen s=simulation_screen();
    if(key>=1073741903 && key<=1073741906 && s==SIM_SELECT) {
        int step=key==1073741903?1:key==1073741904?-1:key==1073741905?4:-4;
        int sel=simulation_selected(); if(sel<0||sel>=12)sel=0;
        simulation_choose((sel+step+12)%12); return;
    }
    if(key==13 || key==32) {
        if(s==SIM_WINNER)simulation_init(2002); else simulation_dismiss();
    }
}
int paredao_screen_show(void) { paredao_screen_render(); return simulation_eliminated(); }
