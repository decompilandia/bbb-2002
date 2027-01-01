/*
 * BBB 2002 Needs System Implementation
 */

#include "needs.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static const char *NEED_NAMES[] = {"Hunger", "Sleep", "Hygiene", "Fun"};

static float needs_clamp(float v) { return !isfinite(v) ? (v > 0 ? 100 : 0) : (v < 0 ? 0 : (v > 100 ? 100 : v)); }
static bool needs_valid_amount(float a) { return isfinite(a) && a > 0; }

void needs_init(Needs *n)
{
    if (!n) return;
    /* Start with decent needs */
    n->acceptance = 60.0f;
    n->hunger = 70.0f;
    n->sleep = 80.0f;
    n->hygiene = 75.0f;
    n->fun = 60.0f;
}

void needs_update(Needs *n, float dt)
{
    if (!n || !isfinite(dt) || dt <= 0) return; /* dt negativo/NaN nao reverte necessidades */
    /* Apply decay rates scaled by delta time */
    n->hunger -= HUNGER_DECAY * dt;
    n->sleep -= SLEEP_DECAY * dt;
    n->hygiene -= HYGIENE_DECAY * dt;
    n->fun -= FUN_DECAY * dt;

    /* Clamp to valid range */
    n->hunger = needs_clamp(n->hunger);
    n->sleep = needs_clamp(n->sleep);
    n->hygiene = needs_clamp(n->hygiene);
    n->fun = needs_clamp(n->fun);
}

void needs_apply_eat(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->hunger += amount;
    if (n->hunger > 100) n->hunger = 100;
    /* Eating also slightly helps fun */
    n->fun += amount * 0.1f;
    if (n->fun > 100) n->fun = 100;
}

void needs_apply_sleep(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->sleep += amount;
    if (n->sleep > 100) n->sleep = 100;
}

void needs_apply_hygiene(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->hygiene += amount;
    if (n->hygiene > 100) n->hygiene = 100;
}

void needs_apply_fun(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->fun += amount;
    if (n->fun > 100) n->fun = 100;
    /* Fun activities can slightly reduce sleep need */
    n->sleep -= amount * 0.1f;
    if (n->sleep < 0) n->sleep = 0;
}

int needs_get_urgent(const Needs *n)
{
    if (!n) return -1;
    int urgent = 0;
    float min_val = n->hunger;

    if (n->sleep < min_val) {
        min_val = n->sleep;
        urgent = 1;
    }
    if (n->hygiene < min_val) {
        min_val = n->hygiene;
        urgent = 2;
    }
    if (n->fun < min_val) {
        min_val = n->fun;
        urgent = 3;
    }

    return urgent;
}

float needs_get_priority(const Needs *n, int need_type)
{
    if (!n) return 0;
    switch (need_type) {
        case 0: return 100.0f - n->hunger;
        case 1: return 100.0f - n->sleep;
        case 2: return 100.0f - n->hygiene;
        case 3: return 100.0f - n->fun;
        default: return 0;
    }
}

void needs_print(const Needs *n, int char_id)
{
    if (!n) return;
    printf("[NEEDS] Char %2d: H=%.0f S=%.0f Hy=%.0f F=%.0f | Urgent: %s\n",
           char_id,
           n->hunger, n->sleep, n->hygiene, n->fun,
           NEED_NAMES[needs_get_urgent(n)]);
}

bool needs_has_critical(const Needs *n)
{
    if (!n) return false;
    return (n->hunger < NEED_CRITICAL ||
            n->sleep < NEED_CRITICAL ||
            n->hygiene < NEED_CRITICAL ||
            n->fun < NEED_CRITICAL);
}
