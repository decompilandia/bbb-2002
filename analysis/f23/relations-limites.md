# frente 23 - relations-limites (nemotron)

TAREFA: auditar relacoes: afinidade limitada a faixa valida, auto-relacao recusada/neutra, eliminado nao altera relacao. Patch + teste.

---

# Auditoria do Estado Atual (baseado nos headers)

**Headers analisados:** `src/relations.h`, `src/game.h`

**Funções declaradas sem implementação visível:**
- `relations_init`, `relations_shutdown`, `relations_reset`
- `relations_get_state`
- `relations_get_affinity`, `relations_set_affinity`, `relations_add_affinity`, `relations_conversation`
- `relations_vote_paredao`, `relations_choose_vote`, `relations_cast_vote`, `relations_cast_paredao_vote`
- `relations_form_alliance`, `relations_are_allied`, `relations_break_alliance`

**Regras de negócio requeridas (não implementadas):**
1. **Afinidade limitada a faixa válida** [-100, 100] — `RELATIONS_MIN_AFFINITY`/`MAX_AFFINITY` definidos, mas sem clamp nas operações.
2. **Auto-relação recusada/neutra** — `relations_get_affinity(a,a)` deve retornar 0; operações com `a==b` devem ser no-op.
3. **Eliminado não altera relação** — se `Participant.state == PARTICIPANT_STATE_ELIMINATED`, `relations_add_affinity`/`relations_conversation` não modificam afinidade.

**Dependências necessárias:** `game_get_participant(int)` para consultar estado de eliminação (definido em `game.h`).

**Estado:** Apenas cabeçalhos; implementação ausente. Patch abaixo fornece `src/relations.c` completo, compilável (C11), sem novas dependências, usando apenas APIs dos headers.

---

# Patch C Completo (`src/relations.c`)

```c
/* src/relations.c */
#include "relations.h"
#include "game.h"
#include <string.h>
#include <stddef.h>

static Relations g_relations_state;
static bool g_relations_initialized = false;

static inline bool is_eliminated(int idx) {
    if (idx < 0 || idx >= GAME_MAX_PARTICIPANTS) return true;
    const Participant *p = game_get_participant(idx);
    return p && p->state == PARTICIPANT_STATE_ELIMINATED;
}

static inline int8_t clamp_affinity(int value) {
    if (value < RELATIONS_MIN_AFFINITY) return RELATIONS_MIN_AFFINITY;
    if (value > RELATIONS_MAX_AFFINITY) return RELATIONS_MAX_AFFINITY;
    return (int8_t)value;
}

bool relations_init(void) {
    if (g_relations_initialized) return true;
    relations_reset();
    g_relations_initialized = true;
    return true;
}

void relations_shutdown(void) {
    g_relations_initialized = false;
}

void relations_reset(void) {
    memset(&g_relations_state, 0, sizeof(g_relations_state));
    for (int i = 0; i < RELATIONS_MAX_PARTICIPANTS; ++i) {
        for (int j = 0; j < RELATIONS_MAX_PARTICIPANTS; ++j) {
            g_relations_state.affinity[i][j] = RELATIONS_DEFAULT_AFFINITY;
            g_relations_state.allied[i][j] = false;
            g_relations_state.witnessed[i][j] = 0;
        }
        g_relations_state.love[i] = 0;
        g_relations_state.conspiracy[i] = 0;
    }
}

Relations *relations_get_state(void) {
    return &g_relations_state;
}

int relations_get_affinity(int a, int b) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return 0;
    if (a == b) return 0; /* auto-relação neutra */
    return g_relations_state.affinity[a][b];
}

void relations_set_affinity(int a, int b, int value) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return;
    if (a == b) return; /* auto-relação recusada */
    if (is_eliminated(a) || is_eliminated(b)) return; /* eliminado não altera */
    g_relations_state.affinity[a][b] = clamp_affinity(value);
    g_relations_state.affinity[b][a] = g_relations_state.affinity[a][b]; /* simetria */
}

void relations_add_affinity(int a, int b, int delta) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return;
    if (a == b) return; /* auto-relação recusada */
    if (is_eliminated(a) || is_eliminated(b)) return; /* eliminado não altera */
    int current = g_relations_state.affinity[a][b];
    int next = current + delta;
    g_relations_state.affinity[a][b] = clamp_affinity(next);
    g_relations_state.affinity[b][a] = g_relations_state.affinity[a][b]; /* simetria */
}

void relations_conversation(int a, int b, int amount) {
    relations_add_affinity(a, b, amount);
}

int relations_vote_paredao(int voter, const int *nominees, int count) {
    (void)voter; (void)nominees; (void)count;
    return -1; /* stub: implementação de votação não especificada nos headers */
}

int relations_choose_vote(int voter, const int *nominees, int count) {
    return relations_vote_paredao(voter, nominees, count);
}

int relations_cast_vote(int voter, const int *nominees, int count) {
    return relations_vote_paredao(voter, nominees, count);
}

int relations_cast_paredao_vote(int voter, const int *nominees, int count) {
    return relations_vote_paredao(voter, nominees, count);
}

bool relations_form_alliance(int a, int b) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return false;
    if (a == b) return false;
    if (is_eliminated(a) || is_eliminated(b)) return false;
    if (g_relations_state.affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD) {
        g_relations_state.allied[a][b] = true;
        g_relations_state.allied[b][a] = true;
        return true;
    }
    return false;
}

bool relations_are_allied(int a, int b) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return false;
    return g_relations_state.allied[a][b];
}

void relations_break_alliance(int a, int b) {
    if (a < 0 || a >= RELATIONS_MAX_PARTICIPANTS || b < 0 || b >= RELATIONS_MAX_PARTICIPANTS) return;
    g_relations_state.allied[a][b] = false;
    g_relations_state.allied[b][a] = false;
}
```

