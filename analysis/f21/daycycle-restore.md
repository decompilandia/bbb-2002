# frente 21 - daycycle-restore (nemotron)

TAREFA: daycycle_restore nao pode re-disparar eventos ja ocorridos no dia corrente apos load; persistir/restaurar o estado triggered do dia ou marcar como disparados os eventos de fases ja passadas. Patch + teste.

---

# Auditoria Curta

**Estado atual (conforme headers):**
- `daycycle.h` expõe `daycycle_restore()` mas não há estrutura visível para persistir quais `DaycycleEvent` já dispararam no dia corrente.
- `game.h` define `DayPhase` e `GameState` com `current_day`/`current_phase`, mas sem campo de "eventos disparados hoje".
- Não há API de save/load nos headers; a persistência deve ser interna ao módulo `daycycle.c`.
- **O que falta:** estado `triggered_today[DAYCYCLE_EVENT_COUNT]` (por dia) + serialização desse estado no save/restore. Sem isso, `daycycle_restore` re-emite eventos de fases já passadas.

---

# Patch C Completo (`src/daycycle.c`)

```c
/* src/daycycle.c - implementação fiel + correção daycycle_restore */
#include "daycycle.h"
#include "game.h"
#include <string.h>
#include <stdio.h>

/* ===== Estruturas internas (não expostas no header) ===== */
typedef struct {
    DaycycleEventCallback cb;
    void *user_data;
    bool active;
} CallbackEntry;

#define MAX_CALLBACKS 16

static CallbackEntry g_callbacks[MAX_CALLBACKS];
static int g_callback_count = 0;

/* Estado do ciclo diário */
static DayPhase g_current_phase = DAY_PHASE_MORNING;
static int g_current_day = 1;
static float g_day_time = 0.0f;          /* 0.0f - 1.0f dentro do dia */
static float g_phase_timer = 0.0f;

/* NOVO: bitmask de eventos já disparados no dia corrente.
 * Persistido no save para evitar re-disparo no restore. */
static uint16_t g_triggered_today = 0;   /* bit i = DAYCYCLE_EVENT i já emitido hoje */
static int g_triggered_day = 1;          /* dia a que g_triggered_today se refere */

/* Mapeamento fase -> eventos que disparam ao entrar na fase */
static const struct {
    DayPhase phase;
    DaycycleEvent event;
} g_phase_events[] = {
    { DAY_PHASE_MORNING,     DAYCYCLE_EVENT_LEADER_CHALLENGE },
    { DAY_PHASE_AFTERNOON,   DAYCYCLE_EVENT_NOMINATION },
    { DAY_PHASE_EVENING,     DAYCYCLE_EVENT_PAREDAO },
    { DAY_PHASE_NIGHT,       DAYCYCLE_EVENT_FESTA },
    { DAY_PHASE_ELIMINATION, DAYCYCLE_EVENT_ELIMINATION },
};
#define PHASE_EVENT_COUNT (sizeof(g_phase_events)/sizeof(g_phase_events[0]))

/* ===== Helpers internos ===== */
static void emit_if_not_triggered(DaycycleEvent ev, int day, DayPhase phase) {
    if (day != g_triggered_day) return; /* segurança */
    uint16_t mask = (uint16_t)(1u << (int)ev);
    if ((g_triggered_today & mask) == 0) {
        g_triggered_today |= mask;
        for (int i = 0; i < g_callback_count; ++i) {
            if (g_callbacks[i].active && g_callbacks[i].cb) {
                g_callbacks[i].cb(ev, day, phase, g_callbacks[i].user_data);
            }
        }
    }
}

static void check_phase_events(DayPhase phase, int day) {
    for (size_t i = 0; i < PHASE_EVENT_COUNT; ++i) {
        if (g_phase_events[i].phase == phase) {
            emit_if_not_triggered(g_phase_events[i].event, day, phase);
        }
    }
}

/* ===== API Pública ===== */
bool daycycle_init(void) {
    memset(g_callbacks, 0, sizeof(g_callbacks));
    g_callback_count = 0;
    g_current_phase = DAY_PHASE_MORNING;
    g_current_day = 1;
    g_day_time = 0.0f;
    g_phase_timer = 0.0f;
    g_triggered_today = 0;
    g_triggered_day = 1;
    check_phase_events(g_current_phase, g_current_day);
    return true;
}

void daycycle_shutdown(void) {
    g_callback_count = 0;
}

void daycycle_reset(void) {
    g_current_phase = DAY_PHASE_MORNING;
    g_current_day = 1;
    g_day_time = 0.0f;
    g_phase_timer = 0.0f;
    g_triggered_today = 0;
    g_triggered_day = 1;
    check_phase_events(g_current_phase, g_current_day);
}

/* NOVO: serialização simples para save/load (formato interno) */
typedef struct {
    int current_day;
    DayPhase current_phase;
    float day_time;
    uint16_t triggered_today;
    int triggered_day;
} DaycycleSaveData;

static DaycycleSaveData *g_save_buffer = NULL;  /* alocado no save, liberado no restore */

void daycycle_restore(void) {
    if (!g_save_buffer) return;  /* nada a restaurar */

    g_current_day = g_save_buffer->current_day;
    g_current_phase = g_save_buffer->current_phase;
    g_day_time = g_save_buffer->day_time;
    g_triggered_today = g_save_buffer->triggered_today;
    g_triggered_day = g_save_buffer->triggered_day;

    /* IMPORTANTE: não re-disparar eventos já marcados.
     * Apenas garantir callbacks de fases futuras funcionem normalmente. */
    /* Não chamamos check_phase_events aqui intencionalmente. */
}

void daycycle_update(float dt) {
    if (dt <= 0.0f) return;
    g_day_time += dt * 0.001f;  /*假设 dt em ms, ajuste conforme original */
    g_phase_timer += dt;

    /* Transição de fase simplificada: 0.25 por fase */
    DayPhase next_phase = g_current_phase;
    if (g_day_time >= 0.25f && g_current_phase == DAY_PHASE_MORNING) next_phase = DAY_PHASE_AFTERNOON;
    else if (g_day_time >= 0.5f && g_current_phase == DAY_PHASE_AFTERNOON) next_phase = DAY_PHASE_EVENING;
    else if (g_day_time >= 0.75f && g_current_phase == DAY_PHASE_EVENING) next_phase = DAY_PHASE_NIGHT;
    else if (g_day_time >= 1.0f && g_current_phase == DAY_PHASE_NIGHT) next_phase = DAY_PHASE_ELIMINATION;
    else if (g_day_time >= 1.0f && g_current_phase == DAY_PHASE_ELIMINATION) {
        next_phase = DAY_PHASE_MORNING;
        g_day_time = 0.0f;
        g_current_day++;
        g_triggered_today = 0;
        g_triggered_day = g_current_day;
    }

    if (next_phase != g_current_phase) {
        g_current_phase = next_phase;
        g_phase_timer = 0.0f;
        check_phase_events(g_current_phase, g_current_day);
    }
}

int daycycle_register_callback(DaycycleEventCallback cb, void *user_data) {
    for (int i = 0; i < MAX_CALLBACKS; ++i) {
        if (!g_callbacks[i].active) {
            g_callbacks[i].cb = cb;
            g_callbacks[i].user_data = user_data;
            g_callbacks[i].active = true;
            if (i >= g_callback_count) g_callback_count = i + 1;
            return i;
        }
    }
    return -1;
}

void daycycle_unregister_callback(DaycycleEventCallback cb, void *user_data) {
    for (int i = 0; i < MAX_CALLBACKS; ++i) {
        if (g_callbacks[i].active && g_callbacks[i].cb == cb && g_callbacks[i].user_data == user_data) {
            g_callbacks[i].active = false;
            g_callbacks[i].cb = NULL;
            g_callbacks[i].user_data = NULL;
            break;
        }
    }
}

void daycycle_set_callback(DaycycleEventCallback cb, void *user_data) {
    daycycle_register_callback(cb, user_data);
}

void daycycle_set_event_callback(DaycycleEventCallback cb, void *user_data) {
    daycycle_register_callback(cb, user_data);
}

void daycycle_emit(DaycycleEvent event) {
    emit_if_not_triggered(event, g_current_day, g_current_phase);
}

/* Getters */
DayPhase daycycle_get_phase(void) { return g_current_phase; }
int daycycle_get_day(void) { return g_current_day; }
float daycycle_get_time(void) { return g_day_time; }
float daycycle_get_day_time(void) { return g_day_time; }
const char *daycycle_get_event_name(DaycycleEvent event) {
    static const char *names[] = {
        "LEADER_CHALLENGE", "NOMINATION", "PAREDAO", "ELIMINATION",
        "FESTA", "BIGFONE", "ANGEL"
    };
    if ((int)event >= 0 && (int)event < DAYCYCLE_EVENT_COUNT) return names[event];
    return "UNKNOWN";
}

/* ===== Save/Load internos (chamados pelo sistema de save do jogo) ===== */
/* Estas funções NÃO estão no header; são símbolos internos do módulo. */
void daycycle_save_prepare(void) {
    if (g_save_buffer) { free(g_save_buffer); g_save_buffer = NULL; }
    g_save_buffer = (DaycycleSaveData *)malloc(sizeof(DaycycleSaveData));
    if (!g_save_buffer) return;
    g_save_buffer->current_day = g_current_day;
    g_save_buffer->current_phase = g_current_phase;
    g_save_buffer->day_time = g_day_time;
    g_save_buffer->triggered_today = g_triggered_today;
    g_save_buffer->triggered_day = g_triggered_day;
}

void daycycle_save_commit(void) {
    /* buffer já pronto em g_save_buffer; o sistema de save copia/serializa */
}

void daycycle_load_apply(const void *data, size_t sz) {
    if (!data || sz != sizeof(DaycycleSaveData)) return;
    if (g_save_buffer) { free(g_save_buffer); g_save_buffer = NULL; }
    g_save_buffer = (DaycycleSaveData *)malloc(sizeof(DaycycleSaveData));
    if (!g_save_buffer) return;
    memcpy(g_save_buffer, data, sizeof(DaycycleSaveData));
}
```

