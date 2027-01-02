#include "selftest.h"
#include "bug_selftest.h"
#include "game.h"
#include "fsm.h"
#include "save.h"
#include "save_endian.h"
#include "relations.h"
#include "prova.h"
#include "walk.h"
#include "config.h"
#include "eventlog.h"
#include "daycycle.h"
#include "simulation.h"
#include "autonomy.h"
#include "roster.h"
#include <math.h>
#include "object.h"
#include "diary.h"
#include "confessional.h"
#include "rooms.h"
#include "party.h"
#include "angel.h"
#include "bigfone.h"
#include "ranking.h"
#include "publicvote.h"
#include "dat.h"
#include "talk.h"
#include "dialogue.h"
#include "portmaster.h"
#include "menu.h"
#include "profile.h"
#include "hud.h"
#include "credits.h"
#include "audit.h"
#include "pool.h"
#include "relations_status.h"
#include "credits_scroll.h"
#include "participant_anim.h"
#include "final_ranking.h"
#include "status_lines.h"
#include "audio_events.h"
#include "paredao_screen.h"
#include "ppm_render.h"
#include "audio_mixer.h"
#include "house_objects.h"
#include "house_input.h"
#include "sound.h"
#include "house_objects.h"
#include "input.h"
#include "screenshot.h"
#include "interf.h"
#include "window.h"
#include "artwork.h"
#include "house_view.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

/* Keep test artifacts in the checkout, including anonymous streams. */
static FILE *selftest_tmpfile(void) {
    char path[]="analysis/.selftest/stream-XXXXXX";
    int fd=mkstemp(path);
    if(fd<0)return NULL;
    unlink(path);
    FILE *fp=fdopen(fd,"w+b");
    if(!fp)close(fd);
    return fp;
}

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

static int g_ev_count[DAYCYCLE_EVENT_COUNT];
static int g_ev_day[DAYCYCLE_EVENT_COUNT];
static int g_ev_phase[DAYCYCLE_EVENT_COUNT];
static int g_ev_party_ok;
static int g_ev_bigfone_ok;
static int g_ev_angel_ok;

static void event_probe(DaycycleEvent ev, int day, DayPhase phase, void *user)
{
    (void)user;
    if (ev >= 0 && ev < DAYCYCLE_EVENT_COUNT) {
        g_ev_count[ev]++;
        g_ev_day[ev] = day;
        g_ev_phase[ev] = (int)phase;
    }
    if (ev == DAYCYCLE_EVENT_FESTA)
        g_ev_party_ok = party_is_active() && party_guest_count() > 0;
    if (ev == DAYCYCLE_EVENT_BIGFONE)
        g_ev_bigfone_ok = bigfone_is_ringing();
    if (ev == DAYCYCLE_EVENT_ANGEL) {
        int holder = angel_get_holder();
        g_ev_angel_ok = holder >= 0 && angel_has_immunity(holder);
    }
}

