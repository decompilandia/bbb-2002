# frente 21 - voto-publico-empate (beam)

TAREFA: voto publico com empate tratado de forma deterministica e percentuais somando 100; eliminado e o mais votado. Patch + teste deterministico com empate forcado.

---

## 1) Auditoria curta (segundo os headers)

- `publicvote.h` expõe apenas o ciclo de vida e consultas: `init/shutdown/clear/run/count/percent/eliminated`. Não define estado interno, total de votos, semântica de `weights`, base percentual, RNG, arredondamento nem regra de desempate.
- `paredao_screen.h` é apenas renderização/click/key/show; não altera simulação.
- `game.h` tem estado de Paredão (`nominees`, `nominee_count`, `votes_cast`, `elimination_active`) e APIs de votação, mas não integra explicitamente `publicvote`; a ligação exata entre `game_*voting*` e `publicvote_run` não está evidenciada.
- Portanto, o patch abaixo implementa o módulo público com suposições explícitas e documentadas, sem inventar APIs não presentes.

## 2) Patch C completo

```c
/* src/publicvote.c
 * Implementacao deterministica do voto publico.
 *
 * Suposicoes documentadas (nao evidenciadas nos headers):
 * - total fixo de 100 votos, logo percent(id) e' a contagem do participante;
 * - weights sao pesos nao-negativos e normalizados internamente;
 * - desempate deterministico mantem o primeiro indicado na ordem do array
 *   nominees (em testes usuais equivalente ao menor id quando a lista esta ordenada);
 * - votos sao distribuidos por maior resto, com desempate por hash da seed.
 */
#include "publicvote.h"

#include <string.h>

#define PV_MAX_NOMINEES 64
#define PV_TOTAL_VOTES 100

static int pv_nominees[PV_MAX_NOMINEES];
static int pv_votes[PV_MAX_NOMINEES];
static int pv_percents[PV_MAX_NOMINEES];

static int pv_nominee_count = 0;
static int pv_total_votes = 0;
static int pv_eliminated_id = -1;
static bool pv_ready = false;

static void pv_clear_state(void)
{
    int i;
    pv_nominee_count = 0;
    pv_total_votes = 0;
    pv_eliminated_id = -1;
    pv_ready = false;
    for (i = 0; i < PV_MAX_NOMINEES; ++i) {
        pv_nominees[i] = 0;
        pv_votes[i] = 0;
        pv_percents[i] = 0;
    }
}

static uint32_t pv_hash(uint32_t seed, int index)
{
    uint32_t x = seed + (uint32_t)index * 0x7feb352du;
    x ^= x >> 16;
    x *= 0x85ebca6bu;
    x ^= x >> 13;
    x *= 0xc2b2ae35u;
    x ^= x >> 16;
    return x;
}

static int pv_should_precede(int i, int j, uint32_t seed, const double *remainders)
{
    if (remainders[i] > remainders[j] + 1e-12) {
        return 1;
    }
    if (remainders[j] > remainders[i] + 1e-12) {
        return 0;
    }
    {
        uint32_t pi = pv_hash(seed, i);
        uint32_t pj = pv_hash(seed, j);
        if (pi != pj) {
            return pi > pj ? 1 : 0;
        }
    }
    return i < j ? 1 : 0;
}

bool publicvote_init(void)
{
    pv_clear_state();
    return true;
}

void publicvote_shutdown(void)
{
    publicvote_clear();
}

void publicvote_clear(void)
{
    pv_clear_state();
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights)
{
    int floors[PV_MAX_NOMINEES];
    double remainders[PV_MAX_NOMINEES];
    int order[PV_MAX_NOMINEES];
    double sum = 0.0;
    int allocated = 0;
    int remaining;
    int i;
    int a;
    int b;
    int best;

    publicvote_clear();

    if (!nominees || !weights || count <= 0 || count > PV_MAX_NOMINEES) {
        return false;
    }

    for (i = 0; i < count; ++i) {
        int j;
        if (!(weights[i] >= 0.0f)) {
            return false;
        }
        for (j = 0; j < i; ++j) {
            if (nominees[j] == nominees[i]) {
                return false;
            }
        }
        sum += (double)weights[i];
    }

    if (!(sum > 0.0)) {
        return false;
    }

    for (i = 0; i < count; ++i) {
        double quota = ((double)weights[i] / sum) * (double)PV_TOTAL_VOTES;
        floors[i] = (int)quota;
        remainders[i] = quota - (double)floors[i];
        allocated += floors[i];
        order[i] = i;
    }

    remaining = PV_TOTAL_VOTES - allocated;
    if (remaining < 0) {
        remaining = 0;
    }

    for (a = 1; a < count; ++a) {
        int key = order[a];
        b = a - 1;
        while (b >= 0 && pv_should_precede(key, order[b], seed, remainders)) {
            order[b + 1] = order[b];
            --b;
        }
        order[b + 1] = key;
    }

    for (i = 0; i < remaining && i < count; ++i) {
        floors[order[i]] += 1;
    }

    for (i = 0; i < count; ++i) {
        pv_nominees[i] = nominees[i];
        pv_votes[i] = floors[i];
        pv_percents[i] = floors[i];
    }

    pv_nominee_count = count;
    pv_total_votes = PV_TOTAL_VOTES;

    best = 0;
    for (i = 1; i < count; ++i) {
        if (pv_votes[i] > pv_votes[best]) {
            best = i;
        }
    }
    pv_eliminated_id = pv_nominees[best];
    pv_ready = true;
    return true;
}

int publicvote_count(void)
{
    return pv_ready ? pv_total_votes : 0;
}

int publicvote_percent(int participant_id)
{
    int i;
    if (!pv_ready) {
        return 0;
    }
    for (i = 0; i < pv_nominee_count; ++i) {
        if (pv_nominees[i] == participant_id) {
            return pv_percents[i];
        }
    }
    return 0;
}

int publicvote_eliminated(void)
{
    return pv_ready ? pv_eliminated_id : -1;
}

bool publicvote_selftest(void)
{
    int nominees[2] = { 1, 2 };
    float equal_weights[2] = { 0.5f, 0.5f };
    float skewed_weights[2] = { 0.8f, 0.2f };
    int sum;

    publicvote_clear();
    if (!publicvote_init()) {
        return false;
    }

    if (!publicvote_run(42u, nominees, 2, equal_weights)) {
        return false;
    }
    if (publicvote_count() != 100) {
        return false;
    }
    if (publicvote_percent(1) != 50 || publicvote_percent(2) != 50) {
        return false;
    }
    sum = publicvote_percent(1) + publicvote_percent(2) + publicvote_percent(999);
    if (sum != 100) {
        return false;
    }
    /* Empate forcado: mesmo numero de votos -> primeiro indicado vence o desempate. */
    if (publicvote_eliminated() != 1) {
        return false;
    }

    if (!publicvote_run(7u, nominees, 2, skewed_weights)) {
        return false;
    }
    if (publicvote_percent(1) <= publicvote_percent(2)) {
        return false;
    }
    if (publicvote_eliminated() != 1) {
        return false;
    }

    if (publicvote_run(1u, nominees, 0, equal_weights)) {
        return false;
    }
    if (publicvote_run(1u, nominees, 2, 0)) {
        return false;
    }

    publicvote_clear();
    if (publicvote_count() != 0 || publicvote_eliminated() != -1) {
        return false;
    }

    publicvote_shutdown();
    return true;
}
```

## 3) Teste headless curto para `--selftest`

A função `publicvote_selftest(void)` acima pode ser chamada pelo ponto de entrada do programa em modo headless. Exemplo de integração mínima no `main` do executável:

```c
#include <string.h>

/* ... includes do projeto ... */

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        return publicvote_selftest() ? 0 : 1;
    }

    /* fluxo normal do jogo */
    return 0;
}
```

O teste prova: inicialização, total de 100 votos, percentuais somando 100, empate forçado `50/50` com desempate determinístico para o primeiro indicado, caso não empatado, rejeição de entrada inválida e limpeza final.
