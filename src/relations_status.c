#include "relations_status.h"

#include <stdio.h>

static bool relations_status_index_valid(int index) {
    return index >= 0 && index < RELATIONS_MAX_PARTICIPANTS;
}

int relations_pair_string_id_for_affinity(int affinity, bool subject_female) {
    if (affinity >= RELATIONS_APAIXONADO_THRESHOLD) {
        return subject_female ? RELATIONS_STRING_APAIXONADA : RELATIONS_STRING_APAIXONADO; /* Apaixonada / Apaixonado */
    }
    if (affinity <= RELATIONS_BRIGADOS_THRESHOLD) {
        return RELATIONS_STRING_BRIGADOS; /* Voces estao brigados */
    }
    return RELATIONS_STRING_RELACIONAMENTO; /* Relacionamento: %d */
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

    relations_reset(); /* nao vaza afinidade de teste p/ o jogo */
    if (failures == 0) {
        printf("relations_status_selftest: PASS\n");
    } else {
        printf("relations_status_selftest: FAIL (%d)\n", failures);
    }
    return failures;
}
