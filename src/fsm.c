/*
 * BBB 2002 FSM (Finite State Machine)
 * From fsm-social.md: 32 named states for AI/social simulation
 * Integrated with Needs System for state decisions
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "fsm.h"
#include "needs.h"

/* FSM States from decomp (FSM_ST_*) */
typedef enum {
    FSM_ST_DEFAULT,
    FSM_ST_WALK,
    FSM_ST_WALK_PERSON,
    FSM_ST_GOTOPERSON,
    FSM_ST_TALKING,
    FSM_ST_LISTENING,
    FSM_ST_GOSSIP,
    FSM_ST_FLIRTING,
    FSM_ST_SWEAR,
    FSM_ST_DANCING,
    FSM_ST_JOKING,
    FSM_ST_KISSING_NO,
    FSM_ST_KISSING_YES,
    FSM_ST_CONSPIRACY_NO,
    FSM_ST_CONSPIRACY_YES,
    FSM_ST_RECONCILE_NO,
    FSM_ST_RECONCILE_YES,
    FSM_ST_BREAK_WRONG,
    FSM_ST_BREAK_CORRECT,
    FSM_ST_PRAISE_SWEEP,
    FSM_ST_PRAISE_COOK,
    FSM_ST_EAT,
    FSM_ST_SLEEP,
    FSM_ST_SHIT,
    FSM_ST_WASH,
    FSM_ST_BATH,
    FSM_ST_SWIM,
    FSM_ST_EXERCISE,
    FSM_ST_SIT,
    FSM_ST_SWEEPING,
    FSM_ST_COOKING,
    FSM_ST_STEAL,
    FSM_ST_CONFESS,
    FSM_ST_DYING,
    FSM_ST_COUNT
} FsmState;

/* Character slot structure (from AI functions in clean-01.c) */
typedef struct {
    FsmState current_state;
    FsmState init_state;
    FsmState previous_state;
    float state_timer;
    Needs needs;
    int action_queue[8];
    int queue_count;
    uint32_t flags;
    uint16_t x, y;
    uint16_t target_x, target_y;
    int relationship_scores[12];
    int tick_count;
    bool needs_printed;
} Character;

static struct {
    bool initialized;
    Character characters[12];
    FsmState global_state;
    float time_scale;
    int print_interval;
} g_fsm;

static const char *STATE_NAMES[] = {
    "DEFAULT", "WALK", "WALK_PERSON", "GOTOPERSON",
    "TALKING", "LISTENING", "GOSSIP", "FLIRTING",
    "SWEAR", "DANCING", "JOKING",
    "KISSING_NO", "KISSING_YES",
    "CONSPIRACY_NO", "CONSPIRACY_YES",
    "RECONCILE_NO", "RECONCILE_YES",
    "BREAK_WRONG", "BREAK_CORRECT",
    "PRAISE_SWEEP", "PRAISE_COOK",
    "EAT", "SLEEP", "SHIT", "WASH",
    "BATH", "SWIM", "EXERCISE", "SIT",
    "SWEEPING", "COOKING", "STEAL", "CONFESS",
    "DYING"
};

bool fsm_init(void)
{
    memset(&g_fsm, 0, sizeof(g_fsm));
    g_fsm.initialized = true;
    g_fsm.global_state = FSM_ST_DEFAULT;
    g_fsm.time_scale = 1.0f;
    g_fsm.print_interval = 50;

    /* Initialize 12 character slots with varied starting positions */
    for (int i = 0; i < 12; i++) {
        g_fsm.characters[i].current_state = FSM_ST_DEFAULT;
        g_fsm.characters[i].init_state = FSM_ST_DEFAULT;
        g_fsm.characters[i].previous_state = FSM_ST_DEFAULT;
        g_fsm.characters[i].x = 100 + (i % 4) * 150;
        g_fsm.characters[i].y = 100 + (i / 4) * 100;
        g_fsm.characters[i].target_x = g_fsm.characters[i].x;
        g_fsm.characters[i].target_y = g_fsm.characters[i].y;
        g_fsm.characters[i].tick_count = 0;
        g_fsm.characters[i].state_timer = 0;
        g_fsm.characters[i].needs_printed = false;
        needs_init(&g_fsm.characters[i].needs);
    }
    
    /* Set up some initial states for testing */
    g_fsm.characters[0].current_state = FSM_ST_WALK;
    g_fsm.characters[1].current_state = FSM_ST_TALKING;
    g_fsm.characters[2].current_state = FSM_ST_EAT;
    g_fsm.characters[3].current_state = FSM_ST_SLEEP;

    return true;
}

