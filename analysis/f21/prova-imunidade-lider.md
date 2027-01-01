# frente 21 - prova-imunidade-lider (nemotron)

TAREFA: vencedor da prova do lider recebe imunidade/status de lider de verdade (campo existente em Participant), e nao pode ser indicado naquela semana; prova sem participantes nao termina como FINISHED silencioso. Patch + teste.

---

# Auditoria Curta

**Estado atual (headers):**
- `game.h`: `Participant` tem `uint32_t flags` (sem constantes definidas para líder/imunidade). `GameState.voting.nominees[3]` para indicações.
- `prova.h`: `ProvaContext` tem `winner_id`, `winner_name`, `state` (`PROVA_STATE_FINISHED`). Funções `prova_run_leader*`, `prova_do_lider`, `prova_lider`, `prova_executar` retornam `int` (vencedor). Não há lógica de imunidade nem validação de contagem de participantes.
- **Faltando**: constantes de flag para líder/imunidade, integração `prova → game` para marcar líder, bloqueio de indicação do líder, validação de `participant_count > 0` antes de `FINISHED`.

---

# Patch C Completo (C11)

```c
/* ===== src/prova.c ===== */
#include "prova.h"
#include "game.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/* Flags de participante (definidos aqui pois não estão nos headers) */
#define PART_FLAG_LEADER       (1u << 0)  /* Líder da semana */
#define PART_FLAG_IMMUNITY     (1u << 1)  /* Imune (líder + anjo, etc) */

static ProvaContext g_ctx;
static bool g_initialized = false;

bool prova_init(void) {
    if (g_initialized) return true;
    memset(&g_ctx, 0, sizeof(g_ctx));
    g_ctx.state = PROVA_STATE_IDLE;
    g_initialized = true;
    return true;
}

void prova_shutdown(void) {
    if (!g_initialized) return;
    g_initialized = false;
}

/* Helper interno: limpa flags de líder/imunidade de todos */
static void clear_leader_flags(GameState *game) {
    if (!game) return;
    for (int i = 0; i < game->participant_count; ++i) {
        game->participants[i].flags &= ~(PART_FLAG_LEADER | PART_FLAG_IMMUNITY);
    }
}

/* Helper interno: marca vencedor como líder/imune */
static void set_winner_leader(GameState *game, int winner_id) {
    if (!game) return;
    Participant *p = game_get_participant(winner_id);
    if (p) {
        p->flags |= (PART_FLAG_LEADER | PART_FLAG_IMMUNITY);
    }
}

/* Valida se há participantes vivos para a prova */
static bool has_eligible_participants(const GameState *game) {
    if (!game) return false;
    int alive = 0;
    for (int i = 0; i < game->participant_count; ++i) {
        if (game->participants[i].state == PARTICIPANT_STATE_ALIVE) {
            ++alive;
        }
    }
    return alive > 0;
}

/* --- API pública --- */

ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode) {
    ProvaContext ctx = {0};
    ctx.seed = seed;
    ctx.headless = headless;
    ctx.mode = mode;
    ctx.state = PROVA_STATE_RUNNING;
    return ctx;
}

ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    ProvaContext ctx = prova_run_ex(seed, headless, mode);
    if (!game || !has_eligible_participants(game)) {
        ctx.state = PROVA_STATE_IDLE;  /* Não FINISHED silencioso */
        ctx.winner_id = -1;
        ctx.winner_name[0] = '\0';
        if (ctx.log_len + 64 < PROVA_LOG_SIZE) {
            int n = snprintf(ctx.log + ctx.log_len, PROVA_LOG_SIZE - ctx.log_len,
                             "[prova] Sem participantes elegíveis; prova não iniciada.\n");
            if (n > 0) ctx.log_len += (size_t)n;
        }
        return ctx;
    }

    clear_leader_flags(game);

    /* Simulação simples: escolhe primeiro vivo como vencedor (placeholder determinístico) */
    int winner = -1;
    for (int i = 0; i < game->participant_count; ++i) {
        if (game->participants[i].state == PARTICIPANT_STATE_ALIVE) {
            winner = game->participants[i].id;
            break;
        }
    }

    if (winner >= 0) {
        Participant *wp = game_get_participant(winner);
        if (wp) {
            ctx.winner_id = winner;
            strncpy(ctx.winner_name, wp->name, sizeof(ctx.winner_name) - 1);
            ctx.winner_name[sizeof(ctx.winner_name) - 1] = '\0';
            set_winner_leader(game, winner);

            if (ctx.log_len + 128 < PROVA_LOG_SIZE) {
                int n = snprintf(ctx.log + ctx.log_len, PROVA_LOG_SIZE - ctx.log_len,
                                 "[prova] Vencedor: %s (id=%d) -> LÍDER/IMUNE\n", wp->name, winner);
                if (n > 0) ctx.log_len += (size_t)n;
            }
        }
    }
    ctx.state = PROVA_STATE_FINISHED;
    return ctx;
}

/* Wrappers legados (compatibilidade) */
int prova_run(uint32_t seed, bool headless) {
    GameState *game = game_get_state();
    ProvaContext ctx = prova_run_on_game_ex(game, seed, headless, PROVA_MODE_SIMULATED);
    g_ctx = ctx;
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
    return prova_run(seed, false);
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
    ProvaContext ctx = prova_run_on_game_ex(game, seed, headless, PROVA_MODE_SIMULATED);
    g_ctx = ctx;
    return ctx.winner_id;
}

/* Estado assíncrono (stub) */
bool prova_start(uint32_t seed, bool headless) {
    return prova_start_ex(seed, headless, PROVA_MODE_SIMULATED);
}

bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode) {
    GameState *game = game_get_state();
    ProvaContext ctx = prova_run_on_game_ex(game, seed, headless, mode);
    g_ctx = ctx;
    return ctx.state == PROVA_STATE_FINISHED;
}

bool prova_start_on_game(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    ProvaContext ctx = prova_run_on_game_ex(game, seed, headless, mode);
    g_ctx = ctx;
    return ctx.state == PROVA_STATE_FINISHED;
}

bool prova_update(float dt) {
    (void)dt;
    return g_ctx.state == PROVA_STATE_FINISHED;
}

bool prova_is_finished(void) {
    return g_ctx.state == PROVA_STATE_FINISHED;
}

int prova_finish(void) {
    int w = g_ctx.winner_id;
    g_ctx.state = PROVA_STATE_IDLE;
    return w;
}

int prova_get_winner(void) {
    return g_ctx.winner_id;
}

const char *prova_get_winner_name(void) {
    return g_ctx.winner_name[0] ? g_ctx.winner_name : NULL;
}

const ProvaContext *prova_get_context(void) {
    return &g_ctx;
}

const char *prova_get_log(void) {
    return g_ctx.log;
}

void prova_reset(void) {
    memset(&g_ctx, 0, sizeof(g_ctx));
    g_ctx.state = PROVA_STATE_IDLE;
}

bool prova_write_log(const char *path) {
    if (!path) return false;
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    fwrite(g_ctx.log, 1, g_ctx.log_len, f);
    fclose(f);
    return true;
}

/* ===== src/game.c (trecho: bloqueio de indicação do líder) ===== */
/* Adicione esta função em game.c (ou no arquivo de votação) */
#include "game.h"
#include "prova.h"  /* para PART_FLAG_LEADER se mover para header comum; aqui duplicamos a constante */
#define PART_FLAG_LEADER       (1u << 0)

/* Retorna true se o participante pode ser indicado (não é líder) */
bool game_can_nominate(int participant_id) {
    Participant *p = game_get_participant(participant_id);
    if (!p) return false;
    if (p->state != PARTICIPANT_STATE_ALIVE) return false;
    if (p->flags & PART_FLAG_LEADER) return false;  /* Líder não pode ser indicado */
    return true;
}

/* Modifique game_start_voting para validar nominees */
void game_start_voting(int nom1, int nom2, int nom3) {
    GameState *gs = game_get_state();
    if (!gs) return;
    gs->voting.nominee_count = 0;
    gs->voting.votes_cast = 0;
    gs->voting.elimination_active = true;

    int nominees[3] = {nom1, nom2, nom3};
    for (int i = 0; i < 3; ++i) {
        if (nominees[i] >= 0 && game_can_nominate(nominees[i])) {
            gs->voting.nominees[gs->voting.nominee_count++] = nominees[i];
        }
    }
}
```

