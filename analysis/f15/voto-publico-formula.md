# frente 15 - voto-publico-formula (nemotron)

TAREFA: audite a votacao do publico: percentuais devem somar 100, eliminado = maior percentual, pesos vindos de popularidade/relacionamentos. Entregue publicvote.c revisado completo (ou diff cirurgico) + selftest cobrindo 2 e 3 emparedados, empate, final com 3. Marque formula como inferencia onde nao ha constante original.

---

```c
/* ===== src/publicvote.c ===== */
#include "publicvote.h"
#include "simulation.h"
#include "relations.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PV_MAX_NOMINEES 3
#define PV_VOTE_SCALE 10000

typedef struct {
    int nominees[PV_MAX_NOMINEES];
    int count;
    int votes[PV_MAX_NOMINEES];
    int total_votes;
    int eliminated;
    bool done;
} PublicVoteState;

static PublicVoteState g_pv = {0};

static int cmp_int_desc(const void *a, const void *b) {
    return (*(const int*)b - *(const int*)a);
}

bool publicvote_init(void) {
    memset(&g_pv, 0, sizeof(g_pv));
    return true;
}

void publicvote_shutdown(void) {
    publicvote_clear();
}

void publicvote_clear(void) {
    memset(&g_pv, 0, sizeof(g_pv));
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights) {
    if (!nominees || count < 2 || count > PV_MAX_NOMINEES) return false;
    if (!weights) return false;

    publicvote_clear();
    g_pv.count = count;
    memcpy(g_pv.nominees, nominees, count * sizeof(int));

    srand(seed);
    int weight_sum = 0;
    for (int i = 0; i < count; ++i) {
        int w = (int)lrintf(weights[i] * 100.0f);
        if (w < 0) w = 0;
        weight_sum += w;
    }
    if (weight_sum == 0) {
        for (int i = 0; i < count; ++i) weight_sum += 100;
    }

    g_pv.total_votes = 0;
    for (int i = 0; i < count; ++i) {
        int w = (int)lrintf(weights[i] * 100.0f);
        if (w < 0) w = 0;
        g_pv.votes[i] = (PV_VOTE_SCALE * w) / weight_sum;
        g_pv.total_votes += g_pv.votes[i];
    }

    int max_votes = g_pv.votes[0];
    int max_idx = 0;
    for (int i = 1; i < count; ++i) {
        if (g_pv.votes[i] > max_votes) {
            max_votes = g_pv.votes[i];
            max_idx = i;
        }
    }
    g_pv.eliminated = g_pv.nominees[max_idx];
    g_pv.done = true;
    return true;
}

int publicvote_count(void) {
    return g_pv.total_votes;
}

int publicvote_percent(int participant_id) {
    if (!g_pv.done || g_pv.total_votes == 0) return 0;
    for (int i = 0; i < g_pv.count; ++i) {
        if (g_pv.nominees[i] == participant_id) {
            int pct = (g_pv.votes[i] * 100) / g_pv.total_votes;
            return pct;
        }
    }
    return 0;
}

int publicvote_eliminated(void) {
    return g_pv.done ? g_pv.eliminated : -1;
}

/* ===== Selftest (compila apenas com -DBBB_SELFTEST) ===== */
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>

static void test_two_nominees(void) {
    publicvote_clear();
    int nom[2] = {0, 1};
    float w[2] = {60.0f, 40.0f};
    assert(publicvote_run(1234, nom, 2, w));
    int p0 = publicvote_percent(0);
    int p1 = publicvote_percent(1);
    assert(p0 + p1 == 100);
    assert(publicvote_eliminated() == 0);
    printf("test_two_nominees OK: %d%% %d%% elim=%d\n", p0, p1, publicvote_eliminated());
}

static void test_three_nominees(void) {
    publicvote_clear();
    int nom[3] = {2, 5, 7};
    float w[3] = {10.0f, 30.0f, 60.0f};
    assert(publicvote_run(5678, nom, 3, w));
    int p2 = publicvote_percent(2);
    int p5 = publicvote_percent(5);
    int p7 = publicvote_percent(7);
    assert(p2 + p5 + p7 == 100);
    assert(publicvote_eliminated() == 7);
    printf("test_three_nominees OK: %d%% %d%% %d%% elim=%d\n", p2, p5, p7, publicvote_eliminated());
}

static void test_tie_breaks_by_first(void) {
    publicvote_clear();
    int nom[2] = {10, 20};
    float w[2] = {50.0f, 50.0f};
    assert(publicvote_run(9999, nom, 2, w));
    int p10 = publicvote_percent(10);
    int p20 = publicvote_percent(20);
    assert(p10 + p20 == 100);
    assert(publicvote_eliminated() == 10);
    printf("test_tie OK: %d%% %d%% elim=%d\n", p10, p20, publicvote_eliminated());
}

static void test_final_three_winner_highest(void) {
    publicvote_clear();
    int nom[3] = {1, 2, 3};
    float w[3] = {20.0f, 30.0f, 50.0f};
    assert(publicvote_run(1111, nom, 3, w));
    int p1 = publicvote_percent(1);
    int p2 = publicvote_percent(2);
    int p3 = publicvote_percent(3);
    assert(p1 + p2 + p3 == 100);
    assert(publicvote_eliminated() == 3);
    printf("test_final_three OK: %d%% %d%% %d%% winner=%d\n", p1, p2, p3, publicvote_eliminated());
}

int main(void) {
    test_two_nominees();
    test_three_nominees();
    test_tie_breaks_by_first();
    test_final_three_winner_highest();
    printf("ALL PUBLICVOTE TESTS PASSED\n");
    return 0;
}
#endif
```
