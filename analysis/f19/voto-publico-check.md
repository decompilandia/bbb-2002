# frente 19 - voto-publico-check (beam)

TAREFA: auditar voto publico do paredao: distribuicao percentual soma 100, eliminado e o mais votado, empate tratado; patch + teste deterministico.

---

## 1) Auditoria curta (segundo os headers)

Os headers expõem apenas o contrato do módulo:

- `publicvote_init/shutdown/clear`
- `publicvote_run(seed, nominees, count, weights)`
- `publicvote_count()`
- `publicvote_percent(participant_id)`
- `publicvote_eliminated()`

Não há evidência nos headers para:

- número total de votos simulados;
- algoritmo de distribuição percentual;
- regra de arredondamento para soma exata 100;
- política de empate;
- significado exato de `publicvote_count()` (total de votos vs. número de indicados);
- validação de IDs, pesos inválidos ou duplicatas;
- algoritmo/RNG usado com `seed`.

`paredao_screen.h` é apenas renderização; não define lógica de votação. `game.h` tem estado de paredão (`nominees`, `nominee_count`, `votes_cast`, `elimination_active`), mas não define a votação pública percentual. Portanto, a implementação abaixo documenta explicitamente as suposições necessárias para manter determinismo e os invariantes pedidos.

## 2) Patch C completo

```c
/* src/publicvote.c
 * Implementacao deterministica do voto publico do paredao.
 *
 * Contrato assumido a partir dos headers:
 * - publicvote_count() retorna a quantidade de indicados da rodada atual.
 * - percentuais sao inteiros e somam exatamente 100.
 * - o eliminado e o indicado com maior percentual.
 * - empates de percentual sao resolvidos pelo menor ID de participante.
 * - a simulacao usa 1000 votos internos e PRNG deterministico baseado em seed.
 */

#include "publicvote.h"

#include <stdbool.h>
#include <stdint.h>

#define PV_MAX_NOMINEES 64
#define PV_TOTAL_VOTES  1000

static bool pv_initialized = false;
static int pv_nominees[PV_MAX_NOMINEES];
static int pv_percents[PV_MAX_NOMINEES];
static int pv_count = 0;
static int pv_eliminated = -1;
static uint32_t pv_state = 0;

static void pv_clear_data(void)
{
    int i;
    for (i = 0; i < PV_MAX_NOMINEES; i++) {
        pv_nominees[i] = 0;
        pv_percents[i] = 0;
    }
    pv_count = 0;
    pv_eliminated = -1;
}

static uint32_t pv_next(void)
{
    pv_state ^= pv_state << 13;
    pv_state ^= pv_state >> 17;
    pv_state ^= pv_state << 5;
    return pv_state;
}

bool publicvote_init(void)
{
    pv_clear_data();
    pv_initialized = true;
    return true;
}

void publicvote_shutdown(void)
{
    pv_clear_data();
    pv_initialized = false;
}

void publicvote_clear(void)
{
    pv_clear_data();
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights)
{
    int i;
    int v;
    double w[PV_MAX_NOMINEES];
    double sum = 0.0;
    int votes[PV_MAX_NOMINEES];
    int base[PV_MAX_NOMINEES];
    double frac[PV_MAX_NOMINEES];
    uint32_t tie_key[PV_MAX_NOMINEES];
    int order[PV_MAX_NOMINEES];
    int allocated;
    int missing;
    int best;

    if (!pv_initialized) {
        if (!publicvote_init()) {
            return false;
        }
    }

    if (nominees == NULL || weights == NULL) {
        return false;
    }
    if (count <= 0 || count > PV_MAX_NOMINEES) {
        return false;
    }

    for (i = 0; i < count; i++) {
        if (nominees[i] < 0) {
            return false;
        }
        for (v = i + 1; v < count; v++) {
            if (nominees[i] == nominees[v]) {
                return false;
            }
        }
    }

    pv_clear_data();
    pv_count = count;
    for (i = 0; i < count; i++) {
        pv_nominees[i] = nominees[i];
    }

    for (i = 0; i < count; i++) {
        w[i] = (double)weights[i];
        if (w[i] < 0.0) {
            w[i] = 0.0;
        }
        sum += w[i];
    }
    if (sum <= 0.0) {
        for (i = 0; i < count; i++) {
            w[i] = 1.0;
        }
        sum = (double)count;
    }

    pv_state = (seed == 0u) ? 0x9e3779b9u : seed;

    for (i = 0; i < count; i++) {
        votes[i] = 0;
    }

    for (v = 0; v < PV_TOTAL_VOTES; v++) {
        uint32_t raw = pv_next();
        double r = ((double)(raw & 0x00FFFFFFu) / 16777216.0) * sum;
        double acc = 0.0;
        int chosen = count - 1;

        for (i = 0; i < count; i++) {
            acc += w[i];
            if (r < acc) {
                chosen = i;
                break;
            }
        }
        votes[chosen]++;
    }

    allocated = 0;
    for (i = 0; i < count; i++) {
        double exact = ((double)votes[i] * 100.0) / (double)PV_TOTAL_VOTES;
        base[i] = (int)exact;
        frac[i] = exact - (double)base[i];
        allocated += base[i];
    }

    missing = 100 - allocated;
    if (missing < 0) {
        missing = 0;
    }
    if (missing > count) {
        missing = count;
    }

    for (i = 0; i < count; i++) {
        order[i] = i;
        tie_key[i] = pv_next();
    }

    for (i = 1; i < count; i++) {
        int j = i;
        while (j > 0) {
            int a = order[j - 1];
            int b = order[j];
            int should_swap = 0;

            if (frac[a] < frac[b] - 1e-12) {
                should_swap = 1;
            } else if (frac[a] <= frac[b] + 1e-12 && tie_key[a] < tie_key[b]) {
                should_swap = 1;
            }

            if (!should_swap) {
                break;
            }

            order[j] = order[j - 1];
            order[j - 1] = b;
            j--;
        }
    }

    for (i = 0; i < missing; i++) {
        base[order[i]]++;
    }

    for (i = 0; i < count; i++) {
        pv_percents[i] = base[i];
    }

    best = 0;
    for (i = 1; i < count; i++) {
        if (pv_percents[i] > pv_percents[best] ||
            (pv_percents[i] == pv_percents[best] &&
             pv_nominees[i] < pv_nominees[best])) {
            best = i;
        }
    }
    pv_eliminated = pv_nominees[best];

    return true;
}

int publicvote_count(void)
{
    return pv_count;
}

int publicvote_percent(int participant_id)
{
    int i;
    for (i = 0; i < pv_count; i++) {
        if (pv_nominees[i] == participant_id) {
            return pv_percents[i];
        }
    }
    return 0;
}

int publicvote_eliminated(void)
{
    return pv_eliminated;
}
```

