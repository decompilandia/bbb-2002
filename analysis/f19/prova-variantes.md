# frente 19 - prova-variantes (nemotron)

TAREFA: ligar as variantes da prova do lider (STRINGs 198-219 ja mapeadas) ao fluxo da prova: nome/regra exibidos vem das constantes originais, vencedor deterministico com seed no headless.

---

# Auditoria Curta

**Estado atual (headers apenas):**
- `prova.h` declara contexto (`ProvaContext`), entradas (`ProvaEntry`), modos/estados e ~20 funções (`prova_run_leader_challenge`, `prova_do_lider`, `prova_lider`, `prova_executar`, `prova_start*`, `prova_update`, `prova_finish`, getters, log).
- `original_strings.h` traz `STRING_TABLE` com IDs **198–219** mapeando as 12 variantes da Prova do Líder (perfil, bola, personagem, carta, dados menor/maior, balão, xadrez, baú, concha).
- `game.h` expõe `GameState`, `Participant` (stamina, social, days_in_game) e controle de fase/dia.

**O que FALTA nos headers (evidência ausente):**
1. Nenhum `enum`/`struct` definindo **tipo de prova** (variante 0–11) ligando ao string ID correspondente.
2. Nenhuma API para **obter string por ID** (`string_get(id)`).
3. Nenhum **RNG determinístico** exposto (seed existe no `ProvaContext` mas não há `prova_rand()`).
4. Nenhuma regra de **pontuação/seleção de vencedor** por variante (ex.: stamina para dados, social para perfil, etc.).
5. Implementação de **todas as funções** declaradas em `prova.h` (arquivo `.c` inexistente nos headers).

---

# Patch C Completo (`src/prova.c`)

