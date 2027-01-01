# Relatório de Integração: Módulo `pool` (BBB 2002)

## 1. API Pública Exata do Módulo (`pool.h`)

```c
typedef struct { int x, y, w, h; } PoolArea;
typedef struct { bool swimming; float seconds; } SwimState;
typedef struct { float acceptance, hunger, sleep, hygiene, fun; } Needs;

#define POOL_HYGIENE_GAIN_PER_SEC 2.0f
#define POOL_FUN_GAIN_PER_SEC     1.0f
#define POOL_STRING_NADANDO       469

void        pool_area_set(PoolArea *area, int x, int y, int w, int h);
bool        pool_area_contains(const PoolArea *area, int px, int py);
void        swim_state_reset(SwimState *state);
bool        pool_swim_update(SwimState *state, const PoolArea *area,
                             int participant_x, int participant_y,
                             Needs *needs, float dt);
int         pool_selftest(void);
```

## 2. Onde Ligar no Jogo Real (Arquivo/Função Chamadora)

| Arquivo | Função Provável | Ponto de Injeção | Observação |
|---------|-----------------|------------------|------------|
| `simulation.c` | `sim_update_participant()` ou `sim_tick()` | Loop de atualização por participante (jogador + NPCs) | Chamar `pool_swim_update()` com `dt` do frame; requer `PoolArea` global da casa e `SwimState` por participante (inferência) |
| `autonomy.c` | `autonomy_decide_action()` | Antes de escolher ação autônoma, se `pool_area_contains()` e `needs.hygiene < 70 || needs.fun < 70` | Iniciar natação autônoma; string 469 ("nadando") aparece no HUD (inferência) |
| `game.c` | `game_handle_interact_pool()` | Ao jogador acionar "Entrar na piscina" (ação direta) | Setar `state->swimming = true` via `pool_swim_update()` com `dt=0` no primeiro frame (inferência) |
| `house_render.c` | `house_get_pool_rect()` | Fornecer `PoolArea` fixa do lote (coordenadas isométricas convertidas) | Única fonte de geometria da piscina; usada por simulação e autonomia (inferência) |
| `hud.c` | `hud_draw_status()` | Se `state->swimming` desenhar STRING 469 | Já existe tabela de strings; apenas ler flag (inferência) |

> **Nota**: `Needs` já existe no participante; `SwimState` deve ser adicionado ao struct do participante (ex: `Participant.swim`). `PoolArea` é singleton por casa.

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

**Arquivo: `simulation.c`** (trecho no loop de atualização por participante)

```c
/* Includes necessários */
#include "pool.h"
#include "participant.h"   /* struct Participant { ..., SwimState swim; Needs needs; int x, y; } */
#include "house.h"         /* extern PoolArea g_house_pool_area; */

/* Dentro de sim_update_participant(Participant *p, float dt) ou sim_tick() */
void sim_update_participant(Participant *p, float dt)
{
    /* ... código existente ... */

    /* Atualiza estado de natação e necessidades */
    if (g_house_pool_area.w > 0 && g_house_pool_area.h > 0) {
        pool_swim_update(&p->swim, &g_house_pool_area,
                         p->x, p->y, &p->needs, dt);
    }

    /* ... código existente ... */
}
```

**Arquivo: `autonomy.c`** (trecho na decisão de ação)

```c
#include "pool.h"
#include "participant.h"
#include "house.h"

Action autonomy_decide_action(Participant *p)
{
    /* ... código existente ... */

    if (g_house_pool_area.w > 0 &&
        pool_area_contains(&g_house_pool_area, p->x, p->y) &&
        (p->needs.hygiene < 70.0f || p->needs.fun < 70.0f) &&
        !p->swim.swimming) {
        return ACTION_SWIM;   /* ACTION_SWIM já definido em action.h (inferência) */
    }

    /* ... código existente ... */
}
```

**Arquivo: `house_render.c`** (expor área da piscina)

```c
#include "pool.h"
#include "house.h"

PoolArea g_house_pool_area = {0};

void house_init_pool_area(int iso_x, int iso_y, int iso_w, int iso_h)
{
    /* Conversão isométrica para coordenadas de simulação (inferência) */
    pool_area_set(&g_house_pool_area, iso_x, iso_y, iso_w, iso_h);
}
```

## 4. Asserts de Selftest Nomeados (Prova de Ligação)

Executar `pool_selftest()` após integração valida:

| Assert Nomeado | Condição Verificada |
|----------------|---------------------|
| `POOL_AREA_CONTAINS_INSIDE` | `pool_area_contains(&area, 5, 5) == true` |
| `POOL_AREA_CONTAINS_EDGE` | `pool_area_contains(&area, 14, 14) == true` |
| `POOL_AREA_CONTAINS_OUTSIDE_X` | `pool_area_contains(&area, 15, 5) == false` |
| `POOL_AREA_CONTAINS_OUTSIDE_Y` | `pool_area_contains(&area, 5, 15) == false` |
| `POOL_AREA_CONTAINS_NEGATIVE` | `pool_area_contains(&area, 4, 5) == false` |
| `POOL_AREA_CONTAINS_NULL` | `pool_area_contains(NULL, 5, 5) == false` |
| `POOL_AREA_INVALID_ZERO_W` | `pool_area_contains(&invalid, 0, 0) == false` |
| `SWIM_STATE_RESET_ZERO` | `state.swimming == false && state.seconds == 0.0f` |
| `SWIM_UPDATE_NULL_STATE` | `pool_swim_update(NULL, ...) == false` |
| `SWIM_UPDATE_NULL_AREA` | `pool_swim_update(&state, NULL, ...) == false` |
| `SWIM_UPDATE_NULL_NEEDS` | `pool_swim_update(&state, &area, ..., NULL, ...) == false` |
| `SWIM_UPDATE_ENTER_GAIN` | `state.swimming == true && state.seconds == 2.0f && hygiene == 34.0f && fun == 33.0f` |
| `SWIM_UPDATE_ACCUMULATE` | `state.seconds == 3.0f` após 2s + 1s |
| `SWIM_UPDATE_EXIT_RESET` | `state.swimming == false && state.seconds == 0.0f` ao sair |
| `SWIM_UPDATE_NO_GAIN_OUTSIDE` | `hygiene/fun` inalterados fora da piscina |
| `SWIM_UPDATE_CLAMP_100` | `hygiene/fun` saturam em 100.0f |
| `SWIM_UPDATE_NEGATIVE_DT_ZERO` | `dt < 0` tratado como 0; `seconds` não decrementa |

**Critério de Sucesso**: `pool_selftest()` retorna 0 e imprime `pool_selftest: PASS (string 469)`.