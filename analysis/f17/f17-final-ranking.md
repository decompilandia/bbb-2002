# Relatório: Módulo `final_ranking` (BBB 2002)

## 1. API Pública Exata (do código embutido)

**Headers necessários:** `final_ranking.h`, `simulation.h`, `game.h`

**Struct exposta:**
```c
typedef struct {
    int ordered_ids[3];         /* IDs ordenados desc (maior % primeiro) */
    int ordered_percents[3];    % correspondentes */
    int winner_id;              /* ordered_ids[0] */
    int winner_percent;         /* ordered_percents[0] */
    int player_place;           /* 1..3 se player está no top3, 0 caso contrário */
    int line_ids[2];            /* [0]=STRING 64 (anúncio vencedor), [1]=220/221/222/223 */
} FinalThreeResult;
```

**Funções exportadas:**
| Assinatura | Retorno | Descrição |
|------------|---------|-----------|
| `int final_three_resolve(const int ids[3], const int percents[3], int player_id, FinalThreeResult *out)` | `0` ok, `-1` erro | Ordena 3 finalistas (stable desc), preenche `out`. `line_ids[0]=64`; `line_ids[1]=220+place-1` se player no top3, senão `223`. |
| `int final_ranking_build_for_current_final(FinalThreeResult *fr)` | `0` ok, `-1` erro | Coleta 3 elegíveis via `simulation_eligible`/`simulation_percent`, chama `final_three_resolve` com `simulation_player()`. |
| `int final_ranking_selftest(void)` | `0` PASS, `>0` falhas | Teste interno (já implementado). |

**Constantes de string (DAT original):**
- `FINAL_STR_WINNER_ANNOUNCE = 64`
- `FINAL_STR_FIRST = 220` (1º lugar)
- `FINAL_STR_ELIMINATED = 223` (fora do top3 / eliminado)

---

## 2. Onde Ligar no Jogo Real

**Arquivo alvo:** `simulation.c`  
**Função chamadora provável:** `simulation_end_game()` ou `simulation_final_screen()` (inferência: única tela pós-vencedor que mostra ranking final).  
**Contexto:** Após determinar vencedor, antes de renderizar HUD final / transição de menu.

**Ponto de inserção (inferência baseada em strings 64/220-223):**
```c
/* simulation.c - dentro de simulation_end_game() ou similar */
FinalThreeResult fr;
if (final_ranking_build_for_current_final(&fr) == 0) {
    /* fr.line_ids[0] (64) e fr.line_ids[1] (220-223) prontos para hud_draw_text / menu_show_final */
    /* fr.ordered_ids[0..2] e fr.ordered_percents[0..2] para exibição de % */
}
```
**Nenhuma outra chamada necessária** — módulo é autossuficiente e só usa `simulation_*`.

---

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

**Arquivo:** `simulation.c` (incluir `final_ranking.h` no topo)

```c
/* --- PATCH: simulation.c --- */
#include "final_ranking.h"          /* ADD */

/* Dentro de simulation_end_game() ou simulation_final_screen() */
void simulation_end_game(void)
{
    /* ... código existente até definição do vencedor ... */

    /* BEGIN PATCH */
    FinalThreeResult fr;
    if (final_ranking_build_for_current_final(&fr) == 0) {
        /* Exemplo de uso das strings originais (DAT) */
        extern const char *dat_get_string(int id);  /* já existe no projeto */
        const char *announce = dat_get_string(fr.line_ids[0]);   /* STRING 64 */
        const char *place_str  = dat_get_string(fr.line_ids[1]); /* 220/221/222/223 */

        /* Chamada real de renderização (nomes originais do projeto) */
        hud_show_final_ranking(announce, place_str,
                               fr.ordered_ids, fr.ordered_percents, 3);
    }
    /* END PATCH */

    /* ... resto da transição para menu ... */
}
```
*Não quebra `-DBBB_SDL_STUB` — apenas chama API existente (`dat_get_string`, `hud_show_final_ranking`).*

---

## 4. Asserts de Selftest Nomeados (para provar a ligação)

Adicionar em `final_ranking.c` (ou arquivo de teste dedicado) e compilar **sem** `-DBBB_SDL_STUB`:

```c
/* final_ranking_selftest_asserts.c */
#include "final_ranking.h"
#include <assert.h>

static void assert_final_ranking_linkage(void)
{
    FinalThreeResult r;
    int ids[3] = {10, 20, 30};
    int pc[3]  = {30, 50, 20};

    /* Teste 1: player em 1º */
    assert(final_three_resolve(ids, pc, 20, &r) == 0);
    assert(r.winner_id == 20);
    assert(r.player_place == 1);
    assert(r.line_ids[0] == 64);
    assert(r.line_ids[1] == 220);           /* STRING 220 = 1º lugar */

    /* Teste 2: player em 3º */
    assert(final_three_resolve(ids, pc, 30, &r) == 0);
    assert(r.player_place == 3);
    assert(r.line_ids[1] == 222);           /* STRING 222 = 3º lugar */

    /* Teste 3: empate preserva ordem de entrada (inferência) */
    int tids[3] = {5, 6, 7};
    int tpc[3]  = {40, 40, 20};
    assert(final_three_resolve(tids, tpc, 6, &r) == 0);
    assert(r.ordered_ids[0] == 5 && r.ordered_ids[1] == 6);
    assert(r.player_place == 2);
    assert(r.line_ids[1] == 221);           /* STRING 221 = 2º lugar */

    /* Teste 4: player fora do top3 */
    assert(final_three_resolve(ids, pc, 99, &r) == 0);
    assert(r.player_place == 0);
    assert(r.line_ids[1] == 223);           /* STRING 223 = ELIMINADO */

    /* Teste 5: validação de ponteiros/valores inválidos */
    assert(final_three_resolve(NULL, pc, 10, &r) == -1);
    assert(final_three_resolve(ids, NULL, 10, &r) == -1);
    assert(final_three_resolve(ids, pc, 10, NULL) == -1);
    int badpc[3] = {10, -1, 20};
    assert(final_three_resolve(ids, badpc, 10, &r) == -1);
}
```
**Execução:** chamar `assert_final_ranking_linkage()` no `main` de teste ou no `final_ranking_selftest` existente. Falha de `assert` = ligação quebrada.