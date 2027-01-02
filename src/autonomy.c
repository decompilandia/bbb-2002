/* Per-participant walk -> perform -> outcome FSM. STRINGS 380..416 and
 * original named YES/NO states supply actions; numerical tuning is port code. */
#include "autonomy.h"
#include "game.h"
#include "walk.h"
#include "rooms.h"
#include "relations.h"
#include "eventlog.h"
#include "daycycle.h"
#include "simulation.h"
#include "menu.h"
#include "roster.h"
#include "pool.h"
#include "confessional.h"
#include "house_objects.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int action, partner, third, last_action, last_chore;
    float timer, approach_timer;
    int follow_x, follow_y;
    bool moving, resolved;
    int guest_of;
    float retry;
    char fsm[32];
} Actor;
static Actor actors[GAME_MAX_PARTICIPANTS];
static const int defaults[]={412,400,411,380,415};
static void log_action(int id,const char *outcome) {
    Actor *a=&actors[id];
    const char *other=a->partner>=0?game_get_state()->participants[a->partner].name:"";
    eventlog_addf(game_get_day(),(int)(daycycle_get_time()/10+6)%24,"%s: %s %s - %s",
        game_get_state()->participants[id].name,menu_get_string(a->action),other,outcome);
}
void autonomy_reset(void) {
    memset(actors,0,sizeof actors);
    for(int i=0;i<GAME_MAX_PARTICIPANTS;i++) {
        actors[i].action=actors[i].partner=actors[i].third=-1;
        actors[i].last_action=actors[i].last_chore=-1;
        actors[i].guest_of=-1;
        strcpy(actors[i].fsm,"DEFAULT");
    }
}
static bool valid(int id) { GameState *g37=game_get_state(); return g37 && id>=0 && id<g37->participant_count && id<GAME_MAX_PARTICIPANTS && game_is_participant_active(id); }
static void notice(const char *msg) {
    if (!msg) return;
    eventlog_add(game_get_day(),(int)(daycycle_get_time()/10+6)%24,msg);
}
static void abort_object(int id,const char *msg,Participant *p) {
    Actor *a=&actors[id];
    if(msg)notice(msg);
    a->action=-1; a->moving=false; strcpy(a->fsm,"DEFAULT");
    p->state=PARTICIPANT_STATE_ALIVE;
}
static void begin(int id,int action,int partner,int third,int x,int y) {
    Actor *a=&actors[id]; a->action=action; a->partner=partner; a->third=third;
    a->guest_of=-1;
    a->timer=a->approach_timer=0; a->resolved=false; a->moving=true;
    a->follow_x=x; a->follow_y=y;
    strcpy(a->fsm,partner>=0?"WALK_PERSON":"WALK"); walk_order(id,x,y);
}
void autonomy_walk(int id,int x,int y) {
    if(valid(id))begin(id,-2,-1,-1,x,y);
}
static int low_need(int id,int action) {
    const Needs *n=&simulation_needs()[id];
    float acceptance=0,motivation=0,energy=10,food=10,hygiene=20;
    if(action==384) { acceptance=35; motivation=25; energy=25; hygiene=30; }
    if(action==385) { acceptance=50; motivation=25; hygiene=40; }
    if(action==386 || action==387) { acceptance=60; motivation=25; hygiene=50; }
    if(action==381 || action==382)motivation=25;
    if(action==390 || action==392)hygiene=0;
    /* 412/414 sao a via de recuperar Alimentacao (STRING 362); nao se
     * bloqueia comer/roubar por fome baixa. */
    if(action==412 || action==414)food=0;
    if(action==399 || action==400)energy=food=hygiene=0;
    if(action>=409 && action<=411)hygiene=food=energy=0;
    if(n->acceptance<acceptance)return 375;
    if(n->fun<motivation)return 376;
    if(n->sleep<energy)return 377;
    if(n->hunger<food)return 378;
    if(n->hygiene<hygiene)return 379;
    return 0;
}
bool autonomy_action_available(int id,int target,int action) {
    if(!valid(id)||!valid(target)||id==target)return false;
    int r=relations_get_affinity(id,target);
    Relations *rel=relations_get_state();
    if(action==381 && r<=-40)return false;
    if(action==382 && (r<=-60 || (game_get_participant(target)->state!=PARTICIPANT_STATE_COOKING &&
                               game_get_participant(target)->state!=PARTICIPANT_STATE_SWEEPING)))return false;
    if(action==384 && r<0)return false;
    if(action==385 && r<=20)return false;
    if((action==386 || action==387) && (r<=40 || (id<6)==(target<6)))return false;
    if(action==388 && (r<0 || simulation_indicated()<0 || simulation_group()>=0))return false;
    if(action==389) {
        bool found=false;
        for(int j=0;j<12;j++)if(rel->witnessed[id][j]==target+1)found=true;
        if(!found)return false;
    }
    if(action==390 && rel->love[id]!=target+1)return false;
    if(action==391 && r>=-60)return false;
    return low_need(id,action)==0;
}
static void witness(int offender,int victim) {
    if(!valid(victim))return;
    Participant *p=game_get_participant(offender);
    for(int i=0;i<12;i++)if(valid(i) && i!=offender) {
        Participant *o=game_get_participant(i);
        if(abs(o->x-p->x)<110 && abs(o->y-p->y)<65)
            relations_get_state()->witnessed[i][offender]=victim+1;
    }
}
bool autonomy_interact(int id,int partner,int action,int third) {
    if(!valid(id)||!valid(partner)||id==partner||action<380||action>392)return false;
    if(!autonomy_action_available(id,partner,action)) {
        int reason=low_need(id,action);
        if(reason) {
            char msg[180]; snprintf(msg,sizeof msg,menu_get_string(reason),menu_get_string(action));
            eventlog_add(game_get_day(),6,msg);
        }
        return false;
    }
    if(action==388 && (!valid(third)||third==id||third==partner))return false;
    /* A real menu takes time to use. Once accepted, the NPC waits for the
     * approaching speaker instead of walking away for the whole timeout. */
    if(partner!=simulation_player()) {
        /* Autonomous invitations wait for an idle recipient. Cancelling an
         * NPC's route/activity on every invitation starves that NPC forever. */
        if(id!=simulation_player() &&
           (actors[partner].guest_of>=0 || actors[partner].action!=-1))return false;
        walk_stop(partner);
        actors[partner].action=-1; actors[partner].moving=false;
        actors[partner].guest_of=id;
    }
    Participant *p=game_get_participant(partner);
    begin(id,action,partner,third,p->x+12,p->y+8); return true;
}
void autonomy_object(int id,int action,int x,int y) {
    if(!valid(id) || action<399 || action>416)return;
    Participant *p=game_get_participant(id);
    /* STRINGS 466-468: mesa compartilhada de um unico preparo. */
    if(action==408 && simulation_table_food()>=0) {
        abort_object(id,simulation_table_busy_message(),p);
        return;
    }
    if((action==412 || action==414) && simulation_table_food()<0) {
        abort_object(id,simulation_table_message(),p);
        return;
    }
    int reason=low_need(id,action);
    if(reason) {
        char msg[180];
        snprintf(msg,sizeof msg,menu_get_string(reason),menu_get_string(action));
        abort_object(id,msg,p);
        return;
    }
    begin(id,action,-1,-1,x,y);
}
void autonomy_order(int id,int activity) {
    if(!valid(id)||activity<0||activity>4)return;
    if(activity==3) {
        GameState *g=game_get_state();
        for(int k=1;k<g->participant_count;k++) {
            int j=(id+k)%g->participant_count;
            if(valid(j)) { autonomy_interact(id,j,380,-1); return; }
        }
        return;
    }
    int action=defaults[activity];
    /* STRING 362: com fome, come o que houver na mesa ou prepara no fogao. */
    if(activity==0 && simulation_table_food()<0) action=408;
    /* Use the same furniture as clicking, preferring unclaimed destinations.
     * Room centres sent everyone to the same spot, sometimes inside a wall. */
    int best=-1; float score=INFINITY;
    Participant *p=game_get_participant(id);
    for(int k=0;k<house_objects_count;k++) {
        const HouseObject *o=&house_objects[k]; bool supports=false;
        for(int j=0;j<8 && o->actions[j];j++)if(o->actions[j]==action)supports=true;
        if(!supports)continue;
        float cost=hypotf(p->x-o->x,p->y-o->y)+(float)(rand()%20);
        for(int j=0;j<GAME_MAX_PARTICIPANTS;j++)
            if(j!=id && actors[j].action>=399 &&
               abs(actors[j].follow_x-o->x)<28 && abs(actors[j].follow_y-(o->y-12))<24)cost+=200;
        if(cost<score) { score=cost; best=k; }
    }
    if(best<0)return;
    const HouseObject *o=&house_objects[best];
    int x=o->x,y=o->y-12;
    /* Separate approaches to shared fixtures and pool water. */
    if(activity==0 || activity==2 || activity==4) {
        x+=(id%3-1)*10; y+=(id/3%3-1)*5;
    }
    autonomy_object(id,action,x,y);
}
int autonomy_social_chance(int id,int partner,int action) {
    if(!valid(id)||!valid(partner))return 0;
    int attr=action==381?ATTR_HUMOR:action==385||action==386?ATTR_LIBIDO:
        action==388?ATTR_CHARACTER:action==384?ATTR_FITNESS:ATTR_COMMUNICATION;
    int chance=40+roster_attribute(id,ATTR_CHARISMA)*4+roster_attribute(id,attr)*4+
        relations_get_affinity(partner,id)/3+(roster_attribute(id,ATTR_HYGIENE)-3)*2;
    int trait=simulation_trait(id);
    if((trait==3 && action==380)||(trait==7 && (action==385||action==386))||
       (trait==8 && action==381)||(trait==11 && action==388))chance+=18;
    if(trait==6 && action==380)chance-=18;
    if(trait==1 || trait==2)chance-=8;
    if(simulation_trait(partner)==5 && (action==388||action==389))chance-=18;
    if(action==391)chance+=roster_attribute(partner,ATTR_EMOTION)*3+roster_attribute(id,ATTR_EMOTION)*2;
    if(trait==9 && action==391)chance+=15;
    if(trait==0 && (action==380 || action==384))chance+=8;
    if(action==386)chance-=20;
    if(chance<5)chance=5;
    if(chance>95)chance=95;
    return chance;
}
const char *autonomy_fsm_state(int id) { return id>=0 && id<GAME_MAX_PARTICIPANTS?actors[id].fsm:"DEFAULT"; }
const char *autonomy_activity_name(int id) {
    if(!valid(id))return "Eliminado do BBB";
    if(walk_is_moving(id))return "Caminhando";
    return actors[id].action>=380?menu_get_string(actors[id].action):"Na casa";
}
static void social_result(int id,Needs *n) {
    Actor *a=&actors[id]; int target=a->partner,action=a->action;
    if(!valid(target))return;
    const char *states[]={"TALKING","JOKING","PRAISE","KISSING","DANCING","FLIRTING",
        "KISSING","SLEEP","CONSPIRACY","GOSSIP","BREAK","RECONCILE","SWEAR"};
    bool yes=rand()%100<autonomy_social_chance(id,target,action);
    Relations *rel=relations_get_state();
    if(action==386 && rel->love[id]==target+1 && rel->love[target]==id+1)yes=true;
    if(action==386 && yes) {
        if(rel->love[id] && rel->love[id]!=target+1)witness(id,rel->love[id]-1);
        if(relations_get_affinity(id,target)>60 && !rel->love[id] && !rel->love[target]) {
            rel->love[id]=target+1; rel->love[target]=id+1;
        }
    }
    if(action==390) {
        rel->love[id]=0;
        if(rel->love[target]==id+1)rel->love[target]=0;
    }
    if(action==392)yes=true;
    snprintf(a->fsm,sizeof a->fsm,"%s_%s",states[action-380],yes?"YES":"NO");
    int delta=yes?4+roster_attribute(id,ATTR_COMMUNICATION): -5;
    if(action==392)delta=-20;
    if(action==391 && yes)delta=25;
    if(action==390) {
        delta=-10;
        strcpy(a->fsm,rel->witnessed[id][target]==id+1?"BREAK_CORRECT":"BREAK_WRONG");
    }
    relations_add_affinity(id,target,delta); relations_add_affinity(target,id,delta);
    int popularity=action==388||action==392?-5:yes?2:-1;
    if(action==388 && yes) {
        relations_form_alliance(id,target);
        rel->conspiracy[target]=a->third+1;
        witness(id,a->third);
        relations_add_affinity(target,a->third,-25);
    }
    if(action==389) {
        n->acceptance-=2; popularity=yes?2:0;
        for(int j=0;j<12;j++)if(rel->witnessed[id][j]==target+1) {
            if(yes)relations_add_affinity(target,j,-20);
            rel->witnessed[id][j]=0;
        }
    }
    if(action==382 && yes) {
        if(actors[target].last_chore>=401 && actors[target].last_chore<=406)strcpy(a->fsm,"PRAISE_SWEEP");
        if(actors[target].last_chore==408)strcpy(a->fsm,"PRAISE_COOK");
    }
    /* Repeating the same action loses public appeal (STRINGS 367/368). */
    if(action==390 || action==392)popularity=rel->witnessed[id][target]==id+1?3:-5;
    if(a->last_action==action)popularity-=3;
    simulation_popularity_add(id,popularity); a->last_action=action;
    needs_apply_fun(n,yes?6:1); n->sleep-=1;
    log_action(id,yes?"Sim":"Não");

}
static void object_effect(int id,Needs *n,float dt) {
    Actor *a=&actors[id]; int act=a->action; Participant *p=game_get_participant(id);
    switch(act) {
    case 399: case 400:
        p->state=act==400?PARTICIPANT_STATE_SLEEPING:PARTICIPANT_STATE_ALIVE;
        strcpy(a->fsm,act==400?"SLEEP":"SIT"); needs_apply_sleep(n,dt*(act==400?7:3)*(simulation_trait(id)==4?1.2f:1)); break;
    case 401: case 402: case 403: case 404: case 405: case 406:
        p->state=PARTICIPANT_STATE_SWEEPING; strcpy(a->fsm,"SWEEPING");
        n->acceptance+=dt; n->fun-=dt*.2f; a->last_chore=act; break;
    case 407:
        p->state=PARTICIPANT_STATE_EXERCISE; strcpy(a->fsm,"EXERCISE");
        n->acceptance+=dt*.7f; needs_apply_fun(n,dt); n->sleep-=dt*.4f*(6-roster_attribute(id,ATTR_FITNESS)); break;
    case 408:
        if(!a->resolved && !simulation_cook_table(id)) {
            abort_object(id,simulation_table_busy_message(),p); return;
        }
        p->state=PARTICIPANT_STATE_COOKING; strcpy(a->fsm,"COOKING");
        n->acceptance+=dt; a->last_chore=act; break;
    case 409: case 410: case 411:
        p->state=PARTICIPANT_STATE_BATH; strcpy(a->fsm,act==409?"WASH":act==410?"SHIT":"BATH");
        needs_apply_hygiene(n,dt*(5+roster_attribute(id,ATTR_HYGIENE))); break;
    case 412: case 414:
        if(!a->resolved && !(act==414 ? simulation_steal_table(id)
                                       : simulation_eat_table(id))) {
            abort_object(id,simulation_table_message(),p); return;
        }
        p->state=PARTICIPANT_STATE_EATING; strcpy(a->fsm,act==414?"STEAL":"EAT");
        needs_apply_eat(n,dt*7); break;
    case 413: strcpy(a->fsm,"CONFESS"); needs_apply_fun(n,dt*2); break;
    case 415: case 416: {
        p->state=PARTICIPANT_STATE_SWIMMING; strcpy(a->fsm,"SWIM");
        /* Frente 17: ganhos de nadar pelo modulo pool (STRING 469),
         * area real da piscina de rooms.c (375,205,115x85); o restante
         * de diversao mantem o balanco anterior (5/s no total). */
        static SwimState swim[GAME_MAX_PARTICIPANTS];
        PoolArea pool; pool_area_set(&pool,375,205,115,85);
        if (pool_swim_update(&swim[id],&pool,p->x,p->y,n,dt))
            needs_apply_fun(n,dt*(5.0f-POOL_FUN_GAIN_PER_SEC));
        else { needs_apply_fun(n,dt*5); needs_apply_hygiene(n,dt*2); }
        n->acceptance+=dt*.3f; break; }
    }
    if(!a->resolved) {
        a->resolved=true;
        simulation_popularity_add(id,act==414?-8:act==400?-1:2);
        if(act==413) confessional_record(id,game_get_day(),
            (int)(daycycle_get_time()/10+6)%24,(int)n->fun);
        if(act==414 && simulation_leader()>=0) {
            relations_add_affinity(simulation_leader(),id,-15); witness(id,simulation_leader());
        }
        if(act==408 || act==401 || act==403)for(int j=0;j<12;j++)if(j!=id && valid(j))relations_add_affinity(j,id,2);
        log_action(id,"feito");
        if(act==408)notice(simulation_table_message());
    }
}
void autonomy_actor_update(int id,Needs *n,float dt) {
    if(!n||dt<=0||!isfinite(dt)||!valid(id))return;
    Actor *a=&actors[id]; Participant *p=game_get_participant(id);
    float motivation=n->fun;
    needs_update(n,dt*.18f);
    int trait=simulation_trait(id);
    if(trait==4)n->sleep=n->sleep>dt*.04f?n->sleep-dt*.04f:0;
    if(trait==10)n->hunger=n->hunger>dt*.03f?n->hunger-dt*.03f:0;
    float base=40+roster_attribute(id,ATTR_HUMOR)*5+(trait==0?10:trait==2?-10:0);
    if(motivation>=base && n->fun<base)n->fun=base;
    if(motivation<base)n->fun=motivation; /* Motivation has a personality floor, manual. */
    if(a->guest_of>=0) {
        int host=a->guest_of;
        if(valid(host) && actors[host].partner==id && actors[host].action>=380 &&
           actors[host].action<=392) {
            p->state=actors[host].moving?PARTICIPANT_STATE_ALIVE:PARTICIPANT_STATE_TALKING;
            strcpy(a->fsm,actors[host].moving?"WALK_PERSON":"LISTENING");
            return;
        }
        a->guest_of=-1;
        strcpy(a->fsm,"DEFAULT"); p->state=PARTICIPANT_STATE_ALIVE;
    }
    if(a->action==-1) {
        /* The human participant never receives an autonomous movement order. */
        if(id==simulation_player() && !simulation_watching())return;
        a->retry-=dt;
        if(a->retry>0)return;
        a->retry=.5f+(float)(id%4)*.2f;
        int urgent=needs_get_urgent(n), action=urgent;
        if(100-needs_get_priority(n,urgent)>45) {
            int trait=simulation_trait(id);
            action=trait==4?1:trait==10?0:trait==6?4:rand()%5;
        }
        if(action==3) {
            int partner=(id+1+rand()%11)%12;
            if(valid(partner))autonomy_interact(id,partner,380+rand()%6,-1);
        } else {
            /* Avoid every hungry actor queuing at the single kitchen. */
            int users=0;
            for(int j=0;j<GAME_MAX_PARTICIPANTS;j++)
                if(j!=id && actors[j].action==defaults[action])users++;
            if(action==0)for(int j=0;j<GAME_MAX_PARTICIPANTS;j++)
                if(j!=id && actors[j].action==408)users++;
            if(users>=(action==0 || action==2?2:3) &&
               100-needs_get_priority(n,urgent)>20)action=action==4?1:4;
            autonomy_order(id,action);
        }
        return;
    }
    if(a->moving) {
        a->approach_timer+=dt;
        if(a->approach_timer>45) {
            walk_stop(id); a->action=-1; a->moving=false; a->retry=1;
            strcpy(a->fsm,"DEFAULT"); return;
        }
        if(a->partner>=0) {
            if(!valid(a->partner)) { walk_stop(id); abort_object(id,NULL,p); return; }
            Participant *b=game_get_participant(a->partner);
            bool near=abs(p->x-b->x)<=35 && abs(p->y-b->y)<=25;
            if(near)walk_finish_near(id,20);
            if(!near || walk_is_moving(id)) {
                a->timer+=dt;
                if(a->timer>40) { walk_stop(id); abort_object(id,NULL,p); return; }
                if(!walk_is_moving(id) || (a->approach_timer>=.5f &&
                   (abs(a->follow_x-b->x-12)>12 || abs(a->follow_y-b->y-8)>8))) {
                    a->follow_x=b->x+12; a->follow_y=b->y+8; a->approach_timer=0;
                    walk_order(id,a->follow_x,a->follow_y);
                }
                return;
            }
        } else if(a->action>=399) {
            /* Several actors may use the same furniture. An accessible
             * approach within the separation radius is sufficient; waiting
             * for an occupied exact waypoint used to stall forever. */
            if(!walk_finish_near(id,10)) {
                if(!walk_is_moving(id)) {
                    a->action=-1; a->moving=false; a->retry=1;
                    strcpy(a->fsm,"DEFAULT");
                }
                return;
            }
        } else if(walk_is_moving(id))return;
        a->moving=false; a->timer=0;
    }
    a->timer+=dt;
    if(a->action==-2) { a->action=-1; strcpy(a->fsm,"DEFAULT"); return; }
    if(a->action<399) {
        p->state=PARTICIPANT_STATE_TALKING;
        if(!a->resolved) { social_result(id,n); a->resolved=true; }
    } else object_effect(id,n,dt);
    if(n->acceptance>100)n->acceptance=100;
    if(n->acceptance<0)n->acceptance=0;
    if(n->sleep<0)n->sleep=0;
    if(n->fun<0)n->fun=0;
    p->room_id=rooms_at_point(p->x,p->y);
    p->stamina=(uint8_t)n->sleep; p->social=(uint8_t)n->acceptance;
    if(a->timer>12) { a->action=-1; strcpy(a->fsm,"DEFAULT"); p->state=PARTICIPANT_STATE_ALIVE; }
}
void autonomy_update(Needs *n,float dt) { autonomy_actor_update(simulation_player(),n,dt); }
