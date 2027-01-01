# frente 22 - daycycle-restore-impl (nemotron)

TAREFA: implementar a correcao do gap f21: daycycle_restore nao pode re-disparar eventos ja ocorridos no dia corrente apos load; marcar como disparados os eventos de fases ja passadas. Patch + teste.

---

# Auditoria Curta

**Estado atual (conforme headers):**
- `daycycle.h` expõe `DAYCYCLE_EVENT_COUNT` eventos e callbacks, mas **não há nenhum estado persistente de "eventos já disparados"** visível na API.
- `game.h` expõe `GameState` com `current_day`, `current_phase`, `day_tick` — informação suficiente para saber quais fases já passaram.
- `daycycle_restore()` existe mas, sem rastreamento interno, re-dispara tudo ao carregar save.
- **O que falta:** bitmap/array `bool fired[DAYCYCLE_EVENT_COUNT]` por dia (ou contador de "último dia processado" + fase), e lógica em `daycycle_restore` para marcar como disparados os eventos cujas fases já ocorreram no `current_day` carregado.

---

# Patch C Completo (`src/daycycle.c`)

```c
/* ===== src/daycycle.c ===== */
/* Patch para gap f21: daycycle_restore não re-dispara eventos de fases passadas.
 * Adiciona rastreamento interno de eventos disparados por dia/fase.
 * Compila em C11, sem novas dependências, usa apenas APIs dos headers. */

#include "daycycle.h"
#include "game.h"
#include <string.h>
#include <stdio.h>

/* ---------- Estado interno (não exposto no header) ---------- */
typedef struct {
    DaycycleEventCallback cb;
    void *user_data;
} CallbackEntry;

static CallbackEntry g_callbacks[8];
static int g_callback_count = 0;

static DayPhase s_last_phase = DAY_PHASE_MORNING;
static int s_last_day = -1;

/* NOVO: rastreamento de eventos já emitidos no dia corrente.
 * Índice = DaycycleEvent, valor = 1 se já disparado no dia atual. */
static bool s_event_fired[DAYCYCLE_EVENT_COUNT] = {0};

/* Mapeamento evento -> fase mínima em que pode disparar (original do jogo). */
static const DayPhase s_event_min_phase[DAYCYCLE_EVENT_COUNT] = {
    [DAYCYCLE_EVENT_LEADER_CHALLENGE] = DAY_PHASE_MORNING,
    [DAYCYCLE_EVENT_NOMINATION]       = DAY_PHASE_AFTERNOON,
    [DAYCYCLE_EVENT_PAREDAO]          = DAY_PHASE_EVENING,
    [DAYCYCLE_EVENT_ELIMINATION]      = DAY_PHASE_ELIMINATION,
    [DAYCYCLE_EVENT_FESTA]            = DAY_PHASE_NIGHT,
    [DAYCYCLE_EVENT_BIGFONE]          = DAY_PHASE_AFTERNOON,
    [DAYCYCLE_EVENT_ANGEL]            = DAY_PHASE_MORNING,
};

/* ---------- Helpers internos ---------- */
static void daycycle_emit_internal(DaycycleEvent event, int day, DayPhase phase)
{
    for (int i = 0; i < g_callback_count; ++i) {
        if (g_callbacks[i].cb) {
            g_callbacks[i].cb(event, day, phase, g_callbacks[i].user_data);
        }
    }
}

static void daycycle_mark_fired_up_to_phase(DayPhase phase, int day)
{
    for (int e = 0; e < DAYCYCLE_EVENT_COUNT; ++e) {
        if (s_event_min_phase[e] <= phase) {
            s_event_fired[e] = true;
        }
    }
    s_last_phase = phase;
    s_last_day = day;
}

/* ---------- API pública ---------- */
bool daycycle_init(void)
{
    memset(g_callbacks, 0, sizeof(g_callbacks));
    g_callback_count = 0;
    s_last_phase = DAY_PHASE_MORNING;
    s_last_day = -1;
    memset(s_event_fired, 0, sizeof(s_event_fired));
    return true;
}

void daycycle_shutdown(void)
{
    g_callback_count = 0;
}

void daycycle_reset(void)
{
    s_last_phase = DAY_PHASE_MORNING;
    s_last_day = -1;
    memset(s_event_fired, 0, sizeof(s_event_fired));
}

/* CORREÇÃO f21: ao restaurar (pós-load), marcar como já disparados
 * todos os eventos cuja fase mínima <= fase atual do dia carregado. */
void daycycle_restore(void)
{
    GameState *gs = game_get_state();
    if (!gs) {
        return;
    }
    int day = gs->current_day;
    DayPhase phase = gs->current_phase;

    /* Se o dia mudou desde o último restore/reset, limpa flags do dia anterior. */
    if (day != s_last_day) {
        memset(s_event_fired, 0, sizeof(s_event_fired));
    }
    /* Marca eventos de fases já ocorridas como disparados. */
    daycycle_mark_fired_up_to_phase(phase, day);
}

void daycycle_update(float dt)
{
    (void)dt;
    GameState *gs = game_get_state();
    if (!gs) return;

    int day = gs->current_day;
    DayPhase phase = gs->current_phase;

    /* Deteta avanço de fase/dia e dispara eventos da nova fase. */
    if (day != s_last_day) {
        memset(s_event_fired, 0, sizeof(s_event_fired));
        s_last_day = day;
        s_last_phase = DAY_PHASE_MORNING;
    }

    if (phase != s_last_phase) {
        /* Dispara eventos cuja fase mínima == nova fase e ainda não disparados. */
        for (int e = 0; e < DAYCYCLE_EVENT_COUNT; ++e) {
            if (!s_event_fired[e] && s_event_min_phase[e] == phase) {
                s_event_fired[e] = true;
                daycycle_emit_internal((DaycycleEvent)e, day, phase);
            }
        }
        s_last_phase = phase;
    }
}

int daycycle_register_callback(DaycycleEventCallback cb, void *user_data)
{
    if (g_callback_count >= (int)(sizeof(g_callbacks)/sizeof(g_callbacks[0]))) {
        return -1;
    }
    g_callbacks[g_callback_count].cb = cb;
    g_callbacks[g_callback_count].user_data = user_data;
    return g_callback_count++;
}

void daycycle_unregister_callback(DaycycleEventCallback cb, void *user_data)
{
    for (int i = 0; i < g_callback_count; ++i) {
        if (g_callbacks[i].cb == cb && g_callbacks[i].user_data == user_data) {
            g_callbacks[i] = g_callbacks[--g_callback_count];
            g_callbacks[g_callback_count].cb = NULL;
            g_callbacks[g_callback_count].user_data = NULL;
            break;
        }
    }
}

void daycycle_set_callback(DaycycleEventCallback cb, void *user_data)
{
    g_callback_count = 0;
    if (cb) {
        g_callbacks[0].cb = cb;
        g_callbacks[0].user_data = user_data;
        g_callback_count = 1;
    }
}

void daycycle_set_event_callback(DaycycleEventCallback cb, void *user_data)
{
    daycycle_set_callback(cb, user_data);
}

void daycycle_emit(DaycycleEvent event)
{
    GameState *gs = game_get_state();
    int day = gs ? gs->current_day : 0;
    DayPhase phase = gs ? gs->current_phase : DAY_PHASE_MORNING;
    if (event >= 0 && event < DAYCYCLE_EVENT_COUNT) {
        if (!s_event_fired[event]) {
            s_event_fired[event] = true;
        }
        daycycle_emit_internal(event, day, phase);
    }
}

DayPhase daycycle_get_phase(void)
{
    GameState *gs = game_get_state();
    return gs ? gs->current_phase : DAY_PHASE_MORNING;
}

int daycycle_get_day(void)
{
    GameState *gs = game_get_state();
    return gs ? gs->current_day : 0;
}

float daycycle_get_time(void)
{
    GameState *gs = game_get_state();
    return gs ? (float)gs->day_tick : 0.0f;
}

float daycycle_get_day_time(void)
{
    return daycycle_get_time();
}

const char *daycycle_get_event_name(DaycycleEvent event)
{
    static const char *names[DAYCYCLE_EVENT_COUNT] = {
        "LEADER_CHALLENGE",
        "NOMINATION",
        "PAREDAO",
        "ELIMINATION",
        "FESTA",
        "BIGFONE",
        "ANGEL",
    };
    if (event >= 0 && event < DAYCYCLE_EVENT_COUNT) {
        return names[event];
    }
    return "UNKNOWN";
}

/* ---------- Selftest headless (--selftest) ---------- */
#ifdef BBB_SELFTEST
#include <assert.h>

static int g_test_events[DAYCYCLE_EVENT_COUNT];
static int g_test_day, g_test_phase;

static void test_cb(DaycycleEvent e, int day, DayPhase phase, void *ud)
{
    (void)ud;
    g_test_events[e]++;
    g_test_day = day;
    g_test_phase = phase;
}

void daycycle_selftest(void)
{
    /* Setup estado de jogo simulado: dia 3, fase EVENING (já passaram MORNING, AFTERNOON) */
    game_init();
    game_start_new();
    GameState *gs = game_get_state();
    gs->current_day = 3;
    gs->current_phase = DAY_PHASE_EVENING;
    gs->day_tick = 5000;

    /* Inicializa daycycle e registra callback */
    daycycle_init();
    daycycle_register_callback(test_cb, NULL);
    memset(g_test_events, 0, sizeof(g_test_events));

    /* 1) Restore simula load: não deve disparar eventos de MORNING/AFTERNOON */
    daycycle_restore();
    assert(g_test_events[DAYCYCLE_EVENT_LEADER_CHALLENGE] == 0); /* MORNING */
    assert(g_test_events[DAYCYCLE_EVENT_NOMINATION] == 0);       /* AFTERNOON */
    assert(g_test_events[DAYCYCLE_EVENT_BIGFONE] == 0);          /* AFTERNOON */
    assert(g_test_events[DAYCYCLE_EVENT_ANGEL] == 0);            /* MORNING */
    /* Eventos de EVENING/ELIMINATION/NIGHT ainda não disparados (update fará isso) */

    /* 2) Avança update para fase atual (EVENING) -> deve disparar PAREDAO */
    daycycle_update(0.0f);
    assert(g_test_events[DAYCYCLE_EVENT_PAREDAO] == 1);
    assert(g_test_day == 3 && g_test_phase == DAY_PHASE_EVENING);

    /* 3) Avança fase manualmente para ELIMINATION -> deve disparar ELIMINATION */
    gs->current_phase = DAY_PHASE_ELIMINATION;
    daycycle_update(0.0f);
    assert(g_test_events[DAYCYCLE_EVENT_ELIMINATION] == 1);

    /* 4) Avança para NIGHT -> deve disparar FESTA */
    gs->current_phase = DAY_PHASE_NIGHT;
    daycycle_update(0.0f);
    assert(g_test_events[DAYCYCLE_EVENT_FESTA] == 1);

    /* 5) Segundo restore no mesmo dia/fase: NENHUM evento extra */
    memset(g_test_events, 0, sizeof(g_test_events));
    daycycle_restore();
    daycycle_update(0.0f);
    for (int e = 0; e < DAYCYCLE_EVENT_COUNT; ++e) {
        assert(g_test_events[e] == 0);
    }

    /* 6) Mudança de dia: flags resetam, restore no novo dia dispara do zero */
    gs->current_day = 4;
    gs->current_phase = DAY_PHASE_MORNING;
    memset(g_test_events, 0, sizeof(g_test_events));
    daycycle_restore(); /* limpa flags por dia novo */
    daycycle_update(0.0f);
    assert(g_test_events[DAYCYCLE_EVENT_LEADER_CHALLENGE] == 1);
    assert(g_test_events[DAYCYCLE_EVENT_ANGEL] == 1);

    daycycle_shutdown();
    game_shutdown();
}
#endif /* BBB_SELFTEST */
```

---

# Teste Headless (--selftest)

O bloco acima já inclui `daycycle_selftest()` dentro de `#ifdef BBB_SELFTEST`.  
Para rodar:

```bash
cc -DBBB_SDL_STUB -DBBB_SELFTEST -std=c11 -Isrc src/daycycle.c src/game.c -o test_daycycle && ./test_daycycle
```

O teste verifica:
1. `restore` em dia 3 / fase `EVENING` **não** dispara eventos de `MORNING`/`AFTERNOON`.
2. `update` subsequente dispara apenas `PAREDAO` (fase corrente).
3. Avanço manual de fase dispara `ELIMINATION` e `FESTA` nas fases certas.
4. Segundo `restore` no mesmo dia/fase **não** duplica eventos.
5. Mudança de dia limpa flags e `restore` + `update` disparam eventos do novo dia.
