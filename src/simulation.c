/* Player-centred flow evidenced by STRINGS 2..15, 30..64, 80..219, 220..223.
 * Scheduling and probability formulas are documented reconstructions. */
#include "simulation.h"
#include "game.h"
#include "fsm.h"
#include "autonomy.h"
#include "walk.h"
#include "daycycle.h"
#include "relations.h"
#include "eventlog.h"
#include "audio_events.h"
#include "house_input.h"
#include "house_view.h"
#include "menu.h"
#include "roster.h"
#include "publicvote.h"
#include "final_ranking.h"
#include "profile.h"
#include "config.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

static struct {
    Needs needs[GAME_MAX_PARTICIPANTS];
    int leader, indicated, group, eliminated, week, player, selected, stage, winner;
    int trait[16], ball[16], popularity[16], ballots[16], percent[16];
    int player_vote;
    unsigned seed;
    bool watching, final;
    int ranking[16];
    int table_food; /* -1 sem comida; sinonimo de autor em STRINGS 466-468. */
    SimulationScreen screen;
    char message[180];
} sim;
static bool initialized;
static float day_scale = 1.0f; /* 4 min default day (daycycle DAY_SECONDS 240). */
static void report(const char *fmt, ...) {
    char msg[256]; va_list ap; va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap); va_end(ap);
    eventlog_add(game_get_day(), (int)(daycycle_get_time()/10+6)%24, msg);
    printf("[BBB] Dia %d: %s\n", game_get_day(), msg);
}
static void notice(SimulationScreen screen, int string_id) {
    sim.screen = screen; sim.stage = 0;
    snprintf(sim.message, sizeof sim.message, "%s", menu_get_string(string_id));
    report("%s", sim.message);
}
static void message(int id) { snprintf(sim.message,sizeof sim.message,"%s",menu_get_string(id)); }
static int least_liked(int who, int exclude, bool group) {
    int best = -1, score = 1000;
    GameState *g = game_get_state();
    for (int i = 0; i < g->participant_count; i++) {
        if (!game_is_participant_active(i) || i == who || i == exclude || (group && i == sim.indicated)) continue;
        int a = relations_get_affinity(who, i);
        if(group && relations_get_state()->conspiracy[who]==i+1)a-=200;
        if (a < score) { score = a; best = i; }
    }
    return best;
}
static void assign_balls(void) {
    int choices[12]; for (int i = 0; i < 12; i++) choices[i] = i;
    /* The player's chosen ball is kept; every housemate takes a different ball. */
    int ball = sim.ball[sim.player];
    choices[ball] = choices[0]; choices[0] = ball;
    for (int i = 11; i > 1; i--) {
        int j = 1+rand()%i, temp = choices[i]; choices[i] = choices[j]; choices[j] = temp;
    }
    int next = 1;
    for (int i = 0; i < 12; i++) if (i != sim.player) sim.ball[i] = choices[next++];
}
static void open_envelope(void) {
    int alive[12], count = 0;
    for (int i = 0; i < 12; i++) if (game_is_participant_active(i)) alive[count++] = i;
    unsigned draw = sim.seed*1664525u + (unsigned)sim.week*1013904223u;
    sim.leader = alive[(draw >> 8) % (unsigned)count];
    sim.stage = 2; message(33);
    report("%s %s - %s %s", sim.message, game_get_state()->participants[sim.leader].name,
           menu_get_string(simulation_prova_result_id()),
           simulation_prova_detail_id() >= 0 ? menu_get_string(simulation_prova_detail_id()) : "");
}
static void start_public(void) {
    GameState *g = game_get_state();
    sim.final = game_get_alive_count() == 3;
    if (sim.final) {
        int ids[3], n=0;
        for (int i=0;i<g->participant_count;i++) if (game_is_participant_active(i)) ids[n++]=i;
        game_start_voting(ids[0],ids[1],ids[2]);
    } else game_start_voting(sim.indicated,sim.group,-1);
    memset(sim.percent,0,sizeof sim.percent);
    notice(SIM_PAREDAO, sim.final ? 347 : 61);
    audio_event(AUDIO_EV_PAREDAO_FORMED);
}
static void count_group(void) {
    GameState *g = game_get_state();
    memset(sim.ballots,0,sizeof sim.ballots);
    for (int i=0;i<g->participant_count;i++) {
        if (!game_is_participant_active(i)) continue;
        int vote = i == sim.player && !sim.watching ? sim.player_vote : least_liked(i,sim.leader,true);
        if (vote >= 0) { sim.ballots[vote]++; report("Voto do Grupo: %s -> %s",g->participants[i].name,g->participants[vote].name); }
    }
    sim.group = -1;
    for (int i=0;i<g->participant_count;i++) {
        if (!game_is_participant_active(i) || i==sim.leader || i==sim.indicated) continue;
        if (sim.group < 0 || sim.ballots[i]>sim.ballots[sim.group] ||
            (sim.ballots[i]==sim.ballots[sim.group] && relations_get_affinity(sim.leader,i)<relations_get_affinity(sim.leader,sim.group))) sim.group=i;
    }
    sim.stage=2; message(53);
    report("%s - %s %s",sim.message,menu_get_string(54),g->participants[sim.group].name);
}
static void public_result(void) {
    GameState *g = game_get_state();
    float weights[3];
    for (int j=0;j<g->voting.nominee_count;j++) {
        int id=g->voting.nominees[j];
        weights[j] = sim.final ? 101-sim.popularity[id] : sim.popularity[id]+1;
    }
    publicvote_run(sim.seed+(unsigned)sim.week*7919u,g->voting.nominees,g->voting.nominee_count,weights);
    int voted=publicvote_eliminated();
    for (int j=0;j<g->voting.nominee_count;j++) {
        int id=g->voting.nominees[j]; sim.percent[id]=publicvote_percent(id);
        g->participants[id].votes_received=(uint16_t)sim.percent[id];
    }
    g->voting.votes_cast=100;
    if (sim.final) {
        sim.winner=voted; sim.ranking[voted]=1;
        int second=-1, third=-1;
        for(int j=0;j<3;j++) {
            int id=g->voting.nominees[j];
            if(id==voted) continue;
            if(second<0 || sim.percent[id]>sim.percent[second]) { third=second; second=id; }
            else third=id;
        }
        sim.ranking[second]=2; sim.ranking[third]=3;
        game_remove_participant(second); game_remove_participant(third);
        g->voting.elimination_active=false;
        notice(SIM_WINNER,64); report("%s %s",sim.message,g->participants[voted].name);
        /* Frente 17: lugar do jogador na final (STRINGS 220-223) pelo
         * modulo final_ranking, a partir dos percentuais do publico. */
        {
            int ids[3], pcs[3];
            for (int j=0;j<3;j++) { ids[j]=g->voting.nominees[j]; pcs[j]=sim.percent[ids[j]]; }
            FinalThreeResult fr;
            if (final_three_resolve(ids,pcs,sim.player,&fr)==0)
                report("%s",menu_get_string(fr.line_ids[1]));
        }
        audio_event(AUDIO_EV_WINNER); return;
    } else {
        sim.eliminated=game_resolve_elimination();
        sim.ranking[sim.eliminated]=game_get_alive_count()+1;
    }
    audio_event(AUDIO_EV_ELIMINATION);
    notice(SIM_RESULT,63);
    report("%s %s (%d%%)",sim.message,g->participants[sim.eliminated].name,sim.percent[sim.eliminated]);
}
static void scheduled(DaycycleEvent ev, int day, DayPhase phase, void *user) {
    (void)phase; (void)user;
    if (game_get_alive_count()<=1) return;
    switch(ev) {
    case DAYCYCLE_EVENT_LEADER_CHALLENGE:
        sim.indicated=sim.group=-1; sim.player_vote=-1;
        if (game_get_alive_count()==3) { start_public(); break; }
        memset(relations_get_state()->conspiracy,0,sizeof relations_get_state()->conspiracy);
        sim.leader=-1; assign_balls(); notice(SIM_PROVA,34); break;
    case DAYCYCLE_EVENT_NOMINATION:
        if (sim.leader<0 || sim.final) break;
        notice(SIM_NOMINATION,sim.leader==sim.player && !sim.watching ? 42 : 41); break;
    case DAYCYCLE_EVENT_PAREDAO:
        if (sim.final) break;
        notice(SIM_GROUP,sim.watching ? 52 : 51); break;
    case DAYCYCLE_EVENT_ELIMINATION:
        if (day>1 && game_is_voting_active()) public_result();
        break;
    default: break;
    }
}
void simulation_init(unsigned seed) {
    srand(seed); memset(&sim,0,sizeof sim);
    sim.seed=seed; sim.leader=sim.indicated=sim.group=sim.eliminated=sim.winner=-1;
    sim.table_food=-1;
    sim.week=1; sim.player=sim.selected=0; sim.player_vote=-1;
    game_start_new(); eventlog_init(); relations_init(); publicvote_init();
    GameState *g=game_get_state();
    for(int i=0;i<g->participant_count;i++) {
        needs_init(&sim.needs[i]);
        sim.needs[i].acceptance=40+roster_attribute(i,ATTR_CHARISMA)*5;
        sim.needs[i].fun=40+roster_attribute(i,ATTR_HUMOR)*5;
        sim.trait[i]=i; sim.ball[i]=i;
        sim.popularity[i]=45+roster_attribute(i,ATTR_CHARACTER)*2;
        for(int j=i+1;j<g->participant_count;j++) relations_set_affinity(i,j,rand()%61-30);
    }
    daycycle_init(); daycycle_register_callback(scheduled,NULL);
    walk_reset(); walk_place_participants(); autonomy_reset(); fsm_init(); fsm_bind_needs(sim.needs);
    house_input_init(); house_view_follow(); initialized=true;
    notice(SIM_SELECT,3);
}
void simulation_shutdown(void) { initialized=false; fsm_bind_needs(NULL); }
void simulation_update(float dt) {
    GameState *g=game_get_state();
    if(!initialized || g->paused || dt<=0) return;
    while(dt>.00001f && sim.screen==SIM_HOUSE && game_get_alive_count()>1) {
        float step=dt>.1f ? .1f : dt; dt-=step;
        int day=g->current_day;
        fsm_update(step); walk_update(step); daycycle_update(step * day_scale);
        if(g->current_day!=day) {
            report("Dia %d - semana %d",g->current_day,sim.week);
            /* Recent conduct fades, in accordance with help strings 367/368. */
            for (int i=0;i<12;i++) {
                int baseline=45+roster_attribute(i,ATTR_CHARACTER)*2;
                if (sim.popularity[i]<baseline) sim.popularity[i]++;
                else if (sim.popularity[i]>baseline) sim.popularity[i]--;
            }
        }
    }
}
bool simulation_eligible(int id) {
    if(!initialized || !game_is_participant_active(id)) return false;
    if(sim.screen==SIM_SELECT) return true;
    if(sim.screen==SIM_NOMINATION) return sim.stage==0 && sim.leader==sim.player && !sim.watching && id!=sim.leader;
    if(sim.screen==SIM_GROUP) return sim.stage==0 && !sim.watching && id!=sim.player && id!=sim.leader && id!=sim.indicated;
    return false;
}
bool simulation_choose(int id) {
    if(!simulation_eligible(id)) return false;
    if(sim.screen==SIM_SELECT) { sim.selected=id; return true; }
    if(sim.screen==SIM_NOMINATION) {
        sim.indicated=id; sim.stage=1; message(43);
        report("%s %s",sim.message,game_get_state()->participants[id].name); return true;
    }
    sim.player_vote=id; sim.stage=1; message(52); report("Seu voto: %s",game_get_state()->participants[id].name); return true;
}
bool simulation_profile(int ball) {
    if(!initialized || sim.screen!=SIM_PROFILE || sim.stage!=0 || ball<0 || ball>=12 ||
       sim.player<0 || sim.player>=GAME_MAX_PARTICIPANTS ||
       !game_is_participant_active(sim.player)) return false;
    sim.ball[sim.player]=ball; sim.trait[sim.player]=ball; sim.stage=1; message(90+ball);
    report("Perfil: %s - %s",game_get_state()->participants[sim.player].name,sim.message); return true;
}
bool simulation_vote(int id) { return sim.screen==SIM_GROUP && simulation_choose(id); }
void simulation_dismiss(void) {
    switch(sim.screen) {
    case SIM_SELECT:
        sim.player=sim.selected; game_get_state()->active_participant_id=sim.player;
        notice(SIM_PROFILE, profile_prompt_id(profile_game_for(sim.seed, sim.player))); break;
    case SIM_PROFILE:
        if(sim.stage!=1) return;
        assign_balls(); sim.screen=SIM_HOUSE; house_view_follow(); report("Voce entrou na casa: %s",game_get_state()->participants[sim.player].name); break;
    case SIM_PROVA:
        if(sim.stage==0) { sim.stage=1; message(32); }
        else if(sim.stage==1) open_envelope();
        else sim.screen=SIM_HOUSE;
        break;
    case SIM_NOMINATION:
        if(sim.stage==0) {
            if(sim.leader==sim.player && !sim.watching) return;
            sim.indicated=least_liked(sim.leader,-1,false); sim.stage=1; message(43);
            report("%s %s",sim.message,game_get_state()->participants[sim.indicated].name);
        } else sim.screen=SIM_HOUSE;
        break;
    case SIM_GROUP:
        if(sim.stage==0) {
            if(!sim.watching) return;
            sim.stage=1; message(52);
        } else if(sim.stage==1) count_group();
        else start_public();
        break;
    case SIM_PAREDAO: sim.screen=SIM_HOUSE; break;
    case SIM_RESULT:
        sim.week++;
        if(game_get_alive_count()==1) { notice(SIM_WINNER,64); audio_event(AUDIO_EV_WINNER); }
        else if(sim.eliminated==sim.player && !sim.watching) notice(SIM_GAMEOVER,223);
        else sim.screen=SIM_HOUSE;
        break;
    case SIM_GAMEOVER: sim.watching=true; sim.screen=SIM_HOUSE; report("Acompanhando a temporada apos eliminacao; seu participante permanece o mesmo."); break;
    default: break;
    }
}
void simulation_auto(void) {
    if(sim.screen==SIM_PROFILE && sim.stage==0) { simulation_profile(3); return; }
    if((sim.screen==SIM_NOMINATION || sim.screen==SIM_GROUP) && sim.stage==0) {
        for(int i=0;i<12;i++) if(simulation_eligible(i)) { simulation_choose(i); return; }
    }
    simulation_dismiss();
}
SimulationScreen simulation_screen(void) { return sim.screen; }
const char *simulation_message(void) { return sim.message; }
Needs *simulation_needs(void) { return sim.needs; }
/* STRINGS 466-468: um unico slot de comida preparada na mesa (sem contador
 * %d nas strings; o estado e presenca + autor, inferencia marcada). */
