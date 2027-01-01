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

/* IDs originais de STRINGS (frente 18: constantes, sem literais magicos) */
#define RELATIONS_STRING_APAIXONADO 455
#define RELATIONS_STRING_APAIXONADA 456
#define RELATIONS_STRING_RELACIONAMENTO 457
#define RELATIONS_STRING_BRIGADOS 458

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
#define RELATIONS_STATUS_CONCAT_(a, b) a##b
#define RELATIONS_STATUS_CONCAT(a, b) RELATIONS_STATUS_CONCAT_(a, b)

#define relations_pair_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_pair_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_get_pair_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_get_pair_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_pair_status_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_pair_status_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define relations_status_string_id(...) \
    RELATIONS_STATUS_CONCAT(relations_status_string_id, RELATIONS_STATUS_NARGS(__VA_ARGS__))(__VA_ARGS__)

#endif /* BBB_RELATIONS_STATUS_H */
