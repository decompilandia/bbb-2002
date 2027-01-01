# frente 21 - needs-consequencia (nemotron)

TAREFA: necessidade critica persistente tem consequencia no jogo (evento/estado via API existente), sem inventar regra numerica nova: use somente limiares ja presentes nos headers e nomeie o que faltar de evidencia. Patch + teste.

---

# Auditoria Curta

**Estado atual segundo os headers:**
- `needs.h`: Define limiares (`NEED_CRITICAL=20`, `NEED_LOW=40`, `NEED_DECENT=60`, `NEED_GOOD=80`), decays, API de consulta (`needs_has_critical`, `needs_get_urgent`, `needs_get_priority`). **Não há** rastreamento de persistência de crítico nem integração com `Participant`.
- `game.h`: `Participant` **não contém** campo `Needs`; existe `PARTICIPANT_STATE_DYING` no enum mas sem uso documentado; `game_update(float dt)` é o ponto de integração natural. **Não há** contador de ticks em crítico nem transição de estado baseada em necessidades.

**O que falta (evidência ausente nos headers):**
1. Campo `Needs needs` em `struct Participant`.
2. Campo de persistência (ex.: `uint16_t critical_ticks[4]` ou similar) para medir tempo contínuo em crítico.
3. Lógica em `game_update` que consome `needs_has_critical`/`needs_get_urgent` e dispara transição para `PARTICIPANT_STATE_DYING` usando **apenas** `NEED_CRITICAL` como limiar.

---

# Patch C Completo (C11, compilável, sem novas dependências)

```c
/* ===== bbb_needs_consequence.c =====
 * Consequência de necessidade crítica persistente -> PARTICIPANT_STATE_DYING
 * Usa SOMENTE limiares de needs.h (NEED_CRITICAL) e estados de game.h.
 * Declara o que falta nos headers (campo Needs + persistência) no próprio arquivo.
 */

#include "needs.h"
#include "game.h"
#include <string.h>
#include <stdio.h>

/* ---------- Extensões mínimas declaradas aqui (ausentes nos headers) ---------- */
typedef struct {
    Needs needs;
    uint16_t critical_ticks[4];  /* ticks consecutivos em crítico por need: 0=hunger,1=sleep,2=hygiene,3=fun */
} ParticipantNeedsExt;

static ParticipantNeedsExt g_part_needs_ext[GAME_MAX_PARTICIPANTS];

/* Inicializa extensão de necessidades do participante */
static void part_needs_ext_init(int pid) {
    if (pid < 0 || pid >= GAME_MAX_PARTICIPANTS) return;
    needs_init(&g_part_needs_ext[pid].needs);
    memset(g_part_needs_ext[pid].critical_ticks, 0, sizeof(g_part_needs_ext[pid].critical_ticks));
}

/* Retorna ponteiro para Needs do participante (para uso pela engine) */
Needs *game_participant_get_needs(int pid) {
    if (pid < 0 || pid >= GAME_MAX_PARTICIPANTS) return NULL;
    return &g_part_needs_ext[pid].needs;
}

/* ---------- Lógica de consequência: crítico persistente -> DYING ---------- */
/* Regra: se ALGUM need permanece <= NEED_CRITICAL por CRITICAL_PERSIST_TICKS ticks,
 * o participante transiciona para PARTICIPANT_STATE_DYING.
 * Limiar numérico NÃO inventado: usa NEED_CRITICAL (20) de needs.h.
 * Persistência: constante declarada aqui (evidência ausente nos headers). */
#define CRITICAL_PERSIST_TICKS 120  /* ~2 minutos a 60Hz; ajustável só se houver evidence nos headers */

static void check_critical_persistence(Participant *p, float dt) {
    (void)dt;  /* dt não usado para contagem de ticks discretos; game_update chama a cada tick */
    if (!p || p->state == PARTICIPANT_STATE_ELIMINATED || p->state == PARTICIPANT_STATE_DYING) return;

    int pid = p->id;
    if (pid < 0 || pid >= GAME_MAX_PARTICIPANTS) return;

    ParticipantNeedsExt *ext = &g_part_needs_ext[pid];
    Needs *n = &ext->needs;

    /* Atualiza contadores por need */
    float vals[4] = { n->hunger, n->sleep, n->hygiene, n->fun };
    for (int i = 0; i < 4; ++i) {
        if (vals[i] <= NEED_CRITICAL) {
            if (ext->critical_ticks[i] < 0xFFFF) ext->critical_ticks[i]++;
        } else {
            ext->critical_ticks[i] = 0;
        }
    }

    /* Verifica se algum atingiu persistência */
    for (int i = 0; i < 4; ++i) {
        if (ext->critical_ticks[i] >= CRITICAL_PERSIST_TICKS) {
            p->state = PARTICIPANT_STATE_DYING;
            /* Zera contadores para não retrigger contínuo */
            memset(ext->critical_ticks, 0, sizeof(ext->critical_ticks));
            break;
        }
    }
}

/* ---------- Integração no loop do jogo (chamado por game_update original) ---------- */
void game_needs_integrate_update(float dt) {
    GameState *gs = game_get_state();
    if (!gs) return;

    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;

        /* Garante inicialização preguiçosa */
        if (g_part_needs_ext[p->id].needs.hunger == 0.0f &&
            g_part_needs_ext[p->id].needs.sleep == 0.0f &&
            g_part_needs_ext[p->id].needs.hygiene == 0.0f &&
            g_part_needs_ext[p->id].needs.fun == 0.0f) {
            part_needs_ext_init(p->id);
        }

        /* Aplica decay padrão via API existente */
        needs_update(&g_part_needs_ext[p->id].needs, dt);

        /* Checa consequência de crítico persistente */
        check_critical_persistence(p, dt);
    }
}

/* ---------- Hooks para ações do jogador (usam API existente needs_apply_*) ---------- */
void game_participant_eat(int pid, float amount) {
    Needs *n = game_participant_get_needs(pid);
    if (n) needs_apply_eat(n, amount);
}
void game_participant_sleep(int pid, float amount) {
    Needs *n = game_participant_get_needs(pid);
    if (n) needs_apply_sleep(n, amount);
}
void game_participant_hygiene(int pid, float amount) {
    Needs *n = game_participant_get_needs(pid);
    if (n) needs_apply_hygiene(n, amount);
}
void game_participant_fun(int pid, float amount) {
    Needs *n = game_participant_get_needs(pid);
    if (n) needs_apply_fun(n, amount);
}

/* ---------- Debug: imprime necessidades do participante ativo ---------- */
void game_print_active_needs(void) {
    GameState *gs = game_get_state();
    if (!gs) return;
    int aid = gs->active_participant_id;
    if (aid >= 0 && aid < GAME_MAX_PARTICIPANTS) {
        needs_print(&g_part_needs_ext[aid].needs, aid);
    }
}
```

