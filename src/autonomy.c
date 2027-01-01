#include "autonomy.h"
#include "game.h"
#include "walk.h"
#include "rooms.h"
#include "relations.h"
#include "eventlog.h"
#include "daycycle.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct { int activity, partner; float timer, social_timer; bool moving, manual; } Actor;
static Actor actors[GAME_MAX_PARTICIPANTS];
static const RoomId destinations[] = {ROOM_COZINHA, ROOM_QUARTO, ROOM_BANHO, ROOM_SALA, ROOM_PISCINA};
static const char *names[] = {"Comendo", "Dormindo", "Tomando banho", "Conversando", "Na piscina"};
static const ParticipantState states[] = {PARTICIPANT_STATE_EATING, PARTICIPANT_STATE_SLEEPING,
    PARTICIPANT_STATE_BATH, PARTICIPANT_STATE_TALKING, PARTICIPANT_STATE_SWIMMING};

void autonomy_reset(void) {
    memset(actors, 0, sizeof actors);
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) actors[i].activity = actors[i].partner = -1;
}
static void start(int id, int activity, int partner, bool manual) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS || !game_is_participant_active(id)) return;
    Actor *a = &actors[id];
    const RoomInfo *r = rooms_get(destinations[activity]);
    a->manual = manual;
    a->activity = activity; a->partner = partner; a->moving = true;
    a->timer = 0; a->social_timer = 0;
    if (activity == 4) {
        /* The real pool has two lobes. Keep targets inside the original water. */
        walk_order(id, (id < 6 ? 382 : 425)+(id%3)*10,
                       (id < 6 ? 212 : 258)+(id/3%2)*8);
    } else walk_order(id, r->x+r->w*(1+id%4)/5, r->y+r->h*(1+id/4)/4);
}
static void order_activity(int id, int activity, bool manual) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS || activity < 0 || activity > 4 || !game_is_participant_active(id)) return;
    int partner = -1;
    if (activity == 3) {
        GameState *g = game_get_state();
        for (int k = 1; k < g->participant_count; k++) {
            int j = (id+k)%g->participant_count;
            if (game_is_participant_active(j) && !actors[j].manual && (manual || actors[j].activity == -1 || actors[j].activity == 3)) { partner = j; break; }
        }
    }
    start(id, activity, partner, manual);
    if (partner >= 0) start(partner, 3, id, manual);
}
void autonomy_order(int id, int activity) { order_activity(id, activity, true); }
void autonomy_walk(int id, int x, int y) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return;
    actors[id].activity = -2; actors[id].moving = true; actors[id].manual = true; actors[id].timer = 0;
    walk_order(id, x, y);
}
const char *autonomy_activity_name(int id) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return "Na casa";
    Participant *p = &game_get_state()->participants[id];
    if (p->state == PARTICIPANT_STATE_WALKING) return "Caminhando";
    int activity = actors[id].activity;
    return activity >= 0 && activity <= 4 ? names[activity] : "Na casa";
}
void autonomy_actor_update(int id, Needs *n, float dt) {
    if (!n || dt <= 0 || !game_is_participant_active(id)) return;
    Participant *p = &game_get_state()->participants[id]; Actor *a = &actors[id];
    needs_update(n, dt*.55f);
    if (a->activity == -1) {
        int urgent = needs_get_urgent(n);
        float low = 100-needs_get_priority(n, urgent);
        int action = low < 45 ? urgent : (id + game_get_day() + rand()%5)%5;
        if (daycycle_get_phase() == DAY_PHASE_NIGHT && n->sleep < 85) action = 1;
        /* Pair conversations explicitly; other actors keep their own goals. */
        if (action == 3) order_activity(id, action, false); else start(id, action, -1, false);
        return;
    }
    if (a->moving) {
        if (walk_is_moving(id)) return;
        a->moving = false;
        if (a->activity >= 0) {
            eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                          "%s: %s", p->name, names[a->activity]);
        }
    }
    a->timer += dt;
    if (a->activity == -2) {
        if (a->timer > 8) { a->activity = -1; a->manual = false; }
        return;
    }
    int act = a->activity;
    p->state = states[act];
    switch (act) {
    case 0: needs_apply_eat(n, dt*5); break;
    case 1: needs_apply_sleep(n, dt*4); break;
    case 2: needs_apply_hygiene(n, dt*7); break;
    case 3:
        if (a->partner >= 0 && game_is_participant_active(a->partner)) {
            Participant *b = &game_get_state()->participants[a->partner];
            if (abs(p->x-b->x) < 110 && abs(p->y-b->y) < 60 && !walk_is_moving(a->partner)) {
                needs_apply_fun(n, dt*4); a->social_timer += dt;
                if (a->social_timer >= 5 && id < a->partner) {
                    a->social_timer = 0;
                    relations_conversation(id, a->partner, RELATIONS_CONVERSATION_DELTA);
                    if (relations_get_affinity(id, a->partner) >= RELATIONS_ALLIANCE_THRESHOLD)
                        relations_form_alliance(id, a->partner);
                    eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                                  "%s conversa com %s", p->name, b->name);
                }
            }
        }
        break;
    case 4: needs_apply_fun(n, dt*5); break;
    }
    p->room_id = destinations[act];
    p->stamina = (uint8_t)n->sleep; p->social = (uint8_t)n->fun;
    if (a->timer > 15+id%6) { a->activity = -1; a->manual = false; p->state = PARTICIPANT_STATE_ALIVE; }
}
void autonomy_update(Needs *n, float dt) {
    autonomy_actor_update(game_get_state()->active_participant_id, n, dt);
}
