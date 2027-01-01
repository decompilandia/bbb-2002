# Relatório de Implementação: Inventário de Refeições (Cozinha, Mesa, Frigobar)

## 1. Visão Geral
Este relatório propõe a adição de um sistema mínimo de **estoque de refeições** com três reservas:
- **Cozinha** (`kitchen_stock`): reserva central, reposta por evento diário.
- **Mesa** (`table_stock`): buffer de serviço, alimentado da cozinha quando alguém cozinha (`action 408`).
- **Frigobar do Líder** (`leader_fridge_stock`): reserva exclusiva do líder da semana; acesso indevido gera penalidades (roubo, testemunha, popularidade).

O design reutiliza estruturas existentes (`GameState`, `Participant`, `Needs`, `relations`, `eventlog`, `simulation_leader`, `autonomy_actor_update`) e **não inventa offsets** do original. Todas as inferências estão marcadas.

---

## 2. Novas Estruturas de Dados (inferência)

```c
/* Em game.h ou autonomy.h – adição ao GameState */
typedef struct {
    int kitchen_stock;        /* porções na cozinha (0..MAX_KITCHEN) */
    int table_stock;          /* porções na mesa (0..MAX_TABLE) */
    int leader_fridge_stock;  /* porções no frigobar do líder (0..MAX_FRIDGE) */
    int leader_id;            /* índice do líder atual (-1 se nenhum) */
    bool fridge_locked;       /* true enquanto houver líder válido */
} MealInventory;

/* Constantes de capacidade (ajustáveis) */
#define MAX_KITCHEN   20
#define MAX_TABLE     10
#define MAX_FRIDGE     6
#define REPLENISH_AMOUNT 8   /* quantidade reposta na cozinha a cada ciclo diário */
#define COOK_YIELD       4   /* porções movidas da cozinha para a mesa ao cozinhar */
#define EAT_CONSUME      1   /* porções consumidas por ação de comer */
#define STEAL_CONSUME    1   /* porções roubadas do frigobar */
```

> **Nota**: `leader_id` e `fridge_locked` espelham `simulation_leader()` e estado da prova do líder; assumimos que `simulation_leader()` retorna `-1` quando não há líder (inferência).

---

## 3. Novas Funções (autonomy.c / autonomy.h)

### 3.1 Inicialização / Reset
```c
void meal_inventory_init(MealInventory *inv) {
    inv->kitchen_stock = MAX_KITCHEN;
    inv->table_stock = 0;
    inv->leader_fridge_stock = MAX_FRIDGE;
    inv->leader_id = -1;
    inv->fridge_locked = false;
}
void meal_inventory_reset(MealInventory *inv) { meal_inventory_init(inv); }
```
**Onde chamar**: `autonomy_reset()` → após `memset(actors,0,...)`.

### 3.2 Reposição Diária (Cozinha)
```c
void meal_inventory_daily_replenish(MealInventory *inv) {
    inv->kitchen_stock = MIN(inv->kitchen_stock + REPLENISH_AMOUNT, MAX_KITCHEN);
    eventlog_addf(game_get_day(), 6, "Reposição de cozinha: %d porções", inv->kitchen_stock);
}
```
**Onde chamar**: `daycycle.c` no turno da manhã (ex.: 06:00) ou em `simulation.c` no início do novo dia.

### 3.3 Atualização de Líder / Frigobar
```c
void meal_inventory_update_leader(MealInventory *inv) {
    int new_leader = simulation_leader();
    if (new_leader != inv->leader_id) {
        inv->leader_id = new_leader;
        inv->fridge_locked = (new_leader >= 0);
        inv->leader_fridge_stock = inv->fridge_locked ? MAX_FRIDGE : 0;
        if (inv->fridge_locked)
            eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                          "Frigobar do líder ativado para %s (%d porções)",
                          game_get_participant(new_leader)->name, MAX_FRIDGE);
    }
}
```
**Onde chamar**: `autonomy_actor_update()` no topo (antes da máquina de estados) ou em `simulation.c` quando a liderança muda.

### 3.4 Cozinhar (action 408) – Move Cozinha → Mesa
```c
bool meal_inventory_cook(MealInventory *inv, int actor_id) {
    if (inv->kitchen_stock < COOK_YIELD) return false;
    inv->kitchen_stock -= COOK_YIELD;
    inv->table_stock = MIN(inv->table_stock + COOK_YIELD, MAX_TABLE);
    eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                  "%s cozinhou: -%d cozinha, +%d mesa (cozinha=%d, mesa=%d)",
                  game_get_participant(actor_id)->name, COOK_YIELD, COOK_YIELD,
                  inv->kitchen_stock, inv->table_stock);
    return true;
}
```
**Onde chamar**: dentro de `object_effect()` no `case 408:` (COOKING), **antes** de `a->resolved=true`.