void fsm_shutdown(void)
{
    g_fsm.initialized = false;
}

/* Choose state based on needs priority */
static FsmState pick_need_based_state(Character *ch)
{
    int urgent = needs_get_urgent(&ch->needs);
    int r = rand() % 100;
    
    /* Map urgent need to appropriate state */
    switch (urgent) {
    case 0: /* Hunger */
        if (ch->needs.hunger < NEED_CRITICAL) {
            return FSM_ST_EAT;
        }
        if (r < 30) return FSM_ST_EAT;
        if (r < 50) return FSM_ST_COOKING;
        break;
        
    case 1: /* Sleep */
        if (ch->needs.sleep < NEED_CRITICAL) {
            return FSM_ST_SLEEP;
        }
        if (r < 40) return FSM_ST_SLEEP;
        if (r < 50) return FSM_ST_SIT;
        break;
        
    case 2: /* Hygiene */
        if (ch->needs.hygiene < NEED_CRITICAL) {
            return r < 50 ? FSM_ST_WASH : FSM_ST_BATH;
        }
        if (r < 30) return FSM_ST_WASH;
        if (r < 40) return FSM_ST_BATH;
        if (r < 50) return FSM_ST_SWIM;
        break;
        
    case 3: /* Fun */
        if (r < 20) return FSM_ST_DANCING;
        if (r < 35) return FSM_ST_SWIM;
        if (r < 50) return FSM_ST_EXERCISE;
        break;
    }
    
    /* Default: social or idle */
    if (r < 60) return FSM_ST_WALK;
    if (r < 70) return FSM_ST_SIT;
    
    return FSM_ST_DEFAULT;
}

/* Generate random state transition based on current state and needs */
static FsmState pick_next_state(Character *ch)
{
    /* Check for critical needs first */
    if (needs_has_critical(&ch->needs)) {
        return pick_need_based_state(ch);
    }
    
    int r = rand() % 100;
    
    switch (ch->current_state) {
    case FSM_ST_DEFAULT:
        /* Check which need is lowest */
        if (ch->needs.hunger < NEED_LOW || r < 15) return FSM_ST_EAT;
        if (ch->needs.sleep < NEED_LOW || r < 20) return FSM_ST_SLEEP;
        if (ch->needs.hygiene < NEED_LOW || r < 25) return FSM_ST_WASH;
        if (ch->needs.fun < NEED_LOW || r < 35) return FSM_ST_DANCING;
        
        if (r < 50) return FSM_ST_WALK;
        if (r < 55) return FSM_ST_SIT;
        if (r < 60) return FSM_ST_TALKING;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_WALK:
    case FSM_ST_WALK_PERSON:
    case FSM_ST_GOTOPERSON:
        if (r < 25) return FSM_ST_TALKING;
        if (r < 35) return pick_need_based_state(ch);
        if (r < 45) return FSM_ST_SIT;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_TALKING:
        if (r < 15) return FSM_ST_GOSSIP;
        if (r < 25) return FSM_ST_FLIRTING;
        if (r < 35) return FSM_ST_JOKING;
        if (r < 40) return FSM_ST_SWEAR;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_EAT:
    case FSM_ST_SLEEP:
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
        return FSM_ST_DEFAULT;
        
    case FSM_ST_GOSSIP:
        if (r < 30) return FSM_ST_CONSPIRACY_YES;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_FLIRTING:
        if (r < 25) return FSM_ST_KISSING_YES;
        if (r < 40) return FSM_ST_KISSING_NO;
        return FSM_ST_DEFAULT;
        
    default:
        return FSM_ST_DEFAULT;
    }
}

/* Apply state effects to needs */
static void apply_state_effects(Character *ch)
{
    float effect = 2.0f; /* Base effect per tick */
    
    switch (ch->current_state) {
    case FSM_ST_EAT:
        needs_apply_eat(&ch->needs, effect * 5.0f);
        break;
    case FSM_ST_SLEEP:
        needs_apply_sleep(&ch->needs, effect * 4.0f);
        break;
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
        needs_apply_hygiene(&ch->needs, effect * 5.0f);
        break;
    case FSM_ST_DANCING:
    case FSM_ST_EXERCISE:
        needs_apply_fun(&ch->needs, effect * 4.0f);
        /* Exercise also reduces hygiene slightly */
        ch->needs.hygiene -= effect;
        if (ch->needs.hygiene < 0) ch->needs.hygiene = 0;
        break;
    case FSM_ST_JOKING:
    case FSM_ST_GOSSIP:
        needs_apply_fun(&ch->needs, effect * 2.0f);
        break;
    default:
        break;
    }
}

