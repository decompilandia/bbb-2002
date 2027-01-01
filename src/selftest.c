#include "selftest.h"
#include "game.h"
#include "fsm.h"
#include "save.h"
#include "relations.h"
#include "prova.h"
#include "walk.h"
#include "config.h"
#include "eventlog.h"
#include "daycycle.h"
#include "simulation.h"
#include "autonomy.h"
#include <math.h>
#include "object.h"
#include "diary.h"
#include "rooms.h"
#include "party.h"
#include "angel.h"
#include "shop.h"
#include "bigfone.h"
#include "ranking.h"
#include "publicvote.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int g_tests_passed = 0;
static int g_tests_failed = 0;

static void test_assert(int cond, const char *stage) {
    if (cond) {
        printf("PASS: %s\n", stage);
        g_tests_passed++;
    } else {
        printf("FAIL: %s\n", stage);
        g_tests_failed++;
    }
}

static void compare_game_state(const GameState *a, const GameState *b, const char *stage) {
    int eq = 1;
    if (a->current_day != b->current_day) eq = 0;
    if (a->current_phase != b->current_phase) eq = 0;
    if (a->day_tick != b->day_tick) eq = 0;
    if (a->participant_count != b->participant_count) eq = 0;
    if (a->active_participant_id != b->active_participant_id) eq = 0;
    if (a->voting.nominee_count != b->voting.nominee_count) eq = 0;
    if (a->voting.votes_cast != b->voting.votes_cast) eq = 0;
    if (a->voting.elimination_active != b->voting.elimination_active) eq = 0;
    if (a->game_flags != b->game_flags) eq = 0;
    if (a->paused != b->paused) eq = 0;
    for (int i = 0; i < a->voting.nominee_count; i++) {
        if (a->voting.nominees[i] != b->voting.nominees[i]) eq = 0;
    }
    for (int i = 0; i < a->participant_count; i++) {
        if (strcmp(a->participants[i].name, b->participants[i].name) != 0) eq = 0;
        if (a->participants[i].state != b->participants[i].state) eq = 0;
        if (a->participants[i].room_id != b->participants[i].room_id) eq = 0;
        if (a->participants[i].x != b->participants[i].x) eq = 0;
        if (a->participants[i].y != b->participants[i].y) eq = 0;
        if (a->participants[i].flags != b->participants[i].flags) eq = 0;
        if (a->participants[i].days_in_game != b->participants[i].days_in_game) eq = 0;
        if (a->participants[i].votes_received != b->participants[i].votes_received) eq = 0;
        if (a->participants[i].stamina != b->participants[i].stamina) eq = 0;
        if (a->participants[i].social != b->participants[i].social) eq = 0;
    }
    test_assert(eq, stage);
}

