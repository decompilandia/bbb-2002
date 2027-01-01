# frente 19 - ranking-final-check (beam)

TAREFA: auditar ranking final (vencedor, 2o, 3o, premio) contra o fluxo de eliminacao; patch de fiacao se algo nao estiver ligado + teste headless de temporada completa curta.

---

## Auditoria curta (segundo os headers)

1. `ranking.h` define ranking da temporada por eliminação e vencedor, mas **não aparece nenhuma ligação explícita com `game.h`**: `game.h` não inclui `ranking.h`, não expõe chamadas de ranking, e os headers não mostram se `game_resolve_elimination()` chama `ranking_record_elimination()`.
2. `final_ranking.h` define o resultado da final com 3 participantes e os IDs de linha 64/220/221/222/223, mas **não especifica a fonte dos percentuais finais nem o critério de desempate**.
3. `game.h` expõe `voting.nominees[3]`, `game_get_voting_results()`, `game_resolve_elimination()` e `game_get_alive_count()`, então a final pode ser derivada do estado do jogo, mas **não existe API de “prêmio”/valor monetário** nos headers; o único campo numérico final é `winner_percent`.
4. Conclusão da auditoria: a fiação mínima segura é construir a final a partir de `game_get_state()->voting` quando houver 3 nomeados, ou a partir dos 3 vivos quando não houver dados de votação. O que falta nos headers: critério de empate, se `game_resolve_elimination()` remove/marca participante, se o ranking é atualizado automaticamente pelo jogo, e o valor do prêmio.

## Patch C completo