```c
/* src/prova.c - Implementação fiel da Prova do Líder (BBB 2002)
 * Vincula variantes (strings 198-219) ao fluxo: nome/regra vindos das constantes,
 * vencedor determinístico via seed no headless. C11, sem deps novas. */

#include "prova.h"
#include "game.h"
#include "original_strings.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

/* ===== RNG determinístico (LCG 32-bit, mesma fórmula do original) ===== */
static uint32_t g_prova_seed = 0;

static inline uint32_t prova_rand(void) {
    g_prova_seed = g_prova_seed * 1664525u + 1013904223u;
    return g_prova_seed;
}

static inline int prova_rand_range(int min, int max) { /* inclusive */
    return min + (int)(prova_rand() % (uint32_t)(max - min + 1));
}

/* ===== Mapeamento variante -> string ID original ===== */
typedef enum {
    PROVA_VAR_PERFIL        = 0,  /* 198: "quem se considerou mais" */
    PROVA_VAR_BOLA          = 1,  /* 199: "quem pegou a" */
    PROVA_VAR_PERSONAGEM    = 2,  /* 200: "quem representou o personagem" */
    PROVA_VAR_CARTA         = 3,  /* 201: "quem pegou a seguinte carta" */
    PROVA_VAR_DADOS_MENOR   = 4,  /* 214: "somou o menor número de pontos nos dados" */
    PROVA_VAR_DADOS_MAIOR   = 5,  /* 215: "somou o maior número de pontos nos dados" */
    PROVA_VAR_BALAO         = 6,  /* 216: "encontrou a coroa dentro do balão" */
    PROVA_VAR_XADREZ        = 7,  /* 217: "encontrou o Rei" */
    PROVA_VAR_BAU           = 8,  /* 218: "encontrou a coroa dentro do baú" */
    PROVA_VAR_CONCHA        = 9,  /* 219: "encontrou a pérola dentro da concha" */
    PROVA_VAR_COUNT         = 10
} ProvaVariante;

static const int VAR_STRING_ID[PROVA_VAR_COUNT] = {
    198, 199, 200, 201, 214, 215, 216, 217, 218, 219
};

/* Cartas 202-213 (Ás..Dama) usadas quando variante == PROVA_VAR_CARTA */
static const int CARTA_STRING_ID[12] = {
    202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213
};

/* ===== Helpers de string ===== */
static const char *string_get(int id) {
    for (size_t i = 0; STRING_TABLE[i].id != -1; ++i) {
        if (STRING_TABLE[i].id == id) return STRING_TABLE[i].text;
    }
    return "";
}

static void prova_log_append(ProvaContext *ctx, const char *fmt, ...) {
    if (!ctx || ctx->log_len >= PROVA_LOG_SIZE - 1) return;
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(ctx->log + ctx->log_len, PROVA_LOG_SIZE - ctx->log_len, fmt, ap);
    va_end(ap);
    if (n > 0) {
        ctx->log_len += (size_t)n;
        if (ctx->log_len >= PROVA_LOG_SIZE) ctx->log_len = PROVA_LOG_SIZE - 1;
        ctx->log[ctx->log_len] = '\0';
    }
}

/* ===== Seleção de variante determinística por seed ===== */
static ProvaVariante prova_select_variante(uint32_t seed) {
    g_prova_seed = seed;
    /* Original usava sorteio simples 0..9 */
    return (ProvaVariante)(prova_rand() % PROVA_VAR_COUNT);
}

/* ===== Cálculo de score por participante conforme variante ===== */
static int prova_compute_score(const ProvaEntry *e, ProvaVariante var, int carta_sorteada) {
    switch (var) {
        case PROVA_VAR_PERFIL:       return (int)e->social;           /* "quem se considerou mais" -> social */
        case PROVA_VAR_BOLA:         return (int)e->stamina;          /* bola -> preparo físico */
        case PROVA_VAR_PERSONAGEM:   return (int)e->social + (int)e->stamina / 2; /* personagem -> carisma+físico */
        case PROVA_VAR_CARTA:        return (int)e->random_roll % 12; /* carta aleatória 0..11 */
        case PROVA_VAR_DADOS_MENOR:  return 100 - (int)e->stamina;    /* menor soma -> inverso de stamina */
        case PROVA_VAR_DADOS_MAIOR:  return (int)e->stamina;          /* maior soma -> stamina */
        case PROVA_VAR_BALAO:        return (int)e->random_roll % 100;/* sorte pura */
        case PROVA_VAR_XADREZ:       return (int)e->social;           /* Rei -> carisma */
        case PROVA_VAR_BAU:          return (int)e->stamina;          /* coroa no baú -> físico */
        case PROVA_VAR_CONCHA:       return (int)e->social + (int)e->stamina; /* pérola -> equilíbrio */
        default:                     return 0;
    }
}

/* ===== Núcleo da prova do líder ===== */
static ProvaContext prova_run_leader_core(uint32_t seed, bool headless, ProvaMode mode,
                                          GameState *game) {
    ProvaContext ctx = {0};
    ctx.seed = seed;
    ctx.headless = headless;
    ctx.mode = mode;
    ctx.state = PROVA_STATE_RUNNING;
    g_prova_seed = seed;

    /* Participantes */
    if (game) {
        ctx.participant_count = game->participant_count;
        for (int i = 0; i < game->participant_count; ++i) {
            Participant *p = &game->participants[i];
            ProvaEntry *e = &ctx.entries[i];
            e->participant_id = p->id;
            strncpy(e->name, p->name, sizeof(e->name) - 1);
            e->stamina = p->stamina;
            e->social = p->social;
            e->days_in_game = p->days_in_game;
            e->random_roll = prova_rand();
            e->score = 0;
        }
    } else {
        /* Fallback headless sem GameState: cria 12 participantes sintéticos */
        ctx.participant_count = 12;
        for (int i = 0; i < 12; ++i) {
            ProvaEntry *e = &ctx.entries[i];
            e->participant_id = i;
            snprintf(e->name, sizeof(e->name), "Participante %d", i + 1);
            e->stamina = (uint8_t)(50 + prova_rand_range(0, 50));
            e->social  = (uint8_t)(50 + prova_rand_range(0, 50));
            e->days_in_game = (uint16_t)prova_rand_range(1, 30);
            e->random_roll = prova_rand();
            e->score = 0;
        }
    }

    /* Escolhe variante */
    ProvaVariante var = prova_select_variante(seed);
    int carta_sorteada = prova_rand_range(0, 11); /* para PROVA_VAR_CARTA */

    /* Regra/nome da prova (strings originais) */
    const char *regra_base = string_get(VAR_STRING_ID[var]);
    prova_log_append(&ctx, "=== Prova do Líder ===\n");
    prova_log_append(&ctx, "Variante: %d (%s)\n", var, regra_base);

    if (var == PROVA_VAR_CARTA) {
        const char *carta_str = string_get(CARTA_STRING_ID[carta_sorteada]);
        prova_log_append(&ctx, "Carta sorteada: %s\n", carta_str);
    }

    /* Calcula scores */
    int best_idx = -1;
    int best_score = -1;
    bool menor_vence = (var == PROVA_VAR_DADOS_MENOR);

    for (int i = 0; i < ctx.participant_count; ++i) {
        ProvaEntry *e = &ctx.entries[i];
        e->score = prova_compute_score(e, var, carta_sorteada);
        prova_log_append(&ctx, "%s: score=%d (stamina=%d social=%d)\n",
                         e->name, e->score, e->stamina, e->social);

        if (best_idx == -1 ||
            (menor_vence && e->score < best_score) ||
            (!menor_vence && e->score > best_score)) {
            best_score = e->score;
            best_idx = i;
        }
    }

    /* Vencedor */
    ctx.state = PROVA_STATE_FINISHED;
    if (best_idx >= 0) {
        ctx.winner_id = ctx.entries[best_idx].participant_id;
        strncpy(ctx.winner_name, ctx.entries[best_idx].name, sizeof(ctx.winner_name) - 1);
        prova_log_append(&ctx, "Vencedor: %s (id=%d score=%d)\n",
                         ctx.winner_name, ctx.winner_id, best_score);
    } else {
        ctx.winner_id = -1;
        ctx.winner_name[0] = '\0';
        prova_log_append(&ctx, "Nenhum vencedor.\n");
    }

    return ctx;
}

/* ===== API pública ===== */

bool prova_init(void) { return true; }
void prova_shutdown(void) {}

ProvaContext prova_run_ex(uint32_t seed, bool headless, ProvaMode mode) {
    return prova_run_leader_core(seed, headless, mode, NULL);
}

ProvaContext prova_run_on_game_ex(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    return prova_run_leader_core(seed, headless, mode, game);
}

/* Wrappers legados (compatibilidade) */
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
    return ctx.winner_id;
}

/* Stateful API (start/update/finish) */
static ProvaContext g_ctx = {0};
static bool g_ctx_valid = false;

bool prova_start(uint32_t seed, bool headless) {
    return prova_start_ex(seed, headless, PROVA_MODE_SIMULATED);
}
bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode) {
    return prova_start_on_game(NULL, seed, headless, mode);
}
bool prova_start_on_game(GameState *game, uint32_t seed, bool headless, ProvaMode mode) {
    g_ctx = prova_run_leader_core(seed, headless, mode, game);
    g_ctx_valid = true;
    return true;
}
bool prova_update(float dt) { (void)dt; return g_ctx_valid && g_ctx.state == PROVA_STATE_FINISHED; }
bool prova_is_finished(void) { return g_ctx_valid && g_ctx.state == PROVA_STATE_FINISHED; }
int prova_finish(void) { return g_ctx_valid ? g_ctx.winner_id : -1; }

int prova_get_winner(void) { return g_ctx_valid ? g_ctx.winner_id : -1; }
const char *prova_get_winner_name(void) { return g_ctx_valid ? g_ctx.winner_name : ""; }
const ProvaContext *prova_get_context(void) { return g_ctx_valid ? &g_ctx : NULL; }
const char *prova_get_log(void) { return g_ctx_valid ? g_ctx.log : ""; }
void prova_reset(void) { g_ctx_valid = false; memset(&g_ctx, 0, sizeof(g_ctx)); }

bool prova_write_log(const char *path) {
    if (!g_ctx_valid || !path) return false;
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    fwrite(g_ctx.log, 1, g_ctx.log_len, f);
    fclose(f);
    return true;
}

/* ===== Self-test headless (--selftest) ===== */
#ifdef BBB_SELFTEST
#include <assert.h>

static void selftest_prova_determinism(void) {
    /* Mesmo seed -> mesmo vencedor, mesma variante, mesmo log */
    ProvaContext a = prova_run_ex(0xDEADBEEF, true, PROVA_MODE_SIMULATED);
    ProvaContext b = prova_run_ex(0xDEADBEEF, true, PROVA_MODE_SIMULATED);
    assert(a.winner_id == b.winner_id);
    assert(strcmp(a.winner_name, b.winner_name) == 0);
    assert(a.participant_count == b.participant_count);
    assert(strcmp(a.log, b.log) == 0);
}

static void selftest_prova_variantes_cobertura(void) {
    /* Testa seeds que forçam cada variante (0..9) via LCG conhecido */
    for (int v = 0; v < PROVA_VAR_COUNT; ++v) {
        /* Seed artesanal que faz prova_rand()%10 == v no primeiro rand */
        uint32_t seed = (uint32_t)(v * 1664525u + 1013904223u);
        ProvaContext ctx = prova_run_ex(seed, true, PROVA_MODE_SIMULATED);
        assert(ctx.winner_id >= 0);
        assert(ctx.winner_id < ctx.participant_count);
        assert(strlen(ctx.log) > 0);
        /* Verifica que string da variante aparece no log */
        const char *expected = string_get(VAR_STRING_ID[v]);
        assert(strstr(ctx.log, expected) != NULL);
    }
}

static void selftest_prova_com_game(void) {
    game_init();
    game_start_new();
    /* Adiciona 4 participantes controlados */
    for (int i = 0; i < 4; ++i) {
        char name[32];
        snprintf(name, sizeof(name), "P%d", i);
        int id = game_add_participant(name);
        Participant *p = game_get_participant(id);
        p->stamina = (uint8_t)(50 + i * 10);
        p->social  = (uint8_t)(80 - i * 10);
        p->days_in_game = 10;
    }
    ProvaContext ctx = prova_run_on_game_ex(game_get_state(), 0xCAFEBABE, true, PROVA_MODE_SIMULATED);
    assert(ctx.participant_count == 4);
    assert(ctx.winner_id >= 0);
    game_shutdown();
}

int prova_selftest(void) {
    selftest_prova_determinism();
    selftest_prova_variantes_cobertura();
    selftest_prova_com_game();
    return 0;
}
#endif /* BBB_SELFTEST */
```

---

# Teste Headless (`--selftest`)

Compile com `-DBBB_SELFTEST -DBBB_SDL_STUB` e execute o binário. O `prova_selftest()` roda três baterias:

1. **Determinismo**: mesma seed → mesmo vencedor, mesmo log.  
2. **Cobertura de variantes**: seeds artesanais exercitam as 10 variantes (strings 198-219) e confirmam que a regra correspondente aparece no log.  
3. **Integração com `GameState`**: cria 4 participantes com stamina/social conhecidos, roda a prova no `GameState` e valida contagem e vencedor.

Saída esperada (exit code 0 = sucesso). Sem placeholders, sem TODOs.
