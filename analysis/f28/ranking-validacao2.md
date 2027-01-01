# frente 28 - ranking-validacao2 (nemotron)

TAREFA: auditar ranking (2a passagem): empate, id invalido, ordem apos eliminacao, NULL.

---

### Tabela de Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **1. Falta verificação limite superior ID** (`id >= 12`) | `ranking_get_position(12)` ou `ranking_elimination_day(12)` retorna `-1` (desconhecido) em vez de tratar como inválido (diferente de `record_elimination`/`set_winner` que rejeitam). | Em `ranking_get_position` e `ranking_elimination_day`: adicionar `if (participant_id >= GAME_MAX_PARTICIPANTS) return -1;` após checar `< 0`. |
| **2. Reinicialização implícita pós-shutdown** (estado corrompido/uso após free lógico) | `ranking_shutdown()` -> `ranking_record_elimination(0, 1)` realoca `eliminations` (era `NULL`) e opera como se `init` tivesse sido chamado, mascarando erro de ciclo de vida e vazando memória se não houver 2º `shutdown`. | Adicionar flag estática `s_initialized`. `init`=true, `shutdown`=false, `clear`=não mexe. Guardar **todas** APIs públicas com `if (!s_initialized) return erro;`. |
| **3. `ranking_clear` zera flag de init** (se corrigir Bug 2) | Se `clear` zerar `s_initialized`, sequência `init` -> `clear` -> `record` falha. `clear` deve limpar dados, não desinicializar módulo. | Em `ranking_clear`: **não** alterar `s_initialized` (manter `true`). |

---

### Correções em `src/ranking.c` (prontas para colar)

```c
/* ===== src/ranking.c ===== */
#include "ranking.h"
#include "game.h"

#include <stddef.h>
#include <stdlib.h>

typedef struct {
    int participant_id;
    int day;
} RankingElimination;

static RankingElimination *eliminations = NULL;
static size_t elimination_count = 0;
static size_t elimination_capacity = 0;
static int winner_id = -1;
static bool s_initialized = false; /* NOVO: rastreia ciclo de vida explícito */

static void reset_state(void) {
    free(eliminations);
    eliminations = NULL;
    elimination_count = 0;
    elimination_capacity = 0;
    winner_id = -1;
}

bool ranking_init(void) {
    reset_state();
    s_initialized = true; /* NOVO */
    return true;
}

void ranking_shutdown(void) {
    reset_state();
    s_initialized = false; /* NOVO */
}

void ranking_clear(void) {
    reset_state();
    /* s_initialized inalterado: clear == novo jogo, não desinit */
}

static bool is_eliminated(int participant_id) {
    size_t i;
    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            return true;
        }
    }
    return false;
}

bool ranking_record_elimination(int participant_id, int day) {
    if (!s_initialized) return false; /* NOVO: guarda uso pós-shutdown */
    RankingElimination *tmp;
    size_t new_capacity;

    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (winner_id == participant_id) {
        return false;
    }
    if (is_eliminated(participant_id)) {
        return false;
    }

    if (elimination_count == elimination_capacity) {
        if (elimination_capacity == 0) {
            new_capacity = 8;
        } else {
            new_capacity = elimination_capacity * 2;
            if (new_capacity < elimination_capacity) {
                return false;
            }
        }
        if (new_capacity > (size_t)-1 / sizeof(*tmp)) {
            return false;
        }
        tmp = realloc(eliminations, new_capacity * sizeof(*tmp));
        if (tmp == NULL) {
            return false;
        }
        eliminations = tmp;
        elimination_capacity = new_capacity
    }

    eliminations[elimination_count].participant_id = participant_id;
    eliminations[elimination_count].day = day;
    ++elimination_count;
    return true;
}

bool ranking_set_winner(int participant_id) {
    if (!s_initialized) return false; /* NOVO */
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }
    if (winner_id != -1 && winner_id != participant_id) {
        return false;
    }
    if (is_eliminated(participant_id)) {
        return false;
    }
    winner_id = participant_id;
    return true;
}

int ranking_winner(void) {
    if (!s_initialized) return -1; /* NOVO */
    return winner_id;
}

int ranking_count(void) {
    if (!s_initialized) return 0; /* NOVO */
    size_t total = elimination_count + (winner_id != -1 ? 1U : 0U);
    return (int)total;
}

int ranking_get_position(int participant_id) {
    if (!s_initialized) return -1; /* NOVO */
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) { /* CORRIGIDO: limite superior */
        return -1;
    }
    size_t i;
    size_t reverse_index;

    if (winner_id == participant_id) {
        return 1;
    }
    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            reverse_index = elimination_count - 1U - i;
            if (winner_id != -1) {
                return (int)(2U + reverse_index);
            }
            return (int)(1U + reverse_index);
        }
    }
    return -1;
}

int ranking_elimination_day(int participant_id) {
    if (!s_initialized) return -1; /* NOVO */
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) { /* CORRIGIDO: limite superior */
        return -1;
    }
    size_t i;
    for (i = 0; i < elimination_count; ++i) {
        if (eliminations[i].participant_id == participant_id) {
            return eliminations[i].day;
        }
    }
    return -1;
}
```