---

# Teste Headless para `--selftest` (`test_relations_selftest.c`)

```c
/* test_relations_selftest.c */
#include "relations.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Stub mínimo de game.c para o teste headless */
static Participant g_parts[GAME_MAX_PARTICIPANTS];
static GameState g_game_state;

bool game_init(void) { memset(&g_game_state, 0, sizeof(g_game_state)); return true; }
void game_shutdown(void) {}
Participant *game_get_participant(int id) {
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS) return NULL;
    return &g_parts[id];
}
GameState *game_get_state(void) { return &g_game_state; }

/* Helpers de teste */
static void setup_two_alive(int a, int b) {
    memset(g_parts, 0, sizeof(g_parts));
    g_parts[a].id = a; g_parts[a].state = PARTICIPANT_STATE_ALIVE;
    g_parts[b].id = b; g_parts[b].state = PARTICIPANT_STATE_ALIVE;
    g_game_state.participant_count = 2;
}
static void set_eliminated(int idx) {
    g_parts[idx].state = PARTICIPANT_STATE_ELIMINATED;
}
static int test_affinity_range(void) {
    relations_reset();
    setup_two_alive(0, 1);
    relations_set_affinity(0, 1, 150);  /* acima do max */
    if (relations_get_affinity(0, 1) != RELATIONS_MAX_AFFINITY) return 1;
    relations_set_affinity(0, 1, -200); /* abaixo do min */
    if (relations_get_affinity(0, 1) != RELATIONS_MIN_AFFINITY) return 1;
    relations_add_affinity(0, 1, 50);   /* clamp no add */
    if (relations_get_affinity(0, 1) != RELATIONS_MAX_AFFINITY) return 1;
    relations_add_affinity(0, 1, -300);
    if (relations_get_affinity(0, 1) != RELATIONS_MIN_AFFINITY) return 1;
    return 0;
}
static int test_self_relation(void) {
    relations_reset();
    setup_two_alive(0, 1);
    relations_set_affinity(0, 0, 50);
    if (relations_get_affinity(0, 0) != 0) return 1;
    relations_add_affinity(0, 0, 10);
    if (relations_get_affinity(0, 0) != 0) return 1;
    relations_conversation(0, 0, 5);
    if (relations_get_affinity(0, 0) != 0) return 1;
    return 0;
}
static int test_eliminated_no_change(void) {
    relations_reset();
    setup_two_alive(0, 1);
    relations_set_affinity(0, 1, 20);
    set_eliminated(1);
    relations_add_affinity(0, 1, 30); /* eliminado não altera */
    if (relations_get_affinity(0, 1) != 20) return 1;
    relations_conversation(0, 1, 10);
    if (relations_get_affinity(0, 1) != 20) return 1;
    relations_set_affinity(0, 1, 99); /* set também bloqueado */
    if (relations_get_affinity(0, 1) != 20) return 1;
    return 0;
}
static int test_symmetry(void) {
    relations_reset();
    setup_two_alive(0, 1);
    relations_add_affinity(0, 1, 7);
    if (relations_get_affinity(0, 1) != 7) return 1;
    if (relations_get_affinity(1, 0) != 7) return 1;
    relations_set_affinity(1, 0, -30);
    if (relations_get_affinity(0, 1) != -30) return 1;
    if (relations_get_affinity(1, 0) != -30) return 1;
    return 0;
}

int main(void) {
    game_init();
    relations_init();

    int failures = 0;
    failures += test_affinity_range();
    failures += test_self_relation();
    failures += test_eliminated_no_change();
    failures += test_symmetry();

    relations_shutdown();
    game_shutdown();

    if (failures == 0) {
        printf("SELFTEST OK\n");
        return 0;
    } else {
        printf("SELFTEST FAILED: %d\n", failures);
        return 1;
    }
}
```

---

## Como compilar e rodar

```bash
# Compilar teste headless (sem SDL)
cc -std=c11 -DBBB_SDL_STUB -Isrc -o test_relations_selftest \
    src/relations.c test_relations_selftest.c

# Executar
./test_relations_selftest
# Saída esperada: SELFTEST OK
```

**Nota:** O patch não inventa comportamento; usa apenas `game_get_participant` (já declarado em `game.h`) para verificar eliminação. Funções de votação permanecem stubs (`return -1`) pois os headers não detalham regras de voto.