int selftest_run(void) {
    char save_path[512];
    static GameState before_copy;
    GameState *state_before = &before_copy;
    GameState *state_after = NULL;

    printf("=== BBB 2002 Self-Test Start ===\n");

    /* 1. Initialize subsystems */
    test_assert(game_init(), "game_init");
    test_assert(fsm_init(), "fsm_init");

    /* 2. Start new game */
    game_start_new();
    int alive0 = game_get_alive_count();
    test_assert(alive0 > 0, "temporada inicia com participantes");

    /* 3. Add participants (need at least 3 for paredão) */
    int ids[4];
    ids[0] = game_add_participant("Alice");
    ids[1] = game_add_participant("Bruno");
    ids[2] = game_add_participant("Carla");
    ids[3] = game_add_participant("Diego");
    test_assert(game_get_alive_count() >= alive0, "add participants nao reduz vivos");
    int alive_before_elim = game_get_alive_count();

    /* 4. Run 700 ticks headless */
    fsm_run_simulation(700);
    test_assert(game_get_day() > 0, "day advanced after 700 ticks");

    /* 5. Force paredão voting (pick first 3 alive) */
    game_start_voting(ids[0], ids[1], ids[2]);
    test_assert(game_is_voting_active(), "voting active after start_voting");

    /* 6. Cast votes: each alive votes for first nominee */
    for (int i = 0; i < 4; i++) {
        game_cast_vote(ids[i], ids[0]);
    }
    test_assert(game_get_voting_results(NULL) >= 0, "voting results accessible");

    /* 7. Resolve elimination */
    int eliminated = game_resolve_elimination();
    test_assert(eliminated == ids[0], "correct participant eliminated");
    test_assert(game_get_alive_count() == alive_before_elim - 1, "alive count after elimination");

    /* 8. Save game */
    Save_MakeFilename(save_path, sizeof(save_path), ".");
    test_assert(Save_Save(save_path) == 1, "save game");

    /* Capture state before load */
    before_copy = *game_get_state();   /* copia real, nao ponteiro */

    /* 9. Shutdown and re-init to simulate fresh load */
    fsm_shutdown();
    game_shutdown();
    test_assert(game_init(), "game_init after shutdown");
    test_assert(fsm_init(), "fsm_init after shutdown");

    /* 10. Load game */
    test_assert(Save_Load(save_path) == 1, "load game");

    /* 11. Compare state */
    state_after = game_get_state();
    compare_game_state(state_before, state_after, "save/load state equality");

    /* 12. Rodada 32: modulos ligados (relations/prova/walk/config/
     * eventlog/daycycle) */
    test_assert(relations_init(), "relations_init");
    relations_set_affinity(0, 1, -50);
    relations_set_affinity(0, 2, 50);
    {
        int nom[2] = {1, 2};
        test_assert(relations_vote_paredao(0, nom, 2) == 1,
                    "relations vota no menos querido");
    }
    relations_conversation(0, 1, 10);
    test_assert(relations_get_affinity(0, 1) > -50,
                "conversa sobe afinidade");
    {
        /* Apos save/load os ids podem nao ser o indice: conferir pelo id. */
        GameState *gs = game_get_state();
        int lider = prova_run(123u, true), lider_vivo = 0;
        for (int i = 0; i < gs->participant_count; i++)
            if (gs->participants[i].id == lider &&
                gs->participants[i].state != PARTICIPANT_STATE_ELIMINATED)
                lider_vivo = 1;
        test_assert(lider >= 0 && lider_vivo, "prova retorna lider vivo");
    }
    {
        GameState *gs = game_get_state();
        int w = -1;
        for (int i = 0; i < gs->participant_count; i++)
            if (gs->participants[i].state != PARTICIPANT_STATE_ELIMINATED) {
                w = i; break;
            }
        test_assert(w >= 0, "ha participante vivo para walk");
        if (w >= 0) {
            gs->paused = false;
            gs->participants[w].x = 100; gs->participants[w].y = 100;
            gs->participants[w].state = PARTICIPANT_STATE_ALIVE;
            walk_order(w, 300, 100);
            for (int i = 0; i < 100; i++) walk_update(0.1f);
            test_assert(gs->participants[w].x > 250, "walk anda ate o alvo");
            test_assert(game_is_participant_active(w),
                        "andando continua vivo na contagem");
        }
    }
    {
        Config c, d;
        config_defaults(&c); c.volume = 42; c.game_speed = 3;
        test_assert(config_save(&c, "/tmp/bbb-test.cfg"), "config_save");
        test_assert(config_load(&d, "/tmp/bbb-test.cfg") &&
                    d.volume == 42 && d.game_speed == 3,
                    "config roundtrip");
    }
    test_assert(eventlog_init(), "eventlog_init");
    eventlog_add(1, 12, "teste rodada 32");
    test_assert(eventlog_count() >= 1, "eventlog registra evento");
    eventlog_shutdown();
    {
        int dia0 = game_get_day();
        daycycle_init();
        daycycle_update(300.0f);   /* > 1 dia de 240s */
        test_assert(game_get_day() > dia0, "daycycle avanca o dia");
        daycycle_shutdown();
    }
    relations_shutdown();

    /* 13. Rodada 34: personality roundtrip + bloco de save com tamanho real */
    {
        Object obj = {7, 0, 0, 0x1234u};
        object_set_personality(&obj, PERSONALITY_WITCH);
        test_assert(object_get_personality(&obj) == PERSONALITY_WITCH &&
                    (obj.flags & 0xffffffu) == 0x1234u,
                    "personality roundtrip preserva flags baixas");
        object_set_personality(&obj, PERSONALITY_COUNT);
        test_assert(object_get_personality(&obj) == PERSONALITY_NONE,
                    "personality invalida vira NONE");
    }
    {
        int bloco[8], lido[8];
        bloco[0] = (int)sizeof(bloco);
        for (int i = 1; i < 8; i++) bloco[i] = i * 111;
        FILE *fp = tmpfile();
        int ok = fp && Save_WriteBlockA(bloco, fp) == 1;
        if (fp) { rewind(fp); ok = ok && Save_ReadBlockA(lido, fp) == 1; }
        test_assert(ok && memcmp(bloco, lido, sizeof(bloco)) == 0,
                    "save bloco A roundtrip tamanho real");
        int invalido[2] = {0, 1};
        test_assert(fp && Save_WriteBlockB(invalido, fp) == 0,
                    "save bloco tamanho invalido rejeitado");
        if (fp) fclose(fp);
    }

    /* 14. Rodada 40: diario/comodos/festa/anjo/mercado/bigfone/ranking/voto publico */
    test_assert(diary_init() && diary_add(1, 3, 20, 50, "confissao um") &&
                diary_add(2, 3, 21, -20, "confissao dois") &&
                diary_add(1, 4, 9, 999, "confissao tres") &&
                diary_count() == 3 && diary_count_for(1) == 2 &&
                diary_last_for(1) && diary_last_for(1)->mood == 100 &&
                diary_get(0) && diary_get(0)->participant_id == 1 &&
                !diary_add(1, 4, 9, 0, NULL) && diary_dump("/tmp/bbb-diary.txt"),
                "diary add/count/last/dump");
    diary_shutdown();
    {
        const RoomInfo *q = rooms_get(ROOM_QUARTO);
        int ok = rooms_count() == ROOM_COUNT && q && q->w >= 40 &&
                 rooms_name(ROOM_CONFESSIONARIO) != NULL &&
                 rooms_name(ROOM_NONE) == NULL &&
                 rooms_at_point(-100, -100) == ROOM_NONE &&
                 q && rooms_at_point(q->x + q->w / 2, q->y + q->h / 2) == ROOM_QUARTO;
        for (int i = 0; i < ROOM_COUNT && ok; i++) {
            const RoomInfo *a = rooms_get((RoomId)i);
            if (!a || a->x < 0 || a->y < 0 || a->x + a->w > 640 ||
                a->y + a->h > 480 || a->capacity <= 0) ok = 0;
            for (int j = i + 1; j < ROOM_COUNT && ok; j++) {
                const RoomInfo *b = rooms_get((RoomId)j);
                if (a->x < b->x + b->w && b->x < a->x + a->w &&
                    a->y < b->y + b->h && b->y < a->y + a->h) ok = 0;
            }
        }
        test_assert(ok, "rooms retangulos validos sem overlap");
    }
    test_assert(party_init() && party_start(5, 1) && party_is_active() &&
                party_add_guest(1) && party_add_guest(2) &&
                !party_add_guest(1) && party_guest_count() == 2 &&
                party_fun_bonus(1) > 0.0f && party_fun_bonus(9) == 0.0f &&
                party_theme_name(0) != NULL && party_theme_name(99) == NULL,
                "party festa/convidados/bonus");
    party_end();
    test_assert(!party_is_active() && party_get_day() == -1,
                "party encerra");
    party_shutdown();
    test_assert(angel_init() && angel_grant(3, 6) &&
                angel_get_holder() == 3 && angel_has_immunity(3) &&
                !angel_use_immunity(4) && angel_use_immunity(3) &&
                !angel_has_immunity(3) && angel_is_used() &&
                !angel_use_immunity(3),
                "angel imunidade uso unico");
    angel_shutdown();
    {
        float fome = 0.0f;
        int preco = shop_item_price(0);
        test_assert(shop_init(10) && shop_item_count() >= 6 && preco > 0 &&
                    shop_item_name(0) != NULL && shop_item_name(99) == NULL &&
                    shop_buy(0) && shop_balance() == 10 - preco &&
                    shop_inventory(0) == 1 && shop_consume(0, &fome) &&
                    fome > 0.0f && shop_inventory(0) == 0 &&
                    shop_earn(5) && !shop_earn(0),
                    "shop compra/consome/estalecas");
        shop_init(0);
        test_assert(!shop_buy(0) && shop_balance() == 0,
                    "shop sem saldo nao compra");
        shop_shutdown();
    }
    test_assert(bigfone_init() && bigfone_message_count() >= 4 &&
                bigfone_ring(7, 18, 2) && bigfone_is_ringing() &&
                !bigfone_ring(7, 18, 1) && bigfone_answer(5) == 2 &&
                !bigfone_is_ringing() && bigfone_last_answerer() == 5 &&
                bigfone_ring_count() == 1 && bigfone_answer(5) == -1 &&
                bigfone_message_text(0) != NULL &&
                bigfone_message_text(99) == NULL,
                "bigfone toca/atende/mensagem");
    bigfone_shutdown();
    test_assert(ranking_init() && ranking_record_elimination(5, 14) &&
                ranking_record_elimination(3, 21) &&
                !ranking_record_elimination(3, 22) &&
                ranking_set_winner(7) && ranking_winner() == 7 &&
                ranking_get_position(7) == 1 &&
                ranking_get_position(3) == 2 &&
                ranking_get_position(5) == 3 &&
                ranking_get_position(99) == -1 &&
                ranking_elimination_day(5) == 14 && ranking_count() == 3,
                "ranking vencedor/eliminados");
    ranking_shutdown();
    {
        int nom[3] = {1, 2, 3};
        int p1[3], soma = 0, maxp = -1, ok = 1;
        test_assert(publicvote_init() &&
                    publicvote_run(2002u, nom, 3, NULL) &&
                    publicvote_count() == 3,
                    "publicvote roda");
        for (int i = 0; i < 3; i++) {
            p1[i] = publicvote_percent(nom[i]);
            soma += p1[i];
            if (p1[i] < 0 || p1[i] > 100) ok = 0;
            if (p1[i] > maxp) maxp = p1[i];
        }
        ok = ok && soma == 100 && publicvote_percent(99) == -1 &&
             publicvote_percent(publicvote_eliminated()) == maxp;
        publicvote_run(2002u, nom, 3, NULL);
        for (int i = 0; i < 3; i++)
            if (publicvote_percent(nom[i]) != p1[i]) ok = 0;
        test_assert(ok, "publicvote soma 100 deterministico");
        publicvote_shutdown();
    }

    /* Live window integration: exercise the same step as SDL and CLI. */
    simulation_init(2002);
    GameState *g = game_get_state();
    int x[GAME_MAX_PARTICIPANTS], y[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < g->participant_count; i++) { x[i] = g->participants[i].x; y[i] = g->participants[i].y; }
    for (int i = 0; i < 30; i++) simulation_update(.1f);
    int moved = 0;
    for (int i = 0; i < g->participant_count; i++)
        if (x[i] != g->participants[i].x || y[i] != g->participants[i].y) moved++;
    test_assert(moved >= 10, "autonomia move todos, independente da selecao");
    Needs *live = simulation_needs();
    autonomy_walk(0, 300, 300);
    g->paused = true; int old_tick = g->day_tick, old_x = g->participants[0].x;
    float hunger = live[0].hunger;
    simulation_update(40);
    test_assert(g->day_tick == old_tick && g->participants[0].x == old_x && live[0].hunger == hunger,
                "pausa congela relogio, movimento e necessidades");
    g->paused = false;
    /* Eating changes only this actor, and only after walking to the kitchen. */
    g->participants[0].x = 24; g->participants[0].y = 340; walk_reset();
    live[0].hunger = 20; autonomy_order(0, 0);
    simulation_update(.1f);
    test_assert(live[0].hunger <= 20 && g->participants[0].state == PARTICIPANT_STATE_WALKING,
                "comida nao recupera necessidade antes da chegada");
    for (int i = 0; i < 100; i++) simulation_update(.1f);
    test_assert(live[0].hunger > 35 && g->participants[0].room_id == ROOM_COZINHA,
                "ordem de comer vai a cozinha e recupera barra real");
    test_assert(fsm_get_character_state(0) == (int)g->participants[0].state,
                "FSM e render usam o mesmo participante");
    live[0].hygiene = 20; autonomy_order(0, 2);
    for (int i = 0; i < 120; i++) simulation_update(.1f);
    test_assert(live[0].hygiene > 40 && g->participants[0].room_id == ROOM_BANHO,
                "ordem de banho usa banheiro e recupera higiene");
    live[0].sleep = 20; autonomy_order(0, 1);
    for (int i = 0; i < 120; i++) simulation_update(.1f);
    test_assert(live[0].sleep > 40 && g->participants[0].room_id == ROOM_QUARTO,
                "ordem de dormir usa quarto e recupera descanso");
    int affinity = relations_get_affinity(0,1);
    autonomy_order(0, 3);
    for (int i = 0; i < 120; i++) simulation_update(.1f);
    test_assert(relations_get_affinity(0,1) > affinity,
                "conversa presencial altera relacao dos atores visiveis");
    simulation_init(2002); /* Restart must retain weekly callbacks. */
    int screens[6] = {0}, live_eliminations = 0, calendar_ok = 1, frozen_ok = 1, vote_ok = 1;
    for (int tick = 0; tick < 5000 && simulation_screen() != SIM_WINNER; tick++) {
        simulation_update(4.8f);
        SimulationScreen screen = simulation_screen();
        if (screen == SIM_HOUSE) continue;
        screens[screen]++;
        int day = game_get_day(), day_tick = g->day_tick;
        if (screen == SIM_PROVA && day%7 != 2) calendar_ok = 0;
        if (screen == SIM_NOMINATION && day%7 != 4) calendar_ok = 0;
        if (screen == SIM_PAREDAO && day%7 != 0) calendar_ok = 0;
        if (screen == SIM_RESULT) {
            live_eliminations++;
            if (day%7 != 1 || game_is_participant_active(simulation_eliminated())) calendar_ok = 0;
        }
        simulation_update(100);
        if (day != game_get_day() || day_tick != g->day_tick) frozen_ok = 0;
        if (screen == SIM_PAREDAO) {
            if (g->voting.votes_cast != game_get_alive_count()) vote_ok = 0;
            int votes = g->voting.votes_cast;
            if (!simulation_vote(0) || simulation_vote(0) || g->voting.votes_cast != votes+1) vote_ok = 0;
            if (screens[screen] == 1) {
                float saved_need = live[0].hunger;
                relations_set_affinity(0, 1, 17);
                int saved_day = g->current_day, saved_tick = g->day_tick, saved_leader = simulation_leader();
                test_assert(Save_Save("/tmp/bbb-live-save.sav") == 1, "save da simulacao integrada");
                simulation_dismiss(); simulation_update(20); live[0].hunger = 0;
                relations_set_affinity(0, 1, -80);
                test_assert(Save_Load("/tmp/bbb-live-save.sav") == 1 &&
                    simulation_screen() == SIM_PAREDAO && g->current_day == saved_day &&
                    g->day_tick == saved_tick && fabsf(live[0].hunger-saved_need) < .01f &&
                    relations_get_affinity(0, 1) == 17 && simulation_leader() == saved_leader,
                    "load restaura calendario, modal, lider, necessidades e relacoes");
            }
        }
        simulation_dismiss();
    }
    test_assert(calendar_ok && screens[SIM_PROVA] == 11 && screens[SIM_NOMINATION] == 11 &&
                screens[SIM_PAREDAO] == 11 && live_eliminations == 11, "ciclo semanal completo no calendario da janela, 11 eliminacoes");
    test_assert(frozen_ok, "telas de evento aguardam confirmacao sem pular dias");
    test_assert(vote_ok, "participantes em qualquer atividade votam; publico vota uma vez");
    test_assert(simulation_screen() == SIM_WINNER && simulation_winner() >= 0 && game_get_alive_count() == 1,
                "temporada chega a tela final com um vencedor");
    old_tick = g->day_tick; simulation_update(1000);
    test_assert(g->day_tick == old_tick, "tela final encerra o relogio da temporada");
    simulation_shutdown(); daycycle_shutdown(); relations_shutdown(); eventlog_shutdown();

    /* 15. Cleanup */
    fsm_shutdown();
    game_shutdown();

    printf("=== Summary: %d passed, %d failed ===\n", g_tests_passed, g_tests_failed);
    return g_tests_failed == 0 ? 0 : 1;
}