int simulation_table_food(void) { return sim.table_food; }
bool simulation_cook_table(int actor) {
    if(!initialized || actor<0 || actor>=GAME_MAX_PARTICIPANTS ||
       !game_is_participant_active(actor) || sim.table_food>=0) return false;
    sim.table_food=actor;
    return true;
}
static bool take_table(void) {
    if(!initialized || sim.table_food<0) return false;
    sim.table_food=-1;
    return true;
}
bool simulation_eat_table(int actor) {
    if(actor<0 || actor>=GAME_MAX_PARTICIPANTS || !game_is_participant_active(actor)) return false;
    return take_table();
}
bool simulation_steal_table(int actor) {
    if(actor<0 || actor>=GAME_MAX_PARTICIPANTS || !game_is_participant_active(actor)) return false;
    return take_table();
}
const char *simulation_table_message(void) {
    static char buf[180];
    GameState *g=game_get_state();
    if(sim.table_food<0 || sim.table_food>=g->participant_count ||
       !game_is_participant_active(sim.table_food))
        snprintf(buf,sizeof buf,menu_get_string(468),"");
    else
        snprintf(buf,sizeof buf,menu_get_string(467),"",
                 g->participants[sim.table_food].name);
    return buf;
}
const char *simulation_table_busy_message(void) {
    static char buf[180];
    snprintf(buf,sizeof buf,menu_get_string(466),"");
    return buf;
}
int simulation_stage(void) { return sim.stage; }
int simulation_profile_game(void) { return profile_game_for(sim.seed, sim.player); }
int simulation_profile_secret(void) { return profile_secret_for(sim.seed, sim.player); }
void simulation_set_day_minutes(int minutes) {
    if (minutes < CONFIG_DAY_MINUTES_MIN) minutes = CONFIG_DAY_MINUTES_MIN;
    if (minutes > CONFIG_DAY_MINUTES_MAX) minutes = CONFIG_DAY_MINUTES_MAX;
    day_scale = 4.0f / (float)minutes;
}
int simulation_day_minutes(void) { return (int)(4.0f / day_scale + 0.5f); }
int simulation_selected(void) { return sim.selected; }
int simulation_player(void) { return sim.player; }
bool simulation_watching(void) { return sim.watching; }
int simulation_trait(int id) { return id>=0 && id<16 ? sim.trait[id] : 0; }
int simulation_ball(int id) { return id>=0 && id<16 ? sim.ball[id] : 0; }
int simulation_popularity(int id) { return id>=0 && id<16 ? sim.popularity[id] : 0; }
void simulation_popularity_add(int id,int delta) { if(id>=0 && id<16) { sim.popularity[id]+=delta; if(sim.popularity[id]<0) sim.popularity[id]=0; if(sim.popularity[id]>100) sim.popularity[id]=100; } }
int simulation_group_votes(int id) { return id>=0 && id<16 ? sim.ballots[id] : 0; }
int simulation_percent(int id) { return id>=0 && id<16 ? sim.percent[id] : 0; }
int simulation_indicated(void) { return sim.indicated; }
int simulation_group(void) { return sim.group; }
bool simulation_final(void) { return sim.final; }
int simulation_position(int id) { return id>=0 && id<16 ? sim.ranking[id] : 0; }
int simulation_leader(void) { return sim.leader; }
/* 9 formas de resultado em STRINGS 198-219: traco, bola, personagem, carta,
 * dados menor, dados maior, balao, xadrez (Rei), bau, concha sao 10 textos;
 * dados menor/maior alternam na mesma variante. Rodizio por semana. */
