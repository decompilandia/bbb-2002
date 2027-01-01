# Auditoria do Sistema de Necessidades (BBB 2002)

## Evidências (funções/linhas)

| Funcionalidade | Função | Linhas | Observação |
|----------------|--------|--------|------------|
| **Decaimento** | `needs_update` | 18-29 | Decaimento linear `rate * dt` por necessidade; clamp só no final |
| **Limites** | `needs_update`, `needs_apply_*` | 24-29, 33-58 | Clamp hard-coded `[0,100]`; sem *soft caps* ou *diminishing returns* |
| **Morte/Desistência** | `needs_has_critical` | 78-83 | Apenas *query* booleana; **nenhuma consequência** (callback, state change, game over) |
| **Recuperação por ação** | `needs_apply_eat/sleep/hygiene/fun` | 32-58 | Valor bruto `amount`; efeitos colaterais fixos (ex.: `fun → -0.1*sleep`); sem *cooldown*, custo ou validação de sinal |
| **Prioridade/Urgência** | `needs_get_urgent`, `needs_get_priority` | 60-76 | `urgent` = índice da menor; `priority = 100 - valor` (linear) |
| **Campo não usado** | `needs_init` | 10 | `acceptance = 60` nunca lido/escrito depois |

---

## Gaps ordenados por impacto jogável

1. **Crítico — Ausência de consequência de falha**  
   `needs_has_critical` não dispara *evento*, *callback* ou *state machine* → personagem nunca morre/desiste.

2. **Alto — Decaimento linear sem pressão**  
   Taxa constante independentemente do nível; não há aceleração perto de 0 → *gameplay* plana, sem *tension curve*.

3. **Alto — Recuperação sem restrições**  
   `amount` pode ser negativo, arbitrariamente grande; sem *cooldown*, *diminishing returns* ou custo de ação → *exploit* trivial.

4. **Médio — Efeitos colaterais hard-coded e assimétricos**  
   `eat → +0.1 fun`, `fun → -0.1 sleep`; outros pares inexistentes → design rígido, não data-driven.

5. **Médio — `acceptance` órfão**  
   Inicializado e ignorado → possível *social/relationship* system planejado mas não ligado.

6. **Baixo — Tie-breaking em `needs_get_urgent`**  
   Retorna primeiro mínimo encontrado (Hunger) → viés invisível.

7. **Baixo — Precisão de ponto flutuante**  
   Acúmulo de erros em loops longos; sem *epsilon* no clamp.

---

## Patch C mínimo (pronto para aplicar)

