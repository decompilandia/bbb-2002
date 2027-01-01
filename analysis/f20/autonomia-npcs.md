# Auditoria de Autonomia dos NPCs

## Evidências (funções/linhas)

| Área | Funções/Linhas-chave |
|------|---------------------|
| **Necessidades & decisão** | `low_need()` (L108-130), `autonomy_action_available()` (L132-160), `autonomy_actor_update()` (L340-410) |
| **Deslocamento** | `walk_order()` (L92, L98, L172, L185), `walk_is_moving()` (L202, L215), perseguição em `autonomy_actor_update()` (L370-385) |
| **Interações sociais** | `autonomy_interact()` (L162-178), `social_result()` (L210-270), `autonomy_social_chance()` (L272-300) |
| **Interações com objetos** | `autonomy_object()` (L180-200), `object_effect()` (L272-338), `autonomy_order()` (L202-225) |
| **FSM/Estados** | `Actor.fsm` (L12, L24, L90, L95, L215, L240, L275-335), `autonomy_fsm_state()` (L302) |
| **Trava em móveis/colisão** | `walk_order()` chamado sem validação de caminho (L92, L98, L172, L185, L383), `rooms_at_point()` só no final (L405) |

---

## Gaps ordenados por impacto jogável

### 1. **CRÍTICO — NPCs travam em móveis/paredes (pathfinding inexistente)**
- `walk_order(id, x, y)` recebe coordenadas brutas; não há verificação de colisão com móveis, paredes ou outros NPCs.
- Perseguição social (L370-385) re-emite `walk_order` a cada frame se distância > 35/25 px, mas **não evita obstáculos**.
- `rooms_at_point()` só atualiza `p->room_id` **após** o movimento (L405), não antes.

### 2. **ALTO — Loop de perseguição infinita sem timeout real**
- `a->timer` zera ao parar de mover (L387), mas **não acumula** enquanto persegue (L377-383).
- Timeout de 30s só dispara se `walk_is_moving()` retornar true; se o pathfinder travar, `walk_is_moving` pode ficar false e o NPC **nunca desiste**.

### 3. **ALTO — Necessidades não impedem ações de forma consistente**
- `low_need()` retorna *string ID* de motivo, mas `autonomy_action_available()` **ignora** o retorno para ações 380-383, 388-389, 391-392 (L132-160).
- `autonomy_interact()` loga motivo mas **prossegue** se `low_need != 0` (L170-176) — bug: deveria retornar `false`.

### 4. **MÉDIO — FSM inconsistente / estados órfãos**
- `strcpy(a->fsm, ...)` em 12+ locais sem enum centralizado; `"DEFAULT"` vs `"WALK"` vs `"WALK_PERSON"` vs `"SLEEP"` etc.
- `social_result()` escreve `fsm` com sufixo `_YES/_NO` (L230), mas `object_effect()` escreve verbos puros (L280-335). Debug/log fica ilegível.

### 5. **MÉDIO — Comida na mesa: race condition / estado sujo**
- `simulation_table_food() >= 0` bloqueia cozinhar (L188), mas **não há lock** entre decisão e `object_effect()` (L300-305).
- Dois NPCs podem passar no `if` e ambos tentarem cozinhar; o segundo aborta com mensagem genérica.

### 6. **BAIXO — Popularidade/fama aplicada fora de ordem**
- `simulation_popularity_add()` chamado **antes** de `log_action()` (L260, L330), mas `log_action` lê `a->action` que pode ter mudado se houver reentrância (não há, mas frágil).

### 7. **BAIXO — Traits hardcoded em múltiplos locais**
- `simulation_trait(id)` comparado com literais 0-11 em `autonomy_social_chance()` (L285-295), `autonomy_actor_update()` (L350-353), `object_effect()` (L280). Adicionar trait exige caça em 3+ funções.

---

## Patches C mínimos (prontos para aplicar)

