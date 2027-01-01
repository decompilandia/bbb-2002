# rodada 32 - ligar-relations-votacao (nemotron)

TAREFA: ligue relations a votacao real: relations_init/reset, conversas aumentam afinidade, e a escolha de voto no paredao usa relations_vote_paredao em vez de aleatorio; indicacao do lider = menor afinidade. Entregue funcoes de integracao prontas para substituir o sorteio em run_paredao.

---

```c
/* ===== INTEGRACAO RELATIONS -> GAME (colar em game.c) ===== */

/* ---- INIT (em game_init, apos game_start_new) ---- */
if (!relations_init()) return false;

/* ---- SHUTDOWN (em game_shutdown, antes de return) ---- */
relations_shutdown();

/* ---- NEW GAME (em game_start_new, apos zerar participants) ---- */
relations_reset();

/* ---- CONVERSA (chamar quando dois participantes interagirem, ex: FSM_TALKING) ---- */
static inline void game_on_conversation(int a, int b) { relations_talk(a, b); }

/* ---- VOTACAO PAREDAO (substituir sorteio em run_paredao/game_cast_vote) ---- */
int game_cast_vote(int from_participant, int to_participant) {
    GameState *gs = game_get_state();
    if (!gs->voting.elimination_active || gs->voting.nominee_count == 0) return -1;
    int vote = relations_vote_paredao(from_participant, gs->voting.nominees, gs->voting.nominees_count);
    if (vote >= 0 && vote < gs->voting.nominee_count) {
        Participant *nom = game_get_participant(gs->voting.nominees[vote]);
        if (nom) nom->votes_received++;
        gs->voting.votes_cast++;
        return gs->voting.nominees[vote];
    }
    return -1;
}

/* ---- INDICACAO LIDER (menor afinidade com lider entre vivos) ---- */
int game_leader_nominate(int leader_id) {
    GameState *gs = game_get_state();
    int worst = -1, min_aff = RELATIONS_MAX_AFFINITY + 1;
    for (int i = 0; i < gs->participant_count; ++i) {
        Participant *p = &gs->participants[i];
        if (p->id == leader_id || p->state != PARTICIPANT_STATE_ALIVE) continue;
        int aff = relations_get_affinity(leader_id, p->id);
        if (aff < min_aff) { min_aff = aff; worst = p->id; }
    }
    return worst; /* -1 se nao houver elegivel */
}

/* ---- RESOLUCAO ELIMINACAO (usar votos ja computados) ---- */
int game_resolve_elimination(void) {
    GameState *gs = game_get_state();
    int max_votes = -1, eliminated = -1;
    for (int i = 0; i < gs->voting.nominee_count; ++i) {
        Participant *nom = game_get_participant(gs->voting.nominees[i]);
        if (nom && nom->votes_received > max_votes) {
            max_votes = nom->votes_received;
            eliminated = nom->id;
        }
    }
    if (eliminated >= 0) game_remove_participant(eliminated);
    gs->voting.elimination_active = false;
    return eliminated;
}
```
