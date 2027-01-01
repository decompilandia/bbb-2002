/*
 * BBB 2002 Needs System
 * Hunger, Sleep, Hygiene, Fun - drive FSM state choices
 */

#ifndef NEEDS_H
#define NEEDS_H

#include <stdint.h>
#include <stdbool.h>

/* Need thresholds for state changes */
#define NEED_CRITICAL   20
#define NEED_LOW        40
#define NEED_DECENT     60
#define NEED_GOOD        80

/* Need decay rates per tick */
#define HUNGER_DECAY     0.5f
#define SLEEP_DECAY      0.8f
#define HYGIENE_DECAY    0.3f
#define FUN_DECAY        0.6f

typedef struct {
    float acceptance;  /* group approval, 0..100 */
    float hunger;      /* 0-100, 0 = starving */
    float sleep;       /* 0-100, 0 = exhausted */
    float hygiene;     /* 0-100, 0 = filthy */
    float fun;         /* 0-100, 0 = bored */
} Needs;

/* Initialize needs to default values */
void needs_init(Needs *n);

/* Update needs - apply decay rates */
void needs_update(Needs *n, float dt);

/* Apply activity effects to needs */
void needs_apply_eat(Needs *n, float amount);
void needs_apply_sleep(Needs *n, float amount);
void needs_apply_hygiene(Needs *n, float amount);
void needs_apply_fun(Needs *n, float amount);

/* Get most urgent need (returns 0-3 for hunger/sleep/hygiene/fun) */
int needs_get_urgent(const Needs *n);

/* Get need priority score for FSM decision */
float needs_get_priority(const Needs *n, int need_type);

/* Print needs status */
void needs_print(const Needs *n, int char_id);

/* Check if any need is critical */
bool needs_has_critical(const Needs *n);

#endif /* NEEDS_H */
