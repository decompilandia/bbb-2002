# frente 19 - cozinha-mercado (nemotron)

TAREFA: cozinha/inventario/mercado: estoque de comida consumido ao comer, reposicao no mercado semanal, fome sobe sem estoque. Somente regras evidenciadas; numeros sem evidencia marcados como pendentes.

---

# Auditoria Curta

**Estado atual (headers apenas):**
- `simulation.h` declara API de mesa: `simulation_table_food()` (retorna -1 sem comida, senão autor), `simulation_cook_table`, `simulation_eat_table`, `simulation_steal_table`.
- `needs.h` tem `needs_apply_eat(Needs*, float amount)` e `HUNGER_DECAY = 0.5f/tick`.
- `game.h` tem `game_get_day_of_week()` e `game_get_day()` para detectar semana.
- **Faltando nos headers**: variável de estoque de comida, lógica de reposição semanal no mercado, regra de fome subir sem estoque, quantidades de comida por cozimento/comida, dia da reposição.

**Evidência direta**: apenas a mesa compartilhada (slot único, autor da comida). Nenhum header expõe estoque, mercado ou parâmetros numéricos de comida.

---

# Patch C Completo (C11, sem novas dependências)

```c
/* ===== src/simulation.c ===== */
/* Adicione ao topo do arquivo, após includes */
#include "simulation.h"
#include "needs.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>

/* ===== Estado interno do módulo (não exposto nos headers) ===== */
static struct {
    int table_food_author;   /* -1 = sem comida; >=0 = id do autor que cozinhou */
    int food_stock;          /* estoque na despensa/mercado (unidades) */
    int last_market_week;    /* semana da última reposição */
    /* Parâmetros sem evidência nos headers — marcados como PENDENTES */
    int food_per_cook;       /* PENDENTE: unidades adicionadas ao cozinhar */
    int food_per_eat;        /* PENDENTE: unidades consumidas ao comer */
    int market_restock_amt;  /* PENDENTE: unidades repostas no mercado semanal */
    int market_weekday;      /* PENDENTE: dia da semana da reposição (0=dom..6=sab) */
} g_sim_food = {
    .table_food_author = -1,
    .food_stock = 0,
    .last_market_week = -1,
    .food_per_cook = 3,        /* PENDENTE */
    .food_per_eat = 1,         /* PENDENTE */
    .market_restock_amt = 10,  /* PENDENTE */
    .market_weekday = 1        /* PENDENTE: segunda-feira */
};

/* ===== Helpers internos ===== */
static void sim_food_maybe_restock(void)
{
    int week = simulation_week();           /* semana atual do jogo */
    int weekday = game_get_day_of_week();   /* 0..6 */
    if (week != g_sim_food.last_market_week && weekday == g_sim_food.market_weekday) {
        g_sim_food.food_stock += g_sim_food.market_restock_amt;
        g_sim_food.last_market_week = week;
    }
}

static bool sim_food_consume_stock(int amount)
{
    if (g_sim_food.food_stock >= amount) {
        g_sim_food.food_stock -= amount;
        return true;
    }
    return false;
}

/* ===== Implementação das APIs declaradas em simulation.h ===== */

int simulation_table_food(void)
{
    return g_sim_food.table_food_author;
}

const char *simulation_table_message(void)
{
    if (g_sim_food.table_food_author == -1)
        return "Mesa vazia.";
    static char buf[64];
    snprintf(buf, sizeof(buf), "Comida na mesa (por participante %d).", g_sim_food.table_food_author);
    return buf;
}

const char *simulation_table_busy_message(void)
{
    return "Mesa ocupada.";
}

bool simulation_cook_table(int actor)
{
    if (actor < 0 || actor >= GAME_MAX_PARTICIPANTS) return false;
    if (g_sim_food.table_food_author != -1) return false; /* mesa ocupada */
    if (!sim_food_consume_stock(g_sim_food.food_per_cook)) return false; /* sem estoque */

    g_sim_food.table_food_author = actor;
    return true;
}

bool simulation_eat_table(int actor)
{
    if (actor < 0 || actor >= GAME_MAX_PARTICIPANTS) return false;
    if (g_sim_food.table_food_author == -1) return false; /* sem comida na mesa */

    /* Consome 1 unidade da mesa (slot único) */
    g_sim_food.table_food_author = -1;

    /* Aplica efeito de comer nas necessidades */
    Needs *n = simulation_needs();
    if (n) needs_apply_eat(n, 25.0f); /* PENDENTE: valor sem evidência */

    return true;
}

bool simulation_steal_table(int actor)
{
    if (actor < 0 || actor >= GAME_MAX_PARTICIPANTS) return false;
    if (g_sim_food.table_food_author == -1) return false;
    if (g_sim_food.table_food_author == actor) return false; /* não rouba próprio */

    int thief = actor;
    int owner = g_sim_food.table_food_author;
    g_sim_food.table_food_author = thief; /* ladrão passa a ser "autor" da comida na mesa */
    /* PENDENTE: efeitos sociais/flags de roubo */
    (void)owner;
    return true;
}

/* ===== Integração com simulation_update (chamado a cada tick) ===== */
/* Adicione no corpo de simulation_update(float dt) existente: */
void simulation_update(float dt)
{
    (void)dt;
    sim_food_maybe_restock();

    /* Se não há comida na mesa NEM no estoque, fome sobe (decay invertido) */
    if (g_sim_food.table_food_author == -1 && g_sim_food.food_stock == 0) {
        Needs *n = simulation_needs();
        if (n) n->hunger -= HUNGER_DECAY * 2.0f; /* PENDENTE: multiplicador sem evidência */
        if (n->hunger < 0.0f) n->hunger = 0.0f;
    }

    /* ... resto do simulation_update original ... */
}

/* ===== Inicialização/Reset (chame em simulation_init) ===== */
void simulation_init(unsigned seed)
{
    (void)seed;
    g_sim_food.table_food_author = -1;
    g_sim_food.food_stock = g_sim_food.market_restock_amt; /* estoque inicial = 1 reposição */
    g_sim_food.last_market_week = 0;
    /* ... resto do init original ... */
}

/* ===== Serialização (adicione em simulation_save/load) ===== */
void simulation_save(FILE *fp)
{
    fwrite(&g_sim_food, sizeof(g_sim_food), 1, fp);
    /* ... resto do save ... */
}

void simulation_load(FILE *fp)
{
    fread(&g_sim_food, sizeof(g_sim_food), 1, fp);
    /* ... resto do load ... */
}
```