int simulation_prova_variant(void) { return (sim.week > 0 ? sim.week - 1 : 0) % 9; }
int simulation_prova_result_id(void) {
    static const int ids[9] = {198, 199, 200, 201, 214, 216, 217, 218, 219};
    int v = simulation_prova_variant();
    if (v == 4 && (sim.week % 2 == 0)) return 215; /* dados: maior nas semanas pares */
    return ids[v];
}
int simulation_prova_detail_id(void) {
    int ball = sim.leader >= 0 ? sim.ball[sim.leader] % 12 : 0;
    switch (simulation_prova_variant()) {
    case 0: return 90 + ball;   /* traco de perfil 90-101 */
    case 1: return 102 + ball;  /* bola 102-113 */
    case 2: return 114 + ball;  /* personagem 114-125 */
    case 3: return 202 + ball;  /* carta As..Dama 202-213 */
    default: return -1;         /* dados/balao/xadrez/bau/concha: frase completa */
    }
}
int simulation_eliminated(void) { return sim.eliminated; }
int simulation_week(void) { return sim.week; }
int simulation_winner(void) {
    if(game_get_alive_count()!=1) return -1;
    for(int i=0;i<12;i++) if(game_is_participant_active(i)) return i;
    return -1;
}
/* Versioned port extension; old extensions are deliberately not reinterpreted. */
void simulation_save(FILE *fp) {
    if(!initialized) return;
    unsigned magic=0x53494d33, size=sizeof sim;
    fwrite(&magic,4,1,fp); fwrite(&size,4,1,fp); fwrite(&sim,sizeof sim,1,fp);
    fwrite(relations_get_state(),sizeof(Relations),1,fp);
}
void simulation_load(FILE *fp) {
    unsigned magic=0,size=0; typeof(sim) restored; Relations rel;
    bool ok=fread(&magic,4,1,fp)==1 && magic==0x53494d33 && fread(&size,4,1,fp)==1 && size==sizeof sim &&
        fread(&restored,sizeof restored,1,fp)==1 && fread(&rel,sizeof rel,1,fp)==1;
    if(ok && restored.screen>=0 && restored.screen<SIM_SCREEN_COUNT && restored.player>=0 && restored.player<12) {
        /* Slots/percentuais fora da faixa (save corrompido) nao podem
         * virar indice de participants[] depois: saneia antes de aplicar. */
        int *slots[]={&restored.leader,&restored.indicated,&restored.group,
                      &restored.eliminated,&restored.winner,&restored.player_vote};
        for(unsigned s=0;s<sizeof slots/sizeof *slots;s++)
            if(*slots[s]<-1 || *slots[s]>=GAME_MAX_PARTICIPANTS) *slots[s]=-1;
        if(restored.selected<0 || restored.selected>=GAME_MAX_PARTICIPANTS)
            restored.selected=restored.player;
        if(restored.week<1) restored.week=1;
        if(restored.stage<0) restored.stage=0;
        if(restored.stage>2) restored.stage=2;
        for(int i=0;i<16;i++) {
            if(restored.percent[i]<0) restored.percent[i]=0;
            if(restored.percent[i]>100) restored.percent[i]=100;
            if(restored.trait[i]<0 || restored.trait[i]>=12) restored.trait[i]=i%12;
            if(restored.ball[i]<0 || restored.ball[i]>=12) restored.ball[i]=i%12;
            if(restored.ballots[i]<0) restored.ballots[i]=0;
            if(restored.ranking[i]<0 || restored.ranking[i]>16) restored.ranking[i]=0;
        }
        if(restored.table_food < -1 || restored.table_food >= GAME_MAX_PARTICIPANTS)
            restored.table_food=-1;
        sim=restored; *relations_get_state()=rel;
    } else {
        memset(&sim,0,sizeof sim); sim.seed=2002; sim.week=1;
        sim.player=game_get_state()->active_participant_id;
        if(sim.player<0 || sim.player>=12) sim.player=0;
        sim.leader=sim.indicated=sim.group=sim.eliminated=-1;
        sim.table_food=-1;
        sim.watching=!game_is_participant_active(sim.player);
        for(int i=0;i<16;i++) { needs_init(&sim.needs[i]); sim.popularity[i]=50; sim.ball[i]=sim.trait[i]=i%12; }
        if(game_get_alive_count()==1) sim.screen=SIM_WINNER;
    }
    initialized=true; game_get_state()->active_participant_id=sim.player;
    int saved_tick=game_get_state()->day_tick;
    daycycle_init(); daycycle_register_callback(scheduled,NULL);
    game_get_state()->day_tick=saved_tick; daycycle_restore();
    walk_reset(); fsm_init(); fsm_bind_needs(sim.needs); house_input_init();
}