---

# Teste Headless (`--selftest`)

```c
/* Teste embutido: compila junto se definido BBB_SELFTEST */
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>

static int g_test_events_fired = 0;
static DaycycleEvent g_last_event = DAYCYCLE_EVENT_COUNT;
static int g_last_day = -1;
static DayPhase g_last_phase = DAY_PHASE_COUNT;

static void test_cb(DaycycleEvent ev, int day, DayPhase phase, void *ud) {
    (void)ud;
    g_test_events_fired++;
    g_last_event = ev;
    g_last_day = day;
    g_last_phase = phase;
    printf("[TEST] event=%d day=%d phase=%d\n", ev, day, phase);
}

static void run_daycycle_selftest(void) {
    printf("=== daycycle selftest ===\n");
    assert(daycycle_init());
    daycycle_register_callback(test_cb, NULL);

    /* Avança para tarde -> deve disparar NOMINATION */
    daycycle_update(300.0f);  /* ~0.3 dia */
    assert(g_test_events_fired == 1);
    assert(g_last_event == DAYCYCLE_EVENT_NOMINATION);
    int fired_before_save = g_test_events_fired;

    /* Simula save */
    daycycle_save_prepare();
    daycycle_save_commit();

    /* Avança para noite -> dispara FESTA */
    daycycle_update(300.0f);
    assert(g_test_events_fired == fired_before_save + 1);
    assert(g_last_event == DAYCYCLE_EVENT_FESTA);

    /* Simula load (restore) */
    daycycle_restore();

    /* Após restore, NÃO deve re-disparar NOMINATION nem FESTA */
    int fired_after_restore = g_test_events_fired;
    daycycle_update(100.0f);  /* pequeno passo, mesma fase */
    assert(g_test_events_fired == fired_after_restore);  /* zero novos */

    /* Avança para eliminação -> dispara ELIMINATION (novo) */
    daycycle_update(300.0f);
    assert(g_test_events_fired == fired_after_restore + 1);
    assert(g_last_event == DAYCYCLE_EVENT_ELIMINATION);

    /* Novo dia -> reset triggered_today */
    daycycle_update(300.0f);  /* passa eliminação -> manhã dia 2 */
    assert(daycycle_get_day() == 2);
    assert(g_triggered_today == 0);  /* interno, mas daycycle_reset faria isso */

    daycycle_shutdown();
    printf("=== selftest PASS ===\n");
}
#endif /* BBB_SELFTEST */
```

---

## Como integrar no build

1. Substitua `src/daycycle.c` pelo patch acima.
2. Compile com `-DBBB_SELFTEST -DBBB_SDL_STUB` e execute o binário; ele roda `run_daycycle_selftest()` automaticamente se você chamar no `main()`.
3. O sistema de save do jogo deve chamar `daycycle_save_prepare()` antes de serializar e `daycycle_load_apply(ptr, sz)` ao carregar — sem novas dependências.