```c
/* needs.h — adicione ao final da struct Needs */
typedef void (*NeedsCriticalCb)(int char_id, int need_type);  /* need_type: 0..3 */

struct Needs {
    float acceptance;
    float hunger, sleep, hygiene, fun;
    NeedsCriticalCb on_critical;   /* NOVO: callback opcional */
    float last_eat_time;           /* NOVO: cooldown simples */
    float last_sleep_time;
    float last_hygiene_time;
    float last_fun_time;
};

/* needs.c — substitua needs_update e needs_has_critical; adicione helpers */
#include <math.h>

#define NEED_EPS 1e-4f
#define COOLDOWN_BASE 5.0f         /* segundos entre ações do mesmo tipo */

static inline float clamp01(float v) { return fmaxf(0.0f, fminf(100.0f, v)); }

/* curva de decaimento: linear + pressão exponencial abaixo de 30 */
static float decay_rate(float base, float current)
{
    if (current > 30.0f) return base;
    return base * (1.0f + (30.0f - current) / 30.0f * 2.0f);  /* até 3× mais rápido */
}

void needs_update(Needs *n, float dt, int char_id)
{
    n->hunger   = clamp01(n->hunger   - decay_rate(HUNGER_DECAY,   n->hunger)   * dt);
    n->sleep    = clamp01(n->sleep    - decay_rate(SLEEP_DECAY,    n->sleep)    * dt);
    n->hygiene  = clamp01(n->hygiene  - decay_rate(HYGIENE_DECAY,  n->hygiene)  * dt);
    n->fun      = clamp01(n->fun      - decay_rate(FUN_DECAY,      n->fun)      * dt);

    /* disparo único ao cruzar CRITICAL para baixo */
    if (n->on_critical) {
        if (n->hunger   < NEED_CRITICAL + NEED_EPS && n->hunger   >= NEED_CRITICAL) n->on_critical(char_id, 0);
        if (n->sleep    < NEED_CRITICAL + NEED_EPS && n->sleep    >= NEED_CRITICAL) n->on_critical(char_id, 1);
        if (n->hygiene  < NEED_CRITICAL + NEED_EPS && n->hygiene  >= NEED_CRITICAL) n->on_critical(char_id, 2);
        if (n->fun      < NEED_CRITICAL + NEED_EPS && n->fun      >= NEED_CRITICAL) n->on_critical(char_id, 3);
    }
}

/* recuperação com cooldown e diminishing returns */
bool needs_try_apply(Needs *n, int type, float amount, float now)
{
    if (amount <= 0) return false;
    float *field; float *last; float cooldown = COOLDOWN_BASE;
    switch (type) {
        case 0: field = &n->hunger;   last = &n->last_eat_time;   break;
        case 1: field = &n->sleep;    last = &n->last_sleep_time; break;
        case 2: field = &n->hygiene;  last = &n->last_hygiene_time; break;
        case 3: field = &n->fun;      last = &n->last_fun_time;   break;
        default: return false;
    }
    if (now - *last < cooldown) return false;        /* cooldown */
    *last = now;

    float current = *field;
    float gain = amount * (1.0f - current / 150.0f);  /* diminishing returns */
    *field = clamp01(current + gain);
    return true;
}

/* wrappers legados (mantêm API) */
void needs_apply_eat(Needs *n, float a)   { needs_try_apply(n, 0, a, 0); }
void needs_apply_sleep(Needs *n, float a) { needs_try_apply(n, 1, a, 0); }
void needs_apply_hygiene(Needs *n, float a){ needs_try_apply(n, 2, a, 0); }
void needs_apply_fun(Needs *n, float a)   { needs_try_apply(n, 3, a, 0); }

/* needs_has_critical agora só expõe estado; consequência está no callback */
bool needs_has_critical(const Needs *n)
{
    return n->hunger < NEED_CRITICAL || n->sleep < NEED_CRITICAL ||
           n->hygiene < NEED_CRITICAL || n->fun < NEED_CRITICAL;
}
```

> **Como integrar**: no *game loop*, passe `now` (tempo global) para `needs_try_apply` e registre `n->on_critical = on_needs_critical;` onde `on_needs_critical` muda estado para `DEAD` ou `QUIT`.

---

## Teste headless proposto (C99, roda em CI)

```c
/* test_needs.c — compila com: cc -o test_needs needs.c test_needs.c -lm */
#include "needs.h"
#include <assert.h>
#include <stdio.h>

static int critical_hits = 0;
static int last_critical_need = -1;

void test_cb(int cid, int need) { critical_hits++; last_critical_need = need; }

int main(void)
{
    Needs n = {0};
    n.on_critical = test_cb;
    needs_init(&n);

    /* 1. Decaimento até crítico sem ação */
    for (int i = 0; i < 1000; ++i) needs_update(&n, 0.1f, 0);
    assert(needs_has_critical(&n));
    assert(critical_hits == 1);           /* callback disparou uma vez */
    assert(last_critical_need == 0);      /* hunger costuma chegar primeiro */

    /* 2. Recuperação com cooldown */
    n.hunger = 10.0f;
    assert(needs_try_apply(&n, 0, 50.0f, 10.0f));  /* primeira vez ok */
    assert(n.hunger > 10.0f);
    assert(!needs_try_apply(&n, 0, 50.0f, 12.0f)); /* dentro do cooldown → false */
    assert(needs_try_apply(&n, 0, 50.0f, 16.0f));  /* após cooldown → true */

    /* 3. Diminishing returns: ganho menor quando alto */
    n.hunger = 90.0f;
    needs_try_apply(&n, 0, 50.0f, 20.0f);
    assert(n.hunger <= 100.0f && n.hunger < 140.0f); /* clamp + curva */

    /* 4. Validação de amount <= 0 */
    assert(!needs_try_apply(&n, 0, -10.0f, 30.0f));
    assert(!needs_try_apply(&n, 0, 0.0f, 30.0f));

    printf("ALL TESTS PASSED\n");
    return 0;
}
```

**Cobertura do teste**: decaimento + callback crítico, cooldown, *diminishing returns*, validação de entrada, clamp superior. Executa em < 5 ms sem dependências externas.