### Patch 1 — Pathfinding stub + validação de destino (evita travar em móveis)
```c
/* autonomy.h — adicionar */
bool walk_path_clear(int id, int x, int y);   /* stub: true se linha reta livre */

/* autonomy.c — substituir walk_order chamadas por wrapper seguro */
static void safe_walk_order(int id, int x, int y) {
    if (walk_path_clear(id, x, y)) walk_order(id, x, y);
    else { actors[id].action = -1; actors[id].moving = false; }
}
/* Trocar L92, L98, L172, L185, L383 para safe_walk_order */
```

### Patch 2 — Timeout de perseguição acumulativo
```c
/* Em autonomy_actor_update(), bloco a->moving (L370-385) */
if (a->moving) {
    if (walk_is_moving(id)) { a->timer += dt; }
    else {
        a->timer += dt;                 /* acumula mesmo parado */
        if (a->timer > 30) { a->action = -1; a->moving = false; return; }
        if (a->partner >= 0 && valid(a->partner)) {
            Participant *b = game_get_participant(a->partner);
            if (abs(p->x - b->x) > 35 || abs(p->y - b->y) > 25)
                safe_walk_order(id, b->x + 12, b->y + 8);
        }
        return;
    }
}
```

### Patch 3 — Bloquear interação se necessidade baixa (corrige L170-176)
```c
/* autonomy_interact() — substituir bloco L170-176 */
if (!autonomy_action_available(id, partner, action)) {
    int reason = low_need(id, action);
    if (reason) {
        char msg[180];
        snprintf(msg, sizeof msg, menu_get_string(reason), menu_get_string(action));
        eventlog_add(game_get_day(), 6, msg);
    }
    return false;   /* <--- ERA FALTANDO */
}
```

### Patch 4 — Enum centralizado de FSM (debug consistente)
```c
/* autonomy.h */
typedef enum {
    FSM_DEFAULT, FSM_WALK, FSM_WALK_PERSON,
    FSM_TALKING_YES, FSM_TALKING_NO, FSM_JOKING_YES, FSM_JOKING_NO,
    FSM_PRAISE_YES, FSM_PRAISE_NO, FSM_KISSING_YES, FSM_KISSING_NO,
    FSM_DANCING_YES, FSM_DANCING_NO, FSM_FLIRTING_YES, FSM_FLIRTING_NO,
    FSM_SLEEP, FSM_SIT, FSM_SWEEPING, FSM_EXERCISE, FSM_COOKING,
    FSM_WASH, FSM_SHIT, FSM_BATH, FSM_EAT, FSM_STEAL, FSM_CONFESS,
    FSM_SWIM, FSM_PRAISE_SWEEP, FSM_PRAISE_COOK,
    FSM_BREAK_CORRECT, FSM_BREAK_WRONG, FSM_CONSPIRACY_YES, FSM_CONSPIRACY_NO,
    FSM_GOSSIP_YES, FSM_GOSSIP_NO, FSM_RECONCILE_YES, FSM_RECONCILE_NO,
    FSM_SWEAR_YES, FSM_SWEAR_NO
} FsmState;

/* autonomy.c — helpers */
static const char *fsm_name(FsmState s) { static const char *n[] = { ... }; return n[s]; }
static void set_fsm(Actor *a, FsmState s) { strncpy(a->fsm, fsm_name(s), sizeof a->fsm); }

/* Substituir todos strcpy(a->fsm, ...) por set_fsm(a, FSM_*) */
```

### Patch 5 — Lock simples para mesa de comida
```c
/* simulation.h — adicionar */
bool simulation_table_try_cook(int id);   /* retorna true se conseguiu lock */
void simulation_table_release(int id);

/* autonomy.c — L188-194 */
if (action == 408) {
    if (!simulation_table_try_cook(id)) {
        abort_object(id, simulation_table_busy_message(), p);
        return;
    }
}
/* object_effect() case 408 — L300-305 */
if (!a->resolved) {
    if (!simulation_cook_table(id)) { simulation_table_release(id); abort_object(...); return; }
    simulation_table_release(id);
}
```

