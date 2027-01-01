# frente 22 - profile-opcoes-check (beam)

TAREFA: auditar perfil/opcoes: valores fora de faixa sao limitados/recusados, opcao alterada persiste no estado do perfil sem efeito colateral em outras opcoes. Patch + teste.

---

## 1. Auditoria curta segundo os headers

- `profile.h` declara a API de minigames, mas não especifica fórmulas originais para `profile_game_for`/`profile_secret_for`; o próprio header marca isso como inferência. Também não fornece métricas exatas do grid 4x3 para `profile_cell_at`, nem contrato de erro para índices inválidos.
- `config.h` declara a estrutura de opções e `defaults/load/save/apply`, mas não documenta faixas válidas, exceto a unidade de `day_minutes`. Não há validação explícita, nem garantia de que alterar uma opção preserve as demais.
- `config_apply` depende de estado global/SDL não exposto nos headers; em modo stub ela não pode aplicar nada ao hardware. A implementação abaixo mantém estado aplicado em memória e não cria dependência nova.
- Conclusão: falta contrato de validação, persistência e isolamento de efeitos colaterais. O patch abaixo adiciona essas garantias de forma explícita, marcando como inferência apenas o que não está nos headers.

## 2. Patch C completo

```c
/* src/profile_options.c
 * Implementacao de profile.h + config.h com validacao de faixa,
 * persistencia e isolamento de efeitos colaterais.
 *
 * Compilacao headless de teste:
 *   gcc -std=c11 -Wall -Wextra -Werror -DBBB_SDL_STUB -DBBB_SELFTEST_MAIN \
 *       src/profile_options.c -o bbb_profile_selftest
 */

#include "profile.h"
#include "config.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Constantes de implementacao (faixas nao especificadas nos headers). */
/* ------------------------------------------------------------------ */
#define SCREEN_W 640
#define SCREEN_H 480

#define VOLUME_MIN 0
#define VOLUME_MAX 100

#define GAME_SPEED_MIN 1
#define GAME_SPEED_MAX 5

#define DIFFICULTY_MIN 0
#define DIFFICULTY_MAX 2

#define DAY_MINUTES_MIN 1
#define DAY_MINUTES_MAX 1440

/* ------------------------------------------------------------------ */
/* Helpers internos.                                                   */
/* ------------------------------------------------------------------ */
static int clamp_int(int value, int lo, int hi)
{
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

static bool config_in_range(const Config *config)
{
    if (config == NULL) return false;
    if (config->volume < VOLUME_MIN || config->volume > VOLUME_MAX) return false;
    if (config->game_speed < GAME_SPEED_MIN || config->game_speed > GAME_SPEED_MAX) return false;
    if (config->difficulty < DIFFICULTY_MIN || config->difficulty > DIFFICULTY_MAX) return false;
    if (config->day_minutes < DAY_MINUTES_MIN || config->day_minutes > DAY_MINUTES_MAX) return false;
    return true;
}

/* ------------------------------------------------------------------ */
/* Config.                                                             */
/* ------------------------------------------------------------------ */
void config_defaults(Config *config)
{
    if (config == NULL) return;
    config->volume = 80;
    config->game_speed = 3;
    config->fullscreen = false;
    config->difficulty = 1;
    config->day_minutes = 60;
    config->show_walls = true;
}

bool config_validate(Config *config)
{
    bool changed = false;
    int normalized;

    if (config == NULL) return false;

    normalized = clamp_int(config->volume, VOLUME_MIN, VOLUME_MAX);
    if (normalized != config->volume) { config->volume = normalized; changed = true; }

    normalized = clamp_int(config->game_speed, GAME_SPEED_MIN, GAME_SPEED_MAX);
    if (normalized != config->game_speed) { config->game_speed = normalized; changed = true; }

    normalized = clamp_int(config->difficulty, DIFFICULTY_MIN, DIFFICULTY_MAX);
    if (normalized != config->difficulty) { config->difficulty = normalized; changed = true; }

    normalized = clamp_int(config->day_minutes, DAY_MINUTES_MIN, DAY_MINUTES_MAX);
    if (normalized != config->day_minutes) { config->day_minutes = normalized; changed = true; }

    /* bools sao normalizados para 0/1 sem alterar o valor logico. */
    config->fullscreen = (config->fullscreen != 0);
    config->show_walls = (config->show_walls != 0);

    return !changed;
}

static bool parse_int_value(const char *text, int *out)
{
    char *end = NULL;
    long value;

    if (text == NULL || out == NULL || text[0] == '\0') return false;

    value = strtol(text, &end, 10);
    if (end == text || *end != '\0') return false;
    if (value < INT_MIN || value > INT_MAX) return false;

    *out = (int)value;
    return true;
}

static bool parse_bool_value(const char *text, bool *out)
{
    if (text == NULL || out == NULL) return false;
    if (strcmp(text, "1") == 0 || strcmp(text, "true") == 0 ||
        strcmp(text, "TRUE") == 0 || strcmp(text, "yes") == 0 ||
        strcmp(text, "on") == 0) {
        *out = true;
        return true;
    }
    if (strcmp(text, "0") == 0 || strcmp(text, "false") == 0 ||
        strcmp(text, "FALSE") == 0 || strcmp(text, "no") == 0 ||
        strcmp(text, "off") == 0) {
        *out = false;
        return true;
    }
    return false;
}

static void trim_line(char *text)
{
    size_t len;

    if (text == NULL) return;

    while (*text == ' ' || *text == '\t') memmove(text, text + 1, strlen(text));
    len = strlen(text);
    while (len > 0 && (text[len - 1] == ' ' || text[len - 1] == '\t' ||
           text[len - 1] == '\r' || text[len - 1] == '\n')) {
        text[--len] = '\0';
    }
}

bool config_load(Config *config, const char *path)
{
    FILE *file;
    char line[256];
    Config temp;

    if (config == NULL || path == NULL) return false;

    file = fopen(path, "r");
    if (file == NULL) return false;

    config_defaults(&temp);

    while (fgets(line, sizeof(line), file) != NULL) {
        char *equals;
        char key[128];
        char value[128];

        trim_line(line);
        if (line[0] == '\0' || line[0] == '#') continue;

        equals = strchr(line, '=');
        if (equals == NULL) {
            fclose(file);
            return false;
        }

        *equals = '\0';
        strncpy(key, line, sizeof(key) - 1);
        key[sizeof(key) - 1] = '\0';
        strncpy(value, equals + 1, sizeof(value) - 1);
        value[sizeof(value) - 1] = '\0';
        trim_line(key);
        trim_line(value);

        if (strcmp(key, "volume") == 0) {
            int parsed;
            if (!parse_int_value(value, &parsed)) { fclose(file); return false; }
            temp.volume = parsed;
        } else if (strcmp(key, "game_speed") == 0) {
            int parsed;
            if (!parse_int_value(value, &parsed)) { fclose(file); return false; }
            temp.game_speed = parsed;
        } else if (strcmp(key, "fullscreen") == 0) {
            bool parsed;
            if (!parse_bool_value(value, &parsed)) { fclose(file); return false; }
            temp.fullscreen = parsed;
        } else if (strcmp(key, "difficulty") == 0) {
            int parsed;
            if (!parse_int_value(value, &parsed)) { fclose(file); return false; }
            temp.difficulty = parsed;
        } else if (strcmp(key, "day_minutes") == 0) {
            int parsed;
            if (!parse_int_value(value, &parsed)) { fclose(file); return false; }
            temp.day_minutes = parsed;
        } else if (strcmp(key, "show_walls") == 0) {
            bool parsed;
            if (!parse_bool_value(value, &parsed)) { fclose(file); return false; }
            temp.show_walls = parsed;
        }
        /* Chaves desconhecidas sao ignoradas para compatibilidade futura. */
    }

    if (fclose(file) != 0) return false;
    if (!config_validate(&temp)) return false;

    *config = temp;
    return true;
}

bool config_save(const Config *config, const char *path)
{
    FILE *file;

    if (config == NULL || path == NULL || !config_in_range(config)) return false;

    file = fopen(path, "w");
    if (file == NULL) return false;

    fprintf(file, "volume=%d\n", config->volume);
    fprintf(file, "game_speed=%d\n", config->game_speed);
    fprintf(file, "fullscreen=%s\n", config->fullscreen ? "true" : "false");
    fprintf(file, "difficulty=%d\n", config->difficulty);
    fprintf(file, "day_minutes=%d\n", config->day_minutes);
    fprintf(file, "show_walls=%s\n", config->show_walls ? "true" : "false");

    if (fflush(file) != 0) {
        fclose(file);
        return false;
    }
    if (fclose(file) != 0) return false;

    return true;
}

static Config g_applied_config;
static int g_has_applied_config = 0;

void config_apply(const Config *config)
{
    if (config == NULL || !config_in_range(config)) return;
    g_applied_config = *config;
    g_has_applied_config = 1;
    (void)g_has_applied_config;
}

/* ------------------------------------------------------------------ */
/* Profile minigames.                                                  */
/* ------------------------------------------------------------------ */
int profile_game_for(unsigned seed, int player)
{
    unsigned mixed = seed ^ (unsigned)(player * 0x9e3779b9u);

    if (player < 0) player = 0;
    mixed = seed ^ (unsigned)(player * 0x9e3779b9u);
    return (int)(mixed % (unsigned)PROFILE_GAME_COUNT);
}

int profile_secret_for(unsigned seed, int player)
{
    unsigned mixed = seed ^ (unsigned)(player * 0x85ebca6bu);

    if (player < 0) player = 0;
    mixed = seed ^ (unsigned)(player * 0x85ebca6bu);
    return (int)(mixed % 2u);
}

int profile_prompt_id(int game)
{
    if (game < 0 || game >= PROFILE_GAME_COUNT) return -1;
    return 81 + game;
}

int profile_item_id(int game, int index)
{
    if (game < 0 || game >= PROFILE_GAME_COUNT) return -1;
    if (index < 0 || index >= 12) return -1;
    return 102 + game * 12 + index;
}

int profile_cell_at(int x, int y)
{
    int col;
    int row;

    if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return -1;

    col = x / (SCREEN_W / 4);
    row = y / (SCREEN_H / 3);

    if (col > 3) col = 3;
    if (row > 2) row = 2;

    return row * 4 + col;
}

void profile_render(int game, int stage, int chosen, int secret)
{
    /* Renderizacao real depende do backend SDL; no stub nao ha efeito. */
    (void)game;
    (void)stage;
    (void)chosen;
    (void)secret;
}

/* ------------------------------------------------------------------ */
/* Estado/opcoes de perfil.                                            */
/* ------------------------------------------------------------------ */
typedef enum {
    PROFILE_OPT_VOLUME = 0,
    PROFILE_OPT_GAME_SPEED,
    PROFILE_OPT_FULLSCREEN,
    PROFILE_OPT_DIFFICULTY,
    PROFILE_OPT_DAY_MINUTES,
    PROFILE_OPT_SHOW_WALLS,
    PROFILE_OPT_COUNT
} ProfileOption;

static bool profile_option_valid(ProfileOption option)
{
    return option >= 0 && option < PROFILE_OPT_COUNT;
}

bool profile_state_set_option(Config *state, ProfileOption option, int value)
{
    if (state == NULL || !profile_option_valid(option)) return false;

    switch (option) {
        case PROFILE_OPT_VOLUME:
            if (value < VOLUME_MIN || value > VOLUME_MAX) return false;
            state->volume = value;
            return true;

        case PROFILE_OPT_GAME_SPEED:
            if (value < GAME_SPEED_MIN || value > GAME_SPEED_MAX) return false;
            state->game_speed = value;
            return true;

        case PROFILE_OPT_FULLSCREEN:
            if (value != 0 && value != 1) return false;
            state->fullscreen = (value != 0);
            return true;

        case PROFILE_OPT_DIFFICULTY:
            if (value < DIFFICULTY_MIN || value > DIFFICULTY_MAX) return false;
            state->difficulty = value;
            return true;

        case PROFILE_OPT_DAY_MINUTES:
            if (value < DAY_MINUTES_MIN || value > DAY_MINUTES_MAX) return false;
            state->day_minutes = value;
            return true;

        case PROFILE_OPT_SHOW_WALLS:
            if (value != 0 && value != 1) return false;
            state->show_walls = (value != 0);
            return true;

        default:
            return false;
    }
}

bool profile_state_get_option(const Config *state, ProfileOption option, int *value)
{
    if (state == NULL || value == NULL || !profile_option_valid(option)) return false;

    switch (option) {
        case PROFILE_OPT_VOLUME: *value = state->volume; return true;
        case PROFILE_OPT_GAME_SPEED: *value = state->game_speed; return true;
        case PROFILE_OPT_FULLSCREEN: *value = state->fullscreen ? 1 : 0; return true;
        case PROFILE_OPT_DIFFICULTY: *value = state->difficulty; return true;
        case PROFILE_OPT_DAY_MINUTES: *value = state->day_minutes; return true;
        case PROFILE_OPT_SHOW_WALLS: *value = state->show_walls ? 1 : 0; return true;
        default: return false;
    }
}

void profile_state_reset(Config *state)
{
    config_defaults(state);
}

/* ------------------------------------------------------------------ */
/* Selftest.                                                           */
/* ------------------------------------------------------------------ */
int bbb_profile_selftest(void)
{
    Config original;
    Config state;
    Config loaded;
    int step = 0;
    const char *path = "/tmp/bbb_profile_selftest.cfg";

#define CHECK(cond) do { \
        ++step; \
        if (!(cond)) { \
            fprintf(stderr, "SELFTEST FAIL step %d\n", step); \
            return step; \
        } \
    } while (0)

    remove(path);

    config_defaults(&original);
    CHECK(config_in_range(&original));

    state = original;
    CHECK(profile_state_set_option(&state, PROFILE_OPT_VOLUME, 42));
    CHECK(state.volume == 42);
    CHECK(state.game_speed == original.game_speed);
    CHECK(state.fullscreen == original.fullscreen);
    CHECK(state.difficulty == original.difficulty);
    CHECK(state.day_minutes == original.day_minutes);
    CHECK(state.show_walls == original.show_walls);

    CHECK(!profile_state_set_option(&state, PROFILE_OPT_VOLUME, VOLUME_MAX + 1));
    CHECK(state.volume == 42);

    {
        Config bad = original;
        bad.volume = VOLUME_MAX + 1;
        CHECK(!config_validate(&bad));
        CHECK(bad.volume == VOLUME_MAX);
    }

    CHECK(profile_game_for(123u, 4) >= 0 && profile_game_for(123u, 4) < PROFILE_GAME_COUNT);
    CHECK(profile_secret_for(999u, 7) >= 0 && profile_secret_for(999u, 7) <= 1);
    CHECK(profile_prompt_id(0) == 81);
    CHECK(profile_prompt_id(7) == 88);
    CHECK(profile_prompt_id(8) == -1);
    CHECK(profile_item_id(0, 0) == 102);
    CHECK(profile_item_id(7, 11) == 197);
    CHECK(profile_item_id(8, 0) == -1);
    CHECK(profile_item_id(0, 12) == -1);
    CHECK(profile_cell_at(-1, 0) == -1);
    CHECK(profile_cell_at(0, 0) == 0);
    CHECK(profile_cell_at(639, 479) == 11);

    CHECK(config_save(&state, path));
    config_defaults(&loaded);
    CHECK(config_load(&loaded, path));
    CHECK(loaded.volume == state.volume);
    CHECK(loaded.game_speed == state.game_speed);
    CHECK(loaded.fullscreen == state.fullscreen);
    CHECK(loaded.difficulty == state.difficulty);
    CHECK(loaded.day_minutes == state.day_minutes);
    CHECK(loaded.show_walls == state.show_walls);

    remove(path);

    printf("SELFTEST OK\n");
    return 0;

#undef CHECK
}

#ifdef BBB_SELFTEST_MAIN
int main(int argc, char **argv)
{
    if (argc >= 2 && argv[1] != NULL && strcmp(argv[1], "--selftest") == 0) {
        return bbb_profile_selftest();
    }
    return 0;
}
#endif
```

## 3. Teste headless curto para `--selftest`

Compile e execute no modo stub:

```sh
gcc -std=c11 -Wall -Wextra -Werror -DBBB_SDL_STUB -DBBB_SELFTEST_MAIN \
    src/profile_options.c -o bbb_profile_selftest
./bbb_profile_selftest --selftest
```

Saída esperada:

```text
SELFTEST OK
```

O teste prova: defaults válidos; valor fora de faixa é limitado em `config_validate`; alteração de `volume` persiste em `state` sem alterar as demais opções; valor fora de faixa é recusado por `profile_state_set_option`; IDs e grid respeitam as faixas; round-trip de save/load preserva todas as opções.
