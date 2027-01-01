# Integração `relations_status`

## Arquivos a criar

- `src/relations_status.h`
- `src/relations_status.c`

## `src/relations_status.h`

```c
#ifndef BBB_RELATIONS_STATUS_H
#define BBB_RELATIONS_STATUS_H

#include <stdbool.h>
#include "relations.h"

#ifndef RELATIONS_APAIXONADO_THRESHOLD
/* inferencia: afinidade alta o suficiente para "Apaixonado/a" */
#define RELATIONS_APAIXONADO_THRESHOLD 75
#endif

#ifndef RELATIONS_BRIGADOS_THRESHOLD
/* inferencia: afinidade baixa o suficiente para "Voces estao brigados" */
#define RELATIONS_BRIGADOS_THRESHOLD (-50)
#endif

int relations_pair_string_id_for_affinity(int affinity, bool subject_female);

int relations_pair_string_id3(int a, int b, bool subject_female);
int relations_pair_string_id2(int a, int b);

int relations_get_pair_string_id3(int a, int b, bool subject_female);
int relations_get_pair_string_id2(int a, int b);

int relations_pair_status_string_id3(int a, int b, bool subject_female);
int relations_pair_status_string_id2(int a, int b);

int relations_status_string_id3(int a, int b, bool subject_female);
int relations_status_string_id2(int a, int b);

int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female);
int relations_status_string_id_state(const Relations *state, int a, int b, bool subject_female);

int relations_status_selftest(void);

#define RELATIONS_STATUS_NARGS(...) RELATIONS_STATUS_NARGS_(__VA_ARGS__, 3, 2, 1)
#define RELATIONS_STATUS_NARGS_(_1, _2, _3, N, ...) N
#define RELATIONS_STATUS_CONCAT(a, b) a##b

#define relations_pair_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_pair_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_get_pair_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_get_pair_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_pair_status_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_pair_status_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_status_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_status_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#endif /* BBB_RELATIONS_STATUS_H */
```

## `src/relations_status.c`

```c
#include "relations_status.h"

#include <stdio.h>

static bool relations_status_index_valid(int index) {
    return index >= 0 && index < RELATIONS_MAX_PARTICIPANTS;
}

int relations_pair_string_id_for_affinity(int affinity, bool subject_female) {
    if (affinity >= RELATIONS_APAIXONADO_THRESHOLD) {
        return subject_female ? 456 : 455; /* Apaixonada / Apaixonado */
    }
    if (affinity <= RELATIONS_BRIGADOS_THRESHOLD) {
        return 458; /* Voces estao brigados */
    }
    return 457; /* Relacionamento: %d */
}

int relations_pair_string_id3(int a, int b, bool subject_female) {
    if (!relations_status_index_valid(a) ||
        !relations_status_index_valid(b) ||
        a == b) {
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

int relations_status_string_id3(int a, int b, bool subject_female) {
    return relations_pair_string_id3(a, b, subject_female);
}

int relations_status_string_id2(int a, int b) {
    return relations_pair_string_id2(a, b);
}

int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female) {
    if (state == NULL ||
        !relations_status_index_valid(a) ||
        !relations_status_index_valid(b) ||
        a == b) {
        return 0;
    }
    return relations_pair_string_id_for_affinity(state->affinity[a][b], subject_female);
}

int relations_status_string_id_state(const Relations *state, int a, int b, bool subject_female) {
    return relations_pair_string_id_state(state, a, b, subject_female);
}

int relations_status_selftest(void) {
    int failures = 0;

    relations_reset();

    relations_set_affinity(0, 1, 90);
    if (relations_pair_string_id(0, 1, false) != 455) failures++;
    if (relations_pair_string_id(0, 1, true) != 456) failures++;

    relations_set_affinity(0, 1, -75);
    if (relations_pair_string_id(0, 1, false) != 458) failures++;

    relations_set_affinity(0, 1, 10);
    if (relations_pair_string_id(0, 1, false) != 457) failures++;

    relations_set_affinity(0, 1, 75);
    if (relations_pair_string_id(0, 1) != 455) failures++;
    if (relations_pair_string_id(0, 1, true) != 456) failures++;
    if (relations_status_string_id(0, 1, false) != 455) failures++;

    relations_set_affinity(0, 1, -50);
    if (relations_pair_string_id(0, 1, false) != 458) failures++;

    if (relations_pair_string_id_for_affinity(74, false) != 457) failures++;
    if (relations_pair_string_id_for_affinity(75, true) != 456) failures++;
    if (relations_pair_string_id_for_affinity(-49, false) != 457) failures++;
    if (relations_pair_string_id_for_affinity(-50, false) != 458) failures++;

    if (relations_pair_string_id3(-1, 1, false) != 0) failures++;
    if (relations_pair_string_id3(0, RELATIONS_MAX_PARTICIPANTS, false) != 0) failures++;
    if (relations_pair_string_id3(0, 0, false) != 0) failures++;

    if (relations_pair_string_id_state(NULL, 0, 1, false) != 0) failures++;

    Relations *state = relations_get_state();
    if (state == NULL) {
        failures++;
    } else {
        state->affinity[0][1] = 75;
        if (relations_pair_string_id_state(state, 0, 1, true) != 456) failures++;
        if (relations_status_string_id_state(state, 0, 1, false) != 455) failures++;
    }

    if (relations_get_pair_string_id(0, 1, false) != relations_pair_string_id(0, 1, false)) failures++;
    if (relations_pair_status_string_id(0, 1, false) != relations_pair_string_id(0, 1, false)) failures++;

    if (failures == 0) {
        printf("relations_status_selftest: PASS\n");
    } else {
        printf("relations_status_selftest: FAIL (%d)\n", failures);
    }
    return failures;
}
```

## Onde colar

1. Crie `src/relations_status.h` e `src/relations_status.c` com os conteúdos acima.
2. Nenhuma alteração obrigatória em `relations.h`; o módulo inclui `relations.h`.
3. Compile normalmente com `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl`.
4. Chame `relations_status_selftest()` onde for conveniente para validar.
5. Limiares 75 e -50 são inferência, marcados nos comentários.