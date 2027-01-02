/* ===== src/house_input.c ===== */
#include "house_input.h"
#include "game.h"
#include "house_view.h"
#include "simulation.h"
#include "autonomy.h"
#include "house_objects.h"
#include "menu.h"
#include "artwork.h"
#include "font.h"
#include "window.h"
#include <string.h>

static Participant *g_selected = NULL;
static HouseInputLog g_log = {0};

static float dist2(int x1, int y1, int x2, int y2) {
    float dx = (float)x1 - x2;
    float dy = (float)y1 - y2;
    return dx*dx + dy*dy;
}

Participant *house_input_at(int x, int y) {
    if (y < HOUSE_SCENE_TOP || y >= HOUSE_SCENE_BOTTOM) return NULL;
    GameState *gs = game_get_state();
    if (!gs) return NULL;
    Participant *front = NULL;
    float scale = house_view_scale();
    float radius2 = 17*17*scale*scale;
    for (int i = 0; i < gs->participant_count && i < GAME_MAX_PARTICIPANTS; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
        int sx, sy; house_view_project(p->x,p->y,&sx,&sy);
        if ((dist2(sx, sy, x, y) <= radius2 ||
            (x >= sx-20*scale && x <= sx+20*scale && y >= sy-72*scale && y <= sy)) &&
            (!front || p->y >= front->y)) front = p;
    }
    return front;
}

void house_input_init(void) {
    house_input_close();
    g_selected = NULL;
    memset(&g_log, 0, sizeof(g_log));
}

void house_input_shutdown(void) {
    house_input_init();
}

static int target=-1, object=-1, actions[16], count;
enum { MENU_WIDTH=244, MENU_HEADER=34, MENU_ROW=21 };
static int menu_x, menu_y, click_x, click_y;
static void place_menu(void) {
    int height=MENU_HEADER+count*MENU_ROW;
    menu_x=click_x; menu_y=click_y;
    if(menu_x>640-MENU_WIDTH)menu_x=640-MENU_WIDTH;
    if(menu_y>480-height)menu_y=480-height;
    if(menu_x<0)menu_x=0;
    if(menu_y<0)menu_y=0;
}
void house_input_menu_bounds(int *x,int *y,int *w,int *h) {
    if(x)*x=menu_x;
    if(y)*y=menu_y;
    if(w)*w=MENU_WIDTH;
    if(h)*h=count?MENU_HEADER+count*MENU_ROW:0;
}
static bool conspiracy;
void house_input_close(void) { target=object=-1; count=0; conspiracy=false; }
bool house_input_menu_open(void) { return count>0; }
int house_input_target(void) { return target; }
int house_input_action_count(void) { return count; }
int house_input_action_id(int row) { return row>=0 && row<count ? actions[row] : -1; }
static const char *participant_name(int id) {
    Participant *p = game_get_participant(id);
    return p ? p->name : menu_get_string(350);
}
const char *house_input_action_label(int row) {
    if(row<0 || row>=count)return menu_get_string(350);
    return conspiracy ? participant_name(actions[row])
                      : menu_get_string(actions[row]);
}
static bool act(int row) {
    int player=simulation_player();
    if(row<0 || row>=count)return false;
    if(conspiracy) {
        autonomy_interact(player,target,388,actions[row]); house_input_close(); return true;
    }
    int action=actions[row];
    if(action==388) {
        conspiracy=true; count=0;
        for(int i=0;i<12;i++)if(game_is_participant_active(i)&&i!=player&&i!=target)actions[count++]=i;
        place_menu();
        return true;
    }
    if(target>=0)autonomy_interact(player,target,action,-1);
    else {
        const HouseObject *o=&house_objects[object];
        autonomy_object(player,action,o->x,o->y-12);
    }
    house_input_close(); return true;
}
void house_input_render(void) {
    if(!count)return;
    window_draw_rect(menu_x,menu_y,MENU_WIDTH,MENU_HEADER+count*MENU_ROW,0x0868);
    window_draw_rect(menu_x,menu_y,MENU_WIDTH,2,0xff6a);
    const char *title=conspiracy?menu_get_string(394):target>=0?participant_name(target):menu_get_string(350);
    font_draw_text(title,menu_x+10,menu_y+10,0xff6a,1);
    artwork_region(33,0,0,16,16,menu_x+222,menu_y+9,16,16);
    for(int i=0;i<count;i++) {
        const char *text=conspiracy?participant_name(actions[i]):menu_get_string(actions[i]);
        window_draw_rect(menu_x+8,menu_y+MENU_HEADER+i*MENU_ROW,228,19,0x19ad);
        bool enabled=conspiracy || target<0 || autonomy_action_available(simulation_player(),target,actions[i]);
        font_draw_text(text,menu_x+15,menu_y+MENU_HEADER+4+i*MENU_ROW,enabled?0xffff:0x7bef,1);
    }
}
void house_input_click(int x, int y) {
    if(simulation_screen()!=SIM_HOUSE || simulation_watching())return;
    if(count && x>=menu_x && x<menu_x+MENU_WIDTH && y>=menu_y && y<menu_y+MENU_HEADER+count*MENU_ROW) {
        if(y>=menu_y+MENU_HEADER) {
            int row=(y-menu_y-MENU_HEADER)/MENU_ROW;
            if(conspiracy || target<0 || (row<count && autonomy_action_available(simulation_player(),target,actions[row])))act(row);
        } else house_input_close();
        return;
    }
    house_input_close();
    if(y<HOUSE_SCENE_TOP || y>=HOUSE_SCENE_BOTTOM)return;
    click_x=x; click_y=y;
    Participant *clicked=house_input_at(x,y);
    if(clicked && clicked->id>=0 && clicked->id<12 && clicked->id!=simulation_player()) {
        g_selected=clicked; target=clicked->id;
        for(int id=380;id<=392;id++)actions[count++]=id;
        place_menu();
        return;
    }
    float scale=house_view_scale();
    for(int i=house_objects_count-1;i>=0;i--) {
        int sx,sy; house_view_project(house_objects[i].x,house_objects[i].y,&sx,&sy);
        bool hit=house_objects[i].sprite>=0
            ? artwork_prop_hit(house_objects[i].sprite,sx,sy,scale,x,y)
            : (x>=sx-24*scale && x<sx+24*scale && y>=sy-35*scale && y<sy+10*scale);
        if(hit) {
            object=i;
            for(int j=0;j<8 && house_objects[i].actions[j];j++)actions[count++]=house_objects[i].actions[j];
            place_menu();
            return;
        }
    }
    int wx,wy;
    if(house_view_unproject(x,y,&wx,&wy))
        autonomy_walk(simulation_player(),wx,wy);
}
void house_input_update(float dt) { (void)dt; }
Participant *house_input_selected(void) { return g_selected; }
HouseInputLog *house_input_get_log(void) { return &g_log; }
void house_input_clear_log(void) { g_log.count=0; g_log.head=0; }
