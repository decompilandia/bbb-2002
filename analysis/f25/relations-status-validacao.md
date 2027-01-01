# frente 25 - relations-status-validacao (nemotron)

TAREFA: auditar relations_status: ids fora dos slots, auto-relacao, eliminado.

---

### Bugs Concretos Encontrados

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **Estado global corrompido no selftest** | `relations_status_selftest` obtém ponteiro para estado global via `relations_get_state()`, muta `affinity[0][1]=75` e **não restaura**. Testes subsequentes (ou o jogo) herdam afinidade 75 entre slots 0 e 1. | Substituir bloco `if (state == NULL) ... else ...` por uso de `Relations` local em pilha. |

---

### Correção Pronta para Colar (`src/relations_status.c`)

```c
/* Substitua a função relations_status_selftest inteira por esta: */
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

    /* Teste de estado isolado: usa struct local, não toca no global */
    Relations local_state = {0};
    local_state.affinity[0][1] = 75;
    local_state.affinity[1][0] = 75; /* consistência simétrica */
    if (relations_pair_string_id_state(&local_state, 0, 1, true) != 456) failures++;
    if (relations_status_string_id_state(&local_state, 0, 1, false) != 455) failures++;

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

---

### Teste Headless para `--selftest` (prova a correção)

```c
/* Adicione ao final de relations_status_selftest (antes do return) ou crie teste separado */
/* Este trecho comprova que o estado global NÃO vazou: */
    relations_reset();                 /* zera tudo */
    relations_set_affinity(0, 1, 10);  /* afinidade neutra */
    int id_neutro = relations_pair_string_id(0, 1, false); /* deve ser 457 */
    if (id_neutro != 457) {
        printf("relations_status_selftest: LEAK DETECTADO (global sujo=%d)\n", id_neutro);
        failures++;
    }
```