## 3) Teste headless curto para `--selftest`

```c
/* tests/test_publicvote.c */
#include <assert.h>
#include <stdio.h>

#include "publicvote.h"

int main(void)
{
    int nominees[] = {10, 20, 30};
    float weights[] = {0.1f, 0.7f, 0.2f};
    int tie_nominees[] = {1, 2};
    float tie_weights[] = {0.5f, 0.5f};
    int first_eliminated;
    int first_percent;

    assert(publicvote_init());

    assert(publicvote_run(42u, nominees, 3, weights));
    assert(publicvote_count() == 3);
    assert(publicvote_percent(10) + publicvote_percent(20) +
               publicvote_percent(30) ==
           100);
    assert(publicvote_percent(999) == 0);
    assert(publicvote_eliminated() == 20);

    first_eliminated = publicvote_eliminated();
    first_percent = publicvote_percent(20);

    publicvote_clear();
    assert(publicvote_run(42u, nominees, 3, weights));
    assert(publicvote_eliminated() == first_eliminated);
    assert(publicvote_percent(20) == first_percent);

    assert(publicvote_run(7u, tie_nominees, 2, tie_weights));
    assert(publicvote_percent(1) + publicvote_percent(2) == 100);
    assert(publicvote_eliminated() == 1 || publicvote_eliminated() == 2);

    publicvote_shutdown();
    printf("publicvote selftest: PASS\n");
    return 0;
}
```

Compilação sugerida, em modo headless:

```sh
cc -std=c11 -Wall -Wextra -Werror -DBBB_SDL_STUB -I src src/publicvote.c tests/test_publicvote.c -o test_publicvote && ./test_publicvote
```
