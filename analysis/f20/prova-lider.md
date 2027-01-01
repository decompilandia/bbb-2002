# Auditoria: Prova do Líder

## Evidências (funções/linhas)

| Item | Função/Linha | Descrição |
|------|--------------|-----------|
| **Variantes** | `prova_run_ex` (L180), `prova_start_ex` (L238) | Únicas que aceitam `ProvaMode` (PLAYABLE/SIMULATED). Demais wrappers fixam `SIMULATED`. |
| **Modo jogável** | `prova_compute` L118-120 | Bônus +15 no score se `mode==PLAYABLE` e `participant_id==active_participant_id`. |
| **Score base** | `prova_compute` L110-112 | `stamina*3 + social*2 + days_in_game*4 + (roll%101)`. |
| **RNG** | `prova_splitmix64` (L14), `prova_compute` L94-98 | SplitMix64 com seed derivado: `seed*0x9e37... ^ 0xc2b2...`. Se `seed==0` → `rng_state=1` (L97-98). |
| **Desempate** | `prova_compute` L122-128 | Maior score vence; empate → menor `participant_id`. `best_id` inicia -1. |
| **Vencedor** | `prova_compute` L130-131 | `ctx->winner_id = best_id`; `ctx->winner_name`. Estado → `FINISHED`. |
| **Imunidade** | **Ausente** | Nenhuma escrita em `Participant.immunity` ou flag de líder. |
| **Contexto global** | `g_prova` (L10), `prova_get_context` (L286) | Instância única, não thread-safe. |
| **Log** | `prova_log_append` (L24), `prova_write_log` (L306) | Buffer fixo `PROVA_LOG_SIZE`, truncamento silencioso. |
| **Ciclo de vida** | `prova_start`/`prova_update`/`prova_finish` (L226, L274, L279) | `update` ignora `dt`; `finish` recalcula se não finalizado (efeito colateral). |

---

## Gaps ordenados por impacto jogável

1. **Imunidade não concedida** (crítico)  
   Vencedor não recebe imunidade nem status de líder. Quebra regra core do jogo.

2. **Variantes indistinguíveis** (alto)  
   Todas usam mesma fórmula de score. Não há `ProvaVariant` (resistência, quiz, sorte, habilidade) com pesos/regra próprios.

3. **Seed 0 → RNG fixo** (médio)  
   L97-98: `seed==0` força `rng_state=1`, tornando provas com seed 0 determinísticas e idênticas.

4. **Validação de participantes** (médio)  
   Se `participant_count==0`, `winner_id` fica -1 mas estado vai para `FINISHED` sem erro/log claro.

5. **Estado global único** (médio)  
   Impede provas simultâneas ou reentrância. `g_prova` sobrescrito a cada chamada.

6. **`prova_finish` recalcula silenciosamente** (baixo)  
   L279-281: side effect inesperado se chamado antes de `FINISHED`.

7. **Log truncado sem aviso** (baixo)  
   `prova_log_append` corta em `PROVA_LOG_SIZE-1` sem indicar perda.

8. **`prova_update` dummy** (baixo)  
   Não simula tempo real; apenas checa flag.

---

## Patch C mínimo (aplicável no arquivo atual)

