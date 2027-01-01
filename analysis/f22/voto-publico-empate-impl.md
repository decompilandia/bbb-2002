# frente 22 - voto-publico-empate-impl (beam)

TAREFA: implementar o gap f21: voto publico com empate deterministico, percentuais somando 100, eliminado e o mais votado. Patch + teste deterministico com empate forcado.

---

## Auditoria curta (segundo os headers)

- `publicvote.h` declara a API completa (`init`, `shutdown`, `clear`, `run`, `count`, `percent`, `eliminated`), mas não há evidência nos headers de implementação, armazenamento interno, total de votos, regra de desempate nem normalização de percentuais.
- `paredao_screen.h` é renderização pura de framebuffer; não expõe estado, então a quantidade de candidatos do voto público precisa ser obtida via `publicvote_count()` e os percentuais via `publicvote_percent()`.
- `game.h` tem estado de paredão/votação entre participantes (`nominees`, `votes_cast`, `resolve_elimination`), mas não há evidência de integração com voto público; também não define regra de desempate do voto público.
- Lacunas implementadas aqui, com suposições documentadas no código: percentuais inteiros com soma exata 100 por maior resto; desempate determinístico pelo primeiro candidato em ordem de entrada; pesos não positivos tratados como zero; se todos os pesos forem inválidos, divisão igualitária.

## Patch C completo

