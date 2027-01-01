/* src/config.c */
#include "config.h"
#include "sound.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim(char *s)
{
    size_t n = strlen(s);

    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[--n] = '\0';
    }

    size_t i = 0;
    while (s[i] != '\0' && isspace((unsigned char)s[i])) {
        ++i;
    }
    if (i > 0) {
        memmove(s, s + i, strlen(s + i) + 1);
    }
}

static bool parse_bool(const char *s)
{
    return strcmp(s, "1") == 0 ||
           strcmp(s, "true") == 0 ||
           strcmp(s, "on") == 0 ||
           strcmp(s, "yes") == 0;
}

static void clamp_config(Config *c)
{
    if (c->volume < 0) c->volume = 0;
    if (c->volume > 100) c->volume = 100;
    if (c->game_speed < 1) c->game_speed = 1;
    if (c->game_speed > 64) c->game_speed = 64;
    if (c->difficulty < 0) c->difficulty = 0;
    if (c->difficulty > 2) c->difficulty = 2;
    /* Limits are a marked inference: the STRINGS table has only "min". */
    if (c->day_minutes < 1) c->day_minutes = 1;
    if (c->day_minutes > 10) c->day_minutes = 10;
}

void config_defaults(Config *config)
{
    if (config == NULL) {
        return;
    }
    config->volume = 100;
    config->game_speed = 1;
    config->fullscreen = false;
    config->difficulty = 1;
    config->day_minutes = 4; /* daycycle DAY_SECONDS 240 = 4 min */
    config->show_walls = true;
}

bool config_load(Config *config, const char *path)
{
    char line[256];

    if (config == NULL) {
        return false;
    }

    config_defaults(config);
    if (path == NULL) {
        return false;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return false;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        trim(line);
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        char *eq = strchr(line, '=');
        if (eq == NULL) {
            continue;
        }

        *eq = '\0';
        char *key = line;
        char *value = eq + 1;
        trim(key);
        trim(value);

        if (strcmp(key, "volume") == 0) {
            config->volume = atoi(value);
        } else if (strcmp(key, "game_speed") == 0) {
            config->game_speed = atoi(value);
        } else if (strcmp(key, "fullscreen") == 0) {
            config->fullscreen = parse_bool(value);
        } else if (strcmp(key, "difficulty") == 0) {
            config->difficulty = atoi(value);
        } else if (strcmp(key, "day_minutes") == 0) {
            config->day_minutes = atoi(value);
        } else if (strcmp(key, "show_walls") == 0) {
            config->show_walls = parse_bool(value);
        }
    }

    fclose(f);
    clamp_config(config);
    return true;
}

bool config_save(const Config *config, const char *path)
{
    if (config == NULL || path == NULL) {
        return false;
    }

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return false;
    }

    fprintf(f, "volume=%d\n", config->volume);
    fprintf(f, "game_speed=%d\n", config->game_speed);
    fprintf(f, "fullscreen=%d\n", config->fullscreen ? 1 : 0);
    fprintf(f, "difficulty=%d\n", config->difficulty);
    fprintf(f, "day_minutes=%d\n", config->day_minutes);
    fprintf(f, "show_walls=%d\n", config->show_walls ? 1 : 0);

    return fclose(f) == 0;
}

void config_apply(const Config *config)
{
    if (config == NULL) {
        return;
    }
    sound_set_master_volume(config->volume);
}
