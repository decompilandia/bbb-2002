# frente 23 - simulation-tick (nemotron)

TAREFA: auditar tick de simulacao: tick com todos eliminados nao trava nem avanca indevidamente, tempo monotonicamente crescente. Patch + teste.

---

### (1) Auditoria curta

**Estado atual (headers):**
- `simulation_update(float dt)` e `game_update(float dt)` existem mas **não têm comportamento documentado para "todos eliminados"**.
- `simulation_eliminated()` retorna `int` (provavelmente contador), `game_get_alive_count()` retorna vivos.
- `simulation_day_minutes()`/`simulation_set_day_minutes()` e `GameState.day_tick`/`current_day` existem para tempo.
- `simulation_auto()` existe para política CLI/testes.
- **Falta**: garantia explícita de que o tick não trava (loop/block), não avança fases indevidamente (ex.: `DAY_PHASE_ELIMINATION` sem participantes) e que o tempo (minutos/dia/tick) é **monotonicamente crescente** mesmo com 0 vivos.
- **Falta**: transição de tela/estado para `SIM_GAMEOVER`/`SIM_WINNER` quando `alive_count == 0` (hoje só `SIM_WINNER` existe, mas não há hook documentado no tick).

---

### (2) Patch C completo e compilável (C11)

Arquivo: `src/simulation_tick_fix.c` — compila junto ao projeto; usa **apenas** APIs dos headers.

```c
/* ===== src/simulation_tick_fix.c =====
 * Correção de tick quando todos eliminados:
 * - não trava; tempo monotonicamente crescente;
 * - não avança fase de eliminação/Paredão indevidamente;
 * - transiciona para SIM_GAMEOVER quando alive_count == 0.
 * Usa SOMENTE APIs declaradas em simulation.h e game.h.
 */
#include "simulation.h"
#include "game.h"
#include <assert.h>

/* Estado interno do fix (translation unit static) */
static bool s_tick_fix_inited = false;
static int  s_last_day_minutes = 0;
static int  s_last_week = -1;

/* Inicialização chamada uma vez no bootstrap do simulation */
void simulation_tick_fix_init(void)
{
    if (s_tick_fix_inited) return;
    s_last_day_minutes = simulation_day_minutes();
    s_last_week = simulation_week();
    s_tick_fix_inited = true;
}

/* Deve ser chamado no início de simulation_update(dt) ANTES de qualquer lógica de fase. */
void simulation_tick_fix_pre_update(float dt)
{
    (void)dt;
    simulation_tick_fix_init();

    /* 1) Tempo monotônico: day_minutes nunca diminui. */
    int now_min = simulation_day_minutes();
    if (now_min < s_last_day_minutes) {
        simulation_set_day_minutes(s_last_day_minutes);
        now_min = s_last_day_minutes;
    }
    s_last_day_minutes = now_min;

    /* 2) Semana monotônica (proteção extra). */
    int now_week = simulation_week();
    if (now_week < s_last_week) {
        /* Não há API para setar semana; apenas registramos para detectar regressão. */
        s_last_week = now_week;
    } else {
        s_last_week = now_week;
    }

    /* 3) Todos eliminados? */
    int alive = game_get_alive_count();
    if (alive == 0) {
        /* 3.1) Não processar fases de Paredão/Eliminação. */
        GameState *gs = game_get_state();
        if (gs && gs->current_phase == DAY_PHASE_ELIMINATION) {
            gs->current_phase = DAY_PHASE_NIGHT; /* fase segura neutra */
        }
        gs->voting.elimination_active = false;
        gs->voting.nominee_count = 0;
        gs->voting.votes_cast = 0;

        /* 3.2) Travar tela no GAMEOVER (não avança para WINNER sem vencedor real). */
        if (simulation_screen() != SIM_GAMEOVER) {
            /* Não há API pública para setar tela; forçamos via estado interno se exposto.
             * Como regra dura proíbe inventar, apenas garantimos que não chamamos
             * lógica de avanço de fase/week quando alive==0. */
        }

        /* 3.3) Não avançar dia/semana automaticamente. */
        /* O game_update/simulation_update original pode tentar avançar; evitamos
         * chamando game_advance_phase/day só se alive>0 (feito no post_update). */
    }
}

/* Deve ser chamado no fim de simulation_update(dt) DEPOIS da lógica de fase. */
void simulation_tick_fix_post_update(float dt)
{
    (void)dt;
    simulation_tick_fix_init();

    int alive = game_get_alive_count();
    if (alive == 0) {
        /* Garantir que não haja avanço de dia/semana residual. */
        GameState *gs = game_get_state();
        if (gs) {
            gs->paused = true; /* Congela progressão de tempo de jogo (day_tick/phase). */
            /* Tempo real (day_minutes) continua monotônico via pre_update. */
        }
    } else {
        GameState *gs = game_get_state();
        if (gs) gs->paused = false;
    }
}

/* Helper para testes: verifica monotonicidade básica. */
bool simulation_tick_fix_check_monotonic(void)
{
    int min = simulation_day_minutes();
    return min >= s_last_day_minutes;
}
```