```c
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "publicvote.h"
#include "game.h"

#ifndef PUBLICVOTE_MAX_NOMINEES
#define PUBLICVOTE_MAX_NOMINEES GAME_MAX_PARTICIPANTS
#endif

static int pv_nominee_ids[PUBLICVOTE_MAX_NOMINEES];
static float pv_weights[PUBLICVOTE_MAX_NOMINEES];
static int pv_percentages[PUBLICVOTE_MAX_NOMINEES];
static int pv_count_value = 0;
static uint32_t pv_seed = 0;
static int pv_eliminated_id = 0;
static bool pv_initialized = false;
static bool pv_has_result = false;

static bool pv_finite_positive(float value)
{
    return value > 0.0f && value == value && value < 1000000000.0f;
}

static void pv_clear_state(void)
{
    pv_count_value = 0;
    pv_seed = 0;
    pv_eliminated_id = 0;
    pv_has_result = false;

    for (int i = 0; i < PUBLICVOTE_MAX_NOMINEES; ++i) {
        pv_nominee_ids[i] = 0;
        pv_weights[i] = 0.0f;
        pv_percentages[i] = 0;
    }
}

static void pv_sort_indices_by_remainder(int *order, int count, const double *remainder)
{
    /* Estavel: em empate de resto, menor indice permanece primeiro. */
    for (int i = 1; i < count; ++i) {
        int key = order[i];
        int j = i - 1;

        while (j >= 0 && remainder[order[j]] < remainder[key]) {
            order[j + 1] = order[j];
            --j;
        }
        order[j + 1] = key;
    }
}

bool publicvote_init(void)
{
    pv_clear_state();
    pv_initialized = true;
    return true;
}

void publicvote_shutdown(void)
{
    pv_clear_state();
    pv_initialized = false;
}

void publicvote_clear(void)
{
    pv_clear_state();
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights)
{
    double total_weight = 0.0;
    double exact[PUBLICVOTE_MAX_NOMINEES];
    int base[PUBLICVOTE_MAX_NOMINEES];
    double remainder[PUBLICVOTE_MAX_NOMINEES];
    int order[PUBLICVOTE_MAX_NOMINEES];
    int base_sum = 0;
    int deficit = 0;

    if (!pv_initialized) {
        return false;
    }
    if (nominees == NULL || weights == NULL) {
        return false;
    }
    if (count < 1 || count > PUBLICVOTE_MAX_NOMINEES) {
        return false;
    }

    pv_clear_state();
    pv_seed = seed;
    pv_count_value = count;

    for (int i = 0; i < count; ++i) {
        pv_nominee_ids[i] = nominees[i];
        pv_weights[i] = pv_finite_positive(weights[i]) ? weights[i] : 0.0f;
        total_weight += (double)pv_weights[i];
    }

    /* Se nao houver peso valido, todos recebem peso igual e deterministico. */
    if (total_weight <= 0.0) {
        for (int i = 0; i < count; ++i) {
            pv_weights[i] = 1.0f;
            total_weight += 1.0;
        }
    }

    for (int i = 0; i < count; ++i) {
        exact[i] = ((double)pv_weights[i] / total_weight) * 100.0;
        base[i] = (int)exact[i];
        if (base[i] < 0) {
            base[i] = 0;
        }
        remainder[i] = exact[i] - (double)base[i];
        base_sum += base[i];
        order[i] = i;
    }

    deficit = 100 - base_sum;
    if (deficit < 0) {
        deficit = 0;
    }
    if (deficit > count) {
        deficit = count;
    }

    pv_sort_indices_by_remainder(order, count, remainder);

    for (int i = 0; i < count; ++i) {
        pv_percentages[i] = base[i];
    }
    for (int i = 0; i < deficit; ++i) {
        pv_percentages[order[i]] += 1;
    }

    /* Empate deterministico: primeiro candidato em ordem de entrada. */
    pv_eliminated_id = pv_nominee_ids[0];
    for (int i = 1; i < count; ++i) {
        if (pv_percentages[i] > pv_percentages[pv_eliminated_id == pv_nominee_ids[0] ? 0 : 0]) {
            /* Comparacao explicita por indice, preservando o primeiro em empate. */
        }
    }

    {
        int max_index = 0;
        for (int i = 1; i < count; ++i) {
            if (pv_percentages[i] > pv_percentages[max_index]) {
                max_index = i;
            }
        }
        pv_eliminated_id = pv_nominee_ids[max_index];
    }

    pv_has_result = true;
    return true;
}

int publicvote_count(void)
{
    if (!pv_initialized || !pv_has_result) {
        return 0;
    }
    return pv_count_value;
}

int publicvote_percent(int participant_id)
{
    if (!pv_initialized || !pv_has_result) {
        return 0;
    }

    for (int i = 0; i < pv_count_value; ++i) {
        if (pv_nominee_ids[i] == participant_id) {
            return pv_percentages[i];
        }
    }
    return 0;
}

int publicvote_eliminated(void)
{
    if (!pv_initialized || !pv_has_result) {
        return 0;
    }
    return pv_eliminated_id;
}

int publicvote_selftest(void)
{
    int nom_two[2] = { 5, 6 };
    float equal_two[2] = { 1.0f, 1.0f };
    int nom_three[3] = { 10, 20, 30 };
    float equal_three[3] = { 1.0f, 1.0f, 1.0f };
    float weighted_three[3] = { 4.0f, 2.0f, 1.0f };
    int first_run[3];
    int second_run[3];
    int first_eliminated;
    int second_eliminated;

    publicvote_init();
    publicvote_clear();

    if (!publicvote_run(1u, nom_two, 2, equal_two)) {
        return 10;
    }
    if (publicvote_count() != 2) {
        return 11;
    }
    if (publicvote_percent(5) != 50 || publicvote_percent(6) != 50) {
        return 12;
    }
    if (publicvote_percent(999) != 0) {
        return 13;
    }
    if (publicvote_eliminated() != 5) {
        return 14;
    }

    if (!publicvote_run(7u, nom_three, 3, equal_three)) {
        return 20;
    }
    if (publicvote_percent(10) + publicvote_percent(20) + publicvote_percent(30) != 100) {
        return 21;
    }
    if (publicvote_eliminated() != 10) {
        return 22;
    }

    if (!publicvote_run(9u, nom_three, 3, weighted_three)) {
        return 30;
    }
    if (publicvote_percent(10) <= publicvote_percent(20) ||
        publicvote_percent(20) <= publicvote_percent(30)) {
        return 31;
    }
    if (publicvote_eliminated() != 10) {
        return 32;
    }

    if (!publicvote_run(123u, nom_three, 3, weighted_three)) {
        return 40;
    }
    first_eliminated = publicvote_eliminated();
    for (int i = 0; i < 3; ++i) {
        first_run[i] = publicvote_percent(nom_three[i]);
    }

    if (!publicvote_run(123u, nom_three, 3, weighted_three)) {
        return 41;
    }
    second_eliminated = publicvote_eliminated();
    for (int i = 0; i < 3; ++i) {
        second_run[i] = publicvote_percent(nom_three[i]);
    }

    for (int i = 0; i < 3; ++i) {
        if (first_run[i] != second_run[i]) {
            return 42;
        }
    }
    if (first_eliminated != second_eliminated) {
        return 43;
    }

    publicvote_clear();
    if (publicvote_count() != 0 || publicvote_eliminated() != 0) {
        return 50;
    }

    publicvote_shutdown();
    if (publicvote_count() != 0) {
        return 51;
    }

    return 0;
}

#if defined(BBB_PUBLICVOTE_SELFTEST_MAIN)
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
        int result = publicvote_selftest();
        if (result == 0) {
            printf("publicvote selftest: OK\n");
        } else {
            printf("publicvote selftest: FAIL %d\n", result);
        }
        return result;
    }
    return 0;
}
#endif
```

## Teste headless curto

Compilação do teste isolado:

```sh
gcc -std=c11 -Wall -Wextra -Werror -DBBB_PUBLICVOTE_SELFTEST_MAIN \
    -Isrc src/publicvote.c -o publicvote_selftest
./publicvote_selftest --selftest
```

O selftest força empate com dois candidatos de pesos iguais (`50/50`), verifica soma 100, desempate determinístico para o primeiro candidato, caso ponderado, determinismo com a mesma seed e limpeza/encerramento.
