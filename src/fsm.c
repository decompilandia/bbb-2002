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
    float state_timer;
    int action_queue[8];
    int queue_count;
    uint32_t flags;
    uint16_t x, y;
    uint16_t target_x, target_y;
    int relationship_scores[12];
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

    /* Initialize 12 character slots */
    for (int i = 0; i < 12; i++) {
        g_fsm.characters[i].current_state = FSM_ST_DEFAULT;
        g_fsm.characters[i].x = 400;
        g_fsm.characters[i].y = 300;
    }

    return true;
}

void fsm_shutdown(void)
{
    g_fsm.initialized = false;
}

static void update_character(Character *ch, float dt)
{
    /* State timer for animation/init phases */
    ch->state_timer += dt;

    switch (ch->current_state) {
    case FSM_ST_WALK:
    case FSM_ST_WALK_PERSON:
        /* Move toward target */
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
            }
        }
        break;

    case FSM_ST_EAT:
    case FSM_ST_SLEEP:
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
    case FSM_ST_EXERCISE:
        /* Timed activities - return to DEFAULT after duration */
        if (ch->state_timer > 10.0f) {
            ch->current_state = FSM_ST_DEFAULT;
            ch->state_timer = 0;
        }
        break;

    case FSM_ST_DYING:
        /* Terminal state */
        break;

    default:
        break;
    }
}

void fsm_update(float dt)
{
    if (!g_fsm.initialized) {
        return;
    }

    dt *= g_fsm.time_scale;

    for (int i = 0; i < 12; i++) {
        update_character(&g_fsm.characters[i], dt);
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
