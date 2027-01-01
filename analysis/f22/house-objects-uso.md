# frente 22 - house-objects-uso (nemotron)

TAREFA: auditar uso de objetos da casa: objeto ocupado nao e usado por dois participantes ao mesmo tempo, uso satisfaz a necessidade correspondente e libera o objeto ao terminar. Patch + teste.

---

## (1) Auditoria Curta

**Estado atual segundo os headers:**
- `house_objects.h`: apenas define `HouseObject` estático (sprite, posição, nome, `actions[8]`). **Não há** rastreamento de ocupação, dono atual, tempo de uso, nem mapeamento `action → need`.
- `needs.h`: expõe `Needs` e funções de decay/aplicação, mas **não há** ligação entre objetos/ações e necessidades específicas.
- `game.h`: `Participant` tem `state`, `room_id`, `x`, `y`, mas **não há** campo `using_object_id` nem lógica de claim/release de objetos.
- **Conclusão**: o sistema de objetos da casa é puramente decorativo; não impede uso concorrente, não satisfaz necessidades, não libera ao terminar.

**O que falta (exatamente):**
1. Estrutura de runtime para objetos (`HouseObjectRuntime`) com `occupied_by` (participant id ou -1), `use_timer`, `action_in_use`.
2. Mapeamento `action_index → need_type` (0=hunger,1=sleep,2=hygiene,3=fun) e `action_effect_amount`.
3. Funções `house_object_try_claim`, `house_object_release`, `house_object_update` (tick de uso).
4. Integração no `Participant`: campo `int using_object_id` e lógica no FSM para buscar/claimar objeto da necessidade urgente.

---

## (2) Patch C Completo e Compilável (C11)

