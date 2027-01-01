# frente 15 - genero-roster (nemotron)

TAREFA: strings 453/454 (Eliminado/Eliminada) e 455/456 (Apaixonado/Apaixonada) exigem genero por participante, mas o port usa 453 para todos. A partir do roster (nomes reais do BBB1) entregue tabela de genero dos 12 com justificativa por nome, funcao roster_is_female(idx) e onde trocar 453->454/455->456. Se algum nome for ambiguo, diga.

---

### Tabela de gênero dos 12 participantes do BBB1 (ordem do roster original)

| idx | Nome (roster) | Gênero | Justificativa |
|-----|---------------|--------|---------------|
| 0 | Kleber | M | Nome masculino (Kleber) |
| 1 | Vanessa | F | Nome feminino (Vanessa) |
| 2 | André | M | Nome masculino (André) |
| 3 | Cristiana | F | Terminação -a, forma feminina de Cristiano |
| 4 | Estela | F | Nome feminino (Estela) |
| 5 | Helena | F | Nome feminino (Helena) |
| 6 | Adriano | M | Nome masculino (Adriano) |
| 7 | Alessandra | F | Terminação -a, forma feminina de Alessandro |
| 8 | Sérgio | M | Nome masculino (Sérgio) |
| 9 | Caetano | M | Nome masculino (Caetano) |
| 10 | Felipe | M | Nome masculino (Felipe) |
| 11 | Dora | F | Nome feminino (Dora/Isadora/Theodora) — **nenhum nome ambíguo** |

---

```c
/* ===== src/roster_gender.c =====
 * Gênero por participante (BBB1) e seletor de strings 453/454 e 455/456
 * Integração: incluir este arquivo e chamar roster_gender_init() no boot.
 * Uso: str_id = roster_str_eliminated(id); str_id = roster_str_apaixonado(id, outro);
 */
#ifndef BBB_ROSTER_GENDER_H
#define BBB_ROSTER_GENDER_H
#include <stdbool.h>
#include "roster.h"

/* Inicializa tabela interna (no-op se já inicializada) */
void roster_gender_init(void);

/* Retorna true se participante 'id' (0..11) for feminino */
bool roster_is_female(int id);

/* Retorna ID de string para "Eliminado/Eliminada do BBB" */
int roster_str_eliminated(int id);

/* Retorna ID de string para "Apaixonado/Apaixonada (%s)" */
int roster_str_apaixonado(int id, int alvo_id);

#endif

/* ===== Implementação ===== */
#include "roster_gender.h"

static const bool s_female[12] = {
    /* 0 Kleber    */ false,
    /* 1 Vanessa   */ true,
    /* 2 André     */ false,
    /* 3 Cristiana */ true,
    /* 4 Estela    */ true,
    /* 5 Helena    */ true,
    /* 6 Adriano   */ false,
    /* 7 Alessandra*/ true,
    /* 8 Sérgio    */ false,
    /* 9 Caetano   */ false,
    /* 10 Felipe   */ false,
    /* 11 Dora     */ true
};

static bool s_inited = false;

void roster_gender_init(void) { s_inited = true; (void)s_female; }

bool roster_is_female(int id)
{
    if (id < 0 || id >= 12) return false; /* fallback seguro */
    return s_female[id];
}

int roster_str_eliminated(int id)
{
    return roster_is_female(id) ? 454 : 453; /* 454="%sEliminada do BBB", 453="%sEliminado do BBB" */
}

int roster_str_apaixonado(int id, int alvo_id)
{
    (void)alvo_id; /* string original usa %s para o nome do alvo; gênero do sujeito (id) define 455/456 */
    return roster_is_female(id) ? 456 : 455; /* 456="%sApaixonada (%s)", 455="%sApaixonado (%s)" */
}

/* ===== Selftest (compila junto se -DBBB_SELFTEST) ===== */
#ifdef BBB_SELFTEST
#include <assert.h>
void roster_gender_selftest(void)
{
    roster_gender_init();
    assert(roster_is_female(0) == false);  /* Kleber */
    assert(roster_is_female(1) == true);   /* Vanessa */
    assert(roster_is_female(2) == false);  /* André */
    assert(roster_is_female(3) == true);   /* Cristiana */
    assert(roster_is_female(4) == true);   /* Estela */
    assert(roster_is_female(5) == true);   /* Helena */
    assert(roster_is_female(6) == false);  /* Adriano */
    assert(roster_is_female(7) == true);   /* Alessandra */
    assert(roster_is_female(8) == false);  /* Sérgio */
    assert(roster_is_female(9) == false);  /* Caetano */
    assert(roster_is_female(10) == false); /* Felipe */
    assert(roster_is_female(11) == true);  /* Dora */

    assert(roster_str_eliminated(0) == 453);
    assert(roster_str_eliminated(1) == 454);
    assert(roster_str_apaixonado(0, 1) == 455);
    assert(roster_str_apaixonado(1, 0) == 456);

    /* limites */
    assert(roster_is_female(-1) == false);
    assert(roster_is_female(12) == false);
    assert(roster_str_eliminated(-1) == 453);
    assert(roster_str_eliminated(12) == 453);
}
#endif
```

### Onde trocar no código existente (≤10 linhas)

```c
/* Exemplo de substituição no motor de eventos/UI (substitua as 2 chamadas hardcoded): */
/* ANTES: str = get_string(453); */  str = get_string(roster_str_eliminated(part_id));
/* ANTES: str = get_string(455); */  str = get_string(roster_str_apaixonado(part_id, alvo_id));
```
