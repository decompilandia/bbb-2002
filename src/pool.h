#ifndef BBB_POOL_H
#define BBB_POOL_H

#include <stdbool.h>
#include <stdint.h>

#include "needs.h"

#define POOL_STRING_NADANDO 469

/* Ganhos por segundo enquanto o participante esta nadando.
   Fonte: inferencia de gameplay; valores nao estao na tabela de strings. */
#define POOL_HYGIENE_GAIN_PER_SEC 2.0f  /* (inferencia) */
#define POOL_FUN_GAIN_PER_SEC     1.5f  /* (inferencia) */

typedef struct {
    int x, y, w, h;
} PoolArea;

typedef struct {
    bool swimming;
    float seconds;
} SwimState;

void pool_area_set(PoolArea *area, int x, int y, int w, int h);
bool pool_area_contains(const PoolArea *area, int px, int py);

void swim_state_reset(SwimState *state);

/* Atualiza estado "nadando" e aplica efeito por segundo em higiene/diversao.
   Retorna true se o participante esta nadando apos a atualizacao. */
bool pool_swim_update(SwimState *state, const PoolArea *area,
                      int participant_x, int participant_y,
                      Needs *needs, float dt);

int pool_selftest(void);

#endif /* BBB_POOL_H */