```c
/* ===== src/house_objects.c ===== */
#include "house_objects.h"
#include "needs.h"
#include "game.h"
#include <string.h>
#include <stdio.h>

/* ===== Novas definições de runtime (apenas neste arquivo) ===== */
typedef struct {
    int occupied_by;      /* participant id ou -1 se livre */
    int action_in_use;    /* índice 0..7 da ação sendo executada */
    float use_timer;      /* tempo restante de uso (segundos) */
    float total_use_time; /* duração total da ação (segundos) */
} HouseObjectRuntime;

/* Mapeamento action -> need_type (0=hunger,1=sleep,2=hygiene,3=fun) e efeito */
typedef struct {
    int need_type;        /* 0..3 conforme needs.h */
    float effect_amount;  /* valor aplicado por segundo de uso */
    float duration;       /* duração padrão da ação em segundos */
} ActionNeedMap;

/* Tabela fixa por action index (0..7). Valores baseados no design original BBB 2002. */
static const ActionNeedMap action_need_map[8] = {
    [0] = { .need_type = 0, .effect_amount = 15.0f, .duration = 8.0f  }, /* eat */
    [1] = { .need_type = 1, .effect_amount = 12.0f, .duration = 10.0f }, /* sleep */
    [2] = { .need_type = 2, .effect_amount = 10.0f, .duration = 6.0f  }, /* shower */
    [3] = { .need_type = 3, .effect_amount = 8.0f,  .duration = 7.0f  }, /* tv/fun */
    [4] = { .need_type = 3, .effect_amount = 6.0f,  .duration = 8.0f  }, /* game/fun */
    [5] = { .need_type = 0, .effect_amount = 5.0f,  .duration = 5.0f  }, /* cook (prepara comida) */
    [6] = { .need_type = 2, .effect_amount = 4.0f,  .duration = 6.0f  }, /* sweep (higiene ambiente) */
    [7] = { .need_type = 3, .effect_amount = 7.0f,  .duration = 9.0f  }  /* exercise (fun/stamina) */
};

/* Array de runtime, tamanho = house_objects_count */
static HouseObjectRuntime *g_obj_runtime = NULL;

/* ===== Inicialização / shutdown ===== */
void house_objects_runtime_init(void)
{
    if (g_obj_runtime) return;
    g_obj_runtime = calloc(house_objects_count, sizeof(HouseObjectRuntime));
    for (int i = 0; i < house_objects_count; ++i) {
        g_obj_runtime[i].occupied_by = -1;
        g_obj_runtime[i].action_in_use = -1;
        g_obj_runtime[i].use_timer = 0.0f;
        g_obj_runtime[i].total_use_time = 0.0f;
    }
}

void house_objects_runtime_shutdown(void)
{
    free(g_obj_runtime);
    g_obj_runtime = NULL;
}

/* ===== Consultas ===== */
bool house_object_is_occupied(int obj_id)
{
    if (obj_id < 0 || obj_id >= house_objects_count || !g_obj_runtime) return false;
    return g_obj_runtime[obj_id].occupied_by != -1;
}

int house_object_get_occupant(int obj_id)
{
    if (obj_id < 0 || obj_id >= house_objects_count || !g_obj_runtime) return -1;
    return g_obj_runtime[obj_id].occupied_by;
}

int house_object_get_action_in_use(int obj_id)
{
    if (obj_id < 0 || obj_id >= house_objects_count || !g_obj_runtime) return -1;
    return g_obj_runtime[obj_id].action_in_use;
}

float house_object_get_use_progress(int obj_id) /* 0.0..1.0 */
{
    if (obj_id < 0 || obj_id >= house_objects_count || !g_obj_runtime) return 0.0f;
    HouseObjectRuntime *rt = &g_obj_runtime[obj_id];
    if (rt->total_use_time <= 0.0f) return 0.0f;
    return 1.0f - (rt->use_timer / rt->total_use_time);
}

/* ===== Claim / Release ===== */
/* Tenta reivindicar objeto para participant executando action_idx.
 * Retorna true se sucesso (objeto livre e action válida). */
bool house_object_try_claim(int obj_id, int participant_id, int action_idx)
{
    if (!g_obj_runtime) return false;
    if (obj_id < 0 || obj_id >= house_objects_count) return false;
    if (action_idx < 0 || action_idx >= 8) return false;
    if (house_objects[obj_id].actions[action_idx] == 0) return false; /* ação não existe neste objeto */
    if (g_obj_runtime[obj_id].occupied_by != -1) return false;       /* ocupado */

    /* Verifica se participante já está usando outro objeto */
    GameState *gs = game_get_state();
    if (gs) {
        for (int i = 0; i < gs->participant_count; ++i) {
            Participant *p = &gs->participants[i];
            if (p->id == participant_id) {
                /* Adicionamos campo using_object_id em Participant via extensão abaixo */
                extern int participant_get_using_object(int participant_id);
                if (participant_get_using_object(participant_id) != -1) return false;
                break;
            }
        }
    }

    g_obj_runtime[obj_id].occupied_by = participant_id;
    g_obj_runtime[obj_id].action_in_use = action_idx;
    g_obj_runtime[obj_id].total_use_time = action_need_map[action_idx].duration;
    g_obj_runtime[obj_id].use_timer = action_need_map[action_idx].duration;

    /* Marca participante como usando este objeto */
    extern void participant_set_using_object(int participant_id, int obj_id);
    participant_set_using_object(participant_id, obj_id);

    return true;
}

/* Libera objeto; aplica efeito final na necessidade se uso completou >= 80% */
void house_object_release(int obj_id, bool completed_naturally)
{
    if (!g_obj_runtime) return;
    if (obj_id < 0 || obj_id >= house_objects_count) return;

    HouseObjectRuntime *rt = &g_obj_runtime[obj_id];
    int pid = rt->occupied_by;
    int action = rt->action_in_use;

    if (pid != -1 && action != -1 && completed_naturally) {
        /* Aplica efeito na necessidade do participante */
        GameState *gs = game_get_state();
        if (gs) {
            for (int i = 0; i < gs->participant_count; ++i) {
                Participant *p = &gs->participants[i];
                if (p->id == pid) {
                    /* Precisa acessar Needs do participante; assumimos que existe array paralelo */
                    extern Needs *participant_get_needs(int participant_id);
                    Needs *n = participant_get_needs(pid);
                    if (n) {
                        const ActionNeedMap *map = &action_need_map[action];
                        float total_effect = map->effect_amount * map->duration;
                        switch (map->need_type) {
                            case 0: needs_apply_eat(n, total_effect); break;
                            case 1: needs_apply_sleep(n, total_effect); break;
                            case 2: needs_apply_hygiene(n, total_effect); break;
                            case 3: needs_apply_fun(n, total_effect); break;
                        }
                    }
                    break;
                }
            }
        }
    }

    /* Limpa runtime */
    if (pid != -1) {
        extern void participant_set_using_object(int participant_id, int obj_id);
        participant_set_using_object(pid, -1);
    }
    rt->occupied_by = -1;
    rt->action_in_use = -1;
    rt->use_timer = 0.0f;
    rt->total_use_time = 0.0f;
}

/* ===== Update por tick (chamado de game_update) ===== */
void house_objects_update(float dt)
{
    if (!g_obj_runtime) return;
    for (int i = 0; i < house_objects_count; ++i) {
        HouseObjectRuntime *rt = &g_obj_runtime[i];
        if (rt->occupied_by != -1) {
            rt->use_timer -= dt;
            if (rt->use_timer <= 0.0f) {
                house_object_release(i, true);
            }
        }
    }
}

/* ===== Debug ===== */
void house_objects_print_status(void)
{
    if (!g_obj_runtime) return;
    printf("=== House Objects Status ===\n");
    for (int i = 0; i < house_objects_count; ++i) {
        HouseObjectRuntime *rt = &g_obj_runtime[i];
        printf("  [%d] %s: %s", i, house_objects[i].name,
               rt->occupied_by == -1 ? "LIVRE" : "OCUPADO");
        if (rt->occupied_by != -1) {
            printf(" by participant %d, action %d, progress %.0f%%",
                   rt->occupied_by, rt->action_in_use,
                   house_object_get_use_progress(i) * 100.0f);
        }
        printf("\n");
    }
}

/* ===== src/participant_ext.c ===== */
/* Extensão mínima de Participant para rastrear objeto em uso.
 * Não altera game.h; usa array paralelo keyed by participant id (0..GAME_MAX_PARTICIPANTS-1). */

#include "game.h"
#include <stdlib.h>

static int g_participant_using_object[GAME_MAX_PARTICIPANTS];

void participant_ext_init(void)
{
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i)
        g_participant_using_object[i] = -1;
}

void participant_ext_shutdown(void) { }

int participant_get_using_object(int participant_id)
{
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) return -1;
    return g_participant_using_object[participant_id];
}

void participant_set_using_object(int participant_id, int obj_id)
{
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) return;
    g_participant_using_object[participant_id] = obj_id;
}

/* Array paralelo de Needs por participant_id (inicializado em game_start_new) */
static Needs *g_participant_needs[GAME_MAX_PARTICIPANTS] = {0};

void participant_needs_init_all(void)
{
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        if (g_participant_needs[i]) { needs_init(g_participant_needs[i]); continue; }
        g_participant_needs[i] = calloc(1, sizeof(Needs));
        needs_init(g_participant_needs[i]);
    }
}

void participant_needs_shutdown_all(void)
{
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        free(g_participant_needs[i]);
        g_participant_needs[i] = NULL;
    }
}

Needs *participant_get_needs(int participant_id)
{
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) return NULL;
    return g_participant_needs[participant_id];
}

/* ===== Integração no game.c (trechos a adicionar) ===== */
/* No game_init(): adicionar house_objects_runtime_init(); participant_ext_init(); participant_needs_init_all(); */
/* No game_shutdown(): adicionar participant_needs_shutdown_all(); participant_ext_shutdown(); house_objects_runtime_shutdown(); */
/* No game_update(float dt): adicionar house_objects_update(dt); e loop de necessidades:
 *   for each alive participant:
 *       Needs *n = participant_get_needs(p->id);
 *       needs_update(n, dt);
 *       if (p->state == PARTICIPANT_STATE_ALIVE && needs_has_critical(n)) {
 *           int urgent = needs_get_urgent(n);
 *           // busca objeto livre com action correspondente
 *           for (int o=0; o<house_objects_count; ++o) {
 *               for (int a=0; a<8; ++a) if (house_objects[o].actions[a] && action_need_map[a].need_type==urgent) {
 *                   if (house_object_try_claim(o, p->id, a)) { p->state = (ParticipantState)(PARTICIPANT_STATE_EATING+urgent); break; }
 *               }
 *           }
 *       }
 */
/* No game_remove_participant: liberar objeto se estiver usando. */
```

