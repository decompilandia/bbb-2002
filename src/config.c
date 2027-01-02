/* src/config.c */
#include "config.h"
#include "audio_events.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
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

/* 1=true, 0=false, -1=lixo (linha ignorada, mantem o default) */
static int parse_bool(const char *s)
{
    if (strcmp(s, "1") == 0 || strcmp(s, "true") == 0 ||
        strcmp(s, "on") == 0 || strcmp(s, "yes") == 0) return 1;
    if (strcmp(s, "0") == 0 || strcmp(s, "false") == 0 ||
        strcmp(s, "off") == 0 || strcmp(s, "no") == 0) return 0;
    return -1;
}

/* Conversao sem validacao era UB em overflow e 0 silencioso em lixo. */
static bool parse_int(const char *s, int *out)
{
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' ||
        v < INT_MIN || v > INT_MAX) return false;
    *out = (int)v;
    return true;
}

static void clamp_config(Config *c)
{
    if (c->volume < 0) c->volume = 0;
    if (c->volume > 100) c->volume = 100;
    if (c->game_speed < 1) c->game_speed = 1;
    if (c->game_speed > 64) c->game_speed = 64;
    if (c->difficulty < 0) c->difficulty = 0;
    if (c->difficulty > 2) c->difficulty = 2;
    if (c->day_minutes < CONFIG_DAY_MINUTES_MIN) c->day_minutes = CONFIG_DAY_MINUTES_MIN;
    if (c->day_minutes > CONFIG_DAY_MINUTES_MAX) c->day_minutes = CONFIG_DAY_MINUTES_MAX;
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
    config->day_minutes = CONFIG_DAY_MINUTES_DEFAULT;
    config->show_walls = true;
}

bool config_load(Config *config, const char *path)
{
    char line[256];

    if (config == NULL) {
        return false;
    }

    if (path == NULL) {
        return false;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return false;
    }
    config_defaults(config);

    while (fgets(line, sizeof(line), f) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(f)) {
            /* linha longa demais: consome o resto e ignora a entrada */
            int ch;
            while ((ch = fgetc(f)) != EOF && ch != '\n') { }
            continue;
        }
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
            parse_int(value, &config->volume);
        } else if (strcmp(key, "game_speed") == 0) {
            parse_int(value, &config->game_speed);
        } else if (strcmp(key, "fullscreen") == 0) {
            { int b = parse_bool(value); if (b >= 0) config->fullscreen = b != 0; }
        } else if (strcmp(key, "difficulty") == 0) {
            parse_int(value, &config->difficulty);
        } else if (strcmp(key, "day_minutes") == 0) {
            parse_int(value, &config->day_minutes);
        } else if (strcmp(key, "show_walls") == 0) {
            { int b = parse_bool(value); if (b >= 0) config->show_walls = b != 0; }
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
    int percent = config->volume;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    /* 00403530 uses integer percent. Round UP into the mixer's 0..128 API
     * so its integer conversion back to percent preserves every 0..100 value.
     * This backend is active with both SDL headers and the runtime bridge. */
    audio_events_set_volume((percent * 128 + 99) / 100);
}
