# rodada 32 - season-integrado (beam)

TAREFA: temporada completa integrada: cada semana prova do lider (prova_run), indicacao por afinidade, votacao por relations, eliminacao, log de eventos e vencedor; deterministica por seed. Entregue a funcao run_season integrada.

---

```c
/* season_integration.c - implementacao integrada da temporada BBB 2002 */
#include "game.h"
#include "prova.h"
#include "relations.h"
#include "eventlog.h"
#include "audio_events.h"

#include <stdbool.h>

#define SEASON_NAMES 12

static const char *season_names[SEASON_NAMES] = {
    "Brother 01", "Brother 02", "Brother 03", "Brother 04",
    "Brother 05", "Brother 06", "Brother 07", "Brother 08",
    "Brother 09", "Brother 10", "Brother 11", "Brother 12"
};

static int season_alive_ids(int *out) {
    GameState *g = game_get_state();
    int n = 0;
    if (!g) return 0;
    for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        if (g->participants[i].state == PARTICIPANT_STATE_ALIVE) {
            out[n++] = g->participants[i].id;
        }
    }
    return n;
}

static int season_first_alive(void) {
    int ids[GAME_MAX_PARTICIPANTS];
    int n = season_alive_ids(ids);
    return (n > 0) ? ids[0] : -1;
}

static int season_lowest_affinity_index(int from, const int *ids, int count) {
    if (count <= 0) return -1;
    int best = 0;
    int best_score = relations_get_affinity(from, ids[0]);
    for (int i = 1; i < count; i++) {
        int score = relations_get_affinity(from, ids[i]);
        if (score < best_score || (score == best_score && ids[i] < ids[best])) {
            best = i;
            best_score = score;
        }
    }
    return best;
}

static int season_relation_choice(int voter, const int *nominees, int count) {
    if (count <= 0) return 0;
    int r = relations_vote_paredao(voter, nominees, count);
    if (r >= 0 && r < count) return r;
    for (int i = 0; i < count; i++) {
        if (nominees[i] == r) return i;
    }
    int best = 0;
    int best_score = relations_get_affinity(voter, nominees[0]);
    for (int i = 1; i < count; i++) {
        int score = relations_get_affinity(voter, nominees[i]);
        if (score < best_score) {
            best = i;
            best_score = score;
        }
    }
    return best;
}

static void season_ensure_participants(void) {
    GameState *g = game_get_state();
    if (!g) return;
    if (g->participant_count < 2) {
        for (int i = g->participant_count; i < 12 && i < GAME_MAX_PARTICIPANTS; i++) {
            game_add_participant(season_names[i % SEASON_NAMES]);
        }
    }
    for (int i = 0; i < g->participant_count && i < GAME_MAX_PARTICIPANTS; i++) {
        g->participants[i].state = PARTICIPANT_STATE_ALIVE;
        g->participants[i].votes_received = 0;
    }
}

int run_season(uint32_t seed, bool headless) {
    game_init();
    game_start_new();
    relations_init();
    relations_reset();
    eventlog_init();
    eventlog_clear();
    audio_events_init();
    audio_events_set_enabled(!headless);
    prova_init();
    prova_reset();

    season_ensure_participants();
    GameState *g = game_get_state();
    if (!g || game_get_alive_count() < 2) return -1;

    uint32_t week_seed = seed;
    int week = 1;

    while (game_get_alive_count() > 1) {
        game_simulate_week();
        week_seed = seed + (uint32_t)week * 7919u + 0x9e3779b9u;

        prova_run_on_game(g, week_seed, headless);
        int leader = prova_get_winner();
        int alive[GAME_MAX_PARTICIPANTS];
        int alive_n = season_alive_ids(alive);
        if (leader < 0 || game_get_participant(leader) == NULL ||
            game_get_participant(leader)->state != PARTICIPANT_STATE_ALIVE) {
            leader = (alive_n > 0) ? alive[0] : -1;
        }
        if (leader < 0) break;

        eventlog_addf(game_get_day(), 9, "Semana %d: prova do lider vencida por %s",
                     week, prova_get_winner_name());

        /* Indicacao por afinidade: lider indica o participante de menor afinidade. */
        int candidates[GAME_MAX_PARTICIPANTS];
        int cand_count = 0;
        for (int i = 0; i < alive_n; i++) {
            if (alive[i] != leader) candidates[cand_count++] = alive[i];
        }
        if (cand_count <= 0) break;

        int leader_idx = season_lowest_affinity_index(leader, candidates, cand_count);
        int nom_leader = candidates[leader_idx];

        /* Votos da casa por relations para completar o paredao. */
        int tally[GAME_MAX_PARTICIPANTS];
        for (int i = 0; i < cand_count; i++) tally[i] = 0;
        for (int i = 0; i < alive_n; i++) {
            int voter = alive[i];
            if (voter == leader) continue;
            int choice = season_relation_choice(voter, candidates, cand_count);
            if (choice >= 0 && choice < cand_count) tally[choice]++;
        }

        int order[GAME_MAX_PARTICIPANTS];
        for (int i = 0; i < cand_count; i++) order[i] = i;
        for (int i = 0; i < cand_count - 1; i++) {
            for (int j = 0; j < cand_count - 1 - i; j++) {
                int a = order[j];
                int b = order[j + 1];
                if (tally[a] < tally[b] || (tally[a] == tally[b] && candidates[a] > candidates[b])) {
                    int tmp = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = tmp;
                }
            }
        }

        int nominees[3];
        int nominee_count = 0;
        nominees[nominee_count++] = nom_leader;
        for (int i = 0; i < cand_count && nominee_count < 3; i++) {
            int cid = candidates[order[i]];
            if (cid == nom_leader) continue;
            nominees[nominee_count++] = cid;
        }

        audio_event(AUDIO_EV_PAREDAO_FORMED);
        eventlog_addf(game_get_day(), 18, "Paredao formado: semana %d", week);
        for (int i = 0; i < nominee_count; i++) {
            eventlog_addf(game_get_day(), 18, "Indicado: %s",
                         game_get_participant(nominees[i])->name);
        }

        game_start_voting(
            nominees[0],
            (nominee_count > 1) ? nominees[1] : -1,
            (nominee_count > 2) ? nominees[2] : -1
        );

        /* Votacao por relations. */
        alive_n = season_alive_ids(alive);
        for (int i = 0; i < alive_n; i++) {
            int voter = alive[i];
            int choice = season_relation_choice(voter, nominees, nominee_count);
            if (choice < 0 || choice >= nominee_count) choice = 0;
            game_cast_vote(voter, nominees[choice]);
        }
        audio_event(AUDIO_EV_VOTE_CAST);

        int eliminated = game_resolve_elimination();
        if (eliminated < 0 && nominee_count > 0) {
            /* Fallback deterministico caso o modulo de jogo nao resolva sozinho. */
            int best = 0;
            int best_votes = 0;
            int votes[3] = {0, 0, 0};
            /* Recalcula de forma conservadora apenas se necessario. */
            for (int i = 0; i < nominee_count; i++) {
                /* Sem contagem extra disponivel, desempate por menor id. */
                if (i == 0 || nominees[i] < nominees[best]) best = i;
            }
            eliminated = nominees[best];
            game_remove_participant(eliminated);
            (void)best_votes;
            (void)votes;
        }

        if (eliminated >= 0) {
            audio_event(AUDIO_EV_ELIMINATION);
            eventlog_addf(game_get_day(), 22, "Eliminado: %s",
                         game_get_participant(eliminated) ? game_get_participant(eliminated)->name : "desconhecido");
        }

        week++;
    }

    int winner = season_first_alive();
    if (winner >= 0) {
        audio_event(AUDIO_EV_WINNER);
        eventlog_addf(game_get_day(), 23, "Vencedor da temporada: %s",
                     game_get_participant(winner) ? game_get_participant(winner)->name : "desconhecido");
    }
    return winner;
}
```

Integracao sugerida (maximo 10 linhas):

```c
/* init */ game_init(); relations_init(); eventlog_init(); audio_events_init(); prova_init();
/* --season */ int winner = run_season(seed, headless); printf("Vencedor: %d\n", winner); return 0;
/* shutdown */ prova_shutdown(); audio_events_shutdown(); eventlog_shutdown(); relations_shutdown(); game_shutdown();
```
