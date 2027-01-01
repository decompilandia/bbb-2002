Diagnóstico (código truncado, mas o ponto de falha está no fluxo `--play`/`--season`): hoje o callback `on_daycycle_event` só imprime “prova/paredão/eliminação”; a eliminação real depende de `run_paredao`, e se ele não chama a mutação de participante ativo, o paredão vira log. Além disso `--play` precisa garantir 7 dias, não apenas N ticks, e `run_season` precisa iterar até sobrar 1 ativo e imprimir vencedor. Assuma `game_eliminate_participant(int)` como mutador real (se o header usar outro nome, troque só essa chamada).

Patch pronto para colar em `src/main.c` (substitua as funções existentes; mantenha includes):

```c
/* Conta participantes ainda ativos. */
static int count_active_participants(void)
{
    GameState *gs = game_get_state();
    int n = 0;
    if (!gs) return 0;
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i)) n++;
    return n;
}

/* Um paredao real: lider indica o menos querido; casa vota por afinidade;
   o mais votado sai de verdade. Retorna id eliminado ou -1. */
static int run_paredao(void)
{
    GameState *gs = game_get_state();
    if (!gs) return -1;

    if (g_leader < 0 || g_leader >= gs->participant_count ||
        !game_is_participant_active(g_leader)) {
        g_leader = prova_run(2002u + (uint32_t)g_week * 97u, !g_window_mode);
    }
    if (g_leader < 0 || g_leader >= gs->participant_count ||
        !game_is_participant_active(g_leader))
        return -1;

    /* indicado pelo lider: menor afinidade */
    int nominated = -1, best_aff = 0; bool first = true;
    for (int i = 0; i < gs->participant_count; i++) {
        if (i == g_leader || !game_is_participant_active(i)) continue;
        int aff = relations_get_affinity(g_leader, i);
        if (first || aff < best_aff) { best_aff = aff; nominated = i; first = false; }
    }
    if (nominated < 0) return -1;

    /* votos da casa: cada ativo vota no ativo (exceto lider) de menor afinidade */
    int votes[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < gs->participant_count; i++) votes[i] = 0;

    for (int v = 0; v < gs->participant_count; v++) {
        if (v == g_leader || !game_is_participant_active(v)) continue;
        int target = -1, min_aff = 0; bool firstt = true;
        for (int i = 0; i < gs->participant_count; i++) {
            if (i == v || i == g_leader || !game_is_participant_active(i)) continue;
            int aff = relations_get_affinity(v, i);
            if (firstt || aff < min_aff) { min_aff = aff; target = i; firstt = false; }
        }
        if (target >= 0) votes[target]++;
    }

    /* mais votado (desempate: menor indice); nunca o lider */
    int eliminated = nominated, max_votes = votes[nominated];
    for (int i = 0; i < gs->participant_count; i++) {
        if (i == g_leader || !game_is_participant_active(i)) continue;
        if (votes[i] > max_votes) { max_votes = votes[i]; eliminated = i; }
    }

    game_eliminate_participant(eliminated);
    printf("[BBB] Paredao: lider=%s indicado=%s eliminado=%s (ativos=%d)\n",
           gs->participants[g_leader].name,
           gs->participants[nominated].name,
           gs->participants[eliminated].name,
           count_active_participants());
    g_leader = -1;
    return eliminated;
}

/* --play: cobre ao menos 1 semana completa, com prova/paredao/eliminacao. */
static bool run_play(int ticks)
{
    (void)ticks;
    if (!init_systems("BBB.DAT")) return false;
    modules_init();
    srand(2002u);
    seed_relations();

    GameState *gs = game_get_state();
    printf("[BBB] --play: %d participantes, semana 1\n",
           gs ? gs->participant_count : 0);

    for (int day = 1; day <= 7; day++) {
        if (gs) gs->current_day = day;
        g_week = 1;
        daily_conversations(4);

        /* prova do lider */
        on_daycycle_event(DAYCYCLE_EVENT_LEADER_CHALLENGE, day, (DayPhase)0, NULL);
        /* indicacao */
        on_daycycle_event(DAYCYCLE_EVENT_NOMINATION, day, (DayPhase)0, NULL);
        /* paredao */
        on_daycycle_event(DAYCYCLE_EVENT_PAREDAO, day, (DayPhase)0, NULL);
        int elim = run_paredao();
        /* eliminacao impressa pelo callback + prova real acima */
        on_daycycle_event(DAYCYCLE_EVENT_ELIMINATION, day, (DayPhase)0, NULL);
        if (elim >= 0)
            printf("[BBB] Dia %d: eliminacao confirmada (ativos=%d)\n",
                   day, count_active_participants());
    }

    modules_shutdown();
    shutdown_systems();
    return true;
}

/* --season: roda ate sobrar 1 vencedor, deterministico por seed. */
static bool run_season(unsigned seed)
{
    if (!init_systems("BBB.DAT")) return false;
    modules_init();
    srand(seed);
    seed_relations();

    g_week = 1;
    GameState *gs = game_get_state();
    while (count_active_participants() > 1 && g_week <= (gs ? gs->participant_count : 1)) {
        printf("[BBB] === Semana %d ===\n", g_week);
        for (int day = 1; day <= 7 && count_active_participants() > 1; day++) {
            if (gs) gs->current_day = (g_week - 1) * 7 + day;
            daily_conversations(4);

            on_daycycle_event(DAYCYCLE_EVENT_LEADER_CHALLENGE,
                              gs ? gs->current_day : day, (DayPhase)0, NULL);
            on_daycycle_event(DAYCYCLE_EVENT_NOMINATION,
                              gs ? gs->current_day : day, (DayPhase)0, NULL);
            on_daycycle_event(DAYCYCLE_EVENT_PAREDAO,
                              gs ? gs->current_day : day, (DayPhase)0, NULL);
            int elim = run_paredao();
            on_daycycle_event(DAYCYCLE_EVENT_ELIMINATION,
                              gs ? gs->current_day : day, (DayPhase)0, NULL);
            if (elim >= 0)
                printf("[BBB] Semana %d Dia %d: eliminado=%s (ativos=%d)\n",
                       g_week, day, gs->participants[elim].name,
                       count_active_participants());
        }
        g_week++;
    }

    for (int i = 0; gs && i < gs->participant_count; i++) {
        if (game_is_participant_active(i)) {
            printf("[BBB] Vencedor: %s\n", gs->participants[i].name);
            break;
        }
    }

    modules_shutdown();
    shutdown_systems();
    return true;
}
```

Como testar headless:

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
/tmp/bbb --play 700
/tmp/bbb --season 2002
```

Critérios de prova:
- `--play` deve imprimir 7 dias, com linhas `venceu a prova do lider`, `paredao formado` e `eliminacao`, além de `Paredao: ... eliminado=...`.
- `count_active_participants()` deve cair de N para N-1 na semana.
- `--season 2002` repetido deve produzir o mesmo vencedor (determinismo por `srand(seed)` e seeds fixas da prova).