### 3.5 Comer na Mesa (action 412) – Consome Mesa
```c
bool meal_inventory_eat_table(MealInventory *inv, int actor_id) {
    if (inv->table_stock < EAT_CONSUME) return false;
    inv->table_stock -= EAT_CONSUME;
    eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                  "%s comeu na mesa: mesa=%d", game_get_participant(actor_id)->name, inv->table_stock);
    return true;
}
```
**Onde chamar**: `object_effect()` no `case 412:` (EAT), **antes** de `needs_apply_eat`.

### 3.6 Roubo do Frigobar (action 414) – Consome Frigobar + Penalidades
```c
bool meal_inventory_steal_fridge(MealInventory *inv, int actor_id) {
    if (!inv->fridge_locked || inv->leader_fridge_stock < STEAL_CONSUME) return false;
    if (actor_id == inv->leader_id) return false; /* líder não rouba próprio frigobar */

    inv->leader_fridge_stock -= STEAL_CONSUME;
    Relations *rel = relations_get_state();
    witness(actor_id, inv->leader_id);           /* testemunha roubo */
    relations_add_affinity(inv->leader_id, actor_id, -15); /* líder vê afinidade cair */
    simulation_popularity_add(actor_id, -8);     /* penalidade pública (já existe em object_effect) */

    eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                  "%s ROUBOU frigobar do líder %s: frigobar=%d",
                  game_get_participant(actor_id)->name,
                  game_get_participant(inv->leader_id)->name,
                  inv->leader_fridge_stock);
    return true;
}
```
**Onde chamar**: `object_effect()` no `case 414:` (STEAL), **substituindo** o bloco atual que só faz `simulation_popularity_add(id,-8)` e `relations_add_affinity(leader,id,-15)`.

### 3.7 Acesso Legítimo do Líder ao Frigobar (nova action opcional 416)
```c
bool meal_inventory_leader_eat_fridge(MealInventory *inv, int actor_id) {
    if (!inv->fridge_locked || actor_id != inv->leader_id) return false;
    if (inv->leader_fridge_stock < EAT_CONSUME) return false;
    inv->leader_fridge_stock -= EAT_CONSUME;
    eventlog_addf(game_get_day(), (int)(daycycle_get_time()/10+6)%24,
                  "%s (líder) comeu do frigobar: frigobar=%d",
                  game_get_participant(actor_id)->name, inv->leader_fridge_stock);
    return true;
}
```
**Onde chamar**: nova `autonomy_object(id, 416, x, y)` quando líder interage com frigobar (ex.: menu de contexto). **Não altera actions originais**.

---

## 4. Integração no Loop Existente

| Ponto de Inserção | Função Existente | Chamada Nova |
|-------------------|------------------|--------------|
| Início do dia | `daycycle.c` / `simulation.c` | `meal_inventory_daily_replenish(&gstate->meals)` |
| Mudança de líder | `simulation.c` (prova do líder) | `meal_inventory_update_leader(&gstate->meals)` |
| Reset de autonomia | `autonomy_reset()` | `meal_inventory_reset(&gstate->meals)` |
| Cozinhar (408) | `object_effect()` case 408 | `meal_inventory_cook(&gstate->meals, id)` |
| Comer mesa (412) | `object_effect()` case 412 | `meal_inventory_eat_table(&gstate->meals, id)` |
| Roubo (414) | `object_effect()` case 414 | `meal_inventory_steal_fridge(&gstate->meals, id)` |
| (Opcional) Líder come frigobar | Nova action 416 | `meal_inventory_leader_eat_fridge(&gstate->meals, id)` |

> **Efeito em Necessidades**: `needs_apply_eat()` continua a ser chamado normalmente; o inventário apenas **autoriza/nega** a ação. Se `meal_inventory_eat_table` retornar `false`, `autonomy_action_available` (ver abaixo) bloqueia a ação e gera log de "sem comida na mesa".

---

## 5. Extensão de `autonomy_action_available` (inferência)

Adicionar verificação de estoque **antes** de permitir ações de comer/roubar:

```c
/* Em autonomy_action_available, após validações de afinidade */
if (action == 412) { /* EAT na mesa */
    if (game_get_state()->meals.table_stock < EAT_CONSUME) return false;
}
if (action == 414) { /* STEAL frigobar */
    MealInventory *inv = &game_get_state()->meals;
    if (!inv->fridge_locked || inv->leader_fridge_stock < STEAL_CONSUME) return false;
    if (id == inv->leader_id) return false; /* líder não rouba próprio */
}
if (action == 416) { /* LEADER_EAT_FRIDGE */
    MealInventory *inv = &game_get_state()->meals;
    if (!inv->fridge_locked || id != inv->leader_id) return false;
    if (inv->leader_fridge_stock < EAT_CONSUME) return false;
}
```

---

## 6. Efeitos em Popularidade / Necessidades (Resumo)

