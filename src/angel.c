#include "angel.h"
#include "game.h"

static int s_holder = -1;
static int s_day = -1;
static bool s_used = false;
static bool s_initialized = false;

bool angel_init(void)
{
    if (s_initialized) {
        return true;
    }
    s_holder = -1;
    s_day = -1;
    s_used = false;
    s_initialized = true;
    return true;
}

void angel_shutdown(void)
{
    if (!s_initialized) {
        return;
    }
    s_holder = -1;
    s_day = -1;
    s_used = false;
    s_initialized = false;
}

void angel_clear(void)
{
    if (!s_initialized) {
        return;
    }
    s_holder = -1;
    s_day = -1;
    s_used = false;
}

bool angel_grant(int participant_id, int day)
{
    if (!s_initialized || participant_id < 0 ||
        participant_id >= GAME_MAX_PARTICIPANTS || day < 0) {
        return false;
    }
    s_holder = participant_id;
    s_day = day;
    s_used = false;
    return true;
}

int angel_get_holder(void)
{
    if (!s_initialized) {
        return -1;
    }
    return s_holder;
}

int angel_get_day(void)
{
    if (!s_initialized) {
        return -1;
    }
    return s_day;
}

bool angel_has_immunity(int participant_id)
{
    if (!s_initialized || participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    return (s_holder == participant_id) && !s_used;
}

bool angel_use_immunity(int participant_id)
{
    if (!s_initialized || participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (s_holder != participant_id || s_used) {
        return false;
    }
    s_used = true;
    return true;
}

bool angel_is_used(void)
{
    if (!s_initialized) {
        return false;
    }
    return s_used;
}
