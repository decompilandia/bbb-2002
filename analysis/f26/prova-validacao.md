# Auditoria de Validacao - Modulo `src/prova.c` (BBB 2002)

## 1. Entradas Aceitas Sem Validacao

| Entrada / Condicao | Local no Codigo | Descricao do Risco | Validacao Ausente |
| :--- | :--- | :--- | :--- |
| **`seed` = 0** | `prova_reset_context` -> `rng_state` calculation | Gera `rng_state = 0xC2B2AE3D27D4EB4F` apos correcao, mas logica `if (rng_state == 0) rng_state = 1;` sugere que 0 e estado invalido para SplitMix64. Seed 0 e aceito silenciosamente. | Nao ha rejeicao ou normalizacao explicita de seed 0 na API publica. |
| **`GameState*` NULL** | `prova_compute`, `prova_run_ex`, `prova_start`, etc. | `game_get_state()` e chamado como fallback. Se `game_get_state()` retornar NULL, loop de participantes e pulado, `participant_count = 0`, vencedor = -1. Sucesso silencioso. | Nao ha verificacao de `game != NULL` apos fallback nem retorno de erro. |
| **`game->participant_count` > `GAME_MAX_PARTICIPANTS`** | `prova_compute` loop condition | Loop limita iteracoes a `GAME_MAX_PARTICIPANTS` (provavelmente 12). Participantes excedentes sao ignorados silenciosamente. | Nao ha log/erro se `game->participant_count > GAME_MAX_PARTICIPANTS`. |
| **`Participant.id` fora de faixa (ex: negativo, > 12)** | `prova_compute` -> `e->participant_id = p->id` | ID copiado cegamente para `ProvaEntry`. Usado como tie-breaker (`e->participant_id < best_id`). ID negativo quebra logica de desempate (menor ID vence). | Nao ha validacao de `p->id >= 0` ou `p->id < 12` (ou `GAME_MAX_PARTICIPANTS`). |
| **`Participant.stamina`, `social`, `days_in_game` overflow/negativos** | `prova_compute` -> `e->score` calculation | Campos sao `uint32_t`/`int` na struct (inferido pelo uso `%u` e cast `(int)`). Cast para `int` e multiplicacao (`*3`, `*2`, `*4`) causam **Signed Integer Overflow (UB)** se valores > ~715M. `days_in_game` negativo (se signed) inverte pontuacao. | Nao ha clamping/validacao de ranges antes do calculo de score. |
| **`float dt` em `prova_update`** | `prova_update(float dt)` | Parametro `dt` ignorado (`(void)dt;`). NaN/Inf aceitos sem efeito colateral direto, mas indicam uso indevido da API. | N/A (parametro nao usado). |
| **`path` NULL em `prova_write_log`** | `prova_write_log` | Verificado: `if (path == NULL) return false;`. **Validado corretamente**. |
| **`fmt` NULL em `prova_log_append`** | `prova_log_append` | Verificado: `if (ctx == NULL || fmt == NULL ...) return;`. **Validado corretamente**. |
| **Buffer Overflow `ctx->log`** | `prova_log_append` | `vsnprintf` usa tamanho restante. `ctx->log_len` atualizado com `written` (int). Se `written >= PROVA_LOG_SIZE - ctx->log_len`, `log_len` vira `PROVA_LOG_SIZE - 1`. **Protegido corretamente**. |
| **`ProvaMode` invalido** | `prova_compute` | Comparacao `ctx->mode == PROVA_MODE_PLAYABLE`. Valores nao definidos caem no `else` (simulada). Sem validacao de enum. | Nao ha `assert` ou `default` em switch (se houver). |

---

## 2. Bugs Concretos, Cenario Gatilho e Correcao Minima

### Bug 1: Signed Integer Overflow no Calculo de `score` (UB C)
**Local:** `prova_compute`, linha `e->score = (int)e->stamina * 3 + ...`
**Cenario:** `stamina = 1.000.000.000` (1e9). `(int)1e9 * 3 = 3e9 > INT_MAX (2.147e9)`. Overflow assinado = Comportamento Indefinido. Resultado `score` imprevisivel, quebra ordenacao/desempate.
**Correcao:** Saturar multiplicacoes em `INT_MAX` ou usar `int64_t` intermediario e saturar no final.

