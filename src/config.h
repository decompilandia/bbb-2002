/* src/config.h */
#ifndef BBB_CONFIG_H
#define BBB_CONFIG_H

#include <stdbool.h>

/* 00406ba0/00406e40/00406f50: dayTicks 900..3000, step 300.
 * 00407928..00407940 displays dayTicks / 300 as STRINGS 339 "min". */
#define CONFIG_DAY_MINUTES_MIN 3
#define CONFIG_DAY_MINUTES_MAX 10
#define CONFIG_DAY_MINUTES_DEFAULT 3

typedef struct {
    int volume;
    int game_speed;
    bool fullscreen;
    int difficulty;
    int day_minutes;   /* "Duração do Dia" (STRINGS 338) in min (339). */
    bool show_walls;   /* "Exibir Paredes" (STRINGS 341). */
} Config;

void config_defaults(Config *config);
bool config_load(Config *config, const char *path);
bool config_save(const Config *config, const char *path);
void config_apply(const Config *config);

#endif /* BBB_CONFIG_H */