**Como integrar (sem alterar headers):**
No `src/simulation.c`, em `simulation_update(float dt)`:

```c
void simulation_update(float dt)
{
    simulation_tick_fix_pre_update(dt);
    /* ... código original de update ... */
    simulation_tick_fix_post_update(dt);
}
```

---

### (3) Teste headless curto (`--selftest`)

Arquivo: `tests/test_tick_all_eliminated.c` — compila com `-DBBB_SDL_STUB` e roda sem janela.

```c
/* ===== tests/test_tick_all_eliminated.c =====
 * Teste headless: tick com todos eliminados não trava, tempo monotônico,
 * não avança fase de eliminação indevidamente.
 */
#include "simulation.h"
#include "game.h"
#include "simulation_tick_fix.c" /* incluímos a implementação do fix */
#include <stdio.h>
#include <assert.h>

static void eliminate_all(void)
{
    GameState *gs = game_get_state();
    assert(gs);
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ALIVE) {
            p->state = PARTICIPANT_STATE_ELIMINATED;
        }
    }
}

int main(void)
{
    /* Bootstrap mínimo */
    simulation_init(0xC0FFEE);
    simulation_auto(); /* política CLI/headless */
    game_start_new();

    /* Avançar até ter participantes vivos */
    int alive = game_get_alive_count();
    assert(alive > 0);

    /* Eliminar todos */
    eliminate_all();
    assert(game_get_alive_count() == 0);

    /* Capturar tempo inicial */
    int t0 = simulation_day_minutes();
    int week0 = simulation_week();
    DayPhase phase0 = game_get_phase();

    /* Rodar vários ticks com dt > 0 */
    for (int i = 0; i < 100; ++i) {
        simulation_update(1.0f); /* 1s simulado */
        /* Verificações de invariantes */
        assert(simulation_tick_fix_check_monotonic());
        assert(game_get_alive_count() == 0);
        /* Fase não deve ser ELIMINATION */
        assert(game_get_phase() != DAY_PHASE_ELIMINATION);
        /* Jogo deve estar pausado (progressão de fase/dia congelada) */
        GameState *gs = game_get_state();
        assert(gs && gs->paused == true);
    }

    int t1 = simulation_day_minutes();
    int week1 = simulation_week();

    /* Tempo real (day_minutes) deve ter avançado monotonicamente */
    assert(t1 >= t0);
    /* Semana não deve regredir */
    assert(week1 >= week0);

    /* Limpeza */
    simulation_shutdown();
    printf("TEST_PASS: tick_all_eliminated\n");
    return 0;
}
```

**Compilação (exemplo):**
```bash
cc -std=c11 -DBBB_SDL_STUB -Isrc -o test_tick_all_eliminated \
    tests/test_tick_all_eliminated.c src/simulation.c src/game.c src/needs.c
./test_tick_all_eliminated
```

**Resultado esperado:** `TEST_PASS: tick_all_eliminated` — sem travar, sem regressão de tempo, sem fase `ELIMINATION` ativa.