### Patch 6 — Trait data-driven (elimina magic numbers)
```c
/* autonomy.h */
typedef struct { int id; int social_bonus[13]; float sleep_mult, hunger_mult; } TraitDef;
extern const TraitDef trait_table[];

/* autonomy.c — substituir switches por lookup */
static const TraitDef *tr(int id) { return &trait_table[simulation_trait(id)]; }
/* Ex: L285 -> if (tr(id)->social_bonus[action] != 0) chance += tr(id)->social_bonus[action]; */
```

---

## Teste headless proposto (C + script)

```c
/* test_autonomy.c — compila com -DTEST_AUTONOMY */
#include "autonomy.h"
#include "simulation.h"
#include <assert.h>
#include <stdio.h>

static void reset_world(void) {
    game_init(); daycycle_set_time(0); simulation_reset();
    autonomy_reset();
    for (int i = 0; i < 12; i++) {
        Needs *n = simulation_needs_mut(i);
        n->acceptance = n->fun = n->sleep = n->hunger = n->hygiene = 50;
    }
}

int main(void) {
    /* 1. NPC não deve travar ao perseguir alvo atrás de parede */
    reset_world();
    game_get_participant(0)->x = 100; game_get_participant(0)->y = 100;
    game_get_participant(1)->x = 500; game_get_participant(1)->y = 500; /* sala diferente */
    autonomy_interact(0, 1, 380, -1);
    for (int t = 0; t < 500; t++) autonomy_actor_update(0, simulation_needs_mut(0), 0.1f);
    assert(actors[0].action == -1 || actors[0].moving == false); /* desistiu no timeout */
    printf("TEST 1 PASS: perseguição com timeout\n");

    /* 2. Necessidade baixa bloqueia interação */
    reset_world();
    simulation_needs_mut(0)->fun = 0; /* motivação zerada */
    bool ok = autonomy_interact(0, 1, 381, -1); /* elogiar requer fun >= 25 */
    assert(!ok);
    printf("TEST 2 PASS: necessidade baixa bloqueia\n");

    /* 3. Dois NPCs não cozinham simultaneamente */
    reset_world();
    autonomy_order(0, 0); /* cozinha */
    autonomy_order(1, 0);
    autonomy_actor_update(0, simulation_needs_mut(0), 0.1f);
    autonomy_actor_update(1, simulation_needs_mut(1), 0.1f);
    int cooking = 0;
    for (int i = 0; i < 2; i++) if (actors[i].action == 408) cooking++;
    assert(cooking <= 1);
    printf("TEST 3 PASS: lock mesa comida\n");

    /* 4. FSM enum consistente */
    reset_world();
    autonomy_order(0, 1); /* dormir */
    autonomy_actor_update(0, simulation_needs_mut(0), 0.1f);
    assert(strcmp(autonomy_fsm_state(0), "SLEEP") == 0 ||
           strcmp(autonomy_fsm_state(0), "SIT") == 0);
    printf("TEST 4 PASS: FSM estados conhecidos\n");

    puts("ALL HEADLESS TESTS PASSED");
    return 0;
}
```

**Execução CI sugerida:**
```bash
gcc -DTEST_AUTONOMY -I. -o test_autonomy test_autonomy.c autonomy.c walk.c rooms.c relations.c simulation.c daycycle.c eventlog.c menu.c roster.c pool.c confessional.c -lm
./test_autonomy
```

---

## Resumo de prioridade

| Prioridade | Patch | Esforço | Risco regressão |
|------------|-------|---------|-----------------|
| 1 | Pathfinding stub + safe_walk_order | Baixo | Baixo |
| 2 | Timeout acumulativo perseguição | Baixo | Baixo |
| 3 | Bloqueio real por necessidade | Baixo | Médio (muda comportamento) |
| 4 | Enum FSM centralizado | Médio | Baixo (só strings) |
| 5 | Lock mesa comida | Médio | Médio (estado global) |
| 6 | Trait data-driven | Alto | Alto (refatoração ampla) |

Aplique patches 1-3 imediatamente; 4-5 na próxima sprint; 6 quando houver janela de refatoração.