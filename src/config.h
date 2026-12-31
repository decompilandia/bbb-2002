/* src/config.h */
#ifndef BBB_CONFIG_H
#define BBB_CONFIG_H

#include <stdbool.h>

typedef struct {
    int volume;
    int game_speed;
    bool fullscreen;
    int difficulty;
} Config;

void config_defaults(Config *config);
bool config_load(Config *config, const char *path);
bool config_save(const Config *config, const char *path);
void config_apply(const Config *config);

#endif /* BBB_CONFIG_H */
