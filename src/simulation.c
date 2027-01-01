/* Single simulation clock and state for the SDL window, --play and --season. */
#include "simulation.h"
#include "game.h"
#include "fsm.h"
#include "autonomy.h"
#include "walk.h"
#include "daycycle.h"
#include "relations.h"
#include "prova.h"
#include "eventlog.h"
#include "audio_events.h"
#include "house_input.h"
#include "house_view.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

static struct {
    Needs needs[GAME_MAX_PARTICIPANTS];
    int leader, indicated, eliminated, week;
    unsigned seed;
    bool public_voted;
    SimulationScreen screen;
    char message[160];
} sim;
static bool initialized;

static void report(const char *fmt, ...) {
    char msg[256]; va_list ap; va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap); va_end(ap);
    eventlog_add(game_get_day(), (int)(daycycle_get_time()/10.0f+6)%24, msg);
    printf("[BBB] Dia %d: %s\n", game_get_day(), msg);
}
static void notice(SimulationScreen screen, const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vsnprintf(sim.message, sizeof sim.message, fmt, ap); va_end(ap);
    sim.screen = screen;
    report("%s", sim.message);
}
static int least_liked(int who, int exclude) {
    GameState *g = game_get_state(); int result = -1, score = 1000;
    for (int i = 0; i < g->participant_count; i++) {
        if (!game_is_participant_active(i) || i == who || i == exclude) continue;
        int a = relations_get_affinity(who, i);
        if (a < score) { score = a; result = i; }
    }
    return result;
}
static void form_paredao(void) {
    GameState *g = game_get_state();
    int nom[3], n = 0, ballots[GAME_MAX_PARTICIPANTS] = {0};
    if (game_get_alive_count() == 2) {
        for (int i = 0; i < g->participant_count; i++)
            if (game_is_participant_active(i)) nom[n++] = i;
    } else {
        if (!game_is_participant_active(sim.indicated))
            sim.indicated = least_liked(sim.leader, -1);
        nom[n++] = sim.indicated;
        for (int i = 0; i < g->participant_count; i++) {
            if (!game_is_participant_active(i)) continue;
            int vote = least_liked(i, sim.leader);
            if (vote >= 0 && vote != sim.indicated) ballots[vote]++;
        }
        while (n < 3 && n < game_get_alive_count()-1) {
            int best = -1;
            for (int i = 0; i < g->participant_count; i++) {
                if (!game_is_participant_active(i) || i == sim.leader) continue;
                bool duplicate = false;
                for (int j = 0; j < n; j++) if (nom[j] == i) duplicate = true;
                if (!duplicate && (best < 0 || ballots[i] > ballots[best])) best = i;
            }
            if (best < 0) break;
            nom[n++] = best;
        }
    }
    if (n < 2) return;
    sim.public_voted = false;
    game_start_voting(nom[0], nom[1], n > 2 ? nom[2] : -1);
    /* Existing relations drive the automatic house vote; the player can add
       one public vote from the Paredao screen. Every active activity can vote. */
    for (int i = 0; i < g->participant_count; i++) {
        if (!game_is_participant_active(i)) continue;
        int vote = relations_vote_paredao(i, nom, n);
        if (vote == i || vote < 0) {
            for (int j = 0; j < n; j++) if (nom[j] != i) { vote = nom[j]; break; }
        }
        game_cast_vote(i, vote);
    }
    audio_event(AUDIO_EV_PAREDAO_FORMED);
    notice(SIM_PAREDAO, "Paredao: %s / %s%s%s", g->participants[nom[0]].name,
           g->participants[nom[1]].name, n > 2 ? " / " : "",
           n > 2 ? g->participants[nom[2]].name : "");
}
static void scheduled(DaycycleEvent ev, int day, DayPhase phase, void *user) {
    (void)phase; (void)user;
    if (game_get_alive_count() <= 1) return;
    GameState *g = game_get_state();
    switch (ev) {
    case DAYCYCLE_EVENT_LEADER_CHALLENGE:
        sim.indicated = -1;
        sim.leader = prova_run(sim.seed + (unsigned)sim.week*97, true);
        notice(SIM_PROVA, "%s venceu a prova do lider!", g->participants[sim.leader].name);
        break;
    case DAYCYCLE_EVENT_NOMINATION:
        if (!game_is_participant_active(sim.leader)) sim.leader = prova_run(sim.seed + sim.week*97, true);
        sim.indicated = least_liked(sim.leader, -1);
        notice(SIM_NOMINATION, "%s indica %s", g->participants[sim.leader].name,
               g->participants[sim.indicated].name);
        break;
    case DAYCYCLE_EVENT_PAREDAO: form_paredao(); break;
    case DAYCYCLE_EVENT_ELIMINATION:
        if (day < 7 || !game_is_voting_active()) break;
        sim.eliminated = game_resolve_elimination();
        if (sim.eliminated < 0) break;
        audio_event(AUDIO_EV_ELIMINATION);
        notice(SIM_RESULT, "Semana %d: Eliminado=%s | %d na casa", sim.week,
               g->participants[sim.eliminated].name, game_get_alive_count());
        house_input_init();
        if (!game_is_participant_active(g->active_participant_id)) {
            for (int i = 0; i < g->participant_count; i++)
                if (game_is_participant_active(i)) { g->active_participant_id = i; break; }
        }
        sim.week++;
        sim.leader = -1; sim.indicated = -1;
        break;
    default: break;
    }
}
void simulation_init(unsigned seed) {
    srand(seed); memset(&sim, 0, sizeof sim);
    sim.seed = seed; sim.leader = sim.indicated = sim.eliminated = -1; sim.week = 1;
    game_start_new(); eventlog_init(); relations_init();
    GameState *g = game_get_state();
    for (int i = 0; i < g->participant_count; i++) {
        needs_init(&sim.needs[i]);
        sim.needs[i].hunger -= (i*7)%24;
        sim.needs[i].sleep -= (i*11)%28;
        sim.needs[i].fun -= (i*13)%23;
        for (int j = i+1; j < g->participant_count; j++)
            relations_set_affinity(i, j, rand()%61-30);
    }
    daycycle_init(); daycycle_register_callback(scheduled, NULL);
    walk_reset(); autonomy_reset(); fsm_init(); fsm_bind_needs(sim.needs);
    house_input_init(); house_view_follow(); initialized = true;
    report("Casa aberta! C/D/B/T: comer, dormir, banho, conversar. +/-: velocidade");
}
void simulation_shutdown(void) { initialized = false; fsm_bind_needs(NULL); }
void simulation_update(float dt) {
    GameState *g = game_get_state();
    if (!initialized || !g || g->paused || dt <= 0) return;
    /* Bounded steps also prevent skipping a modal or an arrival at high speed. */
    while (dt > 0.00001f && sim.screen == SIM_HOUSE && game_get_alive_count() > 1) {
        float step = dt > .1f ? .1f : dt; dt -= step;
        int day = g->current_day; DayPhase phase = g->current_phase;
        fsm_update(step); walk_update(step); daycycle_update(step);
        if (g->current_day != day) {
            report("Amanheceu: dia %d, semana %d", g->current_day, sim.week);
            audio_event(AUDIO_EV_DAY_CHANGE);
        } else if (g->current_phase != phase) audio_event(AUDIO_EV_PHASE_CHANGE);
    }
}
void simulation_dismiss(void) {
    if (sim.screen == SIM_WINNER) return;
    sim.screen = SIM_HOUSE;
    if (game_get_alive_count() == 1) {
        int w = simulation_winner();
        notice(SIM_WINNER, "VENCEDOR: %s", game_get_state()->participants[w].name);
        audio_event(AUDIO_EV_WINNER);
    }
}
bool simulation_vote(int nominee) {
    GameState *g = game_get_state();
    if (sim.screen != SIM_PAREDAO || sim.public_voted || nominee < 0 || nominee >= g->voting.nominee_count) return false;
    if (game_cast_vote(-1, g->voting.nominees[nominee]) != 0) return false;
    sim.public_voted = true; report("Voto do publico registrado"); return true;
}
SimulationScreen simulation_screen(void) { return sim.screen; }
const char *simulation_message(void) { return sim.message; }
Needs *simulation_needs(void) { return sim.needs; }
int simulation_leader(void) { return sim.leader; }
int simulation_eliminated(void) { return sim.eliminated; }
int simulation_week(void) { return sim.week; }
int simulation_winner(void) {
    if (game_get_alive_count() != 1) return -1;
    for (int i = 0; i < game_get_state()->participant_count; i++)
        if (game_is_participant_active(i)) return i;
    return -1;
}
/* Optional versioned port extension; original-sized saves still load. */
void simulation_save(FILE *fp) {
    if (!initialized) return;
    unsigned magic = 0x53494d31;
    fwrite(&magic, sizeof magic, 1, fp); fwrite(&sim, sizeof sim, 1, fp);
    fwrite(relations_get_state(), sizeof(Relations), 1, fp);
}
void simulation_load(FILE *fp) {
    if (!initialized) return;
    unsigned magic = 0;
    if (fread(&magic, sizeof magic, 1, fp) == 1 && magic == 0x53494d31) {
        typeof(sim) restored; Relations rel;
        if (fread(&restored, sizeof restored, 1, fp) == 1 &&
            fread(&rel, sizeof rel, 1, fp) == 1) {
            sim = restored; *relations_get_state() = rel;
        }
    } else {
        sim.week = game_get_state()->participant_count - game_get_alive_count()+1;
        for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) needs_init(&sim.needs[i]);
        sim.leader = -1; sim.indicated = -1; sim.screen = SIM_HOUSE;
    }
    if (game_get_alive_count() == 1) {
        sim.screen = SIM_WINNER;
        snprintf(sim.message, sizeof sim.message, "VENCEDOR: %s", game_get_state()->participants[simulation_winner()].name);
    }
    daycycle_restore(); walk_reset(); autonomy_reset(); house_input_init();
    fsm_bind_needs(sim.needs);
}
