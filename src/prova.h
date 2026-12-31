/* src/prova.h */
#ifndef BBB_PROVA_H
#define BBB_PROVA_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "game.h"

#define PROVA_LOG_SIZE 8192

typedef enum {
    PROVA_MODE_SIMULATED = 0,
    PROVA_MODE_PLAYABLE
} ProvaMode;

typedef enum {
    PROVA_STATE_IDLE = 0,
    PROVA_STATE_RUNNING,
    PROVA_STATE_FINISHED
} ProvaState;

typedef struct {
    int participant_id;
    char name[32];
    uint8_t stamina;
    uint8_t social;
    uint16_t days_in_game;
    uint32_t random_roll;
    int score;
} ProvaEntry;

typedef struct {
    uint32_t seed;
    bool headless;
    ProvaMode mode;
    ProvaState state;
    int participant_count;
    ProvaEntry entries[GAME_MAX_PARTICIPANTS];
    int winner_id;
    char winner_name[32];
    char log[PROVA_LOG_SIZE];
    size_t log_len;
} ProvaContext;

bool prova_init(void);
void prova_shutdown(void);

ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode);
ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed, bool headless, ProvaMode mode);

int prova_run(uint32_t seed, bool headless);
int prova_run_leader_challenge(uint32_t seed, bool headless);
int prova_run_leader(uint32_t seed, bool headless);
int prova_simulate(uint32_t seed);
int prova_play(uint32_t seed);
int prova_do_lider(uint32_t seed, bool headless);
int prova_lider(uint32_t seed, bool headless);
int prova_executar(uint32_t seed, bool headless);
int prova_run_on_game(GameState *game, uint32_t seed, bool headless);

bool prova_start(uint32_t seed, bool headless);
bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode);
bool prova_start_on_game(GameState *game, uint32_t seed, bool headless, ProvaMode mode);
bool prova_update(float dt);
bool prova_is_finished(void);
int prova_finish(void);

int prova_get_winner(void);
const char *prova_get_winner_name(void);
const ProvaContext *prova_get_context(void);
const char *prova_get_log(void);
void prova_reset(void);

bool prova_write_log(const char *path);

#endif /* BBB_PROVA_H */

