# frente 15 - animacoes-acao (nemotron)

TAREFA: participantes tem frames packed idle/caminhada (bancos de 909 sprites, 9 orientacoes). Proponha e implemente animacoes de acao (sentar, deitar, nadar STRING 469, cozinhar, conversar) reusando frames existentes sem inventar sprite: modulo de selecao de frame por acao+orientacao+tempo, puro e testavel. Marque inferencias.

---

```c
/* ===== src/participant_anim.h ===== */
#ifndef BBB_PARTICIPANT_ANIM_H
#define BBB_PARTICIPANT_ANIM_H

#include <stdbool.h>

typedef enum {
    PARTICIPANT_ANIM_IDLE = 0,
    PARTICIPANT_ANIM_WALK = 1,
    PARTICIPANT_ANIM_SIT = 2,
    PARTICIPANT_ANIM_LIE_DOWN = 3,
    PARTICIPANT_ANIM_SWIM = 4,
    PARTICIPANT_ANIM_COOK = 5,
    PARTICIPANT_ANIM_TALK = 6,
    PARTICIPANT_ANIM_COUNT
} participant_anim_action_t;

/* Retorna indice do sprite (0..908) para acao+orientacao(0..8)+tempo(segundos).
 * Reusa frames do banco original 909 sprites x 9 orientacoes. */
int participant_anim_frame(participant_anim_action_t action, int orientation, float time);

/* Numero de frames ciclicos da acao (para looping). */
int participant_anim_frame_count(participant_anim_action_t action);

/* True se acao usa 9 orientacoes; false se frame unico (ex: deitado lateral). */
bool participant_anim_is_directional(participant_anim_action_t action);

#endif /* BBB_PARTICIPANT_ANIM_H */

/* ===== src/participant_anim.c ===== */
#include "participant_anim.h"
#include <assert.h>
#include <math.h>

/* (inferencia) Layout do banco 909 sprites: 9 orientacoes x 101 frames/orientacao.
 * Frames 0..8   = idle  (1 frame/orientacao)
 * Frames 9..26  = walk  (2 frames/orientacao)
 * Frames 27..35 = sit   (1 frame/orientacao)
 * Frames 36..44 = lie   (1 frame/orientacao, orientacao 0..3 validos, outras espelham)
 * Frames 45..53 = swim  (1 frame/orientacao, STRING 469)
 * Frames 54..71 = cook  (2 frames/orientacao)
 * Frames 72..89 = talk  (2 frames/orientacao)
 * Demais frames inutilizados para acoes. */

static const struct {
    int base_frame;      /* frame inicial na orientacao 0 */
    int frames_per_ori;  /* frames por orientacao (ciclo) */
    float fps;           /* velocidade animacao */
    bool directional;    /* usa 9 orientacoes */
} s_action_table[PARTICIPANT_ANIM_COUNT] = {
    [PARTICIPANT_ANIM_IDLE]      = { 0,  1, 0.0f, true  },
    [PARTICIPANT_ANIM_WALK]      = { 9,  2, 8.0f, true  },
    [PARTICIPANT_ANIM_SIT]       = { 27, 1, 0.0f, true  },
    [PARTICIPANT_ANIM_LIE_DOWN]  = { 36, 1, 0.0f, false }, /* so 4 dirs uteis */
    [PARTICIPANT_ANIM_SWIM]      = { 45, 1, 4.0f, true  }, /* STRING 469 */
    [PARTICIPANT_ANIM_COOK]      = { 54, 2, 3.0f, true  },
    [PARTICIPANT_ANIM_TALK]      = { 72, 2, 2.0f, true  },
};

static inline int clamp_ori(int ori, bool directional) {
    if (!directional) {
        /* deitado: 0=N,2=S,6=O,8=L; outros mapeiam para estes */
        static const int map[9] = {0,0,2,2,2,8,6,6,8};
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
#if defined(BBB_SELFTEST) || defined(TEST_BUILD)
void participant_anim_selftest(void) {
    /* Teste basico de indices */
    assert(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 0, 0.0f) == 0);
    assert(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 4, 0.0f) == 4);
    assert(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.0f) == 9);
    assert(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.125f) == 10); /* 8fps -> frame 1 */
    assert(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.25f) == 9);   /* loop */
    assert(participant_anim_frame(PARTICIPANT_ANIM_SIT, 2, 0.0f) == 29);
    assert(participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 1, 0.0f) == 36); /* mapeia p/ 0 */
    assert(participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 6, 0.0f) == 42); /* mapeia p/ 6 */
    assert(participant_anim_frame(PARTICIPANT_ANIM_SWIM, 3, 0.0f) == 48);     /* STRING 469 */
    assert(participant_anim_frame(PARTICIPANT_ANIM_COOK, 5, 0.0f) == 59);
    assert(participant_anim_frame(PARTICIPANT_ANIM_TALK, 7, 0.0f) == 79);

    assert(participant_anim_frame_count(PARTICIPANT_ANIM_IDLE) == 1);
    assert(participant_anim_frame_count(PARTICIPANT_ANIM_WALK) == 2);
    assert(participant_anim_frame_count(PARTICIPANT_ANIM_SWIM) == 1);

    assert(participant_anim_is_directional(PARTICIPANT_ANIM_WALK) == true);
    assert(participant_anim_is_directional(PARTICIPANT_ANIM_LIE_DOWN) == false);
    assert(participant_anim_is_directional(PARTICIPANT_ANIM_SWIM) == true);

    /* Limites: acao invalida cai em IDLE */
    assert(participant_anim_frame(99, 0, 0.0f) == 0);
    assert(participant_anim_frame_count(99) == 1);
}
#endif
```

**Integração (≤10 linhas) em `house_render.c`:**  
```c
#include "participant_anim.h"
/* No loop de render de cada participante: */
int spr = participant_anim_frame(p->action, p->orientation, g_time);
house_draw_sprite(spr, p->screen_x, p->screen_y);
```

**Notas:**  
- Mapeamento de frames baseado em (inferencia) de layout típico 909/9=101 frames/orientação.  
- `LIE_DOWN` não-direcional: apenas 4 orientações úteis (N,S,O,L), demais espelham.  
- `SWIM` usa STRING 469 "Nadando na piscina".  
- Módulo puro, sem dependências SDL, testável isoladamente.
