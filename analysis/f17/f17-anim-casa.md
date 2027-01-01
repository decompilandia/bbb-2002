# Relatório de Integração: `participant_anim` (Frente 17 - BBB 2002)

## 1. API Pública Exata do Módulo Embutido

**Arquivo:** `participant_anim.h` (inferido do uso em `participant_anim.c`)

```c
/* Tipos */
typedef enum {
    PARTICIPANT_ANIM_IDLE      = 0,
    PARTICIPANT_ANIM_WALK      = 1,
    PARTICIPANT_ANIM_SIT       = 2,
    PARTICIPANT_ANIM_LIE_DOWN  = 3,
    PARTICIPANT_ANIM_SWIM      = 4,  /* STRING 469 no DAT original */
    PARTICIPANT_ANIM_COOK      = 5,
    PARTICIPANT_ANIM_TALK      = 6,
    PARTICIPANT_ANIM_COUNT     = 7
} participant_anim_action_t;

/* Funções */
int  participant_anim_frame(participant_anim_action_t action, int orientation, float time);
int  participant_anim_frame_count(participant_anim_action_t action);
bool participant_anim_is_directional(participant_anim_action_t action);
int  participant_anim_selftest(void);  /* Apenas compilação debug/selftest */
```

**Constantes de Layout (Banco 909 - 909 sprites):**
- 9 orientações × 101 frames/orientação (total 909).
- Mapeamento de ação → `base_frame` / `frames_per_ori` / `fps` / `directional` conforme tabela estática `s_action_table` no código.

---

## 2. Onde Ligar no Jogo Real (Inferências Marcadas)

| Arquivo Alvo | Função/Contexto Provável | Ponto de Chamada | Justificativa (Strings/DAT/Manual) |
| :--- | :--- | :--- | :--- |
| **`house_render.c`** | `house_render_participant()` / `iso_draw_participant()` | **Substituir** cálculo manual de `frame_id` por `participant_anim_frame(action, ori, sim_time)` | Render da casa usa banco 909 (participantes). Ações mapeiam para strings de interação (ex: "Cozinhar", "Dormir", "Nadar" - STRING 469). |
| **`simulation.c`** | `participant_update_action()` / `autonomy_tick()` | **Definir** `p->anim_action` (enum `participant_anim_action_t`) baseado no estado da FSM/autonomia | Autonomia define ação atual (caminhar, interagir objeto). Necessário expor ação para render. |
| **`game.c`** | `game_tick()` / `main_loop()` | Passar `sim_time` (float, segundos) para render | `participant_anim_frame` exige `time` para ações cíclicas (WALK 8fps, COOK 3fps, TALK 2fps, SWIM 4fps). |
| **`autonomy.c`** | `autonomy_select_interaction()` | Mapear `interaction_id` → `participant_anim_action_t` | Interações do DAT (cozinhar, dormir, nadar, conversar) mapeiam 1:1 para enums da tabela. |

> **(inferência)** `house_render.c`/`iso.c` atualmente calculam offset de sprite via `participant->state * stride + orientation`. A ligação exige trocar `state` pelo enum `participant_anim_action_t` e usar `participant_anim_frame()`.

---

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

**Arquivo:** `house_render.c` (ou `iso.c` onde ocorre o blit do participante)

```c
/* house_render.c - Incluir header */
#include "participant_anim.h"

/* Dentro da função de draw do participante (ex: iso_draw_participant / house_render_participant) */
/* SUBSTITUIR lógica antiga de frame_idx por: */

static int participant_get_anim_frame(const Participant *p, float sim_time)
{
    /* Mapeamento estado interno -> enum ação (inferência baseada em strings DAT) */
    participant_anim_action_t action = PARTICIPANT_ANIM_IDLE;
    switch (p->current_action) { /* Assumindo campo current_action no struct Participant */
        case ACTION_WALK:       action = PARTICIPANT_ANIM_WALK; break;
        case ACTION_SIT:        action = PARTICIPANT_ANIM_SIT; break;
        case ACTION_SLEEP:      action = PARTICIPANT_ANIM_LIE_DOWN; break;
        case ACTION_SWIM:       action = PARTICIPANT_ANIM_SWIM; break;  /* STRING 469 */
        case ACTION_COOK:       action = PARTICIPANT_ANIM_COOK; break;
        case ACTION_TALK:       action = PARTICIPANT_ANIM_TALK; break;
        default:                action = PARTICIPANT_ANIM_IDLE; break;
    }

    /* Orientação 0-8 (N, NE, E, SE, S, SW, W, NW, ?) */
    int ori = p->orientation % 9;

    return participant_anim_frame(action, ori, sim_time);
}

/* No local do blit: */
int frame_id = participant_get_anim_frame(p, g_game_sim_time); /* g_game_sim_time em segundos */
/* blit_sprite(bank_909, frame_id, x, y); */
```

**Nota:** `g_game_sim_time` deve ser float global atualizado em `game.c` (`+= dt`). Não quebra `-DBBB_SDL_STUB` (sem dependências SDL).

---

## 4. Asserts de Selftest Nomeados (Prova de Ligação)

Adicionar em `participant_anim.c` (bloco `participant_anim_selftest`) ou suite de teste dedicada:

```c
/* --- Asserts de Ligação (Integration Proof) --- */
#define ASSERT_LINK(name, expr) \
    do { if (!(expr)) { printf("LINK FAIL: %s\n", name); failures++; } \
         else { printf("LINK PASS: %s\n", name); } } while(0)

    /* 1. Banco 909: frames calculados não estouram 909 (9 ori * 101 frames) */
    ASSERT_LINK("bank909_bounds_walk_max",
        participant_anim_frame(PARTICIPANT_ANIM_WALK, 8, 1.0f) < 909);
    ASSERT_LINK("bank909_bounds_cook_max",
        participant_anim_frame(PARTICIPANT_ANIM_COOK, 8, 1.0f) < 909);

    /* 2. Orientação deitada (LIE_DOWN) mapeia apenas 4 dirs válidas (0,2,6,8) */
    ASSERT_LINK("lie_down_ori_map_N",
        participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 0, 0) == 36);
    ASSERT_LINK("lie_down_ori_map_S",
        participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 4, 0) == 36 + 2*1); /* ori 4->2 */
    ASSERT_LINK("lie_down_ori_map_W",
        participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 6, 0) == 36 + 6*1);
    ASSERT_LINK("lie_down_ori_map_E",
        participant_anim_frame(PARTICIPANT_ANIM_LIE_DOWN, 2, 0) == 36 + 2*1); /* ori 2 válido */

    /* 3. SWIM usa STRING 469 (índice 45 base, ori 0) -> frame 45 */
    ASSERT_LINK("swim_string469_base",
        participant_anim_frame(PARTICIPANT_ANIM_SWIM, 0, 0) == 45);

    /* 4. Ciclo temporal: WALK 8fps troca frame a cada 0.125s */
    ASSERT_LINK("walk_8fps_tick_0",
        participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.00f) == 9);
    ASSERT_LINK("walk_8fps_tick_1",
        participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.125f) == 10);
    ASSERT_LINK("walk_8fps_tick_2_loop",
        participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.250f) == 9);

    /* 5. Ação inválida cai em IDLE (frame 0..8) sem crash */
    ASSERT_LINK("invalid_action_safe",
        participant_anim_frame(999, 5, 0.0f) >= 0 &&
        participant_anim_frame(999, 5, 0.0f) <= 8);
```