# rodada 32 - ligar-audio-eventos (nemotron)

TAREFA: ligue audio_events: init/shutdown, audio_event() em clique, troca de dia/fase, paredao formado, eliminacao, voto e vencedor; volume vindo da config. Entregue trecho completo com os pontos de chamada.

---

```c
/* ===== main.c - INIT (após config_load e sound_init) ===== */
    audio_events_init();
    audio_events_set_volume(cfg.volume);
    audio_events_set_enabled(true);

/* ===== main.c - EVENT HANDLER (dentro de handle_event, caso SDL_MOUSEBUTTONDOWN) ===== */
    if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT)
        audio_event(AUDIO_EV_CLICK);

/* ===== main.c - UPDATE (após game_update, detectar mudanças de dia/fase) ===== */
    static int last_day = -1, last_phase = -1;
    GameState *gs = game_get_state();
    if (gs->current_day != last_day) { audio_event(AUDIO_EV_DAY_CHANGE); last_day = gs->current_day; }
    if (gs->current_phase != last_phase) { audio_event(AUDIO_EV_PHASE_CHANGE); last_phase = gs->current_phase; }
    if (gs->voting.elimination_active && gs->voting.votes_cast == 1) audio_event(AUDIO_EV_PAREDAO_FORMED);
    if (gs->voting.elimination_active && gs->voting.votes_cast > 1) audio_event(AUDIO_EV_VOTE_CAST);
    if (gs->voting.elimination_active && gs->voting.votes_cast == gs->voting.nominee_count) audio_event(AUDIO_EV_ELIMINATION);
    if (game_get_alive_count() == 1) audio_event(AUDIO_EV_WINNER);

/* ===== main.c - SHUTDOWN (antes de sound_shutdown) ===== */
    audio_events_shutdown();
```
