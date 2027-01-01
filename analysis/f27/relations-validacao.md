# frente 27 - relations-validacao (nemotron)

TAREFA: auditar relations: ids fora dos 12 slots, auto-relacao, afinidade NaN/fora de faixa.

---

### Bugs Concretos Encontrados

| Bug | Cenário | Correção Mínima (src/relations.c) |
| :--- | :--- | :--- |
| **Auto-relação em `set_affinity`** | `relations_set_affinity(5, 5, 50)` escreve em `affinity[5][5]` e chama `try_form_alliance` (que ignora), poluindo estado diagonal. | Na linha 78, adicionar `|| a == b` na guarda: `if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;` |
| **Auto-relação em `add_affinity`** | `relations_add_affinity(5, 5, 10)` incrementa `affinity[5][5]` indevidamente. | Na linha 88, adicionar `|| a == b` na guarda: `if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;` |
| **Auto-relação em `break_alliance`** | `relations_break_alliance(5, 5)` escreve `allied[5][5] = false` (lixo na diagonal). | Na linha 158, adicionar `|| a == b` na guarda: `if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;` |
| **Buffer Overread em `vote_paredao`** | `count` grande (ex: 100) com array `nominees` pequeno (ex: 12) lê memória fora do buffer do chamador. | Na linha 100, após validações, clamp: `if (count > RELATIONS_MAX_PARTICIPANTS) count = RELATIONS_MAX_PARTICIPANTS;` |

---

### Correções Prontas para Colar (src/relations.c)

```c
/* --- relations_set_affinity (linha ~78) --- */
void relations_set_affinity(int a, int b, int value) {
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    g_relations.affinity[a][b] =
        (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    relations_try_form_alliance(a, b);
}

/* --- relations_add_affinity (linha ~88) --- */
void relations_add_affinity(int a, int b, int delta) {
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    int value = g_relations.affinity[a][b] + delta;
    g_relations.affinity[a][b] =
        (int8_t)relations_clamp(value, RELATIONS_MIN_AFFINITY, RELATIONS_MAX_AFFINITY);
    relations_try_form_alliance(a, b);
}

/* --- relations_vote_paredao (linha ~100) --- */
int relations_vote_paredao(int voter, const int *nominees, int count) {
    if (!relations_valid_id(voter) || nominees == NULL || count <= 0) return -1;
    if (count > RELATIONS_MAX_PARTICIPANTS) count = RELATIONS_MAX_PARTICIPANTS;

    int chosen = -1;
    int chosen_affinity = 0;
    bool first = true;
    /* ... resto inalterado ... */
}

/* --- relations_break_alliance (linha ~158) --- */
void relations_break_alliance(int a, int b) {
    if (!relations_valid_id(a) || !relations_valid_id(b) || a == b) return;
    g_relations.allied[a][b] = false;
    g_relations.allied[b][a] = false;
}
```

---

### Teste Headless `--selftest` (colar em src/relations.c ou test.c)

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>

static bool relations_selftest(void) {
    relations_init();

    /* 1. Auto-relação set/add não deve alterar diagonal (mantém 0) */
    relations_set_affinity(0, 0, 50);
    assert(relations_get_affinity(0, 0) == 0);
    relations_add_affinity(0, 0, 10);
    assert(relations_get_affinity(0, 0) == 0);

    /* 2. Auto-relação break_alliance não deve crashar nem afetar outros */
    relations_form_alliance(0, 1);
    assert(relations_are_allied(0, 1));
    relations_break_alliance(0, 0); /* self */
    assert(relations_are_allied(0, 1)); /* par válido intacto */
    assert(!relations_are_allied(0, 0)); /* self sempre false */

    /* 3. Vote com count > MAX_PARTICIPANTS não lê fora do buffer */
    int nominees[12] = {1,2,3,4,5,6,7,8,9,10,11,0};
    relations_set_affinity(0, 1, -100); /* 1 é o mais odiado */
    for (int i = 2; i < 12; i++) relations_set_affinity(0, i, 0);
    int vote = relations_vote_paredao(0, nominees, 100); /* count exagerado */
    assert(vote == 1); /* deve processar só primeiros 12 e escolher 1 */

    relations_shutdown();
    printf("[SELFTEST] relations: OK\n");
    return true;
}
#endif
```
