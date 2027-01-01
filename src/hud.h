/* ===== src/hud.h ===== */
#ifndef BBB_HUD_H
#define BBB_HUD_H

#include <stdbool.h>
#include <stdint.h>
#include "needs.h"

/* HUD colors (RGB565) */
#define HUD_BG_COLOR        0x0000  /* Black background */
#define HUD_TEXT_COLOR      0xFFFF  /* White text */
#define HUD_BAR_BG_COLOR    0x2104  /* Dark gray bar background */
#define HUD_HUNGER_COLOR    0xF800  /* Red */
#define HUD_SLEEP_COLOR     0x001F  /* Blue */
#define HUD_HYGIENE_COLOR   0x07E0  /* Green */
#define HUD_SOCIAL_COLOR    0xFFE0  /* Yellow */
#define HUD_BAR_BORDER      0x8410  /* Gray border */

/* HUD layout constants */
#define HUD_TOP_HEIGHT      28      /* Top info bar height */
#define HUD_BAR_HEIGHT      10      /* Each need bar height */
#define HUD_BAR_WIDTH       150     /* Bar width in pixels */
#define HUD_BAR_X           10      /* Bar left margin */
#define HUD_BAR_Y_START     (HUD_TOP_HEIGHT + 4)
#define HUD_BAR_SPACING     2       /* Vertical spacing between bars */
#define HUD_LABEL_WIDTH     50      /* Label width for need names */

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize HUD module */
bool hud_init(void);

/* Shutdown HUD module */
void hud_shutdown(void);
void hud_toggle_relations(void);

/* Render HUD for selected participant (participant ID, -1 for none) */
void hud_render(int selected);
void hud_set_status(const Needs *needs, int leader_id, int game_speed);
const char *hud_day_name(int weekday);
const char *hud_need_label(int row);
const char *hud_status_label(bool paused);
int hud_portrait_index(int selected);
int hud_get_speed(void);

#ifdef __cplusplus
}
#endif

#endif /* BBB_HUD_H */
