```c
/* Patch para src/main.c - substituir a funcao on_daycycle_event completa */
/* Linhas aproximadas: 85-130 */

static void on_daycycle_event(DaycycleEvent ev, int day, DayPhase phase, void *ud)
{
    (void)phase; (void)ud;
    GameState *gs = game_get_state();
    switch (ev) {
    case DAYCYCLE_EVENT_LEADER_CHALLENGE: {
        int w = prova_run(2002u + (uint32_t)g_week * 97u, !g_window_mode);
        if (w >= 0 && gs && w < gs->participant_count &&
            game_is_participant_active(w)) {
            g_leader = w;
            log_event("Dia %d: %s venceu a prova do lider",
                      day, gs->participants[w].name);
        }
        break; }

    case DAYCYCLE_EVENT_NOMINATION: {
        if (!gs || g_leader < 0) { log_event("Dia %d: sem lider p/ indicar", day); break; }

        /* 1) Lider indica quem tem menor afinidade (vivo, nao ele) */
        int leader_pick = -1, best_aff = RELATIONS_MAX_AFFINITY + 1;
        for (int i = 0; i < gs->participant_count; i++) {
            if (i == g_leader || !game_is_participant_active(i)) continue;
            int aff = relations_get_affinity(g_leader, i);
            if (aff < best_aff) { best_aff = aff; leader_pick = i; }
        }
        if (leader_pick < 0) { log_event("Dia %d: ninguem p/ indicar", day); break; }

        /* 2) Casa vota em 2 indicados adicionais (vivos, nao lider, nao indicado) */
        int house_nom[2] = {-1, -1};
        int house_count = 0;
        for (int v = 0; v < gs->participant_count && house_count < 2; v++) {
            if (v == g_leader || v == leader_pick || !game_is_participant_active(v)) continue;
            /* vota no vivo com menor afinidade (exclui lider e ja indicado) */
            int target = -1, worst = RELATIONS_MAX_AFFINITY + 1;
            for (int i = 0; i < gs->participant_count; i++) {
                if (i == g_leader || i == leader_pick || i == v || !game_is_participant_active(i)) continue;
                int aff = relations_get_affinity(v, i);
                if (aff < worst) { worst = aff; target = i; }
            }
            if (target >= 0) {
                bool dup = false;
                for (int k = 0; k < house_count; k++) if (house_nom[k] == target) { dup = true; break; }
                if (!dup) house_nom[house_count++] = target;
            }
        }
        /* Completa com vivos aleatorios se faltar */
        while (house_count < 2) {
            for (int i = 0; i < gs->participant_count && house_count < 2; i++) {
                if (i == g_leader || i == leader_pick || !game_is_participant_active(i)) continue;
                bool dup = false;
                for (int k = 0; k < house_count; k++) if (house_nom[k] == i) { dup = true; break; }
                if (!dup) house_nom[house_count++] = i;
            }
            if (house_count >= 2) break;
        }

        int nominees[3] = { leader_pick, house_nom[0], house_nom[1] };
        game_start_voting(nominees[0], nominees[1], nominees[2]);

        log_event("Dia %d: Paredao formado: %s (lider), %s, %s",
                  day,
                  gs->participants[nominees[0]].name,
                  gs->participants[nominees[1]].name,
                  gs->participants[nominees[2]].name);
        break; }

    case DAYCYCLE_EVENT_PAREDAO: {
        if (!gs || !game_is_voting_active()) { log_event("Dia %d: sem votacao ativa", day); break; }

        /* Cada vivo (exceto indicados) vota em 1 dos 3 pelo relations */
        int nominees[3];
        int nominee_count = 0;
        game_get_voting_results(NULL); /* so para pegar nominees via state */
        GameState *st = gs; /* gs->voting.nominees tem os 3 */
        for (int i = 0; i < 3; i++) nominees[i] = st->voting.nominees[i];
        nominee_count = st->voting.nominee_count;

        for (int v = 0; v < gs->participant_count; v++) {
            if (!game_is_participant_active(v)) continue;
            bool is_nom = false;
            for (int k = 0; k < nominee_count; k++) if (nominees[k] == v) { is_nom = true; break; }
            if (is_nom) continue;
            int vote_idx = relations_vote_paredao(v, nominees, nominee_count);
            if (vote_idx >= 0 && vote_idx < nominee_count) {
                game_cast_vote(v, nominees[vote_idx]);
            }
        }
        audio_event(AUDIO_EV_PAREDAO_FORMED);
        log_event("Dia %d: Votos do paredao computados", day);
        break; }

    case DAYCYCLE_EVENT_ELIMINATION: {
        if (!gs || !game_is_voting_active()) { log_event("Dia %d: sem eliminacao pendente", day); break; }

        int eliminated = game_resolve_elimination(); /* retorna id eliminado ou -1 */
        if (eliminated >= 0 && eliminated < gs->participant_count) {
            game_remove_participant(eliminated);
            log_event("Dia %d: %s eliminado", day, gs->participants[eliminated].name);
            audio_event(AUDIO_EV_ELIMINATION);
        } else {
            log_event("Dia %d: ninguem eliminado", day);
        }

        /* Avanca semana e checa fim de jogo */
        g_week++;
        int alive = game_get_alive_count();
        if (alive <= 2) {
            int winner = -1;
            for (int i = 0; i < gs->participant_count; i++)
                if (game_is_participant_active(i)) { winner = i; break; }
            if (winner >= 0)
                log_event("FIM DE JOGO: Vencedor %s (semana %d, %d vivos)",
                          gs->participants[winner].name, g_week, alive);
            g_running = false; /* encerra loop principal */
        }
        /* Novo lider na proxima semana sera definido no proximo LEADER_CHALLENGE */
        g_leader = -1;
        break; }

    default: break;
    }
}
```

**APIs usadas (ja existem nos headers):**
- `game_start_voting(int,int,int)` — inicia votacao com 3 indicados
- `game_cast_vote(int from, int to)` — registra voto
- `game_resolve_elimination(void)` — conta votos, retorna id do mais votado (eliminado)
- `game_get_voting_results(int*)` — acessa `gs->voting.nominees[]` via state
- `game_remove_participant(int)` — marca eliminado
- `game_get_alive_count(void)` — conta vivos
- `relations_get_affinity(int,int)` / `relations_vote_paredao(int,const int*,int)` — logica de voto por afinidade

**Justificativa da eliminacao:** `game_resolve_elimination` deve retornar o indicado com **mais votos** (formato BBB: publico/casa vota para *eliminar*). Se seu `game.c` implementar o contrario, inverta a logica la; o patch aqui so consome o retorno.

**Como testar headless (build BBB_SDL_STUB):**
```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
/tmp/bbb --season 2002
# Deve rodar ate log "FIM DE JOGO: Vencedor ...", sem travar na semana 1.
```

**Selftest rapido (adicionar em selftest.c se quiser automatizar):**
```c
/* testa uma semana completa headless */
int test_week_cycle(void) {
    game_start_new(); modules_init();
    daycycle_advance_to(DAYCYCLE_EVENT_LEADER_CHALLENGE); /* prova */
    daycycle_advance_to(DAYCYCLE_EVENT_NOMINATION);       /* indica + 2 votos casa */
    daycycle_advance_to(DAYCYCLE_EVENT_PAREDAO);          /* votacao */
    daycycle_advance_to(DAYCYCLE_EVENT_ELIMINATION);      /* elimina, g_week++ */
    assert(g_week == 2);
    assert(game_get_alive_count() == GAME_MAX_PARTICIPANTS - 1);
    modules_shutdown(); return 1;
}
```