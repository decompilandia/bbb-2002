/* ===== src/house_input.h ===== */
#ifndef BBB_HOUSE_INPUT_H
#define BBB_HOUSE_INPUT_H

#include <stdbool.h>
#include "game.h"

#define HOUSE_INPUT_SELECT_RADIUS 24
#define HOUSE_INPUT_LOG_MAX 64
#define HOUSE_INPUT_LOG_MSG_LEN 128

typedef struct {
    char messages[HOUSE_INPUT_LOG_MAX][HOUSE_INPUT_LOG_MSG_LEN];
    int count;
    int head;
} HouseInputLog;

void house_input_init(void);
void house_input_shutdown(void);
Participant *house_input_at(int x, int y);
void house_input_click(int x, int y);
void house_input_close(void);
bool house_input_menu_open(void);
void house_input_menu_bounds(int *x, int *y, int *w, int *h);
int house_input_target(void);
int house_input_action_count(void);
int house_input_action_id(int row);
const char *house_input_action_label(int row);
void house_input_render(void);
void house_input_update(float dt);
Participant *house_input_selected(void);
HouseInputLog *house_input_get_log(void);
void house_input_clear_log(void);

#endif /* BBB_HOUSE_INPUT_H */