```c
/* --- prova.h: adicione ao enum/tipos existentes --- */
typedef enum {
    PROVA_VARIANT_RESISTENCIA = 0,
    PROVA_VARIANT_QUIZ        = 1,
    PROVA_VARIANT_SORTE       = 2,
    PROVA_VARIANT_HABILIDADE  = 3
} ProvaVariant;

typedef struct {
    ProvaVariant variant;
    int weight_stamina;
    int weight_social;
    int weight_days;
    int weight_random;
    int playable_bonus;
} ProvaRules;

/* --- prova.c: adicione após includes --- */
static const ProvaRules g_prova_rules[] = {
    [PROVA_VARIANT_RESISTENCIA] = { .weight_stamina=5, .weight_social=1, .weight_days=2, .weight_random=1, .playable_bonus=10 },
    [PROVA_VARIANT_QUIZ]        = { .weight_stamina=1, .weight_social=3, .weight_days=2, .weight_random=2, .playable_bonus=15 },
    [PROVA_VARIANT_SORTE]       = { .weight_stamina=1, .weight_social=1, .weight_days=1, .weight_random=6, .playable_bonus=5  },
    [PROVA_VARIANT_HABILIDADE]  = { .weight_stamina=3, .weight_social=2, .weight_days=3, .weight_random=2, .playable_bonus=12 },
};

/* --- substitua prova_compute por esta versão --- */
static void prova_compute(ProvaContext *ctx, GameState *game) {
    if (ctx == NULL) return;
    if (game == NULL) game = game_get_state();

    ctx->participant_count = 0;
    ctx->winner_id = -1;
    ctx->winner_name[0] = '\0';

    if (game != NULL) {
        for (int i = 0; i < game->participant_count &&
                        ctx->participant_count < GAME_MAX_PARTICIPANTS; i++) {
            Participant *p = &game->participants[i];
            if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;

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

    if (ctx->participant_count == 0) {
        prova_log_append(ctx, "PROVA DO LIDER: nenhum participante elegivel\n");
        ctx->state = PROVA_STATE_FINISHED;
        return;
    }

    uint64_t rng_state = ((uint64_t)ctx->seed * 0x9e3779b97f4a7c15ULL) ^ 0xc2b2ae3d27d4eb4fULL;
    rng_state = rng_state ? rng_state : 0x9e3779b97f4a7c15ULL;  /* seed 0 -> estado fixo não-nulo */

    const ProvaRules *rules = &g_prova_rules[ctx->variant];
    int best_score = -1;
    int best_id = -1;
    char best_name[32] = {0};

    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        uint64_t roll = prova_splitmix64(&rng_state);
        e->random_roll = (uint32_t)(roll % 1000U);

        e->score = (int)e->stamina * rules->weight_stamina +
                   (int)e->social * rules->weight_social +
                   (int)e->days_in_game * rules->weight_days +
                   (int)(e->random_roll % 101U) * rules->weight_random;

        if (ctx->mode == PROVA_MODE_PLAYABLE && game != NULL &&
            e->participant_id == game->active_participant_id) {
            e->score += rules->playable_bonus;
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

    /* Concede imunidade e status de líder */
    if (game != NULL && best_id >= 0) {
        for (int i = 0; i < game->participant_count; i++) {
            if (game->participants[i].id == best_id) {
                game->participants[i].immunity = true;      /* assume campo no Participant */
                game->participants[i].is_leader = true;     /* assume campo no Participant */
                break;
            }
        }
    }

    prova_log_append(ctx, "PROVA DO LIDER: seed=%u headless=%s mode=%s variant=%d participantes=%d\n",
                     ctx->seed, ctx->headless ? "sim" : "nao",
                     ctx->mode == PROVA_MODE_PLAYABLE ? "jogavel" : "simulada",
                     ctx->variant, ctx->participant_count);
    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        prova_log_append(ctx, "  id=%d nome=%s stamina=%u social=%u dias=%u roll=%u score=%d%s\n",
                         e->participant_id, e->name, e->stamina, e->social,
                         e->days_in_game, e->random_roll, e->score,
                         e->participant_id == ctx->winner_id ? "  <== VENCEDOR" : "");
    }
    prova_log_append(ctx, "VENCEDOR: id=%d nome=%s score=%d (imunidade=sim)\n",
                     ctx->winner_id, ctx->winner_name, best_score);
}

/* --- adicione setter de variante no contexto --- */
void prova_set_variant(ProvaVariant v) {
    if (!g_initialized) prova_init();
    g_prova.variant = v;
}

/* --- prova_finish: remova recálculo silencioso --- */
int prova_finish(void) {
    if (g_prova.state != PROVA_STATE_FINISHED) {
        prova_log_append(&g_prova, "AVISO: prova_finish chamado antes de FINISHED; calculando agora\n");
        prova_compute(&g_prova, game_get_state());
    }
    return g_prova.winner_id;
}
```

**Mudanças mínimas**:  
- `ProvaVariant` + tabela de pesos `g_prova_rules`  
- `prova_compute` usa regras por variante + concede imunidade/líder  
- Seed 0 → estado RNG fixo não-nulo (evita colisão)  
- Validação `participant_count==0`  
- `prova_finish` loga aviso em vez de recalcular silenciosamente  
- `prova_set_variant` para selecionar variante antes de rodar  

---

## Teste headless proposto