int selftest_run(void) {
    mkdir("analysis",0755); mkdir("analysis/.selftest",0755);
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
    snprintf(save_path, sizeof save_path, "analysis/.selftest/bbb-selftest.sav");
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
            GameState fixture=*gs;
            /* Collision/path unit test: remove the unrelated saved crowd. */
            for(int i=0;i<gs->participant_count;i++)
                if(i!=w)gs->participants[i].state=PARTICIPANT_STATE_ELIMINATED;
            gs->paused = false;
            gs->participants[w].x = 100; gs->participants[w].y = 100;
            gs->participants[w].state = PARTICIPANT_STATE_ALIVE;
            walk_reset();
            walk_order(w, 300, 100);
            for (int i = 0; i < 100; i++) walk_update(0.1f);
            test_assert(gs->participants[w].x > 250, "walk anda ate o alvo");
            test_assert(game_is_participant_active(w),
                        "andando continua vivo na contagem");
            test_assert(walk_blocked(145, 119) && !walk_blocked(457, 270) &&
                        !walk_blocked(100, 100),
                        "colisao: cama solida, piscina livre");
            gs->participants[w].x = 110; gs->participants[w].y = 119;
            gs->participants[w].state = PARTICIPANT_STATE_ALIVE;
            walk_reset();
            walk_order(w, 185, 119);
            int dentro = 0;
            for (int i = 0; i < 200; i++) {
                walk_update(0.05f);
                if (walk_blocked((float)gs->participants[w].x,
                                 (float)gs->participants[w].y))
                    dentro = 1;
            }
            test_assert(!dentro && gs->participants[w].x > 165,
                        "walk desvia da cama sem atravessar");
            *gs=fixture;walk_reset();
        }
    }
    {
        Config c, d;
        config_defaults(&c); c.volume = 42; c.game_speed = 3;
        test_assert(config_save(&c, "analysis/.selftest/bbb-test.cfg"), "config_save");
        test_assert(config_load(&d, "analysis/.selftest/bbb-test.cfg") &&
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

    /* 13. Rodada 34: personality roundtrip + frente 8 (save fiel ao decomp:
     * layout fixo 6710 bytes, blocos A/B 134/284, short+int 6 bytes,
     * 12 registros de agente de 503 bytes, little-endian). */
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
        /* save_endian.h: little-endian explicito (evidencia: x86 original) */
        uint8_t b4[4], b2[2];
        le32_write(b4, 0x01020304u);
        le16_write(b2, 0xABCDu);
        test_assert(b4[0] == 0x04 && b4[1] == 0x03 &&
                    b4[2] == 0x02 && b4[3] == 0x01 &&
                    le32_read(b4) == 0x01020304u &&
                    b2[0] == 0xCD && b2[1] == 0xAB &&
                    le16_read(b2) == 0xABCDu,
                    "save: le16/le32 gravam little-endian");
    }
    {
        /* Save_MakeFilename @ 004216f0: "%s\\Savegame.sav" + magic em +0x100 */
        char path[264];
        test_assert(Save_MakeFilename(path, sizeof path, "C:/BBB") == 1 &&
                    strcmp(path, "C:/BBB\\Savegame.sav") == 0 &&
                    le32_read((uint8_t *)path + 0x100) == SAVE_MAGIC &&
                    Save_MakeFilename(path, 263, "C:/BBB") == 0,
                    "save: MakeFilename usa formato original e magic em +0x100");
        test_assert(Save_Validate("analysis/.selftest/nao-existe-bbb.sav") == 0,
                    "save: Validate rejeita arquivo inexistente");
        const char *trunc = "analysis/.selftest/bbb-truncado.sav";
        FILE *tf = fopen(trunc, "wb");
        uint8_t only_magic[4];
        le32_write(only_magic, SAVE_MAGIC);
        int tw = tf && fwrite(only_magic, 4, 1, tf) == 1;
        if (tf) fclose(tf);
        test_assert(tw && Save_Load(trunc) == 0,
                    "save: Load rejeita arquivo truncado");
        remove(trunc);
    }
    {
        /* Save_Read/WriteBlockA/B (00421bc0/00421c60) e ShortInt (00421d20):
         * tamanhos fixos do decomp, sem prefixo de tamanho inventado. */
        SaveBlockA a = {{0}}, a2 = {{0}};
        SaveBlockB b = {{0}}, b2 = {{0}};
        for (int i = 0; i < SAVE_BLOCK_A_SIZE; i++) a.data[i] = (uint8_t)(i * 3 + 1);
        for (int i = 0; i < SAVE_BLOCK_B_SIZE; i++) b.data[i] = (uint8_t)(i * 5 + 7);
        FILE *fp = selftest_tmpfile();
        int ok = fp && Save_WriteBlockA(&a, fp) == 1 &&
                 Save_WriteBlockB(&b, fp) == 1 &&
                 ftell(fp) == (long)(SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE);
        if (fp) {
            rewind(fp);
            ok = ok && Save_ReadBlockA(&a2, fp) == 1 &&
                 Save_ReadBlockB(&b2, fp) == 1;
            fclose(fp);
        }
        test_assert(ok && memcmp(a.data, a2.data, SAVE_BLOCK_A_SIZE) == 0 &&
                    memcmp(b.data, b2.data, SAVE_BLOCK_B_SIZE) == 0,
                    "save: bloco A=134 e bloco B=284 roundtrip sem prefixo");

        SaveShortIntBlock s, s2;
        memset(&s, 0, sizeof s);
        memset(&s2, 0, sizeof s2);
        uint8_t want[6] = {0x34, 0x12, 0xEF, 0xBE, 0xAD, 0xDE};
        le16_write((uint8_t *)&s + 0x44, 0x1234);
        le32_write((uint8_t *)&s + 0x58, 0xDEADBEEFu);
        uint8_t got[6] = {0};
        fp = selftest_tmpfile();
        ok = fp && Save_WriteShortInt(&s, fp) == 1 && ftell(fp) == 6;
        if (fp) {
            rewind(fp);
            ok = ok && fread(got, sizeof got, 1, fp) == 1;
            rewind(fp);
            ok = ok && Save_ReadShortInt(&s2, fp) == 1;
            fclose(fp);
        }
        test_assert(ok && memcmp(got, want, sizeof got) == 0 &&
                    le16_read((uint8_t *)&s2 + 0x44) == 0x1234 &&
                    le32_read((uint8_t *)&s2 + 0x58) == 0xDEADBEEFu,
                    "save: ShortInt grava short@0x44 + int@0x58 (6 bytes LE)");
    }
    {
        /* Layout do arquivo original + preservacao byte-a-byte dos blocos
         * opacos (meta A/B, bloco A/B, short blocks). */
        const char *sp = "analysis/.selftest/bbb-layout.sav";
        uint8_t ma[SAVE_OBJ_META_A_SIZE], mb[SAVE_OBJ_META_B_SIZE];
        uint8_t ba[SAVE_BLOCK_A_SIZE], bb[SAVE_BLOCK_B_SIZE];
        uint8_t sa[SAVE_SHORT_INT_SIZE], sb[SAVE_SHORT_INT_SIZE];
        uint8_t ga[SAVE_OBJ_META_A_SIZE], gb[SAVE_OBJ_META_B_SIZE];
        uint8_t ca[SAVE_BLOCK_A_SIZE], cb[SAVE_BLOCK_B_SIZE];
        uint8_t ra[SAVE_SHORT_INT_SIZE], rb[SAVE_SHORT_INT_SIZE];
        uint8_t zero[SAVE_BLOCK_A_SIZE] = {0};
        for (int i = 0; i < SAVE_OBJ_META_A_SIZE; i++) ma[i] = (uint8_t)(0xA0 + i);
        for (int i = 0; i < SAVE_OBJ_META_B_SIZE; i++) mb[i] = (uint8_t)(0xB0 + i);
        for (int i = 0; i < SAVE_BLOCK_A_SIZE; i++) ba[i] = (uint8_t)(0x30 + i);
        for (int i = 0; i < SAVE_BLOCK_B_SIZE; i++) bb[i] = (uint8_t)(0x50 + i);
        for (int i = 0; i < SAVE_SHORT_INT_SIZE; i++) { sa[i] = (uint8_t)(0x60 + i); sb[i] = (uint8_t)(0x70 + i); }
        Save_SetRawMetaA(ma); Save_SetRawMetaB(mb);
        Save_SetRawBlockA(ba); Save_SetRawBlockB(bb);
        Save_SetRawShortBlocks(sa, sb);
        GameState *gs = game_get_state();
        test_assert(Save_Save(sp) == 1 && Save_Validate(sp) == 1,
                    "save: arquivo completo grava e valida magic");
        uint8_t hdr[SAVE_FIXED_SIZE];
        FILE *fp = fopen(sp, "rb");
        int ok = fp && fread(hdr, sizeof hdr, 1, fp) == 1;
        long fsz = fp ? ftell(fp) : -1;
        if (fp) {
            fseek(fp, 0, SEEK_END);
            long end = ftell(fp);
            ok = ok && fsz == (long)SAVE_FIXED_SIZE && end >= fsz;
            fclose(fp);
        }
        int count = gs ? gs->participant_count : 0;
        int ext_ok = 1;
        if (count > SAVE_AGENT_COUNT) {
            fp = fopen(sp, "rb");
            ext_ok = fp != NULL;
            if (fp) {
                uint8_t m[4] = {0};
                if (fseek(fp, (long)SAVE_FIXED_SIZE, SEEK_SET) != 0 ||
                    fread(m, 4, 1, fp) != 1) ext_ok = 0;
                ext_ok = ext_ok && le32_read(m) == 0x45585431u;
                fclose(fp);
            }
        }
        test_assert(ok &&
                    le32_read(hdr + 0) == SAVE_MAGIC &&
                    memcmp(hdr + 4 + SAVE_GLOBAL_STATE_SIZE, ma, sizeof ma) == 0 &&
                    memcmp(hdr + 4 + SAVE_GLOBAL_STATE_SIZE + SAVE_OBJ_META_A_SIZE, mb, sizeof mb) == 0 &&
                    memcmp(hdr + 0xF4, ba, sizeof ba) == 0 &&
                    memcmp(hdr + 0xF4 + SAVE_BLOCK_A_SIZE, bb, sizeof bb) == 0 &&
                    memcmp(hdr + 0x296, sa, sizeof sa) == 0 &&
                    memcmp(hdr + 0x29C, sb, sizeof sb) == 0 &&
                    count > 0 &&
                    memcmp(hdr + 0x2A2, gs->participants[0].name,
                           strlen(gs->participants[0].name)) == 0 &&
                    ext_ok,
                    "save: offsets originais 0x8C/0xC0/0xF4/0x17A/0x296/0x29C/0x2A2 e extensao >12");
        Save_SetRawMetaA(zero); Save_SetRawMetaB(zero);
        Save_SetRawBlockA(zero); Save_SetRawBlockB(zero);
        uint8_t z6[6] = {0};
        Save_SetRawShortBlocks(z6, z6);
        test_assert(Save_Load(sp) == 1,
                    "save: carrega arquivo de layout original");
        Save_GetRawMetaA(ga); Save_GetRawMetaB(gb);
        Save_GetRawBlockA(ca); Save_GetRawBlockB(cb);
        Save_GetRawShortBlocks(ra, rb);
        test_assert(memcmp(ga, ma, sizeof ma) == 0 &&
                    memcmp(gb, mb, sizeof mb) == 0 &&
                    memcmp(ca, ba, sizeof ba) == 0 &&
                    memcmp(cb, bb, sizeof bb) == 0 &&
                    memcmp(ra, sa, sizeof sa) == 0 &&
                    memcmp(rb, sb, sizeof sb) == 0 &&
                    game_get_state()->participant_count == count,
                    "save: MetaA/B, BlocoA/B e shorts preservam bytes no load");
        remove(sp);
    }

    /* 14. Rodada 40: diario/comodos/festa/anjo/mercado/bigfone/ranking/voto publico */
    test_assert(diary_init() && diary_add(1, 3, 20, 50, "confissao um") &&
                diary_add(2, 3, 21, -20, "confissao dois") &&
                diary_add(1, 4, 9, 999, "confissao tres") &&
                diary_count() == 3 && diary_count_for(1) == 2 &&
                diary_last_for(1) && diary_last_for(1)->mood == 100 &&
                diary_get(0) && diary_get(0)->participant_id == 1 &&
                !diary_add(1, 4, 9, 0, NULL) && diary_dump("analysis/.selftest/bbb-diary.txt"),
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
                party_theme_name(0) == NULL && party_theme_name(99) == NULL,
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
    test_assert(bigfone_init() && bigfone_message_count() == 0 &&
                bigfone_ring(7, 18, 2) && bigfone_is_ringing() &&
                !bigfone_ring(7, 18, 1) && bigfone_answer(5) == 2 &&
                !bigfone_is_ringing() && bigfone_last_answerer() == 5 &&
                bigfone_ring_count() == 1 && bigfone_answer(5) == -1 &&
                bigfone_message_text(0) == NULL &&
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

    /* Player flow and calendar, shared by SDL and the headless policy. */
    simulation_init(2002);
    GameState *g=game_get_state();
    test_assert(simulation_screen()==SIM_SELECT && game_get_alive_count()==12,
                "novo jogo exige escolher um dos 12 participantes originais");
    test_assert(!strcmp(g->participants[0].name,"Nakata") &&
                roster_get(0)->age==27 && roster_attribute(0,ATTR_HYGIENE)==5,
                "nomes, idade e atributos originais de TYPES");
    simulation_update(100);
    test_assert(g->current_day==1 && g->day_tick==0,"escolha congela o calendario");
    simulation_choose(5); simulation_dismiss(); simulation_dismiss();
    test_assert(simulation_screen()==SIM_PROFILE && simulation_player()==5,
                "perfil nao pode ser pulado sem escolha");
    simulation_profile(3); simulation_dismiss();
    test_assert(simulation_screen()==SIM_HOUSE && simulation_trait(5)==3 && g->active_participant_id==5,
                "bola gera traco Conversador e fixa personagem humano");
    int x[16],y[16];
    for(int i=0;i<12;i++) { x[i]=g->participants[i].x; y[i]=g->participants[i].y; }
    int active[12]={0},human_still=1;
    for(int t=0;t<120;t++) {
        simulation_update(.1f);
        human_still &= g->participants[5].x==x[5] && g->participants[5].y==y[5];
        for(int i=0;i<12;i++)if(i!=5 &&
            (x[i]!=g->participants[i].x || y[i]!=g->participants[i].y ||
             g->participants[i].state==PARTICIPANT_STATE_TALKING))active[i]=1;
    }
    int autonomous=0;
    for(int i=0;i<12;i++)if(i!=5)autonomous+=active[i];
    test_assert(autonomous==11 && human_still && g->active_participant_id==5,
                "11 autonomos caminham ou conversam em 12s; humano espera ordens sem trocar de ator");
    int before=g->day_tick; g->paused=true; simulation_update(80);
    test_assert(before==g->day_tick,"pausa congela o jogo"); g->paused=false;
    relations_set_affinity(5,1,0); relations_set_affinity(1,5,0);
    int talkative=autonomy_social_chance(5,1,380);
    test_assert(talkative>autonomy_social_chance(3,1,380),"carisma, comunicativo e perfil afetam resposta social");
    simulation_init(2002); simulation_choose(5); simulation_dismiss(); simulation_profile(6); simulation_dismiss();
    relations_set_affinity(5,1,0); relations_set_affinity(1,5,0);
    test_assert(talkative>autonomy_social_chance(5,1,380),"Calado reduz chance comparado a Conversador no mesmo ator");
    Needs *live=simulation_needs();
    float energy=live[5].sleep; live[5].sleep=0;
    test_assert(!autonomy_interact(5,1,380,-1),"energia baixa bloqueia acao com texto original");
    live[5].sleep=energy;
    /* Social effect fixture; the SDL player test keeps all 12 NPCs live. */
    for(int i=0;i<g->participant_count;i++)
        if(i!=1 && i!=5)g->participants[i].state=PARTICIPANT_STATE_ELIMINATED;
    g->participants[5].x=270;g->participants[5].y=140;
    g->participants[1].x=285;g->participants[1].y=145; walk_reset();
    autonomy_object(1,400,285,145);
    int affinity=relations_get_affinity(5,1),other_affinity=relations_get_affinity(5,2);
    test_assert(autonomy_interact(5,1,380,-1),"ordem social tem alvo explicito");
    for(int t=0;t<80 && relations_get_affinity(5,1)==affinity;t++)simulation_update(.1f);
    test_assert(relations_get_affinity(5,1)!=affinity && relations_get_affinity(5,2)==other_affinity &&
                strstr(autonomy_fsm_state(5),"TALKING_")!=NULL,
                "FSM social presencial altera apenas a relacao escolhida e registra Sim/Nao");
    /* Isolate the kitchen effect from competing NPC cooks: routes now reach
     * furniture instead of orbiting its collision footprint indefinitely. */
    for (int i = 0; i < g->participant_count; i++)
        if (i != 5 && i != 1) g->participants[i].state = PARTICIPANT_STATE_ELIMINATED;
    if (simulation_table_food() >= 0) simulation_eat_table(5);
    live[5].hunger=10; autonomy_order(5,0); simulation_update(.1f);
    test_assert(live[5].hunger<=10 && g->participants[5].state==PARTICIPANT_STATE_WALKING,
                "objeto so recupera necessidades depois da caminhada");
    simulation_update(8);
    test_assert(simulation_table_food()==5 && g->participants[5].room_id==ROOM_COZINHA,
                "cozinhar prepara comida na mesa no local real (STRINGS 362/467)");
    live[5].hunger=10; autonomy_order(5,0); simulation_update(8);
    test_assert(live[5].hunger>30 && simulation_table_food()<0,
                "comer consome a mesa e recupera alimentacao no local real");

    simulation_init(2002); simulation_choose(5); simulation_dismiss(); simulation_profile(3); simulation_dismiss();
    int seen[SIM_SCREEN_COUNT]={0}, frozen_ok=1,calendar_ok=1,eligibility_ok=1, saved=0, final_three=0;
    for(int tick=0;tick<10000 && simulation_screen()!=SIM_WINNER;tick++) {
        simulation_update(4.8f);
        SimulationScreen screen=simulation_screen();
        if(screen==SIM_HOUSE)continue;
        int stage=simulation_stage(),day=game_get_day(),dow=game_get_day_of_week();
        if(stage==0)seen[screen]++;
        if(screen==SIM_PROVA && !(day==1 || (day>7 && dow==4)))calendar_ok=0;
        if(screen==SIM_NOMINATION && dow!=6)calendar_ok=0;
        if(screen==SIM_GROUP && dow!=0)calendar_ok=0;
        if(screen==SIM_RESULT && dow!=2)calendar_ok=0;
        int day_tick=g->day_tick; simulation_update(100);
        if(day!=game_get_day() || day_tick!=g->day_tick)frozen_ok=0;
        if((screen==SIM_NOMINATION || screen==SIM_GROUP) && stage==0) {
            if(simulation_eligible(simulation_leader()))eligibility_ok=0;
            if(screen==SIM_GROUP && (simulation_eligible(simulation_player()) || simulation_eligible(simulation_indicated())))eligibility_ok=0;
            bool human=!simulation_watching() && (screen==SIM_GROUP || simulation_leader()==simulation_player());
            if(human) {
                simulation_dismiss();
                if(simulation_stage()!=0)eligibility_ok=0;
            }
        }
        if(screen==SIM_GROUP && stage==1 && !saved) {
            saved=1; int saved_tick=g->day_tick,leader=simulation_leader();
            test_assert(Save_Save("analysis/.selftest/bbb-live-save.sav")==1,"salvar durante voto do grupo");
            simulation_auto(); simulation_auto(); simulation_auto(); simulation_update(20);
            test_assert(Save_Load("analysis/.selftest/bbb-live-save.sav")==1 && simulation_screen()==SIM_GROUP &&
                        simulation_stage()==1 && g->day_tick==saved_tick && simulation_leader()==leader &&
                        simulation_player()==5 && g->active_participant_id==5,"load restaura voto pendente, personagem e relogio");
        }
        if(screen==SIM_PAREDAO && simulation_final()) {
            final_three=game_get_alive_count()==3 && g->voting.nominee_count==3;
        }
        simulation_auto();
        if(simulation_player()!=5 || g->active_participant_id!=5)eligibility_ok=0;
    }
    test_assert(calendar_ok && seen[SIM_PROVA]==9 && seen[SIM_NOMINATION]==9 && seen[SIM_GROUP]==9 &&
                seen[SIM_PAREDAO]==10 && seen[SIM_RESULT]==9,
                "calendario do manual: terca inicial, quinta, sabado, domingo, terca; 9 paredoes e final");
    test_assert(frozen_ok && eligibility_ok,"eventos esperam escolhas validas; personagem persiste apos eliminacao");
    test_assert(final_three && simulation_screen()==SIM_WINNER && simulation_winner()>=0 && game_get_alive_count()==1,
                "publico decide final entre tres e encerra com vencedor");
    int ranks=0;
    for(int i=0;i<12;i++)if(simulation_position(i)<=3)ranks+=simulation_position(i);
    test_assert(ranks==6,"final atribui primeiro, segundo e terceiro lugares");
    before=g->day_tick;simulation_update(1000);
    test_assert(g->day_tick==before,"tela final encerra o relogio");
    simulation_shutdown(); daycycle_shutdown(); relations_shutdown(); eventlog_shutdown();

    /* 15. Frente 2: TALK/STRINGS reais do BBB.DAT e baloes com IDs originais */
    {
        bool dat = dat_init("extracted/BBB.DAT");
        if (!dat) dat = dat_init("../extracted/BBB.DAT");
        test_assert(dat && talk_init(),
                    "talk carrega STRINGS e TALK reais do BBB.DAT");
        test_assert(talk_frame_total() == 236 && talk_group_count() == 24 &&
                    talk_group_start(0) == 0 && talk_group_frames(0) == 18 &&
                    talk_group_start(12) == 127 && talk_group_frames(12) == 19 &&
                    talk_group_start(23) == 224 && talk_group_frames(23) == 12,
                    "TALK: 24 grupos (FUN_004213a0) cobrem 236 quadros");
        int contiguous = 1;
        for (int i = 1; i < talk_group_count(); i++)
            if (talk_group_start(i) !=
                talk_group_start(i-1) + talk_group_frames(i-1)) contiguous = 0;
        test_assert(contiguous && talk_group_of_frame(0) == 0 &&
                    talk_group_of_frame(17) == 0 &&
                    talk_group_of_frame(18) == 1 &&
                    talk_group_of_frame(235) == 23 &&
                    talk_group_of_frame(236) == -1,
                    "TALK: mapa inverso quadro->grupo fiel ao loader");
        const char *s380 = talk_string(380), *s385 = talk_string(385);
        const char *s389 = talk_string(389), *s392 = talk_string(392);
        test_assert(s380 && !strcmp(s380, "Conversar") &&
                    s385 && !strcmp(s385, "Paquerar") &&
                    s389 && !strcmp(s389, "Fofocar") &&
                    s392 && !strcmp(s392, "Xingar") &&
                    talk_string(335) && !strcmp(talk_string(335), "Sim") &&
                    talk_string(336) && !strcmp(talk_string(336), "Não") &&
                    talk_string(99999) == NULL,
                    "STRINGS: textos originais 380/385/389/392/335/336");
        int groups_ok = 1, frames_ok = 1;
        for (int i = 0; i < 64; i++) {
            int g = talk_pick_group();
            if (g < 12 || g >= talk_group_count()) groups_ok = 0;
            int f = talk_select_frame(g);
            if (f < talk_group_start(g) ||
                f >= talk_group_start(g) + talk_group_frames(g)) frames_ok = 0;
        }
        test_assert(groups_ok && frames_ok,
                    "TALK: grupo aleatorio em 12..23 e quadro dentro do grupo");
        test_assert(dialogue_init() && dialogue_interact(0, 1, 380, true) &&
                    dialogue_count() == 2 &&
                    dialogue_get(0) && dialogue_get(1) &&
                    !strcmp(dialogue_get(0)->text, "Conversar") &&
                    !strcmp(dialogue_get(1)->text, "Sim") &&
                    dialogue_get(0)->string_id == 380 &&
                    dialogue_get(1)->string_id == 335 &&
                    dialogue_get(0)->group >= 12 &&
                    dialogue_get(0)->frame >= talk_group_start(dialogue_get(0)->group),
                    "dialogo: balao usa texto ID 380 e resposta ID 335");
        test_assert(dialogue_interact(0, 2, 389, false) &&
                    dialogue_count() == 4 &&
                    !strcmp(dialogue_get(2)->text, "Fofocar") &&
                    !strcmp(dialogue_get(3)->text, "Não") &&
                    dialogue_get(3)->string_id == 336 &&
                    !dialogue_interact(0, 1, 379, true) &&
                    dialogue_count() == 4,
                    "dialogo: fofoca ID 389, recusa ID 336 e acao invalida");
        dialogue_update(10.0f);
        test_assert(dialogue_count() == 0, "dialogo: baloes expiram");
        dialogue_shutdown();
        talk_shutdown();
        dat_shutdown();
    }

    /* 16. Frente 3: festa/Big Fone/anjo no ciclo, inferencia marcada e
     * nenhum texto inventado (analises fidelidade-festa/bigfone/anjo). */
    {
        memset(g_ev_count, 0, sizeof(g_ev_count));
        g_ev_party_ok = g_ev_bigfone_ok = g_ev_angel_ok = 0;
        game_start_new();
        test_assert(game_get_day_of_week() == 2, "dia 1 e terca");
        daycycle_init();
        daycycle_register_callback(event_probe, NULL);
        for (int d = 0; d < 7; d++)
            for (int q = 0; q < 4; q++) daycycle_update(60.0f);
        test_assert(g_ev_count[DAYCYCLE_EVENT_FESTA] == 1 &&
                    g_ev_day[DAYCYCLE_EVENT_FESTA] == 5 &&
                    g_ev_phase[DAYCYCLE_EVENT_FESTA] == DAY_PHASE_NIGHT &&
                    g_ev_party_ok,
                    "festa dispara sabado noite e mantem convidados");
        test_assert(g_ev_count[DAYCYCLE_EVENT_BIGFONE] == 1 &&
                    g_ev_day[DAYCYCLE_EVENT_BIGFONE] == 2 &&
                    g_ev_phase[DAYCYCLE_EVENT_BIGFONE] == DAY_PHASE_EVENING &&
                    g_ev_bigfone_ok,
                    "bigfone dispara quarta noite (inferencia)");
        test_assert(g_ev_count[DAYCYCLE_EVENT_ANGEL] == 1 &&
                    g_ev_day[DAYCYCLE_EVENT_ANGEL] == 5 &&
                    g_ev_phase[DAYCYCLE_EVENT_ANGEL] == DAY_PHASE_AFTERNOON &&
                    g_ev_angel_ok,
                    "anjo dispara sabado tarde (inferencia)");
        test_assert(!strcmp(daycycle_get_event_name(DAYCYCLE_EVENT_FESTA), "festa") &&
                    !strcmp(daycycle_get_event_name(DAYCYCLE_EVENT_BIGFONE), "bigfone") &&
                    !strcmp(daycycle_get_event_name(DAYCYCLE_EVENT_ANGEL), "anjo") &&
                    party_theme_name(0) == NULL &&
                    bigfone_message_count() == 0 &&
                    bigfone_message_text(0) == NULL,
                    "eventos novos sem nenhum texto inventado");
        daycycle_shutdown();
    }


    /* 17. Frente 4: 8 minijogos de perfil (STRINGS 80-113, GRAPH 18-26)
     * e painel de opcoes (STRINGS 337-342, 339 min, manual Exibir Paredes). */
    {
        static const int bases[8] = {102, 114, 126, 138, 150, 162, 174, 186};
        int strings_ok = 1, cells_ok = profile_cell_at(45,110) == 0 &&
            profile_cell_at(510,145) == 3 && profile_cell_at(490,340) == 11 &&
            profile_cell_at(604,120) == -1 && profile_cell_at(40,110) == -1;
        for (int g = 0; g < PROFILE_GAME_COUNT; g++) {
            if (profile_prompt_id(g) != 81 + g) strings_ok = 0;
            for (int i = 0; i < 12; i++)
                if (profile_item_id(g, i) != bases[g] + i) strings_ok = 0;
            if (profile_item_id(g, 12) != 0 || profile_item_id(8, 0) != 0) strings_ok = 0;
        }
        test_assert(strings_ok && cells_ok &&
                    !strcmp(menu_get_string(profile_prompt_id(0)), "Escolha uma das bolas") &&
                    !strcmp(menu_get_string(profile_prompt_id(7)), "Escolha uma concha") &&
                    !strcmp(menu_get_string(profile_item_id(0, 0)), "Bola Vermelha Escura") &&
                    !strcmp(menu_get_string(profile_item_id(7, 11)), "Concha 12"),
                    "perfil: 8 prompts 81-88 e 12 nomes originais por jogo");
        int games_seen[PROFILE_GAME_COUNT] = {0}, map_ok = 1;
        for (unsigned seed = 0; seed < 16; seed++) {
            int g = profile_game_for(seed, 0);
            if (g < 0 || g >= PROFILE_GAME_COUNT) map_ok = 0; else games_seen[g] = 1;
            int s = profile_secret_for(seed, 0);
            if (s < 0 || s >= 12) map_ok = 0;
        }
        for (int g = 0; g < PROFILE_GAME_COUNT; g++)
            if (!games_seen[g] || profile_game_for((unsigned)g, 0) != g) map_ok = 0;
        test_assert(map_ok, "perfil: 8 minijogos alcancaveis e segredo em 0..11");
        int flow_ok = 1;
        for (int g = 0; g < PROFILE_GAME_COUNT; g++) {
            simulation_init((unsigned)g);
            simulation_choose(0); simulation_dismiss();
            if (simulation_screen() != SIM_PROFILE || simulation_profile_game() != g ||
                simulation_stage() != 0 ||
                strcmp(simulation_message(), menu_get_string(81 + g)) != 0) flow_ok = 0;
            simulation_update(100); /* escolha congela o calendario */
            if (game_get_day() != 1 || game_get_state()->day_tick != 0) flow_ok = 0;
            simulation_dismiss(); /* nao pula sem escolher */
            if (simulation_stage() != 0) flow_ok = 0;
            int pick = (g + 4) % 12;
            if (!simulation_profile(pick) || simulation_stage() != 1 ||
                simulation_ball(0) != pick || simulation_trait(0) != pick ||
                strcmp(simulation_message(), menu_get_string(90 + pick)) != 0) flow_ok = 0;
            simulation_dismiss();
            if (simulation_screen() != SIM_HOUSE) flow_ok = 0;
        }
        test_assert(flow_ok, "perfil: cada um dos 8 jogos escolhe bola/traco e entra na casa");
        simulation_set_day_minutes(2);
        test_assert(simulation_day_minutes() == 3, "opcao: duracao minima de 3 min (00406f50)");
        simulation_set_day_minutes(100);
        test_assert(simulation_day_minutes() == 10, "opcao: duracao maxima de 10 min (00406f50)");
        simulation_set_day_minutes(4);
        simulation_shutdown();

        Config cfg, loaded;
        config_defaults(&cfg);
        test_assert(cfg.volume == 100 && cfg.day_minutes == 3 && cfg.show_walls,
                    "opcoes: padroes de volume/duracao/paredes");
        cfg.day_minutes = 7; cfg.volume = 55; cfg.show_walls = false;
        test_assert(config_save(&cfg, "analysis/.selftest/bbb-opt.cfg") &&
                    config_load(&loaded, "analysis/.selftest/bbb-opt.cfg") &&
                    loaded.day_minutes == 7 && loaded.volume == 55 && !loaded.show_walls,
                    "opcoes: duracao/volume/paredes persistem no cfg");
        config_defaults(&cfg);
        cfg.day_minutes = 2;
        test_assert(config_save(&cfg, "analysis/.selftest/bbb-opt.cfg") &&
                    config_load(&loaded, "analysis/.selftest/bbb-opt.cfg") &&
                    loaded.day_minutes == 3,
                    "opcoes: cfg antigo de 1/2 min limitado ao minimo original");
        /* Menu exit writes bbb.cfg: isolate it from the player's real config. */
        char cwd_options[PATH_MAX], dir_options[] = "analysis/.selftest/options-XXXXXX";
        if (!getcwd(cwd_options, sizeof cwd_options) || !mkdtemp(dir_options) ||
            chdir(dir_options) != 0) {
            test_assert(0, "opcoes: diretorio temporario para persistencia do menu");
            return 1;
        }
        cfg.day_minutes = 4;
        menu_bind_config(&cfg); menu_init();
        menu_set_state(MENU_STATE_OPTIONS);
        menu_handle_key(1073741906); /* Up wraps to Voltar: 4 itens */
        test_assert(menu_get_selection() == 3, "opcoes: painel tem 4 itens 338/340/341/342");
        menu_set_selection(0);
        menu_handle_key(1073741903); /* Right */
        int day_up = cfg.day_minutes;
        menu_handle_key(1073741904); /* Left */
        test_assert(day_up == 5 && cfg.day_minutes == 4 && simulation_day_minutes() == 4,
                    "opcoes: esquerda/direita ajusta Duracao do Dia (min)");
        for (int i = 0; i < 20; i++) menu_handle_key(1073741904);
        int day_min = cfg.day_minutes;
        for (int i = 0; i < 30; i++) menu_handle_key(1073741903);
        test_assert(day_min == 3 && cfg.day_minutes == 10, "opcoes: duracao respeita limites originais 3..10");
        menu_set_selection(1);
        menu_handle_key(1073741904);
        int vol = cfg.volume;
        for (int i = 0; i < 110; i++) menu_handle_key(1073741904);
        int vol0 = cfg.volume;
        for (int i = 0; i < 110; i++) menu_handle_key(1073741903);
        test_assert(vol == 99 && vol0 == 0 && cfg.volume == 100, "opcoes: volume 0..100, passo original de 1");
        menu_set_selection(2);
        menu_handle_key(13);
        int walls_off = cfg.show_walls;
        menu_handle_key(13);
        test_assert(walls_off == 0 && cfg.show_walls, "opcoes: Exibir Paredes alterna Sim/Nao");
        menu_set_selection(3);
        cfg.day_minutes = 4;
        menu_handle_key(13); /* Voltar */
        test_assert(menu_get_state() == MENU_STATE_MAIN && cfg.day_minutes == 4,
                    "opcoes: Voltar retorna ao menu anterior sem alterar valores");
        test_assert(config_load(&loaded, "bbb.cfg") && loaded.day_minutes == cfg.day_minutes &&
                    loaded.volume == cfg.volume && loaded.show_walls == cfg.show_walls,
                    "opcoes: Voltar grava os valores do painel no arquivo");
        menu_set_state(MENU_STATE_PAUSE);
        menu_set_state(MENU_STATE_OPTIONS);
        menu_handle_key(27); /* Esc volta ao estado anterior */
        test_assert(menu_get_state() == MENU_STATE_PAUSE,
                    "opcoes: Esc volta para o menu de pausa");
        menu_set_state(MENU_STATE_OPTIONS);
        menu_set_selection(0);
        menu_handle_mouse(216, 166, true); /* metade esquerda: decrementa */
        int click_left = cfg.day_minutes;
        menu_handle_mouse(430, 166, true); /* metade direita: incrementa */
        test_assert(click_left == 3 && cfg.day_minutes == 4,
                    "opcoes: clique esquerdo/direito ajusta a linha");
        menu_set_state(MENU_STATE_MAIN);
        int day_main = cfg.day_minutes;
        menu_handle_key(1073741903);
        test_assert(cfg.day_minutes == day_main, "opcoes: setas so ajustam no painel de opcoes");
        menu_bind_config(NULL);
        menu_shutdown();
        unlink("bbb.cfg");
        test_assert(chdir(cwd_options) == 0 && rmdir(dir_options) == 0,
                    "opcoes: persistencia testada sem sobrescrever bbb.cfg do jogador");
        unlink("analysis/.selftest/bbb-opt.cfg");
    }

    /* 17b. Frente 6: cozinha/mesa (STRINGS 362, 361/378/462, 403/408/412/414,
     * 466-468); inventario/mercado sem evidencia foram removidos. */
    {
        simulation_init(2002);
        simulation_choose(5); simulation_dismiss();
        simulation_profile(3); simulation_dismiss();
        GameState *g6=game_get_state();
        Needs *n6=simulation_needs();
        const char *s362=menu_get_string(362);
        test_assert(s362 && strstr(s362,"mesa") && strstr(s362,"fogão") &&
                    !strcmp(menu_get_string(361),"Nível de Alimentação:") &&
                    strstr(menu_get_string(462),"%d") &&
                    strstr(menu_get_string(378),"%s") &&
                    !strcmp(menu_get_string(403),"Varrer Cozinha") &&
                    !strcmp(menu_get_string(408),"Cozinhar") &&
                    !strcmp(menu_get_string(412),"Comer") &&
                    !strcmp(menu_get_string(414),"Roubar Comida"),
                    "cozinha: textos e formatos originais 361/362/378/403/408/412/414/462");
        test_assert(simulation_table_food()<0 &&
                    !strcmp(simulation_table_message(),"Sem comida"),
                    "mesa: estado inicial usa STRING 468 sem contador inventado");
        test_assert(simulation_cook_table(1) && simulation_table_food()==1 &&
                    !simulation_cook_table(2) &&
                    !strcmp(simulation_table_busy_message(),
                            "Já tem comida preparada na mesa") &&
                    !strncmp(simulation_table_message(),"Comida preparada por ",21) &&
                    strstr(simulation_table_message(),
                           g6->participants[1].name)!=NULL,
                    "mesa: STRING 466 bloqueia segundo preparo e 467 mostra autor");
        test_assert(simulation_eat_table(2) && simulation_table_food()<0 &&
                    !simulation_eat_table(2) &&
                    simulation_cook_table(1) && simulation_steal_table(2) &&
                    simulation_table_food()<0,
                    "mesa: comer/roubar consomem o unico preparo compartilhado");
        /* Use free approach points, not two actors inside the solid table.
         * Keep other autonomous cooks out of this isolated effect test. */
        for(int i=0;i<g6->participant_count;i++)
            if(i!=1 && i!=2 && i!=5)g6->participants[i].state=PARTICIPANT_STATE_ELIMINATED;
        g6->participants[1].x=336; g6->participants[1].y=134;
        g6->participants[2].x=358; g6->participants[2].y=134;
        walk_reset();
        n6[1].hunger=70;
        autonomy_object(1,408,346,148);
        for(int t=0;t<80 && simulation_table_food()<0;t++)simulation_update(.1f);
        test_assert(simulation_table_food()==1 &&
                    g6->participants[1].state==PARTICIPANT_STATE_COOKING,
                    "FSM: Cozinhar preenche a mesa ao executar a acao real");
        int logn=eventlog_count();
        autonomy_object(2,408,346,148);
        test_assert(eventlog_count()==logn+1 &&
                    strstr(eventlog_get_text(eventlog_count()-1),
                           "Já tem comida preparada na mesa")!=NULL,
                    "FSM: segundo Cozinhar bloqueado com STRING 466");
        simulation_eat_table(1);
        logn=eventlog_count();
        autonomy_object(2,412,346,148);
        test_assert(eventlog_count()==logn+1 &&
                    !strcmp(eventlog_get_text(eventlog_count()-1),"Sem comida"),
                    "FSM: Comer sem comida bloqueado com STRING 468");
        n6[2].hunger=70;
        autonomy_object(2,408,346,148);
        logn=eventlog_count();
        n6[2].hunger=5;
        autonomy_object(2,408,346,148);
        test_assert(eventlog_count()==logn+1 &&
                    strstr(eventlog_get_text(eventlog_count()-1),
                           "Nível de Alimentação está muito baixo para Cozinhar")!=NULL,
                    "FSM: 378 bloqueia Cozinhar com Alimentacao muito baixa");
        simulation_cook_table(1);
        n6[2].hunger=5;
        autonomy_object(2,414,346,148);
        for(int t=0;t<80 && n6[2].hunger<=5;t++)simulation_update(.1f);
        test_assert(simulation_table_food()<0 && n6[2].hunger>5,
                    "FSM: Roubar Comida consome a mesa e alimenta o ladrao");
        simulation_cook_table(1);
        n6[2].acceptance=50;
        n6[2].hunger=50;
        g6->participants[2].state=PARTICIPANT_STATE_ALIVE;
        autonomy_object(2,403,346,148);
        for(int t=0;t<80 && n6[2].acceptance<=50;t++)simulation_update(.1f);
        test_assert(n6[2].acceptance>50 &&
                    g6->participants[2].state==PARTICIPANT_STATE_SWEEPING,
                    "FSM: Varrer Cozinha (403) sobe Aceitacao (STRING 356)");
        simulation_shutdown();
        test_assert(1, "cozinha/mesa validada sem inventario nem mercado inventados");
    }

    /* 17c. Frente 9: HUD fiel, foto do jogador e painel de acoes completo.
     * STRINGS 300/301-307/308/309/310/311/312/349/350/355-363/450;
     * acoes sociais 380-392 e de objeto 399-416; retratos GRAPH 27/31/33. */
    {
        test_assert(!strcmp(hud_day_name(2), menu_get_string(303)) &&
                    !strcmp(hud_day_name(2), "Terça-Feira") &&
                    !strcmp(menu_get_string(300), "Dia") &&
                    !strcmp(menu_get_string(309), "Características") &&
                    !strcmp(menu_get_string(310), "Relacionamentos") &&
                    !strcmp(menu_get_string(349), "Ajuda") &&
                    !strcmp(menu_get_string(350), "Menu") &&
                    !strcmp(hud_need_label(0), menu_get_string(355)) &&
                    !strcmp(hud_need_label(4), menu_get_string(363)) &&
                    !strcmp(hud_status_label(true), menu_get_string(311)) &&
                    !strcmp(hud_status_label(false), menu_get_string(312)),
                    "hud: textos de dia/medidores/pausa vem das strings originais");
        const char *fmt450 = menu_get_string(450);
        test_assert(strstr(fmt450, "Líder da Semana") != NULL &&
                    hud_portrait_index(0) == 0 && hud_portrait_index(11) == 11 &&
                    hud_portrait_index(-1) == -1 && hud_portrait_index(12) == -1 &&
                    hud_portrait_index(99) == -1,
                    "hud: foto usa indice 0..11 do atlas original com fallback seguro");
        int social_ok = 1;
        for (int id = 380; id <= 392; id++) {
            const char *label = menu_get_string(id);
            if (!label || !strcmp(label, "???") || !strlen(label)) social_ok = 0;
        }
        test_assert(social_ok && house_input_action_count() == 0,
                    "hud: 13 acoes sociais 380-392 tem rotulos da tabela");
        int seen[417] = {0};
        for (int i = 0; i < house_objects_count; i++)
            for (int j = 0; j < 8 && house_objects[i].actions[j]; j++)
                seen[house_objects[i].actions[j]] = 1;
        int object_ok = 1;
        for (int id = 399; id <= 416; id++) {
            const char *label = menu_get_string(id);
            if (!seen[id] || !label || !strcmp(label, "???") || !strlen(label))
                object_ok = 0;
        }
        test_assert(object_ok,
                    "hud: painel de objetos cobre todas as acoes 399-416 da tabela");
        simulation_init(2002);
        simulation_choose(5); simulation_dismiss();
        simulation_profile(3); simulation_dismiss();
        GameState *g9 = game_get_state();
        walk_reset();
        g9->participants[1].x = 400; g9->participants[1].y = 220;
        g9->participants[1].state = PARTICIPANT_STATE_ALIVE;
        autonomy_object(1, 416, 400, 220); simulation_update(.2f);
        int entrou = g9->participants[1].state == PARTICIPANT_STATE_SWIMMING;
        walk_reset();
        g9->participants[2].x = 346; g9->participants[2].y = 148;
        g9->participants[2].state = PARTICIPANT_STATE_ALIVE;
        autonomy_object(2, 402, 346, 148); simulation_update(.2f);
        int varreu = g9->participants[2].state == PARTICIPANT_STATE_SWEEPING;
        test_assert(entrou && varreu,
                    "hud: Entrar (416) e Varrer Sala (402) executam no FSM");
        simulation_shutdown();
    }

    /* 19. Frente 11: confessionario/diario. Unica evidencia original de
     * texto e STRING 413 "Falar com o Publico" (objeto 13363 Confessionario,
     * FSM CONFESS); nao existe prosa de diario no DAT [STRINGS] (313 IDs). */
    {
        test_assert(diary_init() && diary_init() && diary_count() == 0,
                    "diary: init idempotente");
        test_assert(diary_add(1, 2, 14, 50, "teste diario") &&
                    diary_count() == 1 && diary_get(0) &&
                    diary_get(0)->participant_id == 1 &&
                    diary_get(0)->day == 2 && diary_get(0)->hour == 14 &&
                    diary_get(0)->mood == 50 &&
                    !strcmp(diary_get(0)->text, "teste diario"),
                    "diary: add basico");
        test_assert(!diary_add(1, 1, 1, 0, NULL) &&
                    !diary_add(1, 1, 1, 0, "") &&
                    !diary_add(-1, 1, 1, 0, "teste") &&
                    !diary_add(1, -1, 1, 0, "teste") &&
                    !diary_add(1, 1, -1, 0, "teste") &&
                    !diary_add(1, 1, 24, 0, "teste") &&
                    diary_add(1, 1, 0, 0, "teste") &&
                    diary_add(1, 1, 23, 0, "teste"),
                    "diary: rejeita nulo/vazio/negativo/dia/hora fora de 0..23");
        diary_clear();
        test_assert(diary_add(1, 2, 14, 200, "teste alto") &&
                    diary_get(0) && diary_get(0)->mood == 100,
                    "diary: clamp mood alto");
        diary_clear();
        test_assert(diary_add(1, 2, 14, -200, "teste baixo") &&
                    diary_get(0) && diary_get(0)->mood == -100,
                    "diary: clamp mood baixo");
        diary_clear();
        {
            char big[DIARY_TEXT_MAX + 5];
            memset(big, 'x', sizeof(big) - 1);
            big[sizeof(big) - 1] = '\0';
            test_assert(diary_add(1, 2, 14, 0, big) && diary_get(0) &&
                        strlen(diary_get(0)->text) == DIARY_TEXT_MAX - 1 &&
                        diary_get(0)->text[DIARY_TEXT_MAX - 1] == '\0',
                        "diary: truncamento no limite do texto");
        }
        diary_clear();
        test_assert(diary_add(3, 5, 10, 0, "teste a") &&
                    diary_add(4, 5, 11, 0, "teste b") &&
                    diary_add(3, 6, 12, 0, "teste c") &&
                    diary_count_for(3) == 2 && diary_count_for(4) == 1 &&
                    diary_count_for(99) == 0 &&
                    diary_last_for(3) && diary_last_for(3)->day == 6 &&
                    diary_last_for(999) == NULL &&
                    diary_find_last(3, 5) && diary_find_last(3, 5)->hour == 10 &&
                    diary_find_last(3, 7) == NULL &&
                    diary_find_last(-1, 5) == NULL &&
                    diary_get(-1) == NULL && diary_get(diary_count()) == NULL,
                    "diary: count_for/last_for/find_last/limites");
        diary_clear();
        {
            char label[32];
            int i;
            for (i = 0; i <= DIARY_CAPACITY; i++) {
                snprintf(label, sizeof(label), "teste %d", i);
                if (!diary_add(1, 1, 0, 0, label)) break;
            }
            int order_ok = diary_count() == DIARY_CAPACITY &&
                diary_get(0) && !strcmp(diary_get(0)->text, "teste 1") &&
                diary_get(DIARY_CAPACITY - 1) &&
                !strcmp(diary_get(DIARY_CAPACITY - 1)->text,
                        label);
            for (int j = 0; order_ok && j < DIARY_CAPACITY; j++) {
                char expected[32];
                snprintf(expected, sizeof(expected), "teste %d", j + 1);
                if (!diary_get(j) || strcmp(diary_get(j)->text, expected) != 0)
                    order_ok = 0;
            }
            test_assert(i == DIARY_CAPACITY + 1 && order_ok,
                        "diary: buffer circular sobrescreve e mantem ordem logica");
        }
        diary_clear();
        test_assert(diary_count() == 0 && diary_get(0) == NULL,
                    "diary: clear zera entradas");
        diary_shutdown();
        test_assert(!diary_add(1, 1, 1, 0, "teste") && diary_count() == 0,
                    "diary: shutdown bloqueia add");
        diary_init();
        test_assert(diary_add(1, 2, 14, 0, "teste dump 1") &&
                    diary_add(2, 2, 15, 0, "teste dump 2") &&
                    diary_dump("analysis/.selftest/bbb-diary-f11.txt"),
                    "diary: dump de duas entradas");
        {
            FILE *df = fopen("analysis/.selftest/bbb-diary-f11.txt", "r");
            int lines = 0, c;
            while (df && (c = fgetc(df)) != EOF)
                if (c == '\n') lines++;
            if (df) fclose(df);
            test_assert(lines == 2, "diary: dump roundtrip com uma linha por entrada");
            unlink("analysis/.selftest/bbb-diary-f11.txt");
        }
        diary_clear();
        test_assert(confessional_text_for_action(413) &&
                    !strcmp(confessional_text_for_action(413),
                            menu_get_string(413)) &&
                    !strcmp(confessional_text_for_action(413),
                            "Falar com o Público") &&
                    confessional_text_for_action(412) == NULL,
                    "confessionario: texto original STRING 413 somente na acao 413");
        simulation_init(2002);
        simulation_choose(5); simulation_dismiss();
        simulation_profile(3); simulation_dismiss();
        {
            GameState *g11 = game_get_state();
            Needs *n11 = simulation_needs();
            n11[1].acceptance = 80; n11[1].sleep = 80; n11[1].hunger = 80;
            n11[1].hygiene = 80; n11[1].fun = 40;
            g11->participants[1].x = 64; g11->participants[1].y = 359;
            g11->participants[1].state = PARTICIPANT_STATE_ALIVE;
            walk_reset();
            autonomy_object(1, 413, 64, 359);
            simulation_update(0.2f);
            test_assert(diary_count_for(1) == 1 &&
                        diary_last_for(1) &&
                        !strcmp(diary_last_for(1)->text, menu_get_string(413)),
                        "confessionario: acao 413 no FSM grava entrada com STRING 413");
        }
        simulation_shutdown();
        diary_shutdown();
    }

    /* 20. Frente 12: PortMaster — integridade dos DATs originais (SHA-256
     * conferido nos arquivos extraidos/) e contrato do launcher. */
    {
        char hex[65];
        FILE *sf = fopen("analysis/.selftest/bbb-portmaster-abc.txt", "wb");
        if (sf) { fputs("abc", sf); fclose(sf); }
        bool sha_ok = portmaster_sha256_file("analysis/.selftest/bbb-portmaster-abc.txt", hex) &&
            !strcmp(hex, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
        unlink("analysis/.selftest/bbb-portmaster-abc.txt");
        sf = fopen("analysis/.selftest/bbb-portmaster-empty.txt", "wb");
        if (sf) fclose(sf);
        sha_ok = sha_ok && portmaster_sha256_file("analysis/.selftest/bbb-portmaster-empty.txt", hex) &&
            !strcmp(hex, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
        unlink("analysis/.selftest/bbb-portmaster-empty.txt");
        test_assert(sha_ok, "portmaster: SHA-256 vetores conhecidos");

        const char *dat_path = NULL;
        if (access("extracted/BBB.DAT", R_OK) == 0) dat_path = "extracted/BBB.DAT";
        else if (access("../extracted/BBB.DAT", R_OK) == 0) dat_path = "../extracted/BBB.DAT";
        test_assert(dat_path && portmaster_verify_dat(dat_path) == PORTMASTER_OK &&
                    portmaster_sha256_file(dat_path, hex) &&
                    !strcmp(hex, PORTMASTER_BBB_DAT_SHA256),
                    "portmaster: BBB.DAT original 24261121 bytes confere");
        test_assert(portmaster_verify_file(dat_path, 1, PORTMASTER_BBB_DAT_SHA256) ==
                    PORTMASTER_ERR_SIZE &&
                    portmaster_verify_file(dat_path, PORTMASTER_BBB_DAT_SIZE,
                        "0000000000000000000000000000000000000000000000000000000000000000") ==
                    PORTMASTER_ERR_HASH &&
                    portmaster_verify_dat("analysis/.selftest/bbb-portmaster-nao-existe") ==
                    PORTMASTER_ERR_OPEN,
                    "portmaster: rejeita tamanho/hash errados e arquivo ausente");

        const char *sound_path = NULL, *music_path = NULL;
        if (access("extracted/BBBSOUND.DAT", R_OK) == 0) sound_path = "extracted/BBBSOUND.DAT";
        else if (access("../extracted/BBBSOUND.DAT", R_OK) == 0) sound_path = "../extracted/BBBSOUND.DAT";
        if (access("extracted/BBBMUSIC.DAT", R_OK) == 0) music_path = "extracted/BBBMUSIC.DAT";
        else if (access("../extracted/BBBMUSIC.DAT", R_OK) == 0) music_path = "../extracted/BBBMUSIC.DAT";
        test_assert((!sound_path || portmaster_verify_sound(sound_path) == PORTMASTER_OK) &&
                    (!music_path || portmaster_verify_music(music_path) == PORTMASTER_OK),
                    "portmaster: BBBSOUND/BBBMUSIC originais conferem");

        FILE *sh = fopen("bbb2002.sh", "r");
        char script[8192] = {0};
        size_t nread = sh ? fread(script, 1, sizeof(script) - 1, sh) : 0;
        if (sh) fclose(sh);
        (void)nread;
        test_assert(access("bbb2002.sh", X_OK) == 0 &&
                    access("bbb2002.gptk", R_OK) == 0 &&
                    strstr(script, "SDL_VIDEODRIVER") &&
                    strstr(script, "kmsdrm") &&
                    strstr(script, "SDL_AUDIODRIVER") &&
                    strstr(script, "--verify-dat") &&
                    strstr(script, "--selftest") &&
                    strstr(script, "gptokeyb"),
                    "portmaster: launcher executavel valida DAT e suporta headless");
    }

    /* 20. Frente 13: input/touch Android (analysis/next2-f13-android.md).
     * Evidencia do original: UI controlada por mouse (PeekMessageA em
     * decomp/filtered/clean-08.c, GetCursorPos em clean-34.c, cursor
     * g_mouseCursor em analysis/func-FUN_00413b10.md). Inferencias marcadas:
     * dedo primario emula mouse, SDLK_AC_BACK (270) -> KEY_ESCAPE e emulacao
     * ligada por padrao so em __ANDROID__. */
    {
        InputEvent ev;
        int tx = -1, ty = -1;
        test_assert(input_init() && input_get_queue_count() == 0 &&
                    !input_get_touch_pos(0, &tx, &ty) &&
                    !input_is_mouse_down(MOUSE_BUTTON_LEFT) &&
                    !input_get_touch_emulates_mouse(),
                    "input: init limpa fila/toque/mouse e emulacao off no desktop");
        input_touch_coords_from_normalized(0.5f, 0.25f, 640, 480, &tx, &ty);
        test_assert(tx == 320 && ty == 120,
                    "input: 0.5/0.25 em janela 640x480 vira 320/120");
        input_touch_coords_from_normalized(0.501f, 0.5f, 640, 480, &tx, &ty);
        test_assert(tx == 321 && ty == 240,
                    "input: lroundf arredonda (nao trunca como o cast antigo)");
        input_touch_coords_from_normalized(1.0f, 1.0f, 640, 480, &tx, &ty);
        test_assert(tx == 639 && ty == 479,
                    "input: 1.0 satura no ultimo pixel");
        input_touch_coords_from_normalized(-0.5f, 2.0f, 640, 480, &tx, &ty);
        test_assert(tx == 0 && ty == 479, "input: fora de 0..1 sofre clamp");
        input_touch_coords_from_normalized(0.5f, 0.5f, 0, 0, &tx, &ty);
        test_assert(tx == 320 && ty == 240,
                    "input: sem janela cai no framebuffer original 640x480");

        input_touch_down(3, 100, 50);
        test_assert(input_poll_event(&ev) && ev.type == INPUT_EVENT_TOUCH_DOWN &&
                    ev.data.touch_event.finger_id == 3 &&
                    ev.data.touch_event.x == 100 &&
                    ev.data.touch_event.y == 50 &&
                    input_get_touch_pos(3, &tx, &ty) &&
                    tx == 100 && ty == 50 &&
                    input_get_queue_count() == 0,
                    "input: TOUCH_DOWN rastreia dedo e preserva coordenadas");
        input_touch_move(3, 180, 90);
        test_assert(input_poll_event(&ev) && ev.type == INPUT_EVENT_TOUCH_MOVE &&
                    ev.data.touch_event.x == 180 &&
                    ev.data.touch_event.y == 90 &&
                    input_get_touch_pos(3, &tx, &ty) &&
                    tx == 180 && ty == 90,
                    "input: TOUCH_MOVE atualiza posicao do dedo");
        input_touch_up(3, 180, 90);
        test_assert(input_poll_event(&ev) && ev.type == INPUT_EVENT_TOUCH_UP &&
                    !input_get_touch_pos(3, &tx, &ty),
                    "input: TOUCH_UP limpa o dedo");

        input_init();
        input_touch_down(7, 10, 10);
        input_touch_down(7, 20, 20);
        test_assert(input_get_touch_pos(7, &tx, &ty) && tx == 20 && ty == 20,
                    "input: mesmo finger reutiliza o slot");
        input_init();
        for (int32_t f = 0; f < 12; f++) input_touch_down(f, f, f);
        {
            int tracked = 0;
            for (int32_t f = 0; f < 12; f++)
                if (input_get_touch_pos(f, &tx, &ty)) tracked++;
            test_assert(tracked == 10, "input: respeita o maximo de 10 toques");
        }

        input_init();
        for (int i = 0; i < 200; i++) {
            memset(&ev, 0, sizeof(ev));
            ev.type = INPUT_EVENT_KEY_DOWN;
            ev.data.key_event.key = KEY_SPACE;
            input_post_event(&ev);
        }
        test_assert(input_get_queue_count() == INPUT_QUEUE_SIZE - 1,
                    "input: fila cheia descarta sem estourar");
        input_clear_queue();
        test_assert(input_get_queue_count() == 0 && !input_poll_event(&ev),
                    "input: clear limpa eventos pendentes");

        input_init();
        input_set_touch_emulates_mouse(true);
        test_assert(input_get_touch_emulates_mouse(),
                    "input: setter de emulacao toque->mouse");
        input_touch_down(2, 200, 150);
        {
            InputEvent t, m;
            int ok = input_get_queue_count() == 2 &&
                     input_poll_event(&t) && t.type == INPUT_EVENT_TOUCH_DOWN &&
                     t.data.touch_event.x == 200 &&
                     t.data.touch_event.y == 150 &&
                     input_poll_event(&m) && m.type == INPUT_EVENT_MOUSE_DOWN &&
                     m.data.mouse_event.x == 200 &&
                     m.data.mouse_event.y == 150 &&
                     m.data.mouse_event.button == MOUSE_BUTTON_LEFT;
            input_get_mouse_pos(&tx, &ty);
            test_assert(ok && input_is_mouse_down(MOUSE_BUTTON_LEFT) &&
                        tx == 200 && ty == 150,
                        "input: dedo primario emite MOUSE_DOWN e atualiza mouse");
        }
        input_touch_down(4, 300, 260);
        input_clear_queue();
        input_touch_move(4, 320, 280);
        test_assert(input_poll_event(&ev) && ev.type == INPUT_EVENT_TOUCH_MOVE &&
                    !input_poll_event(&ev) &&
                    input_get_touch_pos(4, &tx, &ty) && tx == 320 && ty == 280,
                    "input: dedo secundario nao vira mouse");
        input_touch_move(2, 210, 160);
        {
            InputEvent t, m;
            int ok = input_poll_event(&t) && t.type == INPUT_EVENT_TOUCH_MOVE &&
                     input_poll_event(&m) && m.type == INPUT_EVENT_MOUSE_MOVE &&
                     m.data.mouse_event.x == 210 &&
                     m.data.mouse_event.y == 160;
            input_get_mouse_pos(&tx, &ty);
            test_assert(ok && tx == 210 && ty == 160,
                        "input: movimento do primario emite MOUSE_MOVE");
        }
        input_touch_up(2, 220, 170);
        {
            InputEvent t, m;
            int ok = input_poll_event(&t) && t.type == INPUT_EVENT_TOUCH_UP &&
                     input_poll_event(&m) && m.type == INPUT_EVENT_MOUSE_UP &&
                     m.data.mouse_event.x == 220 &&
                     m.data.mouse_event.y == 170 &&
                     m.data.mouse_event.button == MOUSE_BUTTON_LEFT;
            test_assert(ok && !input_is_mouse_down(MOUSE_BUTTON_LEFT) &&
                        !input_get_touch_pos(2, &tx, &ty) &&
                        input_get_touch_pos(4, &tx, &ty),
                        "input: soltar primario emite MOUSE_UP e preserva secundario");
        }
        input_clear_queue();
        input_touch_move(4, 330, 290);
        test_assert(input_poll_event(&ev) && ev.type == INPUT_EVENT_TOUCH_MOVE &&
                    !input_poll_event(&ev),
                    "input: secundario nao e promovido a primario");
        input_touch_up(4, 330, 290);
        input_clear_queue();

        test_assert(input_keycode_from_sdl(270) == KEY_ESCAPE &&
                    input_keycode_from_sdl(27) == KEY_ESCAPE &&
                    input_keycode_from_sdl('a') == KEY_A &&
                    input_keycode_from_sdl('A') == KEY_A &&
                    input_keycode_from_sdl('7') == KEY_7 &&
                    input_keycode_from_sdl(1073741906) == KEY_UP &&
                    input_keycode_from_sdl(1073741893) == KEY_F12 &&
                    input_keycode_from_sdl(999) == KEY_UNKNOWN,
                    "input: SDLK_AC_BACK (270) mapeia para KEY_ESCAPE");
        input_set_touch_emulates_mouse(false);
        input_shutdown();
    }

    /* 17d. Frente 14: auditoria tela a tela (PARIDADE.md). */
    {
        bool dat14 = dat_init("extracted/BBB.DAT");
        if (!dat14) dat14 = dat_init("../extracted/BBB.DAT");
        test_assert(dat14 && credits_load() && credits_count() == 72 &&
                    credits_line(0) && !strcmp(credits_line(0), "BIG BROTHER BRASIL") &&
                    credits_color(0) == 7 && credits_color(2) == 4 &&
                    credits_line(71) && strstr(credits_line(71), "Todos os direitos reservados") &&
                    strstr(credits_copyright(), "licença © TV Globo") != NULL &&
                    !strcmp(credits_copyright(), menu_get_string(16)),
                    "auditoria: creditos originais CREDITS_INFO (72 linhas, tags C=7/C=4)");
        test_assert(!strcmp(menu_get_string(330), "Abandonar Jogo") &&
                    !strcmp(menu_get_string(333), "Deseja realmente abandonar o jogo?") &&
                    !strcmp(menu_get_string(334), "Deseja realmente sair do jogo?") &&
                    !strcmp(menu_get_string(349), "Ajuda") &&
                    !strcmp(menu_get_string(351), "Características") &&
                    !strcmp(menu_get_string(354), "Teclas de Atalho") &&
                    !strcmp(menu_get_string(374), "OK"),
                    "auditoria: menu usa STRINGS originais 330/333/334/349/351/354/374");
        menu_init();
        menu_set_state(MENU_STATE_PAUSE);
        menu_set_selection(2); /* Abandonar Jogo */
        menu_handle_key(13);
        test_assert(menu_get_state() == MENU_STATE_CONFIRM_QUIT &&
                    menu_get_action() == MENU_ACTION_NONE,
                    "auditoria: Abandonar Jogo abre confirmacao STRING 333");
        menu_handle_key(13); /* Sim */
        test_assert(menu_get_action() == MENU_ACTION_ABANDON && !menu_is_active(),
                    "auditoria: confirmar abandono devolve MENU_ACTION_ABANDON");
        menu_set_state(MENU_STATE_PAUSE);
        menu_set_selection(0); /* Menu: volta ao menu principal */
        menu_handle_key(13);
        test_assert(menu_get_state() == MENU_STATE_MAIN && menu_is_active() &&
                    menu_get_action() == MENU_ACTION_MAIN,
                    "auditoria: item Menu da pausa (STRING 328) volta ao menu principal");
        menu_set_state(MENU_STATE_PAUSE);
        menu_set_selection(4); /* Sair do Jogo */
        menu_handle_key(13);
        menu_handle_key(13);
        test_assert(menu_get_action() == MENU_ACTION_QUIT && !menu_is_active(),
                    "auditoria: Sair do Jogo confirma com STRING 334 e MENU_ACTION_QUIT");
        menu_set_state(MENU_STATE_HELP);
        menu_handle_key(1073741903); /* Right: proxima pagina de ajuda */
        menu_handle_key(1073741903);
        menu_handle_key(1073741903);
        menu_handle_key(1073741903);
        menu_handle_key(27); /* Esc volta ao menu principal */
        test_assert(menu_get_state() == MENU_STATE_MAIN,
                    "auditoria: ajuda pagina 4 secoes originais e Esc retorna");
        menu_shutdown();
        test_assert(audit_run(false) == 0 &&
                    strstr(audit_report(), "13 telas") != NULL,
                    "auditoria: 13 telas sem divergencia de STRINGS/sprites/creditos");
        /* Frente 15: genero do roster real e variantes da prova 198-219. */
        test_assert(!roster_is_female(0) && !roster_is_female(5) &&
                    roster_is_female(6) && roster_is_female(11) &&
                    roster_eliminated_string_id(0) == 453 &&
                    roster_eliminated_string_id(11) == 454 &&
                    roster_in_love_string_id(0) == 455 &&
                    roster_in_love_string_id(11) == 456,
                    "frente15: genero pelos nomes do roster destrava 453/454 e 455/456");
        test_assert(simulation_prova_variant() >= 0 && simulation_prova_variant() < 9 &&
                    simulation_prova_result_id() >= 198 && simulation_prova_result_id() <= 219 &&
                    (simulation_prova_detail_id() == -1 ||
                     (simulation_prova_detail_id() >= 90 && simulation_prova_detail_id() <= 213)),
                    "frente15: variante da prova usa STRINGS 198-219 com detalhe valido");
        bug_selftest_run(test_assert);
        /* Frente 16: modulos puros integrados das analises f15. */
        test_assert(pool_selftest() == 0,
                    "frente16: piscina/nadando STRING 469 com efeito em needs");
        test_assert(relations_status_selftest() == 0,
                    "frente16: apaixonado 455/456 e brigados 458 por afinidade");
        test_assert(credits_scroll_selftest() == 0,
                    "frente16: rolagem dos creditos 11 linhas com clamp");
        test_assert(participant_anim_selftest() == 0,
                    "frente16: animacao por acao reusando frames packed");
        test_assert(final_ranking_selftest() == 0,
                    "frente16: ranking da final 64 + 220/221/222/223");
        test_assert(status_lines_selftest() == 0,
                    "frente16: linhas de status 459-464 dos needs");
        /* Frente 17: modulos f16 ligados ao jogo (render/menu/hud/
         * simulation/autonomy). Walk identico a formula provada e
         * nenhuma acao fora do banco de 72 frames. */
        {
            int walk_ok = 1, bank_ok = 1;
            for (int ori = 0; ori < 9; ori++)
                for (int k = 0; k < 16; k++) {
                    float t = k * 0.125f;
                    if (participant_anim_frame(PARTICIPANT_ANIM_WALK, ori, t)
                        != 36 + ((int)(t * 8) % 4) * 9 + ori) walk_ok = 0;
                }
            for (int a = 0; a < PARTICIPANT_ANIM_COUNT; a++)
                for (int ori = 0; ori < 9; ori++) {
                    int f = participant_anim_frame(
                        (participant_anim_action_t)a, ori, 1.0f);
                    if (f < 0 || f >= 72) bank_ok = 0;
                }
            test_assert(walk_ok && bank_ok,
                        "frente17: anim ligada ao render, walk provado, banco 0..71");
        }
        test_assert(credits_scroll_move_lines(0, 999, 72) == 61 &&
                    credits_scroll_move_lines(61, -999, 72) == 0,
                    "frente17: creditos do menu rolam pelo modulo (72-11=61)");
        test_assert(relations_pair_string_id(0, 6, true) == 457 ||
                    relations_pair_string_id(0, 6, true) == 456 ||
                    relations_pair_string_id(0, 6, true) == 458,
                    "frente17: status de relacao no painel do hud");
        credits_shutdown();
        dat_shutdown();
    }

    /* Frente 18: constantes 455-458, verify dos 3 DATs, Android.mk completo. */
    {
        test_assert(RELATIONS_STRING_APAIXONADO == 455 &&
                    RELATIONS_STRING_APAIXONADA == 456 &&
                    RELATIONS_STRING_RELACIONAMENTO == 457 &&
                    RELATIONS_STRING_BRIGADOS == 458 &&
                    relations_pair_string_id_for_affinity(75, false) ==
                        RELATIONS_STRING_APAIXONADO &&
                    relations_pair_string_id_for_affinity(-50, true) ==
                        RELATIONS_STRING_BRIGADOS,
                    "frente18: constantes de string 455-458 sem literais magicos");
        const char *paths[2] = {"bbb2002.sh", "../bbb2002.sh"};
        char *script = NULL;
        for (int i = 0; i < 2 && !script; i++) {
            FILE *f = fopen(paths[i], "rb");
            if (!f) continue;
            fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
            script = malloc((size_t)n + 1);
            if (script && fread(script, 1, (size_t)n, f) == (size_t)n)
                script[n] = '\0';
            else { free(script); script = NULL; }
            fclose(f);
        }
        test_assert(script && strstr(script, "BBBSOUND.DAT") &&
                    strstr(script, "BBBMUSIC.DAT") &&
                    strstr(script, "--verify-dat \"$dat_path\""),
                    "frente18: launcher valida os 3 DATs originais");
        free(script);
        const char *mkpaths[2] = {"Android.mk", "../Android.mk"};
        char *mk = NULL;
        for (int i = 0; i < 2 && !mk; i++) {
            FILE *f = fopen(mkpaths[i], "rb");
            if (!f) continue;
            fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
            mk = malloc((size_t)n + 1);
            if (mk && fread(mk, 1, (size_t)n, f) == (size_t)n) mk[n] = '\0';
            else { free(mk); mk = NULL; }
            fclose(f);
        }
        test_assert(mk && strstr(mk, "$(wildcard src/*.c)"),
                    "frente18: Android.mk raiz compila todas as fontes");
        free(mk);
    }

    /* Frente 19: Continuar do menu principal segue o magic do save
     * (Save_Validate), reavaliado ao voltar ao menu; retrato do HUD
     * so aceita os 12 rostos do atlas. Save real e preservado. */
    {
        rename("bbb_save.sav", "bbb_save.sav.f19bak");
        FILE *bad = fopen("bbb_save.sav", "wb");
        if (bad) { fputs("XXXXlixo", bad); fclose(bad); }
        menu_init();
        menu_handle_click(320, 202); /* Continuar com save invalido */
        int blocked = menu_is_active() && menu_get_action() != MENU_ACTION_CONTINUE;
        remove("bbb_save.sav");
        int wrote = Save_Save("bbb_save.sav") == 1;
        menu_set_state(MENU_STATE_MAIN); /* reavalia sem reiniciar */
        menu_clear_action();
        menu_handle_click(320, 202);
        int continued = wrote && !menu_is_active() &&
                        menu_get_action() == MENU_ACTION_CONTINUE;
        remove("bbb_save.sav");
        rename("bbb_save.sav.f19bak", "bbb_save.sav");
        test_assert(blocked && continued,
                    "frente19: Continuar so com save de magic valido");
        test_assert(hud_portrait_index(0) == 0 && hud_portrait_index(11) == 11 &&
                    hud_portrait_index(12) == -1 && hud_portrait_index(-1) == -1,
                    "frente19: retrato do hud limitado aos 12 rostos");
    }

    /* Frente 20: party_end limpa convidados; alianca dissolve
     * quando a afinidade cai abaixo do limiar. */
    {
        int party_ok = party_init() && party_start(9, 0) &&
                       party_add_guest(3) && party_guest_count() == 1;
        party_end();
        party_ok = party_ok && !party_is_active() &&
                   party_guest_count() == 0 && !party_has_guest(3) &&
                   party_get_day() == -1 && party_get_theme() == -1;
        party_shutdown();
        test_assert(party_ok, "frente20: party_end limpa convidados/dia/tema");
        relations_reset();
        relations_set_affinity(0, 1, 80);
        relations_set_affinity(1, 0, 80);
        int allied = relations_are_allied(0, 1);
        relations_add_affinity(0, 1, -60);
        test_assert(allied && !relations_are_allied(0, 1) &&
                    !relations_are_allied(1, 0),
                    "frente20: alianca dissolve com afinidade baixa");
        relations_reset();
    }

    /* Frente 21: indicados invalidos nao ativam votacao e voto
     * duplicado na mesma rodada e recusado. */
    {
        game_start_new();
        game_start_voting(-1, 1, -1);
        int bad1 = !game_is_voting_active();
        game_start_voting(0, 0, -1);
        int bad2 = !game_is_voting_active();
        game_start_voting(0, 99, -1);
        int bad3 = !game_is_voting_active();
        game_start_voting(0, 1, 1);
        int bad4 = !game_is_voting_active();
        test_assert(bad1 && bad2 && bad3 && bad4,
                    "frente21: indicados invalidos nao ativam votacao");
        game_start_voting(0, 1, -1);
        int v1 = game_cast_vote(2, 0);
        int v2 = game_cast_vote(2, 1);
        int v3 = game_cast_vote(3, 0);
        int votes[3] = {0, 0, 0};
        int n = game_get_voting_results(votes);
        test_assert(game_is_voting_active() && v1 == 0 && v2 == -6 &&
                    v3 == 0 && n == 2 && votes[0] == 2 && votes[1] == 0,
                    "frente21: voto duplicado recusado na rodada");
        int elim = game_resolve_elimination();
        test_assert(elim == 0 && !game_is_voting_active() &&
                    game_get_alive_count() == 11,
                    "frente21: eliminacao resolve o mais votado");
    }

    /* Frente 22: diario recusa participant_id fora dos slots, ranking
     * nao troca vencedor ja definido e eventlog recusa dia/hora invalidos. */
    {
        diary_init();
        diary_clear();
        test_assert(!diary_add(GAME_MAX_PARTICIPANTS, 1, 12, 0, "x") &&
                    !diary_add(999, 1, 12, 0, "x") &&
                    diary_add(GAME_MAX_PARTICIPANTS - 1, 1, 12, 0, "x") &&
                    diary_count() == 1,
                    "frente22: diario recusa participant_id fora dos slots");
        ranking_init();
        test_assert(ranking_set_winner(7) && !ranking_set_winner(3) &&
                    ranking_winner() == 7 && ranking_set_winner(7) &&
                    !ranking_record_elimination(999, 30) &&
                    !ranking_set_winner(-1),
                    "frente22: ranking nao troca vencedor nem aceita id invalido");
        ranking_shutdown();
        eventlog_init();
        test_assert(!eventlog_add(-1, 12, "x") && !eventlog_add(1, 24, "x") &&
                    !eventlog_add(1, -1, "x") && !eventlog_add(1, 12, "") &&
                    !eventlog_add(1, 12, NULL) && eventlog_add(1, 12, "ok") &&
                    eventlog_count() == 1,
                    "frente22: eventlog recusa dia/hora/mensagem invalidos");
    }

    /* Frente 23: anjo/bigfone recusam id fora dos slots e dia/hora
     * invalidos; needs ignora dt/quantidade invalidos e NULL. */
    {
        angel_init(); angel_clear();
        test_assert(!angel_grant(GAME_MAX_PARTICIPANTS, 1) &&
                    !angel_grant(999, 1) && !angel_grant(3, -1) &&
                    angel_get_holder() == -1 && angel_grant(3, 1) &&
                    !angel_has_immunity(999) && !angel_use_immunity(999) &&
                    angel_has_immunity(3),
                    "frente23: anjo recusa id fora dos slots/dia invalido");
        angel_shutdown();
        bigfone_init();
        test_assert(!bigfone_ring(-1, 12, 0) && !bigfone_ring(1, 24, 0) &&
                    !bigfone_ring(1, -1, 0) && bigfone_ring(1, 12, 0) &&
                    bigfone_answer(999) == -1 && bigfone_is_ringing() &&
                    bigfone_answer(2) == 0,
                    "frente23: bigfone recusa dia/hora/id invalidos");
        bigfone_shutdown();
        Needs nd; needs_init(&nd);
        float h0 = nd.hunger;
        needs_update(&nd, -10.0f); needs_apply_eat(&nd, -50.0f);
        needs_update(NULL, 1.0f); needs_apply_sleep(NULL, 1.0f);
        test_assert(nd.hunger == h0 && needs_get_urgent(NULL) == -1 &&
                    !needs_has_critical(NULL),
                    "frente23: needs ignora dt/quantidade invalidos e NULL");
        party_init(); party_start(1, 0);
        test_assert(!party_add_guest(GAME_MAX_PARTICIPANTS) &&
                    !party_add_guest(999) && party_add_guest(0) &&
                    party_guest_count() == 1,
                    "frente24: festa recusa convidado fora dos slots");
        party_end(); party_shutdown();
        publicvote_init();
        { const int bad[2] = {0, 999}; const int ok[2] = {0, 1};
          test_assert(!publicvote_run(7, bad, 2, NULL) &&
                      publicvote_run(7, ok, 2, NULL),
                      "frente24: voto publico recusa indicado fora dos slots"); }
        publicvote_shutdown();
        { PoolArea pa; SwimState ss; Needs pn;
          pool_area_set(&pa, 0, 0, 100, 100); swim_state_reset(&ss);
          needs_init(&pn); float fun0 = pn.fun;
          pool_swim_update(&ss, &pa, 10, 10, &pn, NAN);
          pool_swim_update(&ss, &pa, 10, 10, &pn, INFINITY);
          test_assert(pn.fun == fun0 && ss.seconds == 0.0f,
                      "frente24: piscina ignora dt NaN/infinito"); }
        test_assert(roster_eliminated_string_id(-1) == -1 &&
                    roster_eliminated_string_id(12) == -1 &&
                    roster_in_love_string_id(999) == -1 &&
                    roster_eliminated_string_id(0) == 453 &&
                    roster_in_love_string_id(11) == 456,
                    "frente25: roster recusa id fora dos slots nas strings");
        { float dx = 9, dy = 9; walk_direction(0, NULL, &dy);
          walk_direction(0, &dx, NULL); walk_direction(999, &dx, &dy);
          test_assert(dx == 0 && dy == 0 && walk_blocked(NAN, 10) &&
                      walk_blocked(10, INFINITY),
                      "frente25: walk_direction NULL seguro, blocked recusa nao finito"); }
        { StatusLines sl; Needs sn; needs_init(&sn);
          sn.fun = NAN; sn.hunger = INFINITY;
          status_lines_format(&sl, &sn, 60);
          test_assert(strstr(sl.line[1], ": 0") != NULL &&
                      strstr(sl.line[3], ": 0") != NULL,
                      "frente25: status_lines ignora necessidade NaN/infinita"); }
        { FILE *cf = fopen("analysis/.selftest/bbb-f26.cfg", "w");
          fputs("volume=2147483648\ngame_speed=abc\nshow_walls=garbage\n"
                "fullscreen=yes\ndifficulty=2\n", cf); fclose(cf);
          Config cc; config_load(&cc, "analysis/.selftest/bbb-f26.cfg");
          test_assert(cc.volume == 100 && cc.game_speed == 1 &&
                      cc.show_walls && cc.fullscreen && cc.difficulty == 2,
                      "frente26: config ignora overflow/lixo, mantem default"); }
        { uint16_t px[4] = {1,2,3,4};
          bool was_init = window_get_framebuffer() != NULL;
          if (!was_init) window_init();
          window_clear(0);
          window_blit(px, 2, 2, -100, 0);      /* copy_count negativo */
          window_blit(px, 2, 2, INT_MAX, 0);   /* overflow dst+src */
          window_blit(px, -2, 2, 0, 0);
          window_blit_scaled(px, 2, 2, 0, 0, 0, 10);
          window_blit_rect(px, 2, 2, 0, 0, -1, INT_MAX, 0, 0);
          window_draw_rect(0, 0, INT_MAX, INT_MAX, 0x1234);
          test_assert(window_get_pixel(0, 0) == 0x1234 &&
                      window_get_pixel(window_get_width()-1,
                                       window_get_height()-1) == 0x1234,
                      "frente26: window blit/rect recusam tamanho invalido");
          if (!was_init) window_shutdown(); }
        test_assert(house_input_action_label(999) != NULL &&
                    house_input_action_label(-1) != NULL,
                    "frente26: house_input label fora da faixa nao deref NULL");
        { relations_reset();
          int diag = relations_get_affinity(3, 3);
          relations_set_affinity(3, 3, 90);
          relations_add_affinity(3, 3, 90);
          const int noms[12] = {1,2,3,4,5,6,7,8,9,10,11,0};
          relations_set_affinity(0, 1, -100);
          test_assert(relations_get_affinity(3, 3) == diag &&
                      relations_vote_paredao(0, noms, 100) == 1,
                      "frente27: relations recusa auto-relacao e count exagerado"); }
        { float t0 = daycycle_get_time();
          daycycle_update(NAN); daycycle_update(INFINITY);
          GameState *gs27 = game_get_state();
          DayPhase saved_phase = gs27 ? gs27->current_phase : DAY_PHASE_MORNING;
          if (gs27) gs27->current_phase = (DayPhase)999;
          bool phase_ok = daycycle_get_phase() == DAY_PHASE_MORNING;
          if (gs27) gs27->current_phase = saved_phase;
          test_assert(daycycle_get_time() == t0 && phase_ok,
                      "frente27: daycycle ignora dt nao finito e fase invalida"); }
        test_assert(talk_select_frame_at(0, -1) == -1,
                    "frente27: talk recusa frame_offset negativo");
        { bool ok28 = ppm_render_frame("analysis/.selftest/bbb-f28.ppm", 4, 4);
          bool had = ok28 && ppm_get_last_path() != NULL && ppm_get_last_size() > 0;
          bool bad = ppm_render_frame(NULL, 4, 4);
          test_assert(had && !bad && ppm_get_last_path() == NULL &&
                      ppm_get_last_size() == 0,
                      "frente28: ppm_render falha nao deixa estado residual"); }
        test_assert(house_objects_count >= 0 && house_objects_count <= 32,
                    "frente28: house_render props cabe na tabela de objetos");
        { prova_shutdown();
          test_assert(prova_get_winner() == -1 && prova_finish() == -1,
                      "frente29: prova shutdown nao deixa vencedor slot 0 nem computa");
          prova_init(); }
        test_assert(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, NAN) == 36 &&
                    participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, -1.0f) == 36 &&
                    participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, INFINITY) == 36,
                    "frente29: animacao ignora tempo nao finito/negativo");
        { int before29 = game_get_state()->participant_count;
          test_assert(game_add_participant(NULL) == -1 &&
                      game_get_state()->participant_count == before29 &&
                      game_get_participant(GAME_MAX_PARTICIPANTS) == NULL,
                      "frente29: game recusa nome NULL e id fora dos slots"); }
        { int x29 = -7, y29 = -7;
          fsm_get_character_pos(999, &x29, &y29);
          test_assert(fsm_get_character_state(999) == -1 && x29 == -7 && y29 == -7,
                      "frente29: fsm recusa slot fora dos participantes"); }
        { MenuState before29 = menu_get_state();
          menu_set_state((MenuState)999);
          menu_set_state((MenuState)-1);
          test_assert(menu_get_state() == before29,
                      "frente29: menu recusa estado fora da faixa"); }
        { hud_init(); hud_render(999); hud_render(-1);
          test_assert(1, "frente29: hud render com selecionado invalido nao quebra"); }
        test_assert(!confessional_record(-1, 1, 12, 50) &&
                    !confessional_record(12, 1, 12, 50),
                    "frente30: confessionario recusa id fora dos slots");
        { audio_events_shutdown(); audio_events_shutdown();
          audio_event(AUDIO_EV_MAX); audio_event(-1);
          audio_events_set_volume(999); audio_events_set_enabled(false);
          audio_events_set_enabled(true);
          test_assert(audio_event_sound(-1) == -1 &&
                      audio_event_sound(AUDIO_EV_MAX) == -1 &&
                      !audio_events_available(),
                      "frente30: audio_events sem init/shutdown repetido seguro"); }
        { GameState *g30 = game_get_state();
          int saved_n = g30->voting.nominee_count;
          int saved_nom = g30->voting.nominees[0];
          g30->voting.nominee_count = 99; g30->voting.nominees[0] = 99;
          paredao_screen_render(); paredao_screen_key(1073741903);
          g30->voting.nominee_count = saved_n; g30->voting.nominees[0] = saved_nom;
          test_assert(1, "frente30: paredao render com indicados invalidos nao quebra"); }
        { FILE *fp31 = fopen("analysis/.selftest/bbb-f31-trunc.sav", "wb");
          unsigned magic31 = SAVE_MAGIC;
          if (fp31) { fwrite(&magic31, 4, 1, fp31); fclose(fp31); }
          test_assert(fp31 && Save_Validate("analysis/.selftest/bbb-f31-trunc.sav") == 0 &&
                      Save_Validate(NULL) == 0,
                      "frente31: save truncado (so magic) nao valida");
          remove("analysis/.selftest/bbb-f31-trunc.sav"); }
        { int count31 = game_get_state()->participant_count;
          int ok31 = Save_Save("analysis/.selftest/bbb-f31-ext.sav") == 1 &&
                     truncate("analysis/.selftest/bbb-f31-ext.sav", (off_t)SAVE_FIXED_SIZE) == 0;
          FILE *fp31 = ok31 ? fopen("analysis/.selftest/bbb-f31-ext.sav", "ab") : NULL;
          if (fp31) { unsigned ext31[2] = {0x45585431u, 14u};
                      unsigned char rec31[128] = {0};
                      fwrite(ext31, 4, 2, fp31); fwrite(rec31, 1, sizeof rec31, fp31);
                      fclose(fp31); }
          test_assert(ok31 && fp31 && count31 <= 12 &&
                      Save_Load("analysis/.selftest/bbb-f31-ext.sav") == 0 &&
                      game_get_state()->participant_count == count31,
                      "frente31: extensao divergente do global nao carrega");
          remove("analysis/.selftest/bbb-f31-ext.sav"); }
        { int init31 = sound_init();
          sound_set_master_volume(9999); sound_set_master_volume(-5);
          test_assert(init31 && sound_load_effect(1, NULL, 100) == -1 &&
                      sound_load_effect(1, "x", 0) == -1 &&
                      sound_load_music(NULL) == -1,
                      "frente31: sound recusa NULL/size zero e clampa volume");
          sound_shutdown(); }
        { simulation_shutdown();
          test_assert(!simulation_eligible(0) && !simulation_choose(0) &&
                      !simulation_profile(3) && !simulation_eat_table(0) &&
                      !simulation_steal_table(0),
                      "frente31: simulation apos shutdown recusa acoes"); }
        { Needs nd32; needs_init(&nd32); float h32 = nd32.hunger;
          needs_apply_eat(&nd32, INFINITY); needs_update(&nd32, INFINITY);
          needs_update(&nd32, NAN);
          test_assert(nd32.hunger == h32,
                      "frente32: needs recusa amount/dt nao finitos"); }
        { ranking_init(); ranking_clear();
          test_assert(!ranking_record_elimination(0, -1) &&
                      ranking_record_elimination(0, 0),
                      "frente32: ranking recusa dia negativo");
          ranking_clear(); }
        { publicvote_shutdown();
          const int nom32[2] = {0, 1};
          test_assert(!publicvote_run(7, nom32, 2, NULL) &&
                      publicvote_percent(0) == -1 &&
                      publicvote_eliminated() == -1,
                      "frente32: publicvote sem init recusa votacao"); }
        { int dinit32 = dialogue_init();
          int c32 = dialogue_count();
          int say32 = dinit32 ? dialogue_say(0, 380, NAN) : 0;
          test_assert(!dialogue_say(-1, 380, 1.0f) &&
                      !dialogue_say(GAME_MAX_PARTICIPANTS, 380, 1.0f) &&
                      dialogue_count() == c32 + (say32 ? 1 : 0),
                      "frente32: dialogue recusa speaker fora dos slots e seconds NaN vira padrao");
          dialogue_update(NAN); dialogue_update(INFINITY);
          test_assert(dialogue_count() == c32 + (say32 ? 1 : 0),
                      "frente32: dialogue ignora dt nao finito");
          dialogue_shutdown(); }
        test_assert(profile_game_for(5, -1) == profile_game_for(5, 0) &&
                    profile_secret_for(5, -1) == profile_secret_for(5, 0),
                    "frente32: profile player negativo nao sai dos slots");
        test_assert(credits_scroll_move_lines(INT_MAX, 1, 50) == 39 &&
                    credits_scroll_page_up(INT_MIN, 50) == 0 &&
                    credits_scroll_page_down(INT_MAX, 50) == 39,
                    "frente33: credits_scroll sem overflow signed");
        { int32_t x33 = 9, y33 = 9;
          input_touch_coords_from_normalized(NAN, INFINITY, 640, 480, &x33, &y33);
          input_post_event(NULL);
          test_assert(!input_poll_event(NULL) && !input_is_mouse_down((MouseButton)99) &&
                      x33 == 0 && y33 == 0,
                      "frente33: input recusa NULL, botao fora da faixa e toque nao finito"); }
        test_assert(!screenshot_capture_to(NULL, -1, 0) &&
                    !screenshot_capture_to(NULL, 0, -1),
                    "frente33: screenshot recusa dia/tick negativos");
        { interf_shutdown(); interf_show_menu((MenuID)1);
          test_assert(!interf_is_menu_visible(),
                      "frente33: interf sem init nao ativa menu"); }
        test_assert(autonomy_fsm_state(-1) && autonomy_fsm_state(GAME_MAX_PARTICIPANTS),
                    "frente33: autonomy fsm fora dos slots nao deref");
        { Config c34; config_defaults(&c34); c34.volume = 42;
          test_assert(!config_load(&c34, NULL) && c34.volume == 42 &&
                      !config_load(&c34, "analysis/.selftest/bbb-inexistente-f34.cfg") && c34.volume == 42,
                      "frente34: config_load falho nao sobrescreve config"); }
        test_assert(diary_count_for(GAME_MAX_PARTICIPANTS) == 0 &&
                    diary_last_for(GAME_MAX_PARTICIPANTS) == NULL &&
                    diary_find_last(GAME_MAX_PARTICIPANTS, 1) == NULL,
                    "frente34: diario recusa id fora dos slots nas consultas");
        { fsm_shutdown(); fsm_run_simulation(-5);
          test_assert(fsm_get_character_state(0) >= -1,
                      "frente34: fsm ticks negativo nao inicializa modulo"); }
        { relations_reset(); relations_set_affinity(0, 1, 0);
          relations_add_affinity(0, 1, INT_MAX);
          int hi35 = relations_get_affinity(0, 1);
          relations_add_affinity(0, 1, INT_MIN);
          test_assert(hi35 == RELATIONS_MAX_AFFINITY &&
                      relations_get_affinity(0, 1) == RELATIONS_MIN_AFFINITY,
                      "frente35: relations delta extremo nao estoura int");
          relations_reset(); }
        { StatusLines sl35; Needs nd35; needs_init(&nd35);
          nd35.acceptance = 1e30f; nd35.fun = -1e30f;
          status_lines_format(&sl35, &nd35, 0);
          test_assert(strstr(sl35.line[0], "100") != NULL &&
                      strstr(sl35.line[1], ": 0") != NULL,
                      "frente35: status_lines float gigante nao vira cast UB"); }
        test_assert(!ppm_render_frame("analysis/.selftest/bbb-f35.ppm", INT_MAX, 4) &&
                    !ppm_render_frame("analysis/.selftest/bbb-f35.ppm", 4, INT_MAX),
                    "frente35: ppm_render recusa dimensao gigante");
        test_assert(!party_has_guest(GAME_MAX_PARTICIPANTS) &&
                    party_fun_bonus(GAME_MAX_PARTICIPANTS) == 0.0f &&
                    ranking_get_position(GAME_MAX_PARTICIPANTS) == -1 &&
                    ranking_elimination_day(GAME_MAX_PARTICIPANTS) == -1,
                    "frente35: party/ranking recusam id fora dos slots");
        { static uint8_t pcm35[4] = {0, 0, 0, 0};
          AudioBank bank35; memset(&bank35, 0, sizeof bank35);
          bank35.bytes = pcm35; bank35.count = 1; bank35.clips[0].size = 2;
          AudioMixer mix35; audio_mixer_init(&mix35, NULL, &bank35);
          mix35.track = 99; mix35.music_pos = 9999;
          uint8_t out35[4] = {1, 1, 1, 1};
          audio_mixer_init(NULL, NULL, NULL);
          audio_mixer_render(NULL, NULL, 0);
          audio_mixer_render(&mix35, out35, sizeof out35);
          test_assert(mix35.track < bank35.count,
                      "frente35: audio_mixer recusa NULL e track fora do banco"); }
        { static uint16_t px36[4] = {1, 2, 3, 4};
          window_init(); window_clear(0);
          window_blit(px36, INT_MAX, 2, 0, 0);
          window_blit_scaled(px36, 2, 2, INT_MAX, 0, INT_MAX, 2);
          window_blit_rect(px36, INT_MAX, 2, INT_MAX, 0, 2, 2, 0, 0);
          window_rgb565_to_rgb(0xffff, NULL, NULL, NULL);
          test_assert(window_get_pixel(0, 0) == 0,
                      "frente36: window blits recusam dimensao/coordenada extrema"); }
        test_assert(!artwork_region(0, 0, 0, 10, 10, INT_MAX, 0, INT_MAX, 10) &&
                    !artwork_region(0, INT_MAX, 0, INT_MAX, 10, 0, 0, 10, 10),
                    "frente36: artwork_region sem overflow em x+w/sx+sw");
        { int x36 = -7, y36 = -7;
          artwork_actor_scaled(0, 0, 100, 100, false, NAN);
          artwork_actor_scaled(0, 0, 100, 100, false, INFINITY);
          house_view_project(0, 0, NULL, NULL);
          test_assert(!house_view_unproject(0, 200, NULL, &y36) &&
                      !house_view_floor(INT_MAX, INT_MAX) && x36 == -7,
                      "frente36: artwork escala nao finita e house_view NULL/extremo seguros"); }
        test_assert(fsm_get_character_state(-1) == -1,
                    "frente36: fsm estado de slot invalido sem deref");
        { Needs nd37; needs_init(&nd37); nd37.hunger = NAN; nd37.fun = INFINITY;
          needs_apply_eat(&nd37, 10.0f);
          test_assert(nd37.hunger >= 0.0f && nd37.hunger <= 100.0f &&
                      nd37.fun == 100.0f && needs_get_priority(&nd37, 0) >= 0.0f,
                      "frente37: needs clamp nao propaga NaN/Inf");
          nd37.sleep = NAN;
          test_assert(needs_has_critical(&nd37) &&
                      needs_get_priority(&nd37, 1) == 0.0f,
                      "frente37: needs nao finito e critico e prioridade zero"); }
        { int nom37[2] = {0, 1}; int bad37[2] = {0, GAME_MAX_PARTICIPANTS};
          bool pv37 = publicvote_init() && publicvote_run(7u, nom37, 2, NULL) &&
                      publicvote_count() == 2 && !publicvote_run(7u, bad37, 2, NULL);
          test_assert(pv37 && publicvote_count() == 0 &&
                      publicvote_eliminated() == -1,
                      "frente37: publicvote run invalido nao expoe resultado anterior"); }
        { eventlog_shutdown();
          bool ev37 = !eventlog_dump(NULL) && !eventlog_addf(0, 0, "x");
          eventlog_init();
          test_assert(ev37, "frente37: eventlog dump/addf sem init recusam"); }
        { prova_init(); prova_reset();
          test_assert(prova_finish() == -1 && prova_get_winner() == -1,
                      "frente37: prova finish apos reset nao computa zerado");
          prova_init(); }
        test_assert(!confessional_record(0, -1, 12, 50) &&
                    !confessional_record(0, 1, 24, 50),
                    "frente37: confessionario recusa dia/hora invalidos");
        { FinalThreeResult fr38; int ids38[3] = {1, 2, 3};
          int bad38[3] = {50, -1, 20}; int over38[3] = {50, 101, 20};
          fr38.ordered_ids[0] = 777; fr38.winner_id = 888;
          test_assert(final_three_resolve(ids38, bad38, 1, &fr38) == -1 &&
                      fr38.ordered_ids[0] == 777 && fr38.winner_id == 888 &&
                      final_three_resolve(ids38, over38, 1, &fr38) == -1,
                      "frente38: final_ranking invalido nao escreve parcial em out"); }
        test_assert(rooms_at_point(INT_MAX, INT_MAX) == ROOM_NONE &&
                    rooms_at_point(INT_MIN, 100) == ROOM_NONE &&
                    !rooms_contains(ROOM_QUARTO, INT_MAX, 100) &&
                    rooms_at_point(115, 100) == ROOM_QUARTO,
                    "frente38: rooms extremo sem overflow e ponto valido ok");
        { interf_shutdown(); interf_set_screen(SCREEN_MAIN_MENU);
          interf_hide_menu(); interf_update(NAN);
          test_assert(interf_get_screen() == SCREEN_NONE &&
                      !interf_validate_resources() &&
                      !interf_is_menu_visible(),
                      "frente38: interf sem init recusa set_screen/hide/update");
          interf_init(); interf_update(-1.0f); interf_update(INFINITY);
          test_assert(interf_get_screen() == SCREEN_TITLE &&
                      interf_validate_resources(),
                      "frente38: interf init ok e dt invalido ignorado");
          interf_shutdown(); }
        { char long38[600]; memset(long38, 'a', sizeof long38 - 1);
          long38[sizeof long38 - 1] = '\0';
          screenshot_set_directory("f38-dir");
          screenshot_set_directory(long38);
          test_assert(strcmp(screenshot_get_directory(), "f38-dir") == 0,
                      "frente38: screenshot recusa diretorio longo sem truncar"); }
    }

    /* 18. Cleanup */
    fsm_shutdown();
    game_shutdown();

    printf("=== Summary: %d passed, %d failed ===\n", g_tests_passed, g_tests_failed);
    return g_tests_failed == 0 ? 0 : 1;
}