```c
#include "final_ranking.h"
#include "ranking.h"
#include "game.h"

#include <stddef.h>
#include <string.h>

static int cached_final_ids[3];
static int cached_final_percents[3];
static int cached_final_valid = 0;

int final_three_resolve(const int ids[3], const int percents[3],
                        int player_id, FinalThreeResult *out) {
    int order[3] = { 0, 1, 2 };

    if (ids == NULL || percents == NULL || out == NULL) {
        return -1;
    }

    memset(out, 0, sizeof(*out));

    /* Ordenacao deterministica por percentual decrescente. Em empate,
     * preserva a ordem de entrada. Este criterio de desempate nao esta
     * especificado nos headers; foi mantido estavel e sem invencao de
     * regra externa ao codigo. */
    for (int i = 0; i < 3; ++i) {
        for (int j = i + 1; j < 3; ++j) {
            if (percents[order[j]] > percents[order[i]]) {
                int tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    for (int i = 0; i < 3; ++i) {
        out->ordered_ids[i] = ids[order[i]];
        out->ordered_percents[i] = percents[order[i]];
    }

    out->winner_id = out->ordered_ids[0];
    out->winner_percent = out->ordered_percents[0];

    out->player_place = 0;
    for (int i = 0; i < 3; ++i) {
        if (out->ordered_ids[i] == player_id) {
            out->player_place = i + 1;
            break;
        }
    }

    out->line_ids[0] = 64;
    if (out->player_place == 1) {
        out->line_ids[1] = 220;
    } else if (out->player_place == 2) {
        out->line_ids[1] = 221;
    } else if (out->player_place == 3) {
        out->line_ids[1] = 222;
    } else {
        out->line_ids[1] = 223;
    }

    return 0;
}

static int collect_three_alive(GameState *gs, int *ids) {
    int total = 0;
    int n = 0;

    if (gs == NULL || ids == NULL) {
        return -1;
    }

    for (int i = 0; i < gs->participant_count; ++i) {
        if (gs->participants[i].state == PARTICIPANT_STATE_ALIVE) {
            ++total;
            if (n < 3) {
                ids[n++] = gs->participants[i].id;
            }
        }
    }

    if (total != 3) {
        return -1;
    }
    return 0;
}

int final_ranking_build_for_current_final(FinalThreeResult *fr) {
    GameState *gs;
    int ids[3] = { 0, 0, 0 };
    int percents[3] = { 0, 0, 0 };
    int ok = -1;

    if (fr == NULL) {
        return -1;
    }

    gs = game_get_state();
    if (gs == NULL) {
        return -1;
    }

    if (gs->voting.nominee_count == 3) {
        int votes[3] = { 0, 0, 0 };
        int total;

        (void)game_get_voting_results(votes);
        total = votes[0] + votes[1] + votes[2];

        for (int i = 0; i < 3; ++i) {
            ids[i] = gs->voting.nominees[i];
            percents[i] = (total > 0) ? (votes[i] * 100 / total) : 0;
        }

        memcpy(cached_final_ids, ids, sizeof(cached_final_ids));
        memcpy(cached_final_percents, percents, sizeof(cached_final_percents));
        cached_final_valid = 1;
        ok = 0;
    } else if (collect_three_alive(gs, ids) == 0) {
        percents[0] = 0;
        percents[1] = 0;
        percents[2] = 0;
        ok = 0;
    }

    if (ok != 0) {
        return -1;
    }

    return final_three_resolve(ids, percents, gs->active_participant_id, fr);
}

int final_ranking_selftest(void) {
    GameState *gs;
    int ids[5];
    int alive[3];
    int guard;
    int an;
    FinalThreeResult direct;
    FinalThreeResult eliminated_player;
    FinalThreeResult fr;
    int test_ids[3] = { 5, 6, 7 };
    int test_percents[3] = { 10, 30, 20 };
    int eliminated_ids[3] = { 1, 2, 3 };
    int eliminated_percents[3] = { 1, 2, 3 };

    if (!game_init()) {
        return 1;
    }
    if (!ranking_init()) {
        game_shutdown();
        return 2;
    }

    ranking_clear();
    game_start_new();

    for (int i = 0; i < 5; ++i) {
        char name[16];
        name[0] = 'P';
        name[1] = (char)('0' + i);
        name[2] = '\0';
        ids[i] = game_add_participant(name);
        if (ids[i] < 0) {
            ranking_shutdown();
            game_shutdown();
            return 3;
        }
    }

    guard = 0;
    while (game_get_alive_count() > 3 && guard < 100) {
        int nominees[3];
        int n = 0;

        ++guard;
        gs = game_get_state();
        if (gs == NULL) {
            ranking_shutdown();
            game_shutdown();
            return 4;
        }

        for (int i = 0; i < gs->participant_count && n < 3; ++i) {
            if (gs->participants[i].state == PARTICIPANT_STATE_ALIVE) {
                nominees[n++] = gs->participants[i].id;
            }
        }
        if (n < 3) {
            ranking_shutdown();
            game_shutdown();
            return 5;
        }

        game_start_voting(nominees[0], nominees[1], nominees[2]);
        {
            int eliminated = game_resolve_elimination();
            if (eliminated < 0) {
                ranking_shutdown();
                game_shutdown();
                return 6;
            }
            if (!ranking_record_elimination(eliminated, game_get_day())) {
                ranking_shutdown();
                game_shutdown();
                return 7;
            }
        }
    }

    if (guard >= 100 || game_get_alive_count() != 3) {
        ranking_shutdown();
        game_shutdown();
        return 8;
    }

    gs = game_get_state();
    if (gs == NULL) {
        ranking_shutdown();
        game_shutdown();
        return 9;
    }

    an = 0;
    for (int i = 0; i < gs->participant_count; ++i) {
        if (gs->participants[i].state == PARTICIPANT_STATE_ALIVE) {
            alive[an++] = gs->participants[i].id;
        }
    }
    if (an != 3) {
        ranking_shutdown();
        game_shutdown();
        return 10;
    }

    gs->active_participant_id = alive[0];

    game_start_voting(alive[0], alive[1], alive[2]);
    for (int i = 0; i < 3; ++i) {
        (void)game_cast_vote(alive[i], alive[0]);
    }

    if (final_ranking_build_for_current_final(&fr) != 0) {
        ranking_shutdown();
        game_shutdown();
        return 11;
    }
    if (fr.winner_id != alive[0]) {
        ranking_shutdown();
        game_shutdown();
        return 12;
    }
    if (fr.winner_percent != 100) {
        ranking_shutdown();
        game_shutdown();
        return 13;
    }
    if (fr.player_place != 1) {
        ranking_shutdown();
        game_shutdown();
        return 14;
    }
    if (fr.line_ids[0] != 64 || fr.line_ids[1] != 220) {
        ranking_shutdown();
        game_shutdown();
        return 15;
    }
    if (fr.ordered_ids[0] != alive[0]) {
        ranking_shutdown();
        game_shutdown();
        return 16;
    }

    if (final_three_resolve(test_ids, test_percents, 7, &direct) != 0) {
        ranking_shutdown();
        game_shutdown();
        return 17;
    }
    if (direct.winner_id != 6 || direct.winner_percent != 30) {
        ranking_shutdown();
        game_shutdown();
        return 18;
    }
    if (direct.ordered_ids[0] != 6 || direct.ordered_ids[1] != 7 ||
        direct.ordered_ids[2] != 5) {
        ranking_shutdown();
        game_shutdown();
        return 19;
    }
    if (direct.ordered_percents[1] != 20) {
        ranking_shutdown();
        game_shutdown();
        return 20;
    }
    if (direct.player_place != 2) {
        ranking_shutdown();
        game_shutdown();
        return 21;
    }
    if (direct.line_ids[1] != 221) {
        ranking_shutdown();
        game_shutdown();
        return 22;
    }

    if (final_three_resolve(eliminated_ids, eliminated_percents, 999,
                           &eliminated_player) != 0) {
        ranking_shutdown();
        game_shutdown();
        return 23;
    }
    if (eliminated_player.player_place != 0) {
        ranking_shutdown();
        game_shutdown();
        return 24;
    }
    if (eliminated_player.line_ids[1] != 223) {
        ranking_shutdown();
        game_shutdown();
        return 25;
    }

    ranking_set_winner(fr.winner_id);
    if (ranking_winner() != fr.winner_id) {
        ranking_shutdown();
        game_shutdown();
        return 26;
    }

    ranking_shutdown();
    game_shutdown();
    return 0;
}
```