---

### Teste Headless `--selftest` (C único, compila com `-DBBB_SDL_STUB`)

```c
/* ===== test_ranking_selftest.c =====
 * Compilar: gcc -DBBB_SDL_STUB -DGAME_MAX_PARTICIPANTS=12 -o test_ranking test_ranking_selftest.c src/ranking.c
 * Executar: ./test_ranking
 */
#include "ranking.h"
#include <stdio.h>
#include <assert.h>

#define ASSERT(cond, msg) do { if (!(cond)) { fprintf(stderr, "FALHA: %s (%s:%d)\n", msg, __FILE__, __LINE__); return 1; } } while(0)
#define ASSERT_EQ(a, b, msg) ASSERT((a) == (b), msg " (esperado " #b ", obtido " #a ")")

int main(void) {
    /* --- Teste 1: Ciclo de vida init/shutdown/clear --- */
    ASSERT(ranking_init() == true, "init 1");
    ASSERT(ranking_record_elimination(0, 1) == true, "elim apos init");
    ranking_shutdown();
    ASSERT(ranking_record_elimination(1, 2) == false, "elim apos shutdown (bug 2: reinit implícito)");
    ASSERT(ranking_get_position(0) == -1, "get pos apos shutdown");
    ASSERT(ranking_count() == 0, "count apos shutdown");
    ASSERT(ranking_winner() == -1, "winner apos shutdown");

    ASSERT(ranking_init() == true, "init 2 apos shutdown");
    ASSERT(ranking_record_elimination(2, 3) == true, "elim apos reinit");
    ranking_clear(); /* clear não desinicializa */
    ASSERT(ranking_record_elimination(3, 4) == true, "elim apos clear (bug 3: clear nao zera init)");
    ranking_shutdown();

    /* --- Teste 2: ID fora dos 12 slots (>= GAME_MAX_PARTICIPANTS) --- */
    ASSERT(ranking_init() == true, "init 3");
    ASSERT(ranking_get_position(12) == -1, "get_pos id=12 (bug 1: limite sup)");
    ASSERT(ranking_get_position(100) == -1, "get_pos id=100");
    ASSERT(ranking_elimination_day(12) == -1, "elim_day id=12 (bug 1)");
    ASSERT(ranking_elimination_day(-1) == -1, "elim_day id=-1");
    ASSERT(ranking_record_elimination(12, 1) == false, "record id=12 rejeitado");
    ASSERT(ranking_set_winner(12) == false, "winner id=12 rejeitado");
    ranking_shutdown();

    /* --- Teste 3: Ordem posições (empate/ordem eliminação) --- */
    ASSERT(ranking_init() == true, "init 4");
    /* Eliminação ordem: 0(dia1), 1(dia2), 2(dia3) -> último eliminado=2 */
    ASSERT(ranking_record_elimination(0, 1), "elim 0");
    ASSERT(ranking_record_elimination(1, 2), "elim 1");
    ASSERT(ranking_record_elimination(2, 3), "elim 2");
    /* Sem winner: posições inversas -> 2:1º, 1:2º, 0:3º */
    ASSERT_EQ(ranking_get_position(2), 1, "pos last elim no winner");
    ASSERT_EQ(ranking_get_position(1), 2, "pos mid elim no winner");
    ASSERT_EQ(ranking_get_position(0), 3, "pos first elim no winner");
    ASSERT_EQ(ranking_count(), 3, "count 3 elim no winner");

    /* Com winner (3): winner=1º, elim 2=2º, 1=3º, 0=4º */
    ASSERT(ranking_set_winner(3), "set winner 3");
    ASSERT_EQ(ranking_get_position(3), 1, "pos winner");
    ASSERT_EQ(ranking_get_position(2), 2, "pos last elim c/ winner");
    ASSERT_EQ(ranking_get_position(1), 3, "pos mid elim c/ winner");
    ASSERT_EQ(ranking_get_position(0), 4, "pos first elim c/ winner");
    ASSERT_EQ(ranking_count(), 4, "count 3 elim + winner");
    ASSERT_EQ(ranking_winner(), 3, "winner id");

    /* Duplicatas/Inválidos */
    ASSERT(ranking_record_elimination(0, 5) == false, "elim duplicada 0");
    ASSERT(ranking_record_elimination(3, 5) == false, "elim winner");
    ASSERT(ranking_set_winner(4) == false, "winner ja definido");
    ASSERT(ranking_set_winner(3) == true, "set winner mesmo id idempotente");

    ranking_shutdown();
    printf("SUCESSO: todos os testes de ranking passaram.\n");
    return 0;
}
```