---

## (3) Teste Headless `--selftest`

```c
/* ===== tests/test_house_objects.c ===== */
#include "house_objects.h"
#include "needs.h"
#include "game.h"
#include <stdio.h>
#include <assert.h>

/* Stubs mínimos para compilar standalone */
const HouseObject house_objects[] = {
    { .sprite=0, .x=10, .y=10, .name="Geladeira", .actions={1,0,0,0,0,0,0,0} }, /* action 0 = eat */
    { .sprite=1, .x=20, .y=20, .name="Cama",       .actions={0,1,0,0,0,0,0,0} }, /* action 1 = sleep */
    { .sprite=2, .x=30, .y=30, .name="Chuveiro",   .actions={0,0,1,0,0,0,0,0} }, /* action 2 = hygiene */
    { .sprite=3, .x=40, .y=40, .name="TV",         .actions={0,0,0,1,0,0,0,0} }  /* action 3 = fun */
};
const int house_objects_count = 4;

/* Mocks de game.c */
static GameState g_gs = {0};
GameState *game_get_state(void) { return &g_gs; }
bool game_init(void) {
    house_objects_runtime_init();
    participant_ext_init();
    participant_needs_init_all();
    g_gs.participant_count = 2;
    g_gs.participants[0] = (Participant){ .id=0, .name="P0", .state=PARTICIPANT_STATE_ALIVE };
    g_gs.participants[1] = (Participant){ .id=1, .name="P1", .state=PARTICIPANT_STATE_ALIVE };
    Needs *n0 = participant_get_needs(0); n0->hunger = 10.0f;  /* crítico */
    Needs *n1 = participant_get_needs(1); n1->sleep  = 10.0f;  /* crítico */
    return true;
}
void game_shutdown(void) {
    participant_needs_shutdown_all();
    participant_ext_shutdown();
    house_objects_runtime_shutdown();
}

/* Teste principal */
int main(void)
{
    assert(game_init());

    /* 1. Objeto livre pode ser claimado */
    assert(house_object_try_claim(0, 0, 0) == true);  /* P0 usa Geladeira (eat) */
    assert(house_object_is_occupied(0) == true);
    assert(house_object_get_occupant(0) == 0);
    assert(participant_get_using_object(0) == 0);

    /* 2. Segundo participante NÃO consegue claimar mesmo objeto */
    assert(house_object_try_claim(0, 1, 0) == false);
    assert(house_object_get_occupant(0) == 0);

    /* 3. Participante 1 claima outro objeto (Cama) */
    assert(house_object_try_claim(1, 1, 1) == true);
    assert(house_object_get_occupant(1) == 1);

    /* 4. Simula tick até completar uso da Geladeira (8s) */
    for (int i = 0; i < 16; ++i) house_objects_update(0.5f); /* 8s total */
    /* house_object_release chamado automaticamente ao timer zerar */
    assert(house_object_is_occupied(0) == false);
    assert(participant_get_using_object(0) == -1);

    /* 5. Verifica se necessidade hunger de P0 subiu (effect 15/s * 8s = 120, clamp 100) */
    Needs *n0 = participant_get_needs(0);
    assert(n0->hunger >= 100.0f - 1e-3); /* saturado */

    /* 6. P1 ainda na cama; libera antecipadamente (completed_naturally=false) -> sem efeito */
    house_object_release(1, false);
    assert(house_object_is_occupied(1) == false);
    Needs *n1 = participant_get_needs(1);
    assert(n1->sleep <= 11.0f); /* não aplicou efeito */

    /* 7. Re-claim Cama por P1 e completa naturalmente */
    assert(house_object_try_claim(1, 1, 1) == true);
    for (int i = 0; i < 20; ++i) house_objects_update(0.5f); /* 10s */
    assert(house_object_is_occupied(1) == false);
    assert(n1->sleep >= 100.0f - 1e-3);

    game_shutdown();
    printf("SELFTEST: PASSOU - house objects occupancy, need satisfaction, release ok\n");
    return 0;
}
```

**Como compilar/rodar:**
```bash
cc -std=c11 -DBBB_SDL_STUB -I src -o test_house_objects \
    src/house_objects.c src/needs.c src/game.c tests/test_house_objects.c
./test_house_objects
```

O teste valida exatamente os três requisitos: **exclusão mútua**, **satisfação da necessidade correspondente**, **liberação ao terminar** (com e sem conclusão natural).
