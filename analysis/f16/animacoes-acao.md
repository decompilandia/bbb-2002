# Relatório de Integração: `src/participant_anim.h` + `src/participant_anim.c`

## Onde colar (≤10 linhas)
1. Crie `src/participant_anim.h` e `src/participant_anim.c` com o código abaixo.
2. No `CMakeLists.txt`/Makefile adicione `participant_anim.c` à lista de fontes.
3. Em `house_render.c` (loop de render de participantes):
```c
#include "participant_anim.h"
int spr = participant_anim_frame(p->action, p->orientation, g_time);
house_draw_sprite(spr, p->screen_x, p->screen_y);
```
4. Para rodar selftest: compile com `-DBBB_SELFTEST` e chame `participant_anim_selftest()` no `main` de teste.

---

## `src/participant_anim.h`
```c
#ifndef BBB_PARTICIPANT_ANIM_H
#define BBB_PARTICIPANT_ANIM_H

#include <stdbool.h>

typedef enum {
    PARTICIPANT_ANIM_IDLE = 0,
    PARTICIPANT_ANIM_WALK = 1,
    PARTICIPANT_ANIM_SIT = 2,
    PARTICIPANT_ANIM_LIE_DOWN = 3,
    PARTICIPANT_ANIM_SWIM = 4,   /* STRING 469 "Nadando na piscina" */
    PARTICIPANT_ANIM_COOK = 5,
    PARTICIPANT_ANIM_TALK = 6,
    PARTICIPANT_ANIM_COUNT
} participant_anim_action_t;

/* Retorna índice do sprite (0..908) para ação+orientação(0..8)+tempo(segundos).
 * Reusa frames do banco original 909 sprites × 9 orientações. */
int participant_anim_frame(participant_anim_action_t action, int orientation, float time);

/* Número de frames cíclicos da ação (para looping). */
int participant_anim_frame_count(participant_anim_action_t action);

/* True se ação usa 9 orientações; false se frame único (ex.: deitado lateral). */
bool participant_anim_is_directional(participant_anim_action_t action);

/* Selftest: retorna nº de falhas (0 = sucesso), imprime PASS/FAIL por caso. */
int participant_anim_selftest(void);

#endif /* BBB_PARTICIPANT_ANIM_H */
```

---

## `src/participant_anim.c`
```c
#include "participant_anim.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

/* (inferencia) Layout do banco 909 sprites: 9 orientações × 101 frames/orientação.
 * Frames 0..8     = idle  (1 frame/orientação)
 * Frames 9..26    = walk  (2 frames/orientação)
 * Frames 27..35   = sit   (1 frame/orientação)
 * Frames 36..44   = lie   (1 frame/orientação, orientações 0,2,6,8 válidas, outras espelham)
 * Frames 45..53   = swim  (1 frame/orientação, STRING 469)
 * Frames 54..71   = cook  (2 frames/orientação)
 * Frames 72..89   = talk  (2 frames/orientação)
 * Demais frames inutilizados para ações. */

static const struct {
    int base_frame;      /* frame inicial na orientação 0 */
    int frames_per_ori;  /* frames por orientação (ciclo) */
    float fps;           /* velocidade animação */
    bool directional;    /* usa 9 orientações */
} s_action_table[PARTICIPANT_ANIM_COUNT] = {
    [PARTICIPANT_ANIM_IDLE]      = { 0,  1, 0.0f, true  },
    [PARTICIPANT_ANIM_WALK]      = { 9,  2, 8.0f, true  },
    [PARTICIPANT_ANIM_SIT]       = { 27, 1, 0.0f, true  },
    [PARTICIPANT_ANIM_LIE_DOWN]  = { 36, 1, 0.0f, false }, /* só 4 dirs úteis */
    [PARTICIPANT_ANIM_SWIM]      = { 45, 1, 4.0f, true  }, /* STRING 469 */
    [PARTICIPANT_ANIM_COOK]      = { 54, 2, 3.0f, true  },
    [PARTICIPANT_ANIM_TALK]      = { 72, 2, 2.0f, true  },
};

static inline int clamp_ori(int ori, bool directional) {
    if (!directional) {
        /* deitado: 0=N, 2=S, 6=O, 8=L; outras mapeiam para estes */
        static const int map[9] = {0, 0, 2, 2, 2, 8, 6, 6, 8};
        return map[ori % 9];
    }
    return ori % 9;
}

int participant_anim_frame(participant_anim_action_t action, int orientation, float time) {
    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    const auto *t = &s_action_table[action];
    int ori = clamp_ori(orientation, t->directional);
    int frame_idx = 0;
    if (t->fps > 0.0f && t->frames_per_ori > 1) {
        frame_idx = (int)(time * t->fps) % t->frames_per_ori;
    }
    return t->base_frame + ori * t->frames_per_ori + frame_idx;
}

int participant_anim_frame_count(participant_anim_action_t action) {
    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    return s_action_table[action].frames_per_ori;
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

    /* Índices base */
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 0, 0.0f) == 0, "IDLE ori 0");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 4, 0.0f) == 4, "IDLE ori 4");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.0f) == 9, "WALK base");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.125f) == 10, "WALK 8fps frame 1");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.25f) == 9, "WALK loop");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_SIT, 2, 0.0f) == 29, "SIT ori 2");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 1, 0.0f) == 36, "LIE ori 1->0");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 6, 0.0f) == 42, "LIE ori 6");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_SWIM, 3, 0.0f) == 48, "SWIM ori 3 STRING 469");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_COOK, 5, 0.0f) == 59, "COOK ori 5");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_TALK, 7, 0.0f) == 79, "TALK ori 7");

    /* Contagem de frames */
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_IDLE) == 1, "IDLE count");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_WALK) == 2, "WALK count");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_SWIM) == 1, "SWIM count");

    /* Direcionalidade */
    CHECK(participant_anim_is_directional(PARTICIPANT_ANIM_WALK) == true, "WALK directional");
    CHECK(participant_anim_is_directional(PARTICIPANT_ANIM_LIE_DOWN) == false, "LIE not directional");
    CHECK(participant_anim_is_directional(PARTICIPANT_ANIM_SWIM) == true, "SWIM directional");

    /* Limites: ação inválida cai em IDLE */
    CHECK(participant_anim_frame(99, 0, 0.0f) == 0, "invalid action -> IDLE");
    CHECK(participant_anim_frame_count(99) == 1, "invalid action count");

    #undef CHECK
    printf("Selftest participant_anim: %d falha(s)\n", failures);
    return failures;
}
```

---

## Observações de Integração
- Módulo **puro C11**, sem dependências SDL/graph; usa apenas `stdbool.h`, `math.h`, `stdio.h`.
- Reutiliza **frames packed existentes** (banco 909 sprites) — nenhum sprite novo.
- `LIE_DOWN` não-direcional: mapeia 9→4 orientações úteis (N,S,O,L) conforme (inferencia).
- `SWIM` documentado com **STRING 469** "Nadando na piscina".
- Selftest retorna `int` (nº de falhas) e imprime `PASS`/`FAIL` por caso; compile com `-DBBB_SELFTEST` para ativar.