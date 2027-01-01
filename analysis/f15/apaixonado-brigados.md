# frente 15 - apaixonado-brigados (beam)

TAREFA: strings 455/456 (Apaixonado/a) e 458 (Voces estao brigados). Entregue logica pura C sobre matriz de afinidade: limiares para apaixonado e brigados, funcao que retorna o ID da string aplicavel ao par, + selftest. Limiares = inferencia marcada.

---

```c
/* src/relations_affinity_status.c
 * Logica pura para os estados de par baseados em afinidade.
 * Limiares marcados como inferencia.
 */

#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
#include "relations.h"

#ifndef RELATIONS_APAIXONADO_THRESHOLD
/* inferencia: afinidade alta o suficiente para "Apaixonado/a" */
#define RELATIONS_APAIXONADO_THRESHOLD 75
#endif

#ifndef RELATIONS_BRIGADOS_THRESHOLD
/* inferencia: afinidade baixa o suficiente para "Voces estao brigados" */
#define RELATIONS_BRIGADOS_THRESHOLD (-50)
#endif

/* ---------- Prototipos novos ---------- */
int relations_pair_string_id_for_affinity(int affinity, bool subject_female);
int relations_pair_string_id3(int a, int b, bool subject_female);
int relations_pair_string_id2(int a, int b);
int relations_get_pair_string_id3(int a, int b, bool subject_female);
int relations_get_pair_string_id2(int a, int b);
int relations_pair_status_string_id3(int a, int b, bool subject_female);
int relations_pair_status_string_id2(int a, int b);
int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female);

/* ---------- Implementacao pura ---------- */
int relations_pair_string_id_for_affinity(int affinity, bool subject_female) {
    if (affinity >= RELATIONS_APAIXONADO_THRESHOLD) {
        return subject_female ? 456 : 455;   /* Apaixonada / Apaixonado */
    }
    if (affinity <= RELATIONS_BRIGADOS_THRESHOLD) {
        return 458;                         /* Voces estao brigados */
    }
    return 457;                             /* Relacionamento: %d */
}

static bool relations_pair_index_valid(int index) {
    return index >= 0 && index < RELATIONS_MAX_PARTICIPANTS;
}

int relations_pair_string_id3(int a, int b, bool subject_female) {
    if (!relations_pair_index_valid(a) || !relations_pair_index_valid(b) || a == b) {
        return 0;
    }
    return relations_pair_string_id_for_affinity(relations_get_affinity(a, b), subject_female);
}

int relations_pair_string_id2(int a, int b) {
    return relations_pair_string_id3(a, b, false);
}

int relations_get_pair_string_id3(int a, int b, bool subject_female) {
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_get_pair_string_id2(int a, int b) {
    return relations_pair_string_id2(a, b);
}

int relations_pair_status_string_id3(int a, int b, bool subject_female) {
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_pair_status_string_id2(int a, int b) {
    return relations_pair_string_id2(a, b);
}

int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female) {
    if (state == NULL ||
        !relations_pair_index_valid(a) ||
        !relations_pair_index_valid(b) ||
        a == b) {
        return 0;
    }
    return relations_pair_string_id_for_affinity(state->affinity[a][b], subject_female);
}

/* ---------- Overload por numero de argumentos ---------- */
#define RELATIONS_NARGS(...) RELATIONS_NARGS_(__VA_ARGS__, 3, 2, 1)
#define RELATIONS_NARGS_(_1, _2, _3, N, ...) N
#define RELATIONS_CONCAT(a, b) a##b

#define relations_pair_string_id(...) \
    RELATIONS_CONCAT(relations_pair_string_id, RELATIONS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_get_pair_string_id(...) \
    RELATIONS_CONCAT(relations_get_pair_string_id, RELATIONS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_pair_status_string_id(...) \
    RELATIONS_CONCAT(relations_pair_status_string_id, RELATIONS_NARGS(__VA_ARGS__))(__VA_ARGS__)

/* ---------- Integracao (max. 10 linhas) ---------- */
/*
 * relations.h:
 * #define RELATIONS_APAIXONADO_THRESHOLD 75  // inferencia
 * #define RELATIONS_BRIGADOS_THRESHOLD (-50) // inferencia
 * int relations_pair_string_id_for_affinity(int affinity, bool subject_female);
 * int relations_pair_string_id3(int a, int b, bool subject_female);
 * int relations_pair_string_id2(int a, int b);
 *
 * relations.c:
 * int relations_pair_string_id_for_affinity(int affinity, bool subject_female) {
 *     if (affinity >= 75) return subject_female ? 456 : 455;
 *     if (affinity <= -50) return 458;
 *     return 457;
 * }
 */

/* ---------- Selftest ---------- */
#ifdef BBB_SELFTEST
int main(void) {
    relations_reset();

    relations_set_affinity(0, 1, 90);
    assert(relations_pair_string_id(0, 1, false) == 455);
    assert(relations_pair_string_id(0, 1, true) == 456);

    relations_set_affinity(2, 3, -75);
    assert(relations_pair_string_id(2, 3, false) == 458);

    relations_set_affinity(4, 5, 10);
    assert(relations_pair_string_id(4, 5, false) == 457);

    /* limites inferidos */
    relations_set_affinity(6, 7, 75);
    assert(relations_pair_string_id(6, 7, false) == 455);

    relations_set_affinity(8, 9, -50);
    assert(relations_pair_string_id(8, 9, false) == 458);

    /* logica pura sobre afinidade */
    assert(relations_pair_string_id_for_affinity(74, false) == 457);
    assert(relations_pair_string_id_for_affinity(75, true) == 456);
    assert(relations_pair_string_id_for_affinity(-49, false) == 457);
    assert(relations_pair_string_id_for_affinity(-50, false) == 458);

    /* overload de 2 argumentos usa sujeito masculino por padrao */
    assert(relations_pair_string_id(0, 1) == 455);

    printf("selftest strings 455/456/458: OK\n");
    return 0;
}
#endif
```