```c
/* Substitua o bloco de calculo de score em prova_compute por: */
#include <limits.h> /* INT_MAX, INT_MIN */

static int prova_sat_mul(int base, int mult) {
    if (base > INT_MAX / mult) return INT_MAX;
    if (base < INT_MIN / mult) return INT_MIN;
    return base * mult;
}

static int prova_sat_add(int a, int b) {
    if (b > 0 && a > INT_MAX - b) return INT_MAX;
    if (b < 0 && a < INT_MIN - b) return INT_MIN;
    return a + b;
}

/* Dentro do loop for (int i = 0; i < ctx->participant_count; i++) { ... } */
        int s_stamina = prova_sat_mul((int)e->stamina, 3);
        int s_social  = prova_sat_mul((int)e->social, 2);
        int s_days    = prova_sat_mul((int)e->days_in_game, 4);
        int s_roll    = (int)(e->random_roll % 101U);

        int score = prova_sat_add(s_stamina, s_social);
        score = prova_sat_add(score, s_days);
        score = prova_sat_add(score, s_roll);

        if (ctx->mode == PROVA_MODE_PLAYABLE && game != NULL &&
            e->participant_id == game->active_participant_id) {
            score = prova_sat_add(score, 15);
        }
        e->score = score;
```

### Bug 2: Tie-Breaker Quebrado com `participant_id` Negativo
**Local:** `prova_compute`, condicao `(e->score == best_score && e->participant_id < best_id)`
**Cenario:** Dois participantes empatados com `score = 100`. P1: `id = 5`. P2: `id = -1` (invalido, mas aceito). `best_id` inicia `-1`. P1 processado: `best_id=5`. P2 processado: `score == best_score (100) && -1 < 5` -> **Verdadeiro**. P2 (ID -1) vence incorretamente.
**Correcao:** Inicializar `best_id` com `INT_MAX` e validar `participant_id >= 0` antes de comparar, ou garantir que apenas IDs validos entrem no array (ver Bug 3). Correcao minima no desempate:

```c
/* Substitua a inicializacao e a condicao de vitoria em prova_compute */
    int best_score = -1;
    int best_id = INT_MAX; /* Era -1 */
    char best_name[32];
    best_name[0] = '\0';

    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        /* ... calculo roll/score ... */

        /* Correcao: so considera desempate se ID valido (>=0) */
        bool is_better = false;
        if (e->score > best_score) {
            is_better = true;
        } else if (e->score == best_score && e->participant_id >= 0 && e->participant_id < best_id) {
            is_better = true;
        }

        if (is_better) {
            best_score = e->score;
            best_id = e->participant_id;
            snprintf(best_name, sizeof(best_name), "%s", e->name);
        }
    }
```

### Bug 3: `participant_id` Invalido (Negativo ou >= 12) Propagado para `ProvaEntry`
**Local:** `prova_compute`, `e->participant_id = p->id;`
**Cenario:** `game->participants[0].id = -5` ou `100`. Copiado para `entries[0]`. Log mostra `id=-5`. `prova_get_winner()` retorna `-5`. Sistema externo assume ID valido 0-11 -> crash/logica quebrada.
**Correcao:** Validar `p->id` ao copiar. Pular participante invalido (logar aviso).

```c
/* Substitua o loop de copia de participantes em prova_compute */
    if (game != NULL) {
        for (int i = 0; i < game->participant_count &&
                        ctx->participant_count < GAME_MAX_PARTICIPANTS; i++) {
            Participant *p = &game->participants[i];
            if (p->state == PARTICIPANT_STATE_ELIMINATED) {
                continue;
            }
            /* VALIDACAO NOVA */
            if (p->id < 0 || p->id >= GAME_MAX_PARTICIPANTS) {
                prova_log_append(ctx, "AVISO: Participante ignorado (id invalido %d, idx %d)\n", p->id, i);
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
```

### Bug 4: `prova_run_ex` / `prova_run_on_game_ex` Retornam `ProvaContext` por Valor (Copia Pesada/Insegura)
**Local:** Assinaturas `ProvaContext prova_run_ex(...)` e `ProvaContext prova_run_on_game_ex(...)`.
**Cenario:** `ProvaContext` contem `char log[PROVA_LOG_SIZE]` (provavelmente >= 4KB). Retorno por valor copia stack inteira. Em arquiteturas sem NRVO garantido, estoura stack ou degrada performance. Ponteiro `game_get_state()` interno aponta para estado global, mas struct copiada e snapshot.
**Correcao:** Retornar `const ProvaContext*` (aponta para `g_prova` static) ou `bool` + `prova_get_context()`. **Correcao minima mantendo API:** Mudar retorno para `const ProvaContext*` e retornar `&g_prova`.

```c
/* Altere assinatura e retorno em prova.h e prova.c */
const ProvaContext* prova_run_ex(uint32_t seed, bool headless, ProvaMode mode) {
    if (!g_initialized) prova_init();
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game_get_state());
    return &g_prova; /* Retorna endereco do static global */
}

const ProvaContext* prova_run_on_game_ex(GameState *game, uint32_t seed,
                                         bool headless, ProvaMode mode) {
    if (!g_initialized) prova_init();
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game);
    return &g_prova;
}
/* Atualize wrappers (prova_run, prova_play, etc) para dereferenciar ->winner_id */
int prova_run(uint32_t seed, bool headless) {
    const ProvaContext *ctx = prova_run_ex(seed, headless, PROVA_MODE_SIMULATED);
    return ctx->winner_id;
}
/* Repita para prova_play, prova_simulate, etc. */
```