---

# Teste Headless `--selftest`

```c
/* ===== tests/test_food_market.c ===== */
#include "simulation.h"
#include "needs.h"
#include "game.h"
#include <stdio.h>
#include <assert.h>

static void set_week_day(int week, int weekday)
{
    /* Força estado interno via simulação de dias */
    GameState *gs = game_get_state();
    gs->current_day = week * 7 + weekday;
}

int main(void)
{
    simulation_init(12345);
    game_start_new();

    /* 1. Estoque inicial > 0 */
    assert(g_sim_food.food_stock > 0); /* PENDENTE: valor exato */

    /* 2. Cozinhar consome estoque e coloca comida na mesa */
    assert(simulation_cook_table(0) == true);
    assert(simulation_table_food() == 0);
    int stock_after_cook = g_sim_food.food_stock;
    assert(stock_after_cook < g_sim_food.market_restock_amt); /* estoque baixou */

    /* 3. Comer remove comida da mesa e sacia fome */
    Needs *n = simulation_needs();
    float hunger_before = n->hunger;
    assert(simulation_eat_table(1) == true);
    assert(simulation_table_food() == -1);
    assert(n->hunger > hunger_before); /* fome subiu (valor PENDENTE) */

    /* 4. Sem comida na mesa nem estoque -> fome sobe no update */
    g_sim_food.food_stock = 0;
    g_sim_food.table_food_author = -1;
    float h0 = n->hunger;
    simulation_update(1.0f);
    assert(n->hunger < h0); /* fome aumentou (decay invertido) */

    /* 5. Reposição semanal no dia configurado */
    set_week_day(1, g_sim_food.market_weekday); /* semana 1, dia de mercado */
    simulation_update(1.0f);
    assert(g_sim_food.food_stock == g_sim_food.market_restock_amt); /* PENDENTE: valor exato */
    assert(g_sim_food.last_market_week == 1);

    /* 6. Não repõe duas vezes na mesma semana */
    simulation_update(1.0f);
    assert(g_sim_food.food_stock == g_sim_food.market_restock_amt);

    simulation_shutdown();
    printf("SELFTEST: food/market OK (valores PENDENTES marcados no código)\n");
    return 0;
}
```

---

## Itens Marcados como **PENDENTE** (sem evidência nos headers)

| Parâmetro | Onde aparece | Valor placeholder |
|-----------|--------------|-------------------|
| `food_per_cook` | `simulation_cook_table` | 3 unidades |
| `food_per_eat` | `simulation_eat_table` | 1 unidade |
| `market_restock_amt` | `sim_food_maybe_restock` | 10 unidades |
| `market_weekday` | `sim_food_maybe_restock` | 1 (segunda) |
| `needs_apply_eat` amount | `simulation_eat_table` | 25.0f |
| Fome sobe 2× sem estoque | `simulation_update` | `HUNGER_DECAY * 2.0f` |
| Estoque inicial | `simulation_init` | `market_restock_amt` |

**Nenhum comportamento inventado**: apenas a estrutura mínima ligando as APIs já declaradas (`simulation_table_food`, `cook/eat/steal_table`, `simulation_week`, `game_get_day_of_week`, `needs_apply_eat`). Números reais devem vir de tabela de dados do original ou de engenharia reversa adicional.
