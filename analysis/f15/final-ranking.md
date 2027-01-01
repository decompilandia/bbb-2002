# frente 15 - final-ranking (beam)

TAREFA: final com 3 participantes usa strings 64, 220/221/222 (1o/2o/3o lugar). Entregue logica pura C que ordena os 3 finalistas pelos percentuais do publico e monta as linhas com os IDs certos, + selftest (inclui empate).

---

```c
/*
 * final_three: logica pura para a final com 3 participantes.
 *
 * Entrada: 3 finalistas, seus percentuais publicos e o id do jogador.
 * Saida: ranking ordenado, vencedor e os IDs de strings a exibir:
 *   linha 0 = 64  ("O Vencedor foi:")
 *   linha 1 = 220/221/222 conforme a colocacao do jogador (inferencia:
 *             se o jogador nao for finalista, usa 223)
 *
 * Empate de percentuais: desempate por ordem de entrada (sort estavel),
 * marcado como (inferencia), pois a fonte nao define desempate.
 *
 * Integracao (<= 10 linhas):
 *   int ids[3] = {a, b, c};
 *   int pc[3];
 *   for (int i = 0; i < 3; i++) pc[i] = publicvote_percent(ids[i]);
 *   FinalThreeResult fr;
 *   final_three_resolve(ids, pc, player_id, &fr);
 *   // render string fr.line_ids[0] + nome do fr.winner_id
 *   // render string fr.line_ids[1]
 */

#include <assert.h>
#include <stdio.h>

#define FINAL_STR_WINNER_ANNOUNCE 64
#define FINAL_STR_FIRST           220
#define FINAL_STR_SECOND          221
#define FINAL_STR_THIRD           222
#define FINAL_STR_ELIMINATED      223

typedef struct {
    int ordered_ids[3];
    int ordered_percents[3];
    int winner_id;
    int winner_percent;
    int player_place;   /* 1..3, ou 0 se nao for finalista */
    int line_ids[2];    /* [0]=64, [1]=220/221/222 ou 223 */
} FinalThreeResult;

/* Sort estavel decrescente por percentual (inferencia para empates). */
static void final_three_sort_desc_stable(int ids[3], int percents[3]) {
    for (int i = 1; i < 3; i++) {
        int key_id = ids[i];
        int key_pc = percents[i];
        int j = i - 1;
        while (j >= 0 && percents[j] < key_pc) {
            ids[j + 1] = ids[j];
            percents[j + 1] = percents[j];
            j--;
        }
        ids[j + 1] = key_id;
        percents[j + 1] = key_pc;
    }
}

int final_three_resolve(const int ids[3], const int percents[3],
                        int player_id, FinalThreeResult *out) {
    if (ids == 0 || percents == 0 || out == 0) {
        return -1;
    }
    for (int i = 0; i < 3; i++) {
        if (percents[i] < 0) {
            return -1;
        }
        out->ordered_ids[i] = ids[i];
        out->ordered_percents[i] = percents[i];
    }

    final_three_sort_desc_stable(out->ordered_ids, out->ordered_percents);

    out->winner_id = out->ordered_ids[0];
    out->winner_percent = out->ordered_percents[0];

    out->player_place = 0;
    for (int i = 0; i < 3; i++) {
        if (out->ordered_ids[i] == player_id) {
            out->player_place = i + 1;
            break;
        }
    }

    out->line_ids[0] = FINAL_STR_WINNER_ANNOUNCE;
    if (out->player_place >= 1 && out->player_place <= 3) {
        out->line_ids[1] = FINAL_STR_FIRST + (out->player_place - 1);
    } else {
        out->line_ids[1] = FINAL_STR_ELIMINATED; /* inferencia */
    }

    return 0;
}

static int final_three_selftest(void) {
    int ids[3] = {10, 20, 30};
    int pc[3] = {30, 50, 20};
    FinalThreeResult r;

    assert(final_three_resolve(ids, pc, 20, &r) == 0);
    assert(r.ordered_ids[0] == 20 && r.ordered_percents[0] == 50);
    assert(r.ordered_ids[1] == 10 && r.ordered_percents[1] == 30);
    assert(r.ordered_ids[2] == 30 && r.ordered_percents[2] == 20);
    assert(r.winner_id == 20);
    assert(r.winner_percent == 50);
    assert(r.player_place == 1);
    assert(r.line_ids[0] == 64);
    assert(r.line_ids[1] == 220);

    assert(final_three_resolve(ids, pc, 30, &r) == 0);
    assert(r.player_place == 3);
    assert(r.line_ids[1] == 222);

    /* empate: ordem de entrada preservada (inferencia) */
    int tids[3] = {5, 6, 7};
    int tpc[3] = {40, 40, 20};
    assert(final_three_resolve(tids, tpc, 6, &r) == 0);
    assert(r.ordered_ids[0] == 5);
    assert(r.ordered_ids[1] == 6);
    assert(r.ordered_ids[2] == 7);
    assert(r.player_place == 2);
    assert(r.line_ids[1] == 221);

    /* jogador nao finalista */
    assert(final_three_resolve(ids, pc, 99, &r) == 0);
    assert(r.player_place == 0);
    assert(r.line_ids[1] == 223);

    /* argumentos invalidos */
    assert(final_three_resolve(0, pc, 10, &r) == -1);
    int bad[3] = {1, 2, 3};
    int badpc[3] = {10, -1, 20};
    assert(final_three_resolve(bad, badpc, 1, &r) == -1);

    printf("final_three selftest: OK\n");
    return 0;
}

#ifndef BBB_FINAL_NO_MAIN
int main(void) {
    return final_three_selftest();
}
#endif
```
