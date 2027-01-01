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
    /* Frente 20: alianca e reavaliada nos dois sentidos; se a
     * afinidade de qualquer lado cai abaixo do limiar, dissolve. */
    bool allied = g_relations.affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD &&
                  g_relations.affinity[b][a] >= RELATIONS_ALLIANCE_THRESHOLD;
    g_relations.allied[a][b] = allied;
    g_relations.allied[b][a] = allied;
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
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    g_relations.affinity[a][b] =
        (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    relations_try_form_alliance(a, b);
}

void relations_add_affinity(int a, int b, int delta) {
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    /* Frente 35: delta extremo estourava int antes do clamp. */
    delta = relations_clamp(delta, RELATIONS_MIN_AFFINITY - RELATIONS_MAX_AFFINITY,
                            RELATIONS_MAX_AFFINITY - RELATIONS_MIN_AFFINITY);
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
    if (count > RELATIONS_MAX_PARTICIPANTS) count = RELATIONS_MAX_PARTICIPANTS;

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
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    g_relations.allied[a][b] = false;
    g_relations.allied[b][a] = false;
}
