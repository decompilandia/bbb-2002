# Relatório: relações/status

## Bug/lacuna concreta

`src/relations_status.h` define os thresholds (`RELATIONS_APAIXONADO_THRESHOLD`, `RELATIONS_BRIGADOS_THRESHOLD`), mas não expõe os IDs originais de string esperados pela API/documentação da frente 17 (455–458). A ausência está logo após o bloco de thresholds, por volta de `src/relations_status.h:15` (inferência: ponto natural de definição das constantes). Isso força callers/selftest a usar literais mágicos e quebra a rastreabilidade dos IDs originais.

## Patch cirúrgico

```diff
--- a/src/relations_status.h
+++ b/src/relations_status.h
@@ -13,6 +13,16 @@
 #define RELATIONS_BRIGADOS_THRESHOLD (-50)
 #endif
 
+/* IDs originais de string (DAT/STBL) */
+#ifndef STR_ID_APAIXONADO_MASC
+#define STR_ID_APAIXONADO_MASC 455
+#endif
+#ifndef STR_ID_APAIXONADO_FEM
+#define STR_ID_APAIXONADO_FEM 456
+#endif
+#ifndef STR_ID_REL_GENERICO
+#define STR_ID_REL_GENERICO 457
+#endif
+#ifndef STR_ID_BRIGADOS
+#define STR_ID_BRIGADOS 458
+#endif
+
 int relations_pair_string_id_for_affinity(int affinity, bool subject_female);
```

## Selftest de regressão

Adicionar/substituir em `src/relations_status.c`:

```c
#include <stdio.h>
#include <string.h>

int relations_status_selftest(void) {
    int failures = 0;
    Relations state;

    relations_reset();

    relations_set_affinity(0, 1, 90);
    relations_set_affinity(1, 0, 90);
    if (relations_pair_string_id(0, 1, false) != STR_ID_APAIXONADO_MASC) failures++;
    if (relations_pair_string_id(0, 1, true) != STR_ID_APAIXONADO_FEM) failures++;

    relations_set_affinity(0, 1, -75);
    relations_set_affinity(1, 0, -75);
    if (relations_pair_string_id(0, 1, false) != STR_ID_BRIGADOS) failures++;

    relations_set_affinity(0, 1, 10);
    relations_set_affinity(1, 0, 10);
    if (relations_pair_string_id(0, 1, false) != STR_ID_REL_GENERICO) failures++;

    relations_set_affinity(0, 1, 75);
    relations_set_affinity(1, 0, 75);
    if (relations_pair_string_id(0, 1) != STR_ID_APAIXONADO_MASC) failures++;
    if (relations_pair_string_id(0, 1, true) != STR_ID_APAIXONADO_FEM) failures++;
    if (relations_status_string_id(0, 1, false) != STR_ID_APAIXONADO_MASC) failures++;

    relations_set_affinity(0, 1, -50);
    relations_set_affinity(1, 0, -50);
    if (relations_pair_string_id(0, 1, false) != STR_ID_BRIGADOS) failures++;

    if (relations_pair_string_id_for_affinity(74, false) != STR_ID_REL_GENERICO) failures++;
    if (relations_pair_string_id_for_affinity(75, true) != STR_ID_APAIXONADO_FEM) failures++;
    if (relations_pair_string_id_for_affinity(-49, false) != STR_ID_REL_GENERICO) failures++;
    if (relations_pair_string_id_for_affinity(-50, false) != STR_ID_BRIGADOS) failures++;

    if (relations_pair_string_id3(-1, 1, false) != 0) failures++;
    if (relations_pair_string_id3(0, RELATIONS_MAX_PARTICIPANTS, false) != 0) failures++;
    if (relations_pair_string_id3(0, 0, false) != 0) failures++;
    if (relations_pair_string_id_state(NULL, 0, 1, false) != 0) failures++;

    memset(&state, 0, sizeof(state));
    state.affinity[0][1] = 75;
    if (relations_pair_string_id_state(&state, 0, 1, true) != STR_ID_APAIXONADO_FEM) failures++;
    if (relations_status_string_id_state(&state, 0, 1, false) != STR_ID_APAIXONADO_MASC) failures++;

    relations_set_affinity(0, 1, 75);
    relations_set_affinity(1, 0, 75);
    if (relations_get_pair_string_id(0, 1, false) != relations_pair_string_id(0, 1, false)) failures++;
    if (relations_pair_status_string_id(0, 1, false) != relations_pair_string_id(0, 1, false)) failures++;

    relations_reset();

    if (failures == 0) {
        printf("relations_status_selftest: PASS\n");
    } else {
        printf("relations_status_selftest: FAIL (%d)\n", failures);
    }
    return failures;
}
```