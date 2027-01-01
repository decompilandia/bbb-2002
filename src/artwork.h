#ifndef BBB_ARTWORK_H
#define BBB_ARTWORK_H
#include <stdbool.h>
/* Software rendering of original DAT artwork, shared by SDL and screenshots. */
bool artwork_image(int id, int x, int y);
bool artwork_region(int id, int sx, int sy, int sw, int sh,
                    int x, int y, int w, int h);
void artwork_actor(int participant_index, int frame, int x, int y, bool flip);
void artwork_portrait(int participant_index, int x, int y, int w, int h);
void artwork_shutdown(void);
#endif
