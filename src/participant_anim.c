#include "participant_anim.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

/* Frente 17: layout corrigido para o banco real de atores (72 frames =
 * 8 linhas x 9 orientacoes, artwork.c actors[12][72], packed index
 * art_order*909+frame). Provado em jogo: linha 0 = idle/parado
 * (frame = facing 0..8) e linhas 4..7 = ciclo de andar de 4 frames
 * (frame = 36 + ciclo*9 + facing, 8 fps). O decomp nao evidencia
 * sprite por acao (analysis/fidelidade-anim-mapa.md: indices NAO
 * EVIDENCIADOS), entao sentar/deitar/nadar/cozinhar/falar reusam a
 * linha idle em vez de inventar frames fora do banco (a tabela da
 * frente 16 apontava p/ frames 72..89, que o artwork descarta). */

static const struct ParticipantAnimAction {
    int base_frame;      /* primeira linha da acao (multiplo de 9) */
    int cycle_frames;    /* linhas no ciclo (walk=4, resto=1) */
    float fps;           /* velocidade do ciclo */
    bool directional;    /* usa as 9 orientacoes */
} s_action_table[PARTICIPANT_ANIM_COUNT] = {
    [PARTICIPANT_ANIM_IDLE]      = { 0,  1, 0.0f, true },
    [PARTICIPANT_ANIM_WALK]      = { 36, 4, 8.0f, true },
    [PARTICIPANT_ANIM_SIT]       = { 0,  1, 0.0f, true }, /* sem sprite provado */
    [PARTICIPANT_ANIM_LIE_DOWN]  = { 0,  1, 0.0f, true }, /* sem sprite provado */
    [PARTICIPANT_ANIM_SWIM]      = { 0,  1, 0.0f, true }, /* STRING 469, sem sprite provado */
    [PARTICIPANT_ANIM_COOK]      = { 0,  1, 0.0f, true }, /* sem sprite provado */
    [PARTICIPANT_ANIM_TALK]      = { 0,  1, 0.0f, true }, /* sem sprite provado */
};

int participant_anim_frame(participant_anim_action_t action, int orientation, float time) {
    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    const struct ParticipantAnimAction *t = &s_action_table[action];
    int ori = ((orientation % 9) + 9) % 9;
    int cycle = 0;
    if (t->fps > 0.0f && t->cycle_frames > 1 && isfinite(time) && time >= 0.0f)
        cycle = (int)fmod((double)time * (double)t->fps, (double)t->cycle_frames);
    return t->base_frame + cycle * 9 + ori;
}

int participant_anim_frame_count(participant_anim_action_t action) {
    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    return s_action_table[action].cycle_frames;
}

bool participant_anim_is_directional(participant_anim_action_t action) {
    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    return s_action_table[action].directional;
}

/* ===== Selftest ===== */
int participant_anim_selftest(void) {
    int failures = 0;
    #define CHECK(expr, msg) do { \
        if (!(expr)) { \
            printf("FAIL: %s\n", msg); \
            failures++; \
        } else { \
            printf("PASS: %s\n", msg); \
        } \
    } while (0)

    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 0, 0.0f) == 0, "IDLE ori 0");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 4, 0.0f) == 4, "IDLE ori 4");
    /* Walk identico a formula provada do house_render: 36+ciclo*9+facing */
    int walk_ok = 1;
    for (int ori = 0; ori < 9; ori++)
        for (int k = 0; k < 16; k++) {
            float t = k * 0.125f;
            if (participant_anim_frame(PARTICIPANT_ANIM_WALK, ori, t)
                != 36 + ((int)(t * 8) % 4) * 9 + ori) walk_ok = 0;
        }
    CHECK(walk_ok, "WALK == 36+ciclo*9+facing (formula provada)");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.0f) == 36, "WALK base 36");
    /* Nenhuma acao aponta fora do banco de 72 frames */
    int in_bank = 1;
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; a++)
        for (int ori = 0; ori < 9; ori++)
            for (int k = 0; k < 8; k++) {
                int f = participant_anim_frame((participant_anim_action_t)a, ori, k * 0.25f);
                if (f < 0 || f >= 72) in_bank = 0;
            }
    CHECK(in_bank, "todas as acoes dentro do banco 0..71");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_WALK) == 4, "WALK ciclo 4");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_IDLE) == 1, "IDLE count");
    CHECK(participant_anim_is_directional(PARTICIPANT_ANIM_WALK) == true, "WALK directional");
    CHECK(participant_anim_frame(99, 0, 0.0f) == 0, "invalid action -> IDLE");
    CHECK(participant_anim_frame_count(99) == 1, "invalid action count");

    #undef CHECK
    printf("Selftest participant_anim: %d falha(s)\n", failures);
    return failures;
}
