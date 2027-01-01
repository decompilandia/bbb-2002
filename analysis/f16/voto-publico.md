```c
/* ===== src/publicvote.c (revisão integrada f15) ===== */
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

/* (inferência) calcula pesos a partir de popularidade + afinidade média */
static void pv_compute_weights(const int *nominees, int count, float *out_weights) {
    for (int i = 0; i < count; ++i) {
        int id = nominees[i];
        int pop = simulation_popularity(id);
        int aff_sum = 0, aff_cnt = 0;
        for (int j = 0; j < count; ++j) if (j != i) {
            aff_sum += relations_get_affinity(id, nominees[j]);
            aff_cnt++;
        }
        float aff_avg = aff_cnt ? (float)aff_sum / aff_cnt : 0.0f;
        out_weights[i] = (float)pop + aff_avg * 0.5f; /* (inferência) peso afinidade 0.5 */
        if (out_weights[i] < 0.0f) out_weights[i] = 0.0f;
    }
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights) {
    if (!nominees || count < 2 || count > PV_MAX_NOMINEES) return false;

    publicvote_clear();
    g_pv.count = count;
    memcpy(g_pv.nominees, nominees, count * sizeof(int));

    float wbuf[PV_MAX_NOMINEES];
    const float *w = weights ? weights : (pv_compute_weights(nominees, count, wbuf), wbuf);

    srand(seed);
    int weight_sum = 0;
    for (int i = 0; i < count; ++i) {
        int wi = (int)lrintf(w[i] * 100.0f);
        if (wi < 0) wi = 0;
        weight_sum += wi;
    }
    if (weight_sum == 0) {
        for (int i = 0; i < count; ++i) weight_sum += 100;
    }

    g_pv.total_votes = 0;
    for (int i = 0; i < count; ++i) {
        int wi = (int)lrintf(w[i] * 100.0f);
        if (wi < 0) wi = 0;
        g_pv.votes[i] = (PV_VOTE_SCALE * wi) / weight_sum;
        g_pv.total_votes += g_pv.votes[i];
    }

    /* distribui resto para somar 100% exato */
    int pct_sum = 0;
    for (int i = 0; i < count; ++i) {
        int pct = (g_pv.votes[i] * 100) / g_pv.total_votes;
        g_pv.votes[i] = pct; /* reaproveita array para % */
        pct_sum += pct;
    }
    int rem = 100 - pct_sum;
    for (int i = 0; rem > 0 && i < count; ++i, --rem) g_pv.votes[i]++;

    int max_pct = g_pv.votes[0];
    int max_idx = 0;
    for (int i = 1; i < count; ++i) {
        if (g_pv.votes[i] > max_pct ||
            (g_pv.votes[i] == max_pct && g_pv.nominees[i] < g_pv.nominees[max_idx])) { /* tie-break: menor ID */
            max_pct = g_pv.votes[i];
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
        if (g_pv.nominees[i] == participant_id) return g_pv.votes[i];
    }
    return 0;
}

int publicvote_eliminated(void) {
    return g_pv.done ? g_pv.eliminated : -1;
}

/* ===== Selftest ===== */
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>

int publicvote_selftest(void) {
    int fails = 0;
    #define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("PASS: %s\n", msg); } while(0)

    /* 2 emparedados */
    publicvote_clear();
    int nom2[2] = {0, 1};
    float w2[2] = {60.0f, 40.0f};
    CHECK(publicvote_run(1234, nom2, 2, w2), "run 2 nominees");
    int p0 = publicvote_percent(0), p1 = publicvote_percent(1);
    CHECK(p0 + p1 == 100, "sum 100% 2 nom");
    CHECK(publicvote_eliminated() == 0, "elim highest 2 nom");

    /* 3 emparedados */
    publicvote_clear();
    int nom3[3] = {2, 5, 7};
    float w3[3] = {10.0f, 30.0f, 60.0f};
    CHECK(publicvote_run(5678, nom3, 3, w3), "run 3 nominees");
    int p2 = publicvote_percent(2), p5 = publicvote_percent(5), p7 = publicvote_percent(7);
    CHECK(p2 + p5 + p7 == 100, "sum 100% 3 nom");
    CHECK(publicvote_eliminated() == 7, "elim highest 3 nom");

    /* empate -> menor ID eliminado */
    publicvote_clear();
    int nomT[2] = {10, 20};
    float wT[2] = {50.0f, 50.0f};
    CHECK(publicvote_run(9999, nomT, 2, wT), "run tie");
    int p10 = publicvote_percent(10), p20 = publicvote_percent(20);
    CHECK(p10 + p20 == 100, "sum 100% tie");
    CHECK(publicvote_eliminated() == 10, "tie-break lower ID");

    /* final 3 -> vencedor = maior % (não eliminado) */
    publicvote_clear();
    int nomF[3] = {1, 2, 3};
    float wF[3] = {20.0f, 30.0f, 50.0f};
    CHECK(publicvote_run(1111, nomF, 3, wF), "run final 3");
    int p1 = publicvote_percent(1), p2 = publicvote_percent(2), p3 = publicvote_percent(3);
    CHECK(p1 + p2 + p3 == 100, "sum 100% final 3");
    CHECK(publicvote_eliminated() == 3, "elim highest final 3");

    #undef CHECK
    return fails;
}
#endif
```

**Onde colar:** substitua `src/publicvote.c` integralmente.  
**Integração simulation:** em `simulation.c`, `simulation_percent(id)` deve chamar `publicvote_percent(id)` durante `SIM_PAREDAO`/`SIM_RESULT`; `simulation_vote()` continua para voto da casa.  
**Fórmulas (inferência):** peso = popularidade + 0.5 × afinidade média; desempate por menor ID; distribuição de resto para soma 100%.