#ifndef BBB_ARTWORK_H
#define BBB_ARTWORK_H
#include <stdbool.h>
/* Software rendering of original DAT artwork, shared by SDL and screenshots. */
bool artwork_image(int id, int x, int y);
/* Extract solid panel row spans from an original composite and its backdrop. */
bool artwork_overlay(int id, int backdrop_id, int x, int y);
bool artwork_region(int id, int sx, int sy, int sw, int sh,
                    int x, int y, int w, int h);
void artwork_actor(int participant_index, int frame, int x, int y, bool flip);
void artwork_actor_scaled(int participant_index, int frame, int x, int y, bool flip, float scale);
bool artwork_actor_hit(int index, int frame, int x, int y, bool flip, float scale, int mx, int my);
void artwork_prop(int sprite, int x, int y, float scale);
bool artwork_prop_hit(int sprite, int x, int y, float scale, int mouse_x, int mouse_y);
void artwork_portrait(int participant_index, int x, int y, int w, int h);
void artwork_shutdown(void);
#endif
