```c
/* ===== src/final_ranking.c ===== */
/* Integracao do ranking da final (3 participantes) com simulation/paredao_screen.
 * Cole em src/final_ranking.c e adicione ao build. Inclua final_ranking.h onde precisar. */

#include "final_ranking.h"
#include "simulation.h"
#include <assert.h>
#include <string.h>

#define FINAL_STR_WINNER_ANNOUNCE 64
#define FINAL_STR_FIRST           220
#define FINAL_STR_SECOND          221
#define FINAL_STR_THIRD           222
#define FINAL_STR_ELIMINATED      223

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
    if (!ids || !percents || !out) return -1;
    for (int i = 0; i < 3; i++) {
        if (percents[i] < 0) return -1;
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
        out->line_ids[1] = FINAL_STR_ELIMINATED; /* (inferencia) */
    }
    return 0;
}

/* Chama quando simulation_screen() == SIM_WINNER ou SIM_RESULT final.
 * Preenche fr com IDs de strings para render (line_ids[0]=64, line_ids[1]=220/221/222/223).
 * Retorna 0 em sucesso, -1 se nao houver 3 finalistas validos. */
int final_ranking_build_for_current_final(FinalThreeResult *fr) {
    if (!fr) return -1;
    int player_id = simulation_player();
    int finalist_ids[3];
    int count = 0;
    for (int id = 0; id < 100 && count < 3; id++) { /* (inferencia) limite suposto de participantes */
        if (simulation_eligible(id) && simulation_percent(id) >= 0) {
            finalist_ids[count++] = id;
        }
    }
    if (count != 3) return -1;
    int percents[3];
    for (int i = 0; i < 3; i++) percents[i] = simulation_percent(finalist_ids[i]);
    return final_three_resolve(finalist_ids, percents, player_id, fr);
}

int final_ranking_selftest(void) {
    int failures = 0;
    FinalThreeResult r;
    int ids[3] = {10, 20, 30};
    int pc[3] = {30, 50, 20};
    #define CHK(expr) do { if (!(expr)) { failures++; printf("FAIL: %s\n", #expr); } } while(0)
    CHK(final_three_resolve(ids, pc, 20, &r) == 0);
    CHK(r.ordered_ids[0] == 20 && r.ordered_percents[0] == 50);
    CHK(r.ordered_ids[1] == 10 && r.ordered_percents[1] == 30);
    CHK(r.ordered_ids[2] == 30 && r.ordered_percents[2] == 20);
    CHK(r.winner_id == 20);
    CHK(r.player_place == 1);
    CHK(r.line_ids[0] == 64 && r.line_ids[1] == 220);
    CHK(final_three_resolve(ids, pc, 30, &r) == 0);
    CHK(r.player_place == 3 && r.line_ids[1] == 222);
    /* empate: ordem de entrada preservada (inferencia) */
    int tids[3] = {5, 6, 7};
    int tpc[3] = {40, 40, 20};
    CHK(final_three_resolve(tids, tpc, 6, &r) == 0);
    CHK(r.ordered_ids[0] == 5 && r.ordered_ids[1] == 6 && r.ordered_ids[2] == 7);
    CHK(r.player_place == 2 && r.line_ids[1] == 221);
    /* jogador nao finalista */
    CHK(final_three_resolve(ids, pc, 99, &r) == 0);
    CHK(r.player_place == 0 && r.line_ids[1] == 223);
    /* args invalidos */
    CHK(final_three_resolve(0, pc, 10, &r) == -1);
    int bad[3] = {1,2,3}, badpc[3] = {10,-1,20};
    CHK(final_three_resolve(bad, badpc, 1, &r) == -1);
    printf("final_ranking_selftest: %s (%d falhas)\n", failures ? "FAIL" : "PASS", failures);
    return failures;
}
```

```c
/* ===== src/final_ranking.h ===== */
#ifndef BBB_FINAL_RANKING_H
#define BBB_FINAL_RANKING_H

typedef struct {
    int ordered_ids[3];
    int ordered_percents[3];
    int winner_id;
    int winner_percent;
    int player_place;   /* 1..3, ou 0 se nao finalista */
    int line_ids[2];    /* [0]=64 ("O Vencedor foi:"), [1]=220/221/222/223 */
} FinalThreeResult;

int final_three_resolve(const int ids[3], const int percents[3],
                        int player_id, FinalThreeResult *out);
int final_ranking_build_for_current_final(FinalThreeResult *fr);
int final_ranking_selftest(void);

#endif
```

**Onde colar (≤10 linhas):**
1. Crie `src/final_ranking.c` e `src/final_ranking.h` com o código acima.
2. Em `src/simulation.c`, no handler de `SIM_WINNER`/`SIM_RESULT` final, adicione:
   ```c
   FinalThreeResult fr;
   if (final_ranking_build_for_current_final(&fr) == 0) {
       /* render string fr.line_ids[0] + nome(fr.winner_id) */
       /* render string fr.line_ids[1] */
   }
   ```
3. Adicione `final_ranking.c` ao build (já coberto pelo `src/*.c`).
4. Para testar: `gcc -DBBB_SDL_STUB -DBBB_FINAL_NO_MAIN=0 src/final_ranking.c -o /tmp/fr_test -lm -ldl && /tmp/fr_test`