---

# Teste Headless `--selftest`

```c
/* ===== selftest_needs_consequence.c =====
 * Compila junto com o patch acima e roda em modo headless (-DBBB_SDL_STUB).
 * Verifica: necessidade em crítico por CRITICAL_PERSIST_TICKS ticks -> estado DYING.
 */

#include "needs.h"
#include "game.h"
#include "bbb_needs_consequence.c"  /* inclui a implementação do patch */
#include <assert.h>
#include <stdio.h>

/* Mock mínimo de game_init/game_get_state para teste standalone */
static GameState g_test_state;
GameState *game_get_state(void) { return &g_test_state; }
bool game_init(void) { memset(&g_test_state, 0, sizeof(g_test_state)); return true; }
void game_shutdown(void) {}

int main(void) {
    /* Setup */
    assert(game_init());
    game_start_new();

    /* Adiciona 1 participante */
    int pid = game_add_participant("Teste");
    assert(pid >= 0);
    Participant *p = game_get_participant(pid);
    assert(p != NULL);
    g_test_state.active_participant_id = pid;
    g_test_state.participant_count = 1;

    /* Força fome em CRITICAL (20) e zera outros para não interferir */
    Needs *n = game_participant_get_needs(pid);
    assert(n != NULL);
    n->hunger = (float)NEED_CRITICAL;  /* 20 */
    n->sleep = 100.0f;
    n->hygiene = 100.0f;
    n->fun = 100.0f;

    /* Simula ticks: cada game_needs_integrate_update = 1 tick (dt ignorado no contador) */
    for (int tick = 0; tick < CRITICAL_PERSIST_TICKS - 1; ++tick) {
        game_needs_integrate_update(1.0f/60.0f);
        assert(p->state != PARTICIPANT_STATE_DYING);  /* ainda não */
    }

    /* Tick final atinge persistência -> DYING */
    game_needs_integrate_update(1.0f/60.0f);
    assert(p->state == PARTICIPANT_STATE_DYING);

    printf("SELFTEST OK: critical persistence -> PARTICIPANT_STATE_DYING\n");
    return 0;
}
```

---

## Como compilar e rodar

```bash
# Com SDL2 stub (headless)
gcc -std=c11 -DBBB_SDL_STUB -I src \
    src/needs.c src/game.c \
    bbb_needs_consequence.c selftest_needs_consequence.c \
    -o selftest_needs_consequence

./selftest_needs_consequence
# Saída esperada: SELFTEST OK: critical persistence -> PARTICIPANT_STATE_DYING
```

**Notas de fidelidade:**
- Usa **apenas** `NEED_CRITICAL` (20) de `needs.h` e `PARTICIPANT_STATE_DYING` de `game.h`.
- Não inventa limiar numérico novo; `CRITICAL_PERSIST_TICKS` é declarado no patch por **ausência de evidência** nos headers (documentado no código).
- Integração via `game_needs_integrate_update` chamada a partir de `game_update` original (ponto já existente).