static void update_character(Character *ch, int char_id, float dt, int tick)
{
    /* Update needs decay */
    needs_update(&ch->needs, dt);
    
    /* Apply current state effects */
    apply_state_effects(ch);
    
    /* State timer for animation/init phases */
    ch->state_timer += dt;
    ch->tick_count++;

    /* Transition every ~10 ticks on average, more often if needs critical */
    int transition_chance = needs_has_critical(&ch->needs) ? 25 : 10;
    bool should_transition = ((rand() % 100) < transition_chance);
    
    /* Timed activities - return to DEFAULT after duration */
    switch (ch->current_state) {
    case FSM_ST_WALK:
    case FSM_ST_WALK_PERSON:
        /* Movement simulation */
        if (ch->x != ch->target_x || ch->y != ch->target_y) {
            int dx = ch->target_x - ch->x;
            int dy = ch->target_y - ch->y;
            int dist = dx*dx + dy*dy;
            if (dist > 9) {
                float speed = 100.0f * dt;
                ch->x += (uint16_t)(dx * speed);
                ch->y += (uint16_t)(dy * speed);
            } else {
                ch->x = ch->target_x;
                ch->y = ch->target_y;
                should_transition = true;
            }
        } else {
            /* Pick new random target */
            ch->target_x = 100 + (rand() % 600);
            ch->target_y = 100 + (rand() % 400);
        }
        break;

    case FSM_ST_EAT:
    case FSM_ST_SLEEP:
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
    case FSM_ST_EXERCISE:
    case FSM_ST_SIT:
    case FSM_ST_SWEEPING:
    case FSM_ST_COOKING:
        if (ch->state_timer > 4.0f) {
            should_transition = true;
        }
        break;

    case FSM_ST_TALKING:
    case FSM_ST_LISTENING:
    case FSM_ST_GOSSIP:
    case FSM_ST_FLIRTING:
    case FSM_ST_JOKING:
        if (ch->state_timer > 2.5f) {
            should_transition = true;
        }
        break;

    case FSM_ST_DYING:
        /* Terminal state */
        break;

    default:
        if (ch->state_timer > 1.5f) {
            should_transition = true;
        }
        break;
    }
    
    /* State transition */
    if (should_transition) {
        FsmState new_state = pick_next_state(ch);
        if (new_state != ch->current_state) {
            ch->previous_state = ch->current_state;
            ch->current_state = new_state;
            ch->state_timer = 0;
            ch->needs_printed = false;
            
            /* Log transition with needs */
            if (tick <= 100 || tick % g_fsm.print_interval == 0) {
                printf("[FSM] Tick %3d Char %2d: %-15s -> %-15s | ",
                       tick, char_id,
                       STATE_NAMES[ch->previous_state],
                       STATE_NAMES[ch->current_state]);
                needs_print(&ch->needs, char_id);
            }
        }
    }
}

void fsm_update(float dt)
{
    if (!g_fsm.initialized) {
        return;
    }

    dt *= g_fsm.time_scale;

    static int tick_counter = 0;
    tick_counter++;

    for (int i = 0; i < 12; i++) {
        update_character(&g_fsm.characters[i], i, dt, tick_counter);
    }
}

void fsm_handle_key(int keycode)
{
    if (!g_fsm.initialized) {
        return;
    }

    /* Key input handling placeholder */
    (void)keycode;
}

void fsm_handle_mouse(int x, int y, bool pressed)
{
    if (!g_fsm.initialized) {
        return;
    }

    if (pressed) {
        /* Set walk target for first character */
        g_fsm.characters[0].target_x = (uint16_t)x;
        g_fsm.characters[0].target_y = (uint16_t)y;
        g_fsm.characters[0].current_state = FSM_ST_WALK;
        g_fsm.characters[0].state_timer = 0;
    }
}

const char *fsm_get_state_name(int state)
{
    if (state < 0 || state >= FSM_ST_COUNT) {
        return "UNKNOWN";
    }
    return STATE_NAMES[state];
}

/* Rodada 31: implementa o declarado em fsm.h (simulacao headless) */
void fsm_run_simulation(int num_ticks)
{
    if (!g_fsm.initialized)
        fsm_init();
    for (int i = 0; i < num_ticks; i++)
        fsm_update(1.0f / 60.0f);
}
