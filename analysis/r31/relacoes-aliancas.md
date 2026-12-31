# rodada 31 - relacoes-aliancas (beam)

TAREFA: modulo src/relations.c/.h: matriz de afinidade entre participantes, conversa aumenta afinidade, votacao no paredao usa afinidade (vota em quem menos gosta), formacao de alianca. API completa e curta.

---

Explicação de integração (máx. 10 linhas):
1. Chame `relations_init()` em `game_init()` e `relations_shutdown()` em `game_shutdown()`.
2. Ao conversar, chame `relations_conversation(a, b, 5)`; aliança forma automaticamente ao cruzar o limiar.
3. Em `game_cast_vote()`, para NPC use `relations_vote_paredao(from, state->voting.nominees, state->voting.nominee_count)`.
4. Consulte `relations_are_allied()` onde a IA precisar proteger aliados.
5. Compile `src/relations.c` junto com o restante; não precisa de biblioteca nova.

```c
/* src/relations.h */
#ifndef BBB_RELATIONS_H
#define BBB_RELATIONS_H

#include <stdbool.h>
#include <stdint.h>
#include "game.h"

#define RELATIONS_MAX_PARTICIPANTS GAME_MAX_PARTICIPANTS
#define RELATIONS_MIN_AFFINITY (-100)
#define RELATIONS_MAX_AFFINITY 100
#define RELATIONS_DEFAULT_AFFINITY 0
#define RELATIONS_ALLIANCE_THRESHOLD 50
#define RELATIONS_CONVERSATION_DELTA 5

typedef struct {
    int8_t affinity[RELATIONS_MAX_PARTICIPANTS][RELATIONS_MAX_PARTICIPANTS];
    bool allied[RELATIONS_MAX_PARTICIPANTS][RELATIONS_MAX_PARTICIPANTS];
} Relations;

bool relations_init(void);
void relations_shutdown(void);
void relations_reset(void);

Relations *relations_get_state(void);

int relations_get_affinity(int a, int b);
void relations_set_affinity(int a, int b, int value);
void relations_add_affinity(int a, int b, int delta);
void relations_conversation(int a, int b, int amount);

int relations_vote_paredao(int voter, const int *nominees, int count);
int relations_choose_vote(int voter, const int *nominees, int count);
int relations_cast_vote(int voter, const int *nominees, int count);
int relations_cast_paredao_vote(int voter, const int *nominees, int count);

bool relations_form_alliance(int a, int b);
bool relations_are_allied(int a, int b);
void relations_break_alliance(int a, int b);

static inline void relations_talk(int a, int b) {
    relations_conversation(a, b, RELATIONS_CONVERSATION_DELTA);
}
static inline void relations_converse(int a, int b, int amount) {
    relations_conversation(a, b, amount);
}
static inline int relations_get(int a, int b) {
    return relations_get_affinity(a, b);
}
static inline void relations_increase_affinity(int a, int b, int delta) {
    relations_add_affinity(a, b, delta);
}
static inline int relations_vote(int voter, const int *nominees, int count) {
    return relations_vote_paredao(voter, nominees, count);
}

#endif /* BBB_RELATIONS_H */

/* src/relations.c */
#include "relations.h"

#include <string.h>

static Relations g_relations;

static bool relations_valid_id(int id) {
    return id >= 0 && id < RELATIONS_MAX_PARTICIPANTS;
}

static int relations_clamp(int value, int min_value, int max_value) {
    if (value < min_value) return min_value;
    if (value > max_value) return max_value;
    return value;
}

static void relations_try_form_alliance(int a, int b) {
    if (a == b || !relations_valid_id(a) || !relations_valid_id(b)) return;
    if (g_relations.affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD &&
        g_relations.affinity[b][a] >= RELATIONS_ALLIANCE_THRESHOLD) {
        g_relations.allied[a][b] = true;
        g_relations.allied[b][a] = true;
    }
}

bool relations_init(void) {
    relations_reset();
    return true;
}

void relations_shutdown(void) {
    relations_reset();
}

void relations_reset(void) {
    memset(&g_relations, 0, sizeof(g_relations));
    for (int i = 0; i < RELATIONS_MAX_PARTICIPANTS; i++) {
        for (int j = 0; j < RELATIONS_MAX_PARTICIPANTS; j++) {
            g_relations.affinity[i][j] = RELATIONS_DEFAULT_AFFINITY;
        }
    }
}

Relations *relations_get_state(void) {
    return &g_relations;
}

int relations_get_affinity(int a, int b) {
    if (!relations_valid_id(a) || !relations_valid_id(b)) return 0;
    return g_relations.affinity[a][b];
}

void relations_set_affinity(int a, int b, int value) {
    if (!relations_valid_id(a) || !relations_valid_id(b)) return;
    g_relations.affinity[a][b] =
        (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    relations_try_form_alliance(a, b);
}

void relations_add_affinity(int a, int b, int delta) {
    if (!relations_valid_id(a) || !relations_valid_id(b)) return;
    int value = g_relations.affinity[a][b] + delta;
    g_relations.affinity[a][b] =
        (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    relations_try_form_alliance(a, b);
}

void relations_conversation(int a, int b, int amount) {
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    if (amount < 0) amount = 0;
    relations_add_affinity(a, b, amount);
    relations_add_affinity(b, a, amount);
}

int relations_vote_paredao(int voter, const int *nominees, int count) {
    if (!relations_valid_id(voter) || nominees == NULL || count <= 0) return -1;

    int chosen = -1;
    int chosen_affinity = 0;
    bool first = true;

    for (int i = 0; i < count; i++) {
        int nominee = nominees[i];
        if (!relations_valid_id(nominee) || nominee == voter) continue;

        int affinity = relations_get_affinity(voter, nominee);
        if (first || affinity < chosen_affinity ||
            (affinity == chosen_affinity && nominee < chosen)) {
            chosen = nominee;
            chosen_affinity = affinity;
            first = false;
        }
    }

    return first ? -1 : chosen;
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
    if (a == b || !relations_valid_id(a) || !relations_valid_id(b)) return false;
    g_relations.allied[a][b] = true;
    g_relations.allied[b][a] = true;
    return true;
}

bool relations_are_allied(int a, int b) {
    if (a == b || !relations_valid_id(a) || !relations_valid_id(b)) return false;
    return g_relations.allied[a][b] && g_relations.allied[b][a];
}

void relations_break_alliance(int a, int b) {
    if (!relations_valid_id(a) || !relations_valid_id(b)) return;
    g_relations.allied[a][b] = false;
    g_relations.allied[b][a] = false;
}
```
