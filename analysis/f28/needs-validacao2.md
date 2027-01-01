# frente 28 - needs-validacao2 (nemotron)

TAREFA: auditar needs (2a passagem): clamp 0..100, NaN, decay com dt grande, NULL.

---

**Tabela de bugs concretos**

| Bug | Cenário | Correção mínima (C) |
|-----|---------|---------------------|
| `needs_clamp` propaga NaN | Struct `Needs` não inicializada (campos NaN) passa por `needs_update` → necessidades ficam NaN permanentemente | Substituir `needs_clamp` por versão que trata NaN: `static float needs_clamp(float v) { if (v != v) return 0.0f; return v < 0 ? 0 : (v > 100 ? 100 : v); }` |
| `needs_valid_amount` aceita `INFINITY` | `needs_apply_eat(n, INFINITY)` → fome e diversão viram 100 sem erro, valor inválido aceito | Trocar validação por `isfinite`: `static bool needs_valid_amount(float a) { return isfinite(a) && a > 0; }` (incluir `<math.h>`) |
| `needs_update` aceita `dt` infinito | `needs_update(n, INFINITY)` → todas as necessidades zeradas instantaneamente | Trocar guarda por `if (!n || !(isfinite(dt) && dt > 0)) return;` |
| Funções `apply_*` não sanitizam campos NaN antes de operar | Struct não inicializada passa direto para `needs_apply_eat` → `hunger` continua NaN após adição | Em cada `apply_*`, após modificar o campo, usar `needs_clamp` em vez de `if (>100) =100` / `if (<0) =0`. Exemplo `needs_apply_eat`: `n->hunger = needs_clamp(n->hunger + amount); n->fun = needs_clamp(n->fun + amount * 0.1f);` (igual para sleep, hygiene, fun; em `fun` aplicar `needs_clamp` no `sleep` após redução) |

**Correções unificadas para colar em `src/needs.c`**

```c
/* ===== src/needs.c ===== */
#include "needs.h"
#include <stdio.h>
#include <string.h>
#include <math.h>   /* isnan, isfinite */

static const char *NEED_NAMES[] = {"Hunger", "Sleep", "Hygiene", "Fun"};

static float needs_clamp(float v) { if (v != v) return 0.0f; return v < 0 ? 0 : (v > 100 ? 100 : v); }
static bool needs_valid_amount(float a) { return isfinite(a) && a > 0; }

void needs_init(Needs *n)
{
    if (!n) return;
    n->acceptance = 60.0f;
    n->hunger = 70.0f;
    n->sleep = 80.0f;
    n->hygiene = 75.0f;
    n->fun = 60.0f;
}

void needs_update(Needs *n, float dt)
{
    if (!n || !(isfinite(dt) && dt > 0)) return;
    n->hunger   = needs_clamp(n->hunger   - HUNGER_DECAY   * dt);
    n->sleep    = needs_clamp(n->sleep    - SLEEP_DECAY    * dt);
    n->hygiene  = needs_clamp(n->hygiene  - HYGIENE_DECAY  * dt);
    n->fun      = needs_clamp(n->fun      - FUN_DECAY      * dt);
}

void needs_apply_eat(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->hunger = needs_clamp(n->hunger + amount);
    n->fun    = needs_clamp(n->fun    + amount * 0.1f);
}

void needs_apply_sleep(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->sleep = needs_clamp(n->sleep + amount);
}

void needs_apply_hygiene(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->hygiene = needs_clamp(n->hygiene + amount);
}

void needs_apply_fun(Needs *n, float amount)
{
    if (!n || !needs_valid_amount(amount)) return;
    n->fun   = needs_clamp(n->fun   + amount);
    n->sleep = needs_clamp(n->sleep - amount * 0.1f);
}

int needs_get_urgent(const Needs *n)
{
    if (!n) return -1;
    int urgent = 0;
    float min_val = n->hunger;
    if (n->sleep < min_val) { min_val = n->sleep; urgent = 1; }
    if (n->hygiene < min_val) { min_val = n->hygiene; urgent = 2; }
    if (n->fun < min_val) { min_val = n->fun; urgent = 3; }
    return urgent;
}

float needs_get_priority(const Needs *n, int need_type)
{
    if (!n) return 0;
    switch (need_type) {
        case 0: return 100.0f - n->hunger;
        case 1: return 100.0f - n->sleep;
        case 2: return 100.0f - n->hygiene;
        case 3: return 100.0f - n->fun;
        default: return 0;
    }
}

void needs_print(const Needs *n, int char_id)
{
    if (!n) return;
    printf("[NEEDS] Char %2d: H=%.0f S=%.0f Hy=%.0f F=%.0f | Urgent: %s\n",
           char_id, n->hunger, n->sleep, n->hygiene, n->fun,
           NEED_NAMES[needs_get_urgent(n)]);
}

bool needs_has_critical(const Needs *n)
{
    if (!n) return false;
    return (n->hunger < NEED_CRITICAL ||
            n->sleep < NEED_CRITICAL ||
            n->hygiene < NEED_CRITICAL ||
            n->fun < NEED_CRITICAL);
}
```

