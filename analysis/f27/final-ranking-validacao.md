# frente 27 - final-ranking-validacao (beam)

TAREFA: auditar final_ranking: vencedor invalido, empate, ids fora dos slots.

---

| Bug | Cenário | Correção mínima (C) |
|---|---|---|
| IDs dos 3 finalistas não validados | `ids` com slot fora de `0..GAME_MAX_PARTICIPANTS-1` (ex.: 12) gera `winner_id` inválido | validar todos os `ids[i]` antes de copiar para `out` |
| `out` parcialmente preenchido | percentual negativo em `i>0` retorna `-1` após já ter escrito posições anteriores | validação completa em duas passagens; só depois mutar `out` |
| NaN/infinito | não aplicável: `percents` é `int`; nenhuma correção adicional | — |

```c
/* src/final_ranking.c */
#include "final_ranking.h"
#include "simulation.h"
#include "game.h"
#include <stdio.h>

#define FINAL_STR_WINNER_ANNOUNCE 64
#define FINAL_STR_FIRST           220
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
        if (ids[i] < 0 || ids[i] >= GAME_MAX_PARTICIPANTS) return -1;
        if (percents[i] < 0) return -1;
    }

    for (int i = 0; i < 3; i++) {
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
    out->line_ids[1] = (out->player_place >= 1 && out->player_place <= 3)
        ? FINAL_STR_FIRST + (out->player_place - 1)
        : FINAL_STR_ELIMINATED;
    return 0;
}

int final_ranking_build_for_current_final(FinalThreeResult *fr) {
    if (!fr) return -1;
    int finalist_ids[3];
    int count = 0;
    for (int id = 0; id < GAME_MAX_PARTICIPANTS && count < 3; id++) {
        if (simulation_eligible(id) && simulation_percent(id) >= 0)
            finalist_ids[count++] = id;
    }
    if (count != 3) return -1;
    int percents[3];
    for (int i = 0; i < 3; i++) percents[i] = simulation_percent(finalist_ids[i]);
    return final_three_resolve(finalist_ids, percents, simulation_player(), fr);
}

int final_ranking_selftest(void) {
    int failures = 0;
    FinalThreeResult r;
    int ids[3] = {10, 1, 2};
    int pc[3] = {30, 50, 20};

#define CHK(expr) do { if (!(expr)) { failures++; \
        printf("FAIL: final_ranking %s\n", #expr); } } while (0)

    CHK(final_three_resolve(ids, pc, 1, &r) == 0);
    CHK(r.ordered_ids[0] == 1 && r.ordered_percents[0] == 50);
    CHK(r.ordered_ids[1] == 10 && r.ordered_ids[2] == 2);
    CHK(r.winner_id == 1 && r.player_place == 1);
    CHK(r.line_ids[0] == 64 && r.line_ids[1] == 220);

    CHK(final_three_resolve(ids, pc, 2, &r) == 0);
    CHK(r.player_place == 3 && r.line_ids[1] == 222);

    int tids[3] = {5, 6, 7};
    int tpc[3] = {40, 40, 20};
    CHK(final_three_resolve(tids, tpc, 6, &r) == 0);
    CHK(r.ordered_ids[0] == 5 && r.ordered_ids[1] == 6);
    CHK(r.player_place == 2 && r.line_ids[1] == 221);

    CHK(final_three_resolve(ids, pc, 99, &r) == 0);
    CHK(r.player_place == 0 && r.line_ids[1] == 223);

    CHK(final_three_resolve(0, pc, 10, &r) == -1);

    int bad[3] = {1, 2, 3}, badpc[3] = {10, -1, 20};
    CHK(final_three_resolve(bad, badpc, 1, &r) == -1);

    int badids[3] = {0, 1, GAME_MAX_PARTICIPANTS};
    int goodpc[3] = {10, 20, 30};
    CHK(final_three_resolve(badids, goodpc, 0, &r) == -1);

    r.ordered_ids[0] = 700;
    r.ordered_percents[0] = 800;
    r.winner_id = 900;
    r.winner_percent = 1000;
    r.player_place = 7;
    r.line_ids[0] = 111;
    r.line_ids[1] = 222;
    CHK(final_three_resolve(bad, badpc, 0, &r) == -1);
    CHK(r.ordered_ids[0] == 700);
    CHK(r.ordered_percents[0] == 800);
    CHK(r.winner_id == 900);
    CHK(r.winner_percent == 1000);
    CHK(r.player_place == 7);
    CHK(r.line_ids[0] == 111);
    CHK(r.line_ids[1] == 222);

#undef CHK
    printf("final_ranking_selftest: %s (%d falhas)\n",
           failures ? "FAIL" : "PASS", failures);
    return failures;
}
```