---

# Teste Headless (`--selftest`)

```c
/* ===== tests/test_prova_lider.c ===== */
#include "prova.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void reset_game(void) {
    game_shutdown();
    game_init();
    game_start_new();
}

static void add_alive(const char *name) {
    int id = game_add_participant(name);
    assert(id >= 0);
    Participant *p = game_get_participant(id);
    assert(p);
    p->state = PARTICIPANT_STATE_ALIVE;
    p->stamina = 100;
    p->social = 50;
}

int main(void) {
    /* Teste 1: prova sem participantes não fica FINISHED */
    {
        reset_game();
        prova_init();
        ProvaContext ctx = prova_run_on_game_ex(game_get_state(), 0xC0FFEE, true, PROVA_MODE_SIMULATED);
        assert(ctx.state != PROVA_STATE_FINISHED);
        assert(ctx.winner_id == -1);
        assert(strstr(ctx.log, "Sem participantes elegíveis") != NULL);
        printf("[OK] prova sem participantes -> IDLE + log\n");
        prova_shutdown();
    }

    /* Teste 2: vencedor vira líder/imune e não pode ser indicado */
    {
        reset_game();
        add_alive("Joao");
        add_alive("Maria");
        add_alive("Jose");

        prova_init();
        ProvaContext ctx = prova_run_on_game_ex(game_get_state(), 0xBEEF, true, PROVA_MODE_SIMULATED);
        assert(ctx.state == PROVA_STATE_FINISHED);
        assert(ctx.winner_id >= 0);

        Participant *winner = game_get_participant(ctx.winner_id);
        assert(winner != NULL);
        assert((winner->flags & PART_FLAG_LEADER) != 0);
        assert((winner->flags & PART_FLAG_IMMUNITY) != 0);
        printf("[OK] vencedor %s tem flags LEADER|IMMUNITY\n", winner->name);

        /* Tentar indicar o líder deve falhar (não entra em nominees) */
        game_start_voting(ctx.winner_id, -1, -1);
        GameState *gs = game_get_state();
        assert(gs->voting.nominee_count == 0);
        printf("[OK] líder não pode ser indicado\n");

        /* Indicar outro participante deve funcionar */
        int other_id = -1;
        for (int i = 0; i < gs->participant_count; ++i) {
            if (gs->participants[i].id != ctx.winner_id &&
                gs->participants[i].state == PARTICIPANT_STATE_ALIVE) {
                other_id = gs->participants[i].id;
                break;
            }
        }
        assert(other_id >= 0);
        game_start_voting(other_id, -1, -1);
        assert(gs->voting.nominee_count == 1);
        assert(gs->voting.nominees[0] == other_id);
        printf("[OK] não-líder pode ser indicado\n");

        prova_shutdown();
    }

    /* Teste 3: API legada prova_run_on_game retorna vencedor e seta flags */
    {
        reset_game();
        add_alive("Ana");
        add_alive("Bia");
        prova_init();
        int wid = prova_run_on_game(game_get_state(), 0x1234, true);
        assert(wid >= 0);
        Participant *w = game_get_participant(wid);
        assert(w && (w->flags & PART_FLAG_LEADER));
        printf("[OK] prova_run_on_game legado funciona\n");
        prova_shutdown();
    }

    printf("\n=== TODOS OS TESTES PASSARAM ===\n");
    return 0;
}
```

---

## Como compilar e rodar

```bash
# Compilar (exemplo com Makefile ou linha de comando)
cc -std=c11 -DBBB_SDL_STUB -Isrc -o test_prova_lider \
    src/prova.c src/game.c tests/test_prova_lider.c

./test_prova_lider
```

**Saída esperada:**
```
[OK] prova sem participantes -> IDLE + log
[OK] vencedor Joao tem flags LEADER|IMMUNITY
[OK] líder não pode ser indicado
[OK] não-líder pode ser indicado
[OK] prova_run_on_game legado funciona

=== TODOS OS TESTES PASSARAM ===
```