### Bug 5: `prova_start` / `prova_start_ex` / `prova_start_on_game` Retornam `bool` Mas Sempre `true`
**Local:** Funcoes `prova_start*`.
**Cenario:** `game_get_state()` retorna NULL, `participant_count = 0`. Funcao retorna `true` indicando "iniciado com sucesso", mas `prova_is_finished()` sera true imediatamente com `winner_id = -1`. Chamador nao distingue "iniciou vazio" de "iniciou com participantes".
**Correcao:** Retornar `false` se `ctx->participant_count == 0` apos `prova_compute`.

```c
/* Em prova_start_ex (e outras) */
bool prova_start_ex(uint32_t seed, bool headless, ProvaMode mode) {
    if (!g_initialized) prova_init();
    prova_reset_context(&g_prova, seed, headless, mode);
    prova_compute(&g_prova, game_get_state());
    return g_prova.participant_count > 0; /* Falha se ninguem para competir */
}
```

### Bug 6: `prova_finish` Recomputa Se Estado != FINISHED (Side Effect Silencioso)
**Local:** `prova_finish`.
**Cenario:** Chamador chama `prova_start` (async), esquece de `prova_update`/`prova_is_finished`, chama `prova_finish` direto. `prova_finish` roda `prova_compute` **novamente** com seed/estado atual (pode ter mudado `game_get_state()`). Log duplica, winner pode mudar.
**Correcao:** Afirmar estado ou retornar erro. Minimo: `assert` ou log de aviso.

```c
int prova_finish(void) {
    if (g_prova.state != PROVA_STATE_FINISHED) {
        prova_log_append(&g_prova, "AVISO: prova_finish chamado antes de FINISHED, computando agora.\n");
        prova_compute(&g_prova, game_get_state());
    }
    return g_prova.winner_id;
}
```

---

## 3. Teste Headless `--selftest`

Adicionar no final de `prova.c` (compilado apenas com `-DSELFTEST` ou similar) ou em `test_prova.c` linkado.

