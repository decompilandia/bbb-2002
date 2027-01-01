# frente 22 - ranking-ordenacao (beam)

TAREFA: auditar ranking de participantes: ordenacao estavel e deterministica em empate, eliminados fora do ranking de vivos, ids invalidos ignorados. Patch + teste.

---

## 1) Auditoria curta do estado atual segundo os headers

- `ranking.h` define um **ranking final de temporada**, não um ranking de vivos: vencedor na posição 1, eliminados em ordem reversa de eliminação, ou eliminados numerados a partir de 1 se não houver vencedor.
- Não há nos headers **métrica de desempate, chave de ordenação de vivos, API de ranking de vivos, enumeração de participantes, nem registro de participantes válidos**. Portanto, não é possível implementar ranking de vivos sem inventar comportamento; o que falta é exatamente isso: score/critério, API de consulta/enumeração e fonte de validade de IDs.
- A validade de `participant_id` não está definida em `ranking.h`; o único limite disponível é `GAME_MAX_PARTICIPANTS` em `game.h`, então a implementação abaixo assume IDs inteiros no intervalo `0..GAME_MAX_PARTICIPANTS-1` (índices do array de participantes) e documenta essa suposição.
- Semântica de empate não está especificada. A implementação usa ordenação estável por dia decrescente, preservando a ordem de registro para dias iguais, e ignora IDs inválidos e duplicatas de eliminação.

## 2) Patch completo (`src/ranking.c`)

```c
#include "ranking.h"
#include "game.h"

#include <stdbool.h>
#include <string.h>

#define RANKING_CAPACITY GAME_MAX_PARTICIPANTS

typedef struct {
    int participant_id;
    int day;
    unsigned record_order;
} RankingElimination;

static RankingElimination g_elim[RANKING_CAPACITY];
static int g_elim_count = 0;
static unsigned g_next_record_order = 0U;

static int g_winner = -1;
static bool g_winner_set = false;

static bool valid_participant_id(int participant_id)
{
    return participant_id >= 0 && participant_id < GAME_MAX_PARTICIPANTS;
}

static void remove_elimination(int participant_id)
{
    for (int i = 0; i < g_elim_count; ++i) {
        if (g_elim[i].participant_id == participant_id) {
            for (int j = i + 1; j < g_elim_count; ++j) {
                g_elim[j - 1] = g_elim[j];
            }
            --g_elim_count;
            return;
        }
    }
}

static int find_elimination(int participant_id)
{
    for (int i = 0; i < g_elim_count; ++i) {
        if (g_elim[i].participant_id == participant_id) {
            return i;
        }
    }
    return -1;
}

/* Ordenacao estavel por dia decrescente. Em empate, preserva a ordem de
   registro (record_order crescente). */
static void sorted_elimination_indices(int *indices)
{
    for (int i = 0; i < g_elim_count; ++i) {
        indices[i] = i;
    }

    for (int i = 1; i < g_elim_count; ++i) {
        int key_index = indices[i];
        int j = i - 1;

        while (j >= 0 &&
               g_elim[indices[j]].day < g_elim[key_index].day) {
            indices[j + 1] = indices[j];
            --j;
        }
        indices[j + 1] = key_index;
    }
}

bool ranking_init(void)
{
    ranking_clear();
    return true;
}

void ranking_shutdown(void)
{
    ranking_clear();
}

void ranking_clear(void)
{
    g_elim_count = 0;
    g_next_record_order = 0U;
    g_winner = -1;
    g_winner_set = false;

    for (int i = 0; i < RANKING_CAPACITY; ++i) {
        g_elim[i].participant_id = -1;
        g_elim[i].day = 0;
        g_elim[i].record_order = 0U;
    }
}

bool ranking_record_elimination(int participant_id, int day)
{
    if (!valid_participant_id(participant_id)) {
        return false;
    }

    int existing = find_elimination(participant_id);
    if (existing >= 0) {
        g_elim[existing].day = day;
        return true;
    }

    if (g_elim_count >= RANKING_CAPACITY) {
        return false;
    }

    g_elim[g_elim_count].participant_id = participant_id;
    g_elim[g_elim_count].day = day;
    g_elim[g_elim_count].record_order = g_next_record_order++;
    ++g_elim_count;

    return true;
}

bool ranking_set_winner(int participant_id)
{
    if (!valid_participant_id(participant_id)) {
        return false;
    }

    remove_elimination(participant_id);
    g_winner = participant_id;
    g_winner_set = true;
    return true;
}

int ranking_winner(void)
{
    return g_winner_set ? g_winner : -1;
}

int ranking_count(void)
{
    return g_elim_count + (g_winner_set ? 1 : 0);
}

int ranking_get_position(int participant_id)
{
    if (!valid_participant_id(participant_id)) {
        return -1;
    }

    if (g_winner_set && participant_id == g_winner) {
        return 1;
    }

    int indices[RANKING_CAPACITY];
    sorted_elimination_indices(indices);

    for (int pos = 0; pos < g_elim_count; ++pos) {
        if (g_elim[indices[pos]].participant_id == participant_id) {
            return g_winner_set ? pos + 2 : pos + 1;
        }
    }

    return -1;
}

int ranking_elimination_day(int participant_id)
{
    if (!valid_participant_id(participant_id)) {
        return -1;
    }

    int index = find_elimination(participant_id);
    if (index < 0) {
        return -1;
    }

    return g_elim[index].day;
}
```

## 3) Teste headless curto para `--selftest`

```c
#include "ranking.h"
#include "game.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc < 2 || strcmp(argv[1], "--selftest") != 0) {
        return 0;
    }

    ranking_init();
    ranking_clear();

    /* IDs invalidos sao ignorados. */
    assert(!ranking_record_elimination(-1, 1));
    assert(!ranking_record_elimination(GAME_MAX_PARTICIPANTS, 1));

    /* Empate estavel: mesma data preserva a ordem de registro. */
    assert(ranking_record_elimination(1, 5));
    assert(ranking_record_elimination(2, 5));
    assert(ranking_record_elimination(3, 10));

    assert(ranking_count() == 3);
    assert(ranking_get_position(3) == 1);
    assert(ranking_get_position(1) == 2);
    assert(ranking_get_position(2) == 3);
    assert(ranking_elimination_day(2) == 5);
    assert(ranking_get_position(4) == -1);

    /* Vencedor entra na posicao 1 e desloca os eliminados. */
    assert(ranking_set_winner(0));
    assert(ranking_winner() == 0);
    assert(ranking_get_position(0) == 1);
    assert(ranking_get_position(3) == 2);
    assert(ranking_count() == 4);

    ranking_clear();
    ranking_shutdown();

    puts("ranking selftest: OK");
    return 0;
}
```
