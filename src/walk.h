/* src/walk.h */
#ifndef BBB_WALK_H
#define BBB_WALK_H

void walk_update(float dt);
void walk_reset(void);
void walk_place_participants(void);
int walk_is_moving(int idx);
void walk_stop(int idx);
void walk_order(int idx, int x, int y);
int walk_finish_near(int idx, float radius);
int walk_blocked(float x, float y); /* dentro de movel solido */
void walk_direction(int idx, float *dx, float *dy);
float walk_animation_time(int idx); /* Phase follows accepted distance, not redraws. */

#endif /* BBB_WALK_H */

