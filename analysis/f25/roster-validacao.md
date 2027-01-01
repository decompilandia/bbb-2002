# frente 25 - roster-validacao (nemotron)

TAREFA: auditar roster: indice fora de faixa, nome/genero invalidos, contagem.

---

### Auditoria `roster.c`/`roster.h`

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **Índice fora da faixa em `roster_eliminated_string_id`** | `id < 0` ou `id >= 12` retorna string válida (453/454) para participante inexistente. | Adicionar guarda `if (id < 0 || id >= 12) return -1;` no início da função. |
| **Índice fora da faixa em `roster_in_love_string_id`** | `id < 0` ou `id >= 12` retorna string válida (455/456) para participante inexistente. | Adicionar guarda `if (id < 0 || id >= 12) return -1;` no início da função. |

---

### Correções em `src/roster.c` (prontas para colar)

```c
int roster_eliminated_string_id(int id) {
    if (id < 0 || id >= 12) return -1;
    return roster_is_female(id) ? 454 : 453;
}

int roster_in_love_string_id(int id) {
    if (id < 0 || id >= 12) return -1;
    return roster_is_female(id) ? 456 : 455;
}
```

---

### Teste Headless `--selftest` (colar em `src/selftest.c` ou similar)

```c
#include "roster.h"
#include <assert.h>
#include <stdio.h>

void selftest_roster(void) {
    /* Limites validos */
    assert(roster_eliminated_string_id(0) == 453); /* Masc */
    assert(roster_eliminated_string_id(5) == 453); /* Masc */
    assert(roster_eliminated_string_id(6) == 454); /* Fem */
    assert(roster_eliminated_string_id(11) == 454);/* Fem */
    assert(roster_in_love_string_id(0) == 455);
    assert(roster_in_love_string_id(6) == 456);

    /* Fora da faixa: deve retornar -1 (invalido) */
    assert(roster_eliminated_string_id(-1) == -1);
    assert(roster_eliminated_string_id(12) == -1);
    assert(roster_eliminated_string_id(100) == -1);
    assert(roster_in_love_string_id(-1) == -1);
    assert(roster_in_love_string_id(12) == -1);
    assert(roster_in_love_string_id(100) == -1);

    /* Sanidade atributos/ponteiros */
    assert(roster_get(-1) == NULL);
    assert(roster_get(12) == NULL);
    assert(roster_get(0) != NULL);
    assert(roster_attribute(-1, ATTR_CHARISMA) == 3); /* fallback */
    assert(roster_attribute(0, ATTR_COUNT) == 3);     /* attr invalido -> fallback */
    assert(roster_attribute(0, ATTR_CHARISMA) >= 0);  /* valido */

    printf("[SELFTEST] roster: OK\n");
}
```