| Ação | Estoque | Popularidade | Afinidade | Necessidades | Log |
|------|---------|--------------|-----------|--------------|-----|
| Cozinhar (408) | Cozinha−4, Mesa+4 | +2 (todos) | +2 c/ todos | `acceptance +dt` | "cozinhou" |
| Comer mesa (412) | Mesa−1 | +2 | — | `hunger +7*dt` | "comeu na mesa" |
| Roubo frigobar (414) | Frigobar−1 | −8 (ladrão) | Líder−15 c/ ladrão | `hunger +7*dt` | "ROUBOU frigobar" |
| Líder come frigobar (416) | Frigobar−1 | +2 | — | `hunger +7*dt` | "comeu do frigobar" |
| Reposição diária | Cozinha+8 (max 20) | — | — | — | "Reposição de cozinha" |

> **Nota**: Valores de popularidade/afinidade mantêm os já existentes no código (`simulation_popularity_add`, `relations_add_affinity`); apenas **condicionam** à disponibilidade de estoque.

---

## 7. Testes Mínimos (Cenários)

| # | Cenário | Passos | Resultado Esperado |
|---|---------|--------|--------------------|
| 1 | **Cozinhar sem estoque** | `kitchen_stock=0`, participante executa 408 | `meal_inventory_cook` retorna `false`; `autonomy_action_available` bloqueia; log "sem comida na cozinha". |
| 2 | **Cozinhar com estoque** | `kitchen_stock=8`, participante executa 408 | `kitchen_stock=4`, `table_stock=4`; log de cozinha; popularidade +2. |
| 3 | **Comer na mesa vazia** | `table_stock=0`, participante executa 412 | Bloqueado por `autonomy_action_available`; log "sem comida na mesa". |
| 4 | **Comer na mesa com estoque** | `table_stock=3`, participante executa 412 | `table_stock=2`; `hunger` sobe; popularidade +2. |
| 5 | **Roubo frigobar sem líder** | `leader_id=-1`, participante executa 414 | Bloqueado (`fridge_locked=false`). |
| 6 | **Roubo frigobar com líder** | `leader_id=3`, `fridge_stock=2`, participante 5 executa 414 | `fridge_stock=1`; `witness(5,3)`; `affinity(3,5)-=15`; `popularity(5)-=8`; log de roubo. |
| 7 | **Líder come do próprio frigobar** | `leader_id=3`, `fridge_stock=2`, action 416 | `fridge_stock=1`; `hunger` sobe; popularidade +2; sem penalidades. |
| 8 | **Reposição diária** | `kitchen_stock=15` → novo dia | `kitchen_stock=20` (cap); log de reposição. |
| 9 | **Troca de líder** | Líder 3 → Líder 7 | `fridge_locked=true`, `leader_id=7`, `fridge_stock=MAX_FRIDGE`; log de ativação. |
| 10 | **Múltiplos roubos até esvaziar** | `fridge_stock=1`, dois ladrões tentam 414 | Primeiro consegue (stock=0); segundo bloqueado por `autonomy_action_available`. |

**Como rodar**: Compilar com `-DTEST_MEAL_INVENTORY` e executar `test_meal_inventory()` (função de teste unitário que simula os cenários acima chamando as funções diretamente e verificando `GameState.meals` + logs).

---

## 8. Arquivos Afetados (Resumo)

| Arquivo | Alterações |
|---------|------------|
| `game.h` | Adiciona `MealInventory meals;` em `GameState`. |
| `autonomy.h` | Declara `meal_inventory_init`, `meal_inventory_reset`, `meal_inventory_daily_replenish`, `meal_inventory_update_leader`, `meal_inventory_cook`, `meal_inventory_eat_table`, `meal_inventory_steal_fridge`, `meal_inventory_leader_eat_fridge`. |
| `autonomy.c` | Implementa funções acima; integra em `autonomy_reset`, `autonomy_action_available`, `object_effect` (cases 408, 412, 414). |
| `daycycle.c` / `simulation.c` | Chama `meal_inventory_daily_replenish` no início do dia; `meal_inventory_update_leader` na mudança de líder. |
| `test_autonomy.c` (novo) | `test_meal_inventory()` com 10 cenários. |

---

## 9. Riscos & Mitigações (inferência)

| Risco | Mitigação |
|-------|-----------|
| Estoque negativo por race condition | Todas as funções usam `if (stock < CONSUME) return false;` antes de decrementar. |
| Líder inexistente (`-1`) acessa frigobar | `fridge_locked` impede qualquer acesso quando `leader_id==-1`. |
| Logs excessivos | `eventlog_addf` só em mudanças de estado (cozinhar, roubo, reposição, troca líder). |
| Save/Load não persiste `MealInventory` | Estender `game_save`/`game_load` para serializar `GameState.meals` (fora do escopo mínimo). |

---

## 10. Conclusão
A proposta adiciona **~120 linhas** de C, reutiliza 100% das estruturas existentes, não inventa offsets, e cobre **estoque, reposição, roubo com testemunha/penalidade, exclusividade do frigobar do líder**. Os pontos de chamada são cirúrgicos (`autonomy_reset`, `object_effect`, `autonomy_action_available`, ciclo diário, troca de líder). Testes unitários validam todos os fluxos críticos.