```c
#ifdef PROVA_SELFTEST
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Mocks minimos para game.h */
typedef enum { PARTICIPANT_STATE_ACTIVE=0, PARTICIPANT_STATE_ELIMINATED=1 } ParticipantState;
typedef struct { int id; char name[32]; uint32_t stamina; uint32_t social; uint32_t days_in_game; ParticipantState state; } Participant;
typedef struct { int participant_count; Participant participants[16]; int active_participant_id; } GameState;
#define GAME_MAX_PARTICIPANTS 12
#define PROVA_MODE_SIMULATED 0
#define PROVA_MODE_PLAYABLE 1
#define PROVA_STATE_IDLE 0
#define PROVA_STATE_RUNNING 1
#define PROVA_STATE_FINISHED 2
#define PROVA_LOG_SIZE 4096

static GameState g_mock_game;
GameState* game_get_state(void) { return &g_mock_game; }

/* Inclui prova.c aqui ou linkar objeto. Para teste standalone, assumimos funcoes visiveis. */

static void setup_basic_game(void) {
    memset(&g_mock_game, 0, sizeof(g_mock_game));
    g_mock_game.participant_count = 3;
    g_mock_game.active_participant_id = 1;
    g_mock_game.participants[0] = (Participant){ .id=0, .name="A", .stamina=10, .social=10, .days_in_game=5, .state=PARTICIPANT_STATE_ACTIVE };
    g_mock_game.participants[1] = (Participant){ .id=1, .name="B", .stamina=20, .social=5,  .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    g_mock_game.participants[2] = (Participant){ .id=2, .name="C", .stamina=5,  .social=20, .days_in_game=2,  .state=PARTICIPANT_STATE_ACTIVE };
}

static void test_overflow_score(void) {
    printf("TEST: Overflow Score... ");
    memset(&g_mock_game, 0, sizeof(g_mock_game));
    g_mock_game.participant_count = 1;
    g_mock_game.participants[0] = (Participant){ .id=0, .name="OVF", .stamina=UINT32_MAX, .social=UINT32_MAX, .days_in_game=UINT32_MAX, .state=PARTICIPANT_STATE_ACTIVE };
    
    prova_init();
    ProvaContext ctx = prova_run_ex(123, true, PROVA_MODE_SIMULADA); /* Assumindo correcao Bug 4 retorna struct ou ptr */
    /* Se retorno por valor (codigo original): */
    int winner = prova_run(123, true);
    assert(winner == 0); /* Nao deve crashar (UB) */
    assert(ctx.entries[0].score == INT_MAX); /* Saturado */
    printf("OK\n");
}

static void test_negative_id_tiebreak(void) {
    printf("TEST: Negative ID Tiebreak... ");
    memset(&g_mock_game, 0, sizeof(g_mock_game));
    g_mock_game.participant_count = 2;
    /* Mesmo score base, seed fixo garante mesmo roll */
    g_mock_game.participants[0] = (Participant){ .id=5,  .name="P5",  .stamina=10, .social=10, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    g_mock_game.participants[1] = (Participant){ .id=-1, .name="NEG", .stamina=10, .social=10, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    
    prova_init();
    int winner = prova_run(42, true); /* Seed 42 */
    /* Com correcao Bug 2/3: ID -1 ignorado ou perde desempate. Vencedor deve ser 5. */
    assert(winner == 5); 
    printf("OK\n");
}

static void test_invalid_id_rejected(void) {
    printf("TEST: Invalid ID Rejected... ");
    memset(&g_mock_game, 0, sizeof(g_mock_game));
    g_mock_game.participant_count = 2;
    g_mock_game.participants[0] = (Participant){ .id=13, .name="BAD", .stamina=10, .social=10, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE }; /* >= 12 */
    g_mock_game.participants[1] = (Participant){ .id=1,  .name="OK",  .stamina=10, .social=10, .days_in_game=10, .state=PARTICIPANT_STATE_ACTIVE };
    
    prova_init();
    int winner = prova_run(99, true);
    assert(winner == 1); /* Apenas ID 1 valido */
    const char* log = prova_get_log();
    assert(strstr(log, "id invalido 13") != NULL); /* Log de aviso Bug 3 */
    printf("OK\n");
}

static void test_start_returns_false_on_empty(void) {
    printf("TEST: Start False on Empty... ");
    memset(&g_mock_game, 0, sizeof(g_mock_game));
    g_mock_game.participant_count = 0;
    
    prova_init();
    bool ok = prova_start_ex(1, true, PROVA_MODE_SIMULATED);
    assert(ok == false); /* Correcao Bug 5 */
    assert(prova_get_winner() == -1);
    printf("OK\n");
}

static void test_finish_double_compute_warning(void) {
    printf("TEST: Finish Double Compute... ");
    setup_basic_game();
    prova_init();
    prova_start(111, true); /* Computa uma vez */
    const char* log1 = prova_get_log();
    size_t len1 = strlen(log1);
    
    int w = prova_finish(); /* Deve logar aviso e nao recomputar (ja finished) ou recomputar com aviso */
    const char* log2 = prova_get_log();
    /* Verifica se aviso existe (Bug 6) */
    assert(strstr(log2, "AVISO: prova_finish chamado antes de FINISHED") != NULL || strlen(log2) == len1); 
    printf("OK\n");
}

static void test_null_game_fallback(void) {
    printf("TEST: Null Game Fallback... ");
    /* game_get_state() retorna NULL se g_mock_game nao setado? No codigo real e extern. */
    /* Simulamos chamando prova_run_on_game_ex com NULL */
    prova_init();
    ProvaContext ctx = prova_run_on_game_ex(NULL, 999, true, PROVA_MODE_SIMULATED);
    assert(ctx.participant_count == 0);
    assert(ctx.winner_id == -1);
    assert(strstr(ctx.log, "nenhum participante disponivel") != NULL);
    printf("OK\n");
}

int main(void) {
    test_overflow_score();
    test_negative_id_tiebreak();
    test_invalid_id_rejected();
    test_start_returns_false_on_empty();
    test_finish_double_compute_warning();
    test_null_game_fallback();
    printf("\nTODOS OS TESTES SELFTEST PASSARAM.\n");
    return 0;
}
#endif /* PROVA_SELFTEST */
```

**Instrucao de Compilacao Teste:**
```bash
gcc -DPROVA_SELFTEST -DGAME_MAX_PARTICIPANTS=12 -DPROVA_LOG_SIZE=4096 \
    -DPROVA_MODE_SIMULATED=0 -DPROVA_MODE_PLAYABLE=1 \
    -DPROVA_STATE_IDLE=0 -DPROVA_STATE_RUNNING=1 -DPROVA_STATE_FINISHED=2 \
    -DPARTICIPANT_STATE_ACTIVE=0 -DPARTICIPANT_STATE_ELIMINATED=1 \
    src/prova.c -o test_prova && ./test_prova
```
*(Nota: Requer que `prova.h` defina os enums/structs ou que os defines acima correspondam exatamente ao header real. O teste acima define mocks locais para independencia.)*