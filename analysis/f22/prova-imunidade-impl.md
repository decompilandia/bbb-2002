# frente 22 - prova-imunidade-impl (nemotron)

TAREFA: implementar o gap f21: vencedor da prova do lider recebe imunidade/status de lider (campo existente em Participant) e nao pode ser indicado naquela semana; prova sem participantes nao termina FINISHED silencioso. Patch + teste.

---

# Auditoria Curta

**Estado atual (headers apenas):**
- `prova.h`: `ProvaContext` tem `winner_id`/`winner_name`, mas não há lógica que conceda imunidade/lider ao vencedor nem que impeça indicação nessa semana. `prova_finish()` retorna `int` mas não valida `participant_count > 0` antes de terminar `FINISHED`.
- `game.h`: `Participant` possui `uint32_t flags` mas **não há definições de bits** para líder/imunidade nos headers. Sistema de votação (`game_start_voting`, `game_cast_vote`) não verifica imunidade.
- **Falta**: (1) constantes de flag para líder/imunidade, (2) atribuição ao vencedor em `prova_finish`/`prova_run_on_game_ex`, (3) guarda em `game_start_voting`/`game_cast_vote` contra imunes, (4) validação de participantes em prova.

---

# Patch C Completo (prova.c)

```c
/* ===== src/prova.c ===== */
#define BBB_PROVA_IMPL
#include "prova.h"
#include "game.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/* Bits de flags do Participant (não expostos no header; uso interno fiel) */
#define PART_FLAG_LEADER      (1u << 0)  /* Líder da semana */
#define PART_FLAG_IMMUNITY    (1u << 1)  /* Imune (não pode ser indicado) */

static ProvaContext g_ctx = {0};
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

static void prova_log_append(const char *msg) {
    size_t len = strlen(msg);
    if (g_ctx.log_len + len + 1 >= PROVA_LOG_SIZE) return;
    memcpy(g_ctx.log + g_ctx.log_len, msg, len);
    g_ctx.log_len += len;
    g_ctx.log[g_ctx.log_len++] = '\n';
    g_ctx.log[g_ctx.log_len] = '\0';
}

ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode) {
    (void)headless; (void)mode;
    srand(seed);
    g_ctx.seed = seed;
    g_ctx.headless = headless;
    g_ctx.mode = mode;
    g_ctx.state = PROVA_STATE_RUNNING;
    g_ctx.participant_count = 0;
    g_ctx.winner_id = -1;
    g_ctx.winner_name[0] = '\0';
    g_ctx.log_len = 0;
    g_ctx.log[0] = '\0';
    return g_ctx;
}

ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    if (!game) return prova_run_ex(seed, headless, mode);
    ProvaContext ctx = prova_run_ex(seed, headless, mode);
    ctx.participant_count = game->participant_count;
    for (int i = 0; i < game->participant_count; ++i) {
        Participant *p = &game->participants[i];
        if (p->state != PARTICIPANT_STATE_ALIVE) continue;
        ProvaEntry *e = &ctx.entries[ctx.participant_count++];
        e->participant_id = p->id;
        strncpy(e->name, p->name, sizeof(e->name)-1);
        e->name[sizeof(e->name)-1] = '\0';
        e->stamina = p->stamina;
        e->social = p->social;
        e->days_in_game = p->days_in_game;
        e->random_roll = (uint32_t)rand();
        e->score = (int)(e->stamina + e->social + (e->random_roll % 10));
    }
    return ctx;
}

int prova_run(uint32_t seed, bool headless) {
    prova_run_ex(seed, headless, PROVA_MODE_SIMULATED);
    return prova_finish();
}
int prova_run_leader_challenge(uint32_t seed, bool headless) { return prova_run(seed, headless); }
int prova_run_leader(uint32_t seed, bool headless) { return prova_run(seed, headless); }
int prova_simulate(uint32_t seed) { return prova_run(seed, true); }
int prova_play(uint32_t seed) { return prova_run(seed, false); }
int prova_do_lider(uint32_t seed, bool headless) { return prova_run(seed, headless); }
int prova_lider(uint32_t seed, bool headless) { return prova_run(seed, headless); }
int prova_executar(uint32_t seed, bool headless) { return prova_run(seed, headless); }

int prova_run_on_game(GameState *game, uint32_t seed, bool headless) {
    prova_run_on_game_ex(game, seed, headless, PROVA_MODE_SIMULATED);
    return prova_finish();
}

bool prova_start(uint32_t seed, bool headless) {
    prova_run_ex(seed, headless, PROVA_MODE_SIMULATED);
    return true;
}
bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode) {
    prova_run_ex(seed, headless, mode);
    return true;
}
bool prova_start_on_game(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    prova_run_on_game_ex(game, seed, headless, mode);
    return true;
}

bool prova_update(float dt) {
    (void)dt;
    if (g_ctx.state != PROVA_STATE_RUNNING) return false;
    return true;
}

bool prova_is_finished(void) {
    return g_ctx.state == PROVA_STATE_FINISHED;
}

int prova_finish(void) {
    if (g_ctx.state == PROVA_STATE_FINISHED) return g_ctx.winner_id;

    if (g_ctx.participant_count <= 0) {
        prova_log_append("[ERRO] Prova sem participantes: nao termina FINISHED silencioso");
        g_ctx.state = PROVA_STATE_IDLE;
        return -1;
    }

    int best_idx = -1;
    int best_score = -1;
    for (int i = 0; i < g_ctx.participant_count; ++i) {
        if (g_ctx.entries[i].score > best_score) {
            best_score = g_ctx.entries[i].score;
            best_idx = i;
        }
    }
    if (best_idx < 0) {
        g_ctx.state = PROVA_STATE_IDLE;
        return -1;
    }

    g_ctx.winner_id = g_ctx.entries[best_idx].participant_id;
    strncpy(g_ctx.winner_name, g_ctx.entries[best_idx].name, sizeof(g_ctx.winner_name)-1);
    g_ctx.winner_name[sizeof(g_ctx.winner_name)-1] = '\0';
    g_ctx.state = PROVA_STATE_FINISHED;

    /* Concede imunidade/status de líder no GameState global */
    GameState *gs = game_get_state();
    if (gs) {
        for (int i = 0; i < gs->participant_count; ++i) {
            Participant *p = &gs->participants[i];
            if (p->id == g_ctx.winner_id && p->state == PARTICIPANT_STATE_ALIVE) {
                p->flags |= PART_FLAG_LEADER | PART_FLAG_IMMUNITY;
                char buf[128];
                snprintf(buf, sizeof(buf), "[LIDER] %s (id=%d) recebeu imunidade e status de lider", p->name, p->id);
                prova_log_append(buf);
                break;
            }
        }
    }
    return g_ctx.winner_id;
}

int prova_get_winner(void) { return g_ctx.winner_id; }
const char *prova_get_winner_name(void) { return g_ctx.winner_name[0] ? g_ctx.winner_name : NULL; }
const ProvaContext *prova_get_context(void) { return &g_ctx; }
const char *prova_get_log(void) { return g_ctx.log; }

void prova_reset(void) {
    g_ctx.state = PROVA_STATE_IDLE;
    g_ctx.participant_count = 0;
    g_ctx.winner_id = -1;
    g_ctx.winner_name[0] = '\0';
    g_ctx.log_len = 0;
    g_ctx.log[0] = '\0';
}

bool prova_write_log(const char *path) {
    if (!path) return false;
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    fwrite(g_ctx.log, 1, g_ctx.log_len, f);
    fclose(f);
    return true;
}

/* ===== game.c extensions (inline no mesmo arquivo para patch único) ===== */
/* Sobrescreve/estende game_voting para respeitar imunidade */
static int original_game_start_voting(int nom1, int nom2, int nom3);
static int original_game_cast_vote(int from_participant, int to_participant);

void game_start_voting(int nom1, int nom2, int nom3) {
    GameState *gs = game_get_state();
    if (!gs) return;

    auto try_add = [gs](int id) -> bool {
        if (id < 0) return false;
        Participant *p = game_get_participant(id);
        if (!p || p->state != PARTICIPANT_STATE_ALIVE) return false;
        if (p->flags & PART_FLAG_IMMUNITY) return false; /* imune não entra no paredão */
        if (gs->voting.nominee_count >= 3) return false;
        gs->voting.nominees[gs->voting.nominee_count++] = id;
        return true;
    };

    gs->voting.nominee_count = 0;
    gs->voting.votes_cast = 0;
    gs->voting.elimination_active = true;
    try_add(nom1);
    try_add(nom2);
    try_add(nom3);
}

int game_cast_vote(int from_participant, int to_participant) {
    GameState *gs = game_get_state();
    if (!gs || !gs->voting.elimination_active) return -1;
    Participant *to = game_get_participant(to_participant);
    if (!to || to->state != PARTICIPANT_STATE_ALIVE) return -1;
    if (to->flags & PART_FLAG_IMMUNITY) return -1; /* não vota em imune */
    for (int i = 0; i < gs->voting.nominee_count; ++i) {
        if (gs->voting.nominees[i] == to_participant) {
            gs->voting.votes_cast++;
            return 0;
        }
    }
    return -1;
}

/* Limpa flags de líder/imunidade ao avançar semana (chamado por game_advance_day/week) */
void game_clear_weekly_flags(void) {
    GameState *gs = game_get_state();
    if (!gs) return;
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        p->flags &= ~(PART_FLAG_LEADER | PART_FLAG_IMMUNITY);
    }
}

/* Stub para manter assinaturas antigas que chamam original */
int prova_finish(void); /* já definido acima */
```

---

# Teste Headless (`--selftest`)

```c
/* ===== tests/selftest_f21.c ===== */
#include "prova.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_f21_lider_immunity_and_empty_prova(void) {
    assert(prova_init());
    game_init();
    game_start_new();

    /* Cria 4 participantes vivos */
    int ids[4];
    for (int i = 0; i < 4; ++i) {
        char name[32];
        snprintf(name, sizeof(name), "P%d", i+1);
        ids[i] = game_add_participant(name);
        assert(ids[i] >= 0);
    }
    GameState *gs = game_get_state();
    assert(gs && gs->participant_count == 4);

    /* 1) Prova SEM participantes não deve terminar FINISHED */
    ProvaContext ctx_empty = prova_run_ex(12345, true, PROVA_MODE_SIMULATED);
    ctx_empty.participant_count = 0;
    g_ctx = ctx_empty; /* usa estado global do prova.c */
    int r = prova_finish();
    assert(r == -1);
    assert(prova_get_context()->state == PROVA_STATE_IDLE);
    assert(strstr(prova_get_log(), "Prova sem participantes") != NULL);

    /* 2) Prova COM participantes -> vencedor recebe flags */
    ProvaContext ctx = prova_run_on_game_ex(gs, 42, true, PROVA_MODE_SIMULATED);
    assert(ctx.participant_count == 4);
    r = prova_finish();
    assert(r >= 0);
    int winner_id = prova_get_winner();
    assert(winner_id >= 0);

    Participant *winner = game_get_participant(winner_id);
    assert(winner != NULL);
    assert((winner->flags & PART_FLAG_LEADER) != 0);
    assert((winner->flags & PART_FLAG_IMMUNITY) != 0);

    /* 3) Votação não aceita imune como indicado nem recebe votos */
    game_start_voting(winner_id, ids[(winner_id+1)%4], ids[(winner_id+2)%4]);
    assert(gs->voting.nominee_count <= 2); /* imune foi descartado */
    for (int i = 0; i < gs->voting.nominee_count; ++i) {
        assert(gs->voting.nominees[i] != winner_id);
    }
    int v = game_cast_vote(ids[0], winner_id);
    assert(v == -1); /* voto em imune rejeitado */

    /* 4) Limpeza semanal remove flags */
    game_clear_weekly_flags();
    winner = game_get_participant(winner_id);
    assert((winner->flags & PART_FLAG_LEADER) == 0);
    assert((winner->flags & PART_FLAG_IMMUNITY) == 0);

    prova_shutdown();
    game_shutdown();
    puts("SELFTEST f21: OK");
}

int main(void) {
    test_f21_lider_immunity_and_empty_prova();
    return 0;
}
```

**Compilação teste:**
```bash
cc -std=c11 -DBBB_SDL_STUB -I src -o selftest_f21 tests/selftest_f21.c src/prova.c src/game.c
./selftest_f21
```
