#ifndef BBB_HOUSE_VIEW_H
#define BBB_HOUSE_VIEW_H
#include <stdbool.h>
#include <stdint.h>

/* Simulation coordinates are quarter-size original map coordinates. */
#define HOUSE_WORLD_W 672
#define HOUSE_WORLD_H 480
#define HOUSE_SCENE_TOP 38
#define HOUSE_SCENE_BOTTOM 368
bool house_view_init(void);
void house_view_shutdown(void);
void house_view_prepare(void);
void house_view_background(void);
void house_view_project(int x, int y, int *sx, int *sy);
bool house_view_unproject(int sx, int sy, int *x, int *y);
bool house_view_floor(int x, int y);
float house_view_scale(void);
bool house_view_overview(void);
void house_view_toggle(void);
void house_view_follow(void);
void house_view_pan(int x, int y);
void house_view_text(const char *text, int x, int y, uint16_t color);
#endif
