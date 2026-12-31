# rodada 31 - prova-lider (beam)

TAREFA: modulo src/prova.c/.h: prova do lider jogavel/simlada com atributos dos participantes + aleatoriedade com seed, retorna vencedor e registra log; versao headless deterministica para teste.

---

```c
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

/* src/prova.c */
#include "prova.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static ProvaContext g_prova;
static bool g_initialized = false;

static uint64_t prova_splitmix64(uint64_t *state) {
    uint64_t z = (*state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111b9ULL;
    return z ^ (z >> 31);
}

static void prova_log_append(ProvaContext *ctx, const char *fmt, ...) {
    if (ctx == NULL || fmt == NULL || ctx->log_len >= PROVA_LOG_SIZE - 1) {
        return;
    }

    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(ctx->log + ctx->log_len,
                            PROVA_LOG_SIZE - ctx->log_len,
                            fmt, args);
    va_end(args);

    if (written > 0) {
        ctx->log_len += (size_t)written;
        if (ctx->log_len >= PROVA_LOG_SIZE) {
            ctx->log_len = PROVA_LOG_SIZE - 1;
        }
        ctx->log[ctx->log_len] = '\0';
    }
}

static void prova_reset_context(ProvaContext *ctx, uint32_t seed,
                                bool headless, ProvaMode mode) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->seed = seed;
    ctx->headless = headless;
    ctx->mode = mode;
    ctx->state = PROVA_STATE_RUNNING;
    ctx->winner_id = -1;
    ctx->log[0] = '\0';
    ctx->log_len = 0;
}

static void prova_compute(ProvaContext *ctx, GameState *game) {
    if (ctx == NULL) {
        return;
    }

    if (game == NULL) {
        game = game_get_state();
    }

    ctx->participant_count = 0;
    ctx->winner_id = -1;
    ctx->winner_name[0] = '\0';

    if (game != NULL) {
        for (int i = 0; i < game->participant_count &&
                        ctx->participant_count < GAME_MAX_PARTICIPANTS; i++) {
            Participant *p = &game->participants[i];
            if (p->state == PARTICIPANT_STATE_ELIMINATED) {
                continue;
            }

            ProvaEntry *e = &ctx->entries[ctx->participant_count];
            memset(e, 0, sizeof(*e));
            e->participant_id = p->id;
            snprintf(e->name, sizeof(e->name), "%s", p->name[0] ? p->name : "participante");
            e->stamina = p->stamina;
            e->social = p->social;
            e->days_in_game = p->days_in_game;
            ctx->participant_count++;
        }
    }

    uint64_t rng_state = ((uint64_t)ctx->seed * 0x9e3779b97f4a7c15ULL) ^
                          0xc2b2ae3d27d4eb4fULL;
    if (rng_state == 0) {
        rng_state = 1;
    }

    int best_score = -1;
    int best_id = -1;
    char best_name[32];
    best_name[0] = '\0';

    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        uint64_t roll = prova_splitmix64(&rng_state);
        e->random_roll = (uint32_t)(roll % 1000U);

        e->score = (int)e->stamina * 3 +
                   (int)e->social * 2 +
                   (int)e->days_in_game * 4 +
                   (int)(e->random_roll % 101U);

        if (ctx->mode == PROVA_MODE_PLAYABLE && game != NULL &&
            e->participant_id == game->active_participant_id) {
            e->score += 15;
        }

        if (e->score > best_score ||
            (e->score == best_score && e->participant_id < best_id)) {
            best_score = e->score;
            best_id = e->participant_id;
            snprintf(best_name, sizeof(best_name), "%s", e->name);
        }
    }

    ctx->winner_id = best_id;
    snprintf(ctx->winner_name, sizeof(ctx->winner_name), "%s", best_name);
    ctx->state = PROVA_STATE_FINISHED;

    prova_log_append(ctx, "PROVA DO LIDER: seed=%u headless=%s mode=%s participantes=%d\n",
                     ctx->seed, ctx->headless ? "sim" : "nao",
                     ctx->mode == PROVA_MODE_PLAYABLE ? "jogavel" : "simulada",
                     ctx->participant_count);
    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        prova_log_append(ctx, "  id=%d nome=%s stamina=%u social=%u dias=%u roll=%u score=%d%s\n",
                         e->participant_id, e->name, e->stamina, e->social,
                         e->days_in_game, e->random_roll, e->score,
                         e->participant_id == ctx->winner_id ? "  <== VENCEDOR" : "");
    }
    if (ctx->winner_id >= 0) {
        prova_log_append(ctx, "VENCEDOR: id=%d nome=%s score=%d\n",
                         ctx->winner_id, ctx->winner_name, best_score);
    } else {
        prova_log_append(ctx, "VENCEDOR: nenhum participante disponivel\n");
    }
}

bool prova_init(void) {
    memset(&g_prova, 0, sizeof(g_prova));
    g_prova.state = PROVA_STATE_IDLE;
    g_prova.winner_id = -1;
    g_prova.log[0] = '\0';
    g_initialized = true;
    return true;
}

void prova_shutdown(void) {
    g_initialized = false;
    memset(&g_prova, 0, sizeof(g_prova));
}

ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode) {
    if (!g_initialized) {
        prova_init();
    }
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game_get_state());
    return g_prova;
}

ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed,
                                 bool headless, ProvaMode mode) {
    if (!g_initialized) {
        prova_init();
    }
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game);
    return g_prova;
}

int prova_run(uint32_t seed, bool headless) {
    ProvaContext ctx = prova_run_ex(seed, headless, PROVA_MODE_SIMULATED);
    return ctx.winner_id;
}

int prova_run_leader_challenge(uint32_t seed, bool headless) {
    return prova_run(seed, headless);
}

int prova_run_leader(uint32_t seed, bool headless) {
    return prova_run(seed, headless);
}

int prova_simulate(uint32_t seed) {
    return prova_run(seed, true);
}

int prova_play(uint32_t seed) {
    ProvaContext ctx = prova_run_ex(seed, false, PROVA_MODE_PLAYABLE);
    return ctx.winner_id;
}

int prova_do_lider(uint32_t seed, bool headless) {
    return prova_run(seed, headless);
}

int prova_lider(uint32_t seed, bool headless) {
    return prova_run(seed, headless);
}

int prova_executar(uint32_t seed, bool headless) {
    return prova_run(seed, headless);
}

int prova_run_on_game(GameState *game, uint32_t seed, bool headless) {
    ProvaContext ctx = prova_run_on_game_ex(game, seed, headless,
                                            PROVA_MODE_SIMULATED);
    return ctx.winner_id;
}

bool prova_start(uint32_t seed, bool headless) {
    if (!g_initialized) {
        prova_init();
    }
    prova_reset_context(&g_prova, seed, headless, PROVA_MODE_SIMULATED);
    prova_compute(&g_prova, game_get_state());
    return true;
}

bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode) {
    if (!g_initialized) {
        prova_init();
    }
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game_get_state());
    return true;
}

bool prova_start_on_game(GameState *game, uint32_t seed, bool headless,
                        ProvaMode mode) {
    if (!g_initialized) {
        prova_init();
    }
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game);
    return true;
}

bool prova_update(float dt) {
    (void)dt;
    return g_prova.state == PROVA_STATE_FINISHED;
}

bool prova_is_finished(void) {
    return g_prova.state == PROVA_STATE_FINISHED;
}

int prova_finish(void) {
    if (g_prova.state != PROVA_STATE_FINISHED) {
        prova_compute(&g_prova, game_get_state());
    }
    return g_prova.winner_id;
}

int prova_get_winner(void) {
    return g_prova.winner_id;
}

const char *prova_get_winner_name(void) {
    return g_prova.winner_name;
}

const ProvaContext *prova_get_context(void) {
    return &g_prova;
}

const char *prova_get_log(void) {
    return g_prova.log;
}

void prova_reset(void) {
    memset(&g_prova, 0, sizeof(g_prova));
    g_prova.state = PROVA_STATE_IDLE;
    g_prova.winner_id = -1;
    g_prova.log[0] = '\0';
}

bool prova_write_log(const char *path) {
    if (path == NULL) {
        return false;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }
    fputs(g_prova.log, file);
    fclose(file);
    return true;
}
```