```c
/* test_prova_lider.c - compilar com -DHEADLESS_TEST */
#include "prova.h"
#include "game.h"   /* assume GameState, Participant, game_get_state, game_init */
#include <assert.h>
#include <stdio.h>

static void setup_game(GameState *g) {
    game_init(g);
    g->participant_count = 4;
    g->active_participant_id = 10;
    Participant *p = g->participants;
    p[0] = (Participant){ .id=10, .name="Player", .stamina=80, .social=60, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    p[1] = (Participant){ .id=11, .name="NPC1",   .stamina=70, .social=50, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    p[2] = (Participant){ .id=12, .name="NPC2",   .stamina=90, .social=40, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    p[3] = (Participant){ .id=13, .name="NPC3",   .stamina=60, .social=80, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
}

int main(void) {
    GameState game;
    setup_game(&game);

    /* Teste 1: variante RESISTENCIA, seed fixo, headless */
    prova_set_variant(PROVA_VARIANT_RESISTENCIA);
    ProvaContext ctx = prova_run_on_game_ex(&game, 0xC0FFEE, true, PROVA_MODE_SIMULATED);
    assert(ctx.state == PROVA_STATE_FINISHED);
    assert(ctx.winner_id >= 0);
    assert(ctx.participant_count == 4);
    printf("Teste 1 OK: vencedor id=%d nome=%s\n", ctx.winner_id, ctx.winner_name);

    /* Verifica imunidade concedida */
    bool immunity_found = false;
    for (int i = 0; i < game.participant_count; i++) {
        if (game.participants[i].id == ctx.winner_id) {
            assert(game.participants[i].immunity == true);
            assert(game.participants[i].is_leader == true);
            immunity_found = true;
            break;
        }
    }
    assert(immunity_found);
    printf("Teste 1b OK: imunidade e líder concedidos\n");

    /* Teste 2: determinismo - mesma seed = mesmo vencedor */
    ProvaContext ctx2 = prova_run_on_game_ex(&game, 0xC0FFEE, true, PROVA_MODE_SIMULATED);
    assert(ctx2.winner_id == ctx.winner_id);
    printf("Teste 2 OK: determinismo confirmado\n");

    /* Teste 3: seed 0 não trava RNG */
    ProvaContext ctx3 = prova_run_on_game_ex(&game, 0, true, PROVA_MODE_SIMULATED);
    assert(ctx3.winner_id >= 0);
    printf("Teste 3 OK: seed 0 tratado\n");

    /* Teste 4: modo jogável dá bônus ao player */
    prova_set_variant(PROVA_VARIANT_QUIZ);
    ProvaContext ctx4 = prova_run_on_game_ex(&game, 0xBEEF, false, PROVA_MODE_PLAYABLE);
    /* Player (id=10) deve ter vantagem; não garante vitória mas score deve ser > versão simulada */
    ProvaContext ctx4sim = prova_run_on_game_ex(&game, 0xBEEF, true, PROVA_MODE_SIMULATED);
    int score_playable = -1, score_sim = -1;
    for (int i = 0; i < ctx4.participant_count; i++) {
        if (ctx4.entries[i].participant_id == 10) score_playable = ctx4.entries[i].score;
        if (ctx4sim.entries[i].participant_id == 10) score_sim = ctx4sim.entries[i].score;
    }
    assert(score_playable == score_sim + g_prova_rules[PROVA_VARIANT_QUIZ].playable_bonus);
    printf("Teste 4 OK: bônus jogável aplicado (%d vs %d)\n", score_playable, score_sim);

    /* Teste 5: nenhum participante elegível */
    GameState empty_game;
    game_init(&empty_game);
    empty_game.participant_count = 0;
    ProvaContext ctx5 = prova_run_on_game_ex(&empty_game, 123, true, PROVA_MODE_SIMULATED);
    assert(ctx5.state == PROVA_STATE_FINISHED);
    assert(ctx5.winner_id == -1);
    assert(ctx5.participant_count == 0);
    printf("Teste 5 OK: caso vazio tratado\n");

    printf("\n=== TODOS OS TESTES PASSARAM ===\n");
    return 0;
}
```

**Como rodar**:
```bash
cc -DHEADLESS_TEST -o test_prova test_prova_lider.c prova.c game.c -std=c11
./test_prova
```

**Critérios de passagem**:  
- Vencedor válido em todos cenários  
- Imunidade + líder setados no `GameState`  
- Determinismo por seed  
- Seed 0 não causa RNG degenerado  
- Bônus `PLAYABLE` mensurável  
- Caso vazio não crashe nem deixe estado indefinido