/*
 * BBB 2002 FSM (Finite State Machine)
 * From fsm-social.md: 32 named states for AI/social simulation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "fsm.h"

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
    int action_queue[8];
    int queue_count;
    uint32_t flags;
    uint16_t x, y;
    uint16_t target_x, target_y;
    int relationship_scores[12];
    int tick_count;
} Character;

static struct {
    bool initialized;
    Character characters[12];
    FsmState global_state;
    float time_scale;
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

/* Generate random state transition based on current state */
static FsmState pick_next_state(Character *ch)
{
    /* Weighted transitions based on current state */
    int r = rand() % 100;
    
    switch (ch->current_state) {
    case FSM_ST_DEFAULT:
        if (r < 20) return FSM_ST_WALK;
        if (r < 30) return FSM_ST_SIT;
        if (r < 35) return FSM_ST_TALKING;
        if (r < 40) return FSM_ST_EAT;
        if (r < 45) return FSM_ST_SLEEP;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_WALK:
    case FSM_ST_WALK_PERSON:
    case FSM_ST_GOTOPERSON:
        if (r < 30) return FSM_ST_TALKING;
        if (r < 40) return FSM_ST_EAT;
        if (r < 50) return FSM_ST_SIT;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_TALKING:
        if (r < 20) return FSM_ST_GOSSIP;
        if (r < 30) return FSM_ST_FLIRTING;
        if (r < 40) return FSM_ST_JOKING;
        if (r < 50) return FSM_ST_SWEAR;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_EAT:
    case FSM_ST_SLEEP:
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
        return FSM_ST_DEFAULT;
        
    case FSM_ST_GOSSIP:
        if (r < 40) return FSM_ST_CONSPIRACY_YES;
        return FSM_ST_DEFAULT;
        
    case FSM_ST_FLIRTING:
        if (r < 30) return FSM_ST_KISSING_YES;
        if (r < 50) return FSM_ST_KISSING_NO;
        return FSM_ST_DEFAULT;
        
    default:
        return FSM_ST_DEFAULT;
    }
}

static void update_character(Character *ch, int char_id, float dt, int tick)
{
    /* State timer for animation/init phases */
    ch->state_timer += dt;
    ch->tick_count++;

    /* Transition every ~10 ticks on average */
    bool should_transition = ((rand() % 100) < 10);
    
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
        if (ch->state_timer > 5.0f) {
            should_transition = true;
        }
        break;

    case FSM_ST_TALKING:
    case FSM_ST_LISTENING:
    case FSM_ST_GOSSIP:
    case FSM_ST_FLIRTING:
    case FSM_ST_JOKING:
        if (ch->state_timer > 3.0f) {
            should_transition = true;
        }
        break;

    case FSM_ST_DYING:
        /* Terminal state */
        break;

    default:
        if (ch->state_timer > 2.0f) {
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
            
            /* Log transition */
            if (tick <= 100) {
                printf("[FSM] Tick %3d Char %2d: %s -> %s\n",
                       tick, char_id,
                       STATE_NAMES[ch->previous_state],
                       STATE_NAMES[ch->current_state]);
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

int fsm_get_character_state(int slot)
{
    if (slot < 0 || slot >= 12) {
        return -1;
    }
    return g_fsm.characters[slot].current_state;
}

void fsm_get_character_pos(int slot, int *x, int *y)
{
    if (slot < 0 || slot >= 12 || !x || !y) {
        return;
    }
    *x = g_fsm.characters[slot].x;
    *y = g_fsm.characters[slot].y;
}

/* Run FSM simulation for N ticks (for headless testing) */
void fsm_run_simulation(int num_ticks)
{
    if (!g_fsm.initialized) {
        fprintf(stderr, "[FSM] Cannot run simulation: not initialized\n");
        return;
    }
    
    printf("[FSM] === FSM State Transition Log (100 ticks) ===\n");
    
    /* Seed for reproducible simulation */
    srand(42);
    
    for (int tick = 1; tick <= num_ticks; tick++) {
        /* Fixed timestep: 16ms per tick */
        float dt = 0.016f;
        
        for (int i = 0; i < 12; i++) {
            update_character(&g_fsm.characters[i], i, dt, tick);
        }
    }
    
    printf("[FSM] === Simulation Complete ===\n");
}