**Teste headless para `--selftest` (colar em `src/needs.c` ou arquivo de teste)**

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <math.h>

static void needs_selftest(void)
{
    Needs n;
    /* 1. NULL safety */
    needs_init(NULL);
    needs_update(NULL, 1.0f);
    needs_apply_eat(NULL, 10);
    needs_apply_sleep(NULL, 10);
    needs_apply_hygiene(NULL, 10);
    needs_apply_fun(NULL, 10);
    assert(needs_get_urgent(NULL) == -1);
    assert(needs_get_priority(NULL, 0) == 0);
    needs_print(NULL, 0);
    assert(!needs_has_critical(NULL));

    /* 2. NaN initialization propagation */
    n.hunger = n.sleep = n.hygiene = n.fun = NAN;
    needs_update(&n, 1.0f);
    assert(n.hunger == 0 && n.sleep == 0 && n.hygiene == 0 && n.fun == 0);

    /* 3. INF amount rejected */
    needs_init(&n);
    float h0 = n.hunger;
    needs_apply_eat(&n, INFINITY);
    assert(n.hunger == h0); /* unchanged */
    needs_apply_eat(&n, -5); /* negative rejected */
    assert(n.hunger == h0);

    /* 4. INF dt rejected */
    needs_init(&n);
    h0 = n.hunger;
    needs_update(&n, INFINITY);
    assert(n.hunger == h0);
    needs_update(&n, -1.0f);
    assert(n.hunger == h0);
    needs_update(&n, NAN);
    assert(n.hunger == h0);

    /* 5. Large finite dt clamps to 0 */
    needs_init(&n);
    needs_update(&n, 1e6f);
    assert(n.hunger == 0 && n.sleep == 0 && n.hygiene == 0 && n.fun == 0);

    /* 6. Clamp upper bound via apply */
    needs_init(&n);
    needs_apply_eat(&n, 1000);
    assert(n.hunger == 100 && n.fun == 100);
    needs_apply_sleep(&n, 1000);
    assert(n.sleep == 100);
    needs_apply_hygiene(&n, 1000);
    assert(n.hygiene == 100);
    needs_apply_fun(&n, 1000);
    assert(n.fun == 100 && n.sleep == 0); /* fun reduces sleep */

    /* 7. Urgent/priority/critical logic */
    needs_init(&n);
    n.hunger = 10; n.sleep = 30; n.hygiene = 50; n.fun = 70;
    assert(needs_get_urgent(&n) == 0); /* hunger lowest */
    assert(needs_has_critical(&n));
    n.hunger = 30; n.sleep = 10;
    assert(needs_get_urgent(&n) == 1);
    assert(fabsf(needs_get_priority(&n, 1) - 90.0f) < 0.001f);
}
#endif
```

**Como compilar/testar**
```bash
gcc -DBBB_SELFTEST -DBBB_SDL_STUB -o test_needs src/needs.c -lm
./test_needs  # roda needs_selftest() se main chamar, ou integrar no --selftest global
```
