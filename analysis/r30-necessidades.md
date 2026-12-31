# Relatório BBB 2002 — Needs System

## 1. Lacunas reais deste arquivo rumo a jogável

- **Janela SDL / loop principal:** `needs.c` não cria janela, renderer, fila de eventos nem clock; apenas consome `dt`. Sem loop SDL, o decaimento por tick não é exercitado em tempo real.
- **Casa / mundo:** não há mapa, cômodos, objetos ou pontos de interação (cozinha, cama, banheiro). As ações de restauração existem, mas não estão ligadas a locais.
- **Participantes:** não há array de participantes, IA, agenda, relações sociais nem atualização por personagem; `needs_print` recebe `char_id`, mas não há gestão de múltiplos `Needs`.
- **Paredão:** não há votação, formação de grupos, eliminação nem uso efetivo de humor/voto; o módulo só expõe pressão de voto inferida.
- **Áudio:** não há feedback sonoro para fome, sono, higiene, diversão ou ações.
- **Save:** não há serialização/deserialização de `Needs` nem de estado do jogo.
- **Lacunas internas do módulo:** decaimento só limita por baixo em `needs_update`; ações de restauração limitam por cima, mas não por baixo quando `amount` é negativo; não há validação explícita de intervalo; não há tick nomeado; não há efeito calculado para humor/voto.

## 2. Patch de código C aplicável

Substituir `src/needs.c` por:

```c
/*
 * BBB 2002 Needs System Implementation
 */

#include "needs.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

static const char *NEED_NAMES[] = {"Hunger", "Sleep", "Hygiene", "Fun"};

static float clamp_need(float v)
{
    if (v < 0.0f) return 0.0f;
    if (v > 100.0f) return 100.0f;
    return v;
}

static void needs_clamp(Needs *n)
{
    if (!n) return;
    n->hunger = clamp_need(n->hunger);
    n->sleep = clamp_need(n->sleep);
    n->hygiene = clamp_need(n->hygiene);
    n->fun = clamp_need(n->fun);
}

void needs_init(Needs *n)
{
    if (!n) return;
    /* Start with decent needs */
    n->hunger = 70.0f;
    n->sleep = 80.0f;
    n->hygiene = 75.0f;
    n->fun = 60.0f;
    needs_clamp(n);
}

void needs_update(Needs *n, float dt)
{
    if (!n) return;
    if (dt < 0.0f) dt = 0.0f;

    /* Apply decay rates scaled by delta time */
    n->hunger -= HUNGER_DECAY * dt;
    n->sleep -= SLEEP_DECAY * dt;
    n->hygiene -= HYGIENE_DECAY * dt;
    n->fun -= FUN_DECAY * dt;

    /* Clamp to valid range */
    needs_clamp(n);
}

void needs_tick(Needs *n)
{
    /* One logical game tick. Inference: 1.0 time unit per tick. */
    needs_update(n, 1.0f);
}

void needs_apply_eat(Needs *n, float amount)
{
    if (!n) return;
    n->hunger = clamp_need(n->hunger + amount);
    /* Eating also slightly helps fun */
    n->fun = clamp_need(n->fun + amount * 0.1f);
    needs_clamp(n);
}

void needs_apply_sleep(Needs *n, float amount)
{
    if (!n) return;
    n->sleep = clamp_need(n->sleep + amount);
    needs_clamp(n);
}

void needs_apply_hygiene(Needs *n, float amount)
{
    if (!n) return;
    n->hygiene = clamp_need(n->hygiene + amount);
    needs_clamp(n);
}

void needs_apply_bath(Needs *n, float amount)
{
    /* Alias semantico para higiene/banho. */
    needs_apply_hygiene(n, amount);
}

void needs_apply_fun(Needs *n, float amount)
{
    if (!n) return;
    n->fun = clamp_need(n->fun + amount);
    /* Fun activities can slightly reduce sleep need */
    n->sleep = clamp_need(n->sleep - amount * 0.1f);
    needs_clamp(n);
}

int needs_get_urgent(const Needs *n)
{
    int urgent = 0;
    float min_val;

    if (!n) return 0;
    min_val = n->hunger;

    if (n->sleep < min_val) {
        min_val = n->sleep;
        urgent = 1;
    }
    if (n->hygiene < min_val) {
        min_val = n->hygiene;
        urgent = 2;
    }
    if (n->fun < min_val) {
        min_val = n->fun;
        urgent = 3;
    }

    return urgent;
}

float needs_get_priority(const Needs *n, int need_type)
{
    if (!n) return 0.0f;
    switch (need_type) {
        case 0: return 100.0f - n->hunger;
        case 1: return 100.0f - n->sleep;
        case 2: return 100.0f - n->hygiene;
        case 3: return 100.0f - n->fun;
        default: return 0.0f;
    }
}

void needs_print(const Needs *n, int char_id)
{
    if (!n) return;
    printf("[NEEDS] Char %2d: H=%.0f S=%.0f Hy=%.0f F=%.0f | Urgent: %s\n",
           char_id,
           n->hunger, n->sleep, n->hygiene, n->fun,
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

bool needs_is_valid(const Needs *n)
{
    if (!n) return false;
    return (n->hunger >= 0.0f && n->hunger <= 100.0f &&
            n->sleep >= 0.0f && n->sleep <= 100.0f &&
            n->hygiene >= 0.0f && n->hygiene <= 100.0f &&
            n->fun >= 0.0f && n->fun <= 100.0f);
}

void needs_assert_valid(const Needs *n)
{
    assert(n != NULL);
    assert(n->hunger >= 0.0f && n->hunger <= 100.0f);
    assert(n->sleep >= 0.0f && n->sleep <= 100.0f);
    assert(n->hygiene >= 0.0f && n->hygiene <= 100.0f);
    assert(n->fun >= 0.0f && n->fun <= 100.0f);
}

float needs_average(const Needs *n)
{
    if (!n) return 0.0f;
    return (n->hunger + n->sleep + n->hygiene + n->fun) * 0.25f;
}

float needs_lowest(const Needs *n)
{
    float lowest;

    if (!n) return 0.0f;
    lowest = n->hunger;
    if (n->sleep < lowest) lowest = n->sleep;
    if (n->hygiene < lowest) lowest = n->hygiene;
    if (n->fun < lowest) lowest = n->fun;
    return lowest;
}

float needs_mood_delta(const Needs *n)
{
    /* Inference: humor sobe quando necessidades estao acima de 50 e cai
       quando estao abaixo; necessidade critica aplica penalidade extra. */
    float delta;

    if (!n) return 0.0f;
    delta = (needs_average(n) - 50.0f) / 10.0f;
    if (needs_has_critical(n)) delta -= 5.0f;
    return delta;
}

void needs_apply_mood_effect(const Needs *n, float *mood)
{
    if (!n || !mood) return;
    *mood += needs_mood_delta(n);
}

float needs_vote_pressure(const Needs *n)
{
    /* Inference: pressao de voto aumenta conforme a pior necessidade cai. */
    float pressure;

    if (!n) return 0.0f;
    pressure = (100.0f - needs_lowest(n)) / 100.0f;
    if (needs_has_critical(n)) pressure += 0.25f;
    if (pressure < 0.0f) pressure = 0.0f;
    if (pressure > 1.0f) pressure = 1.0f;
    return pressure;
}
```

Adicionar ao `src/needs.h` existente, sem remover declarações atuais:

```c
void needs_tick(Needs *n);
void needs_apply_bath(Needs *n, float amount);
bool needs_is_valid(const Needs *n);
void needs_assert_valid(const Needs *n);
float needs_average(const Needs *n);
float needs_lowest(const Needs *n);
float needs_mood_delta(const Needs *n);
void needs_apply_mood_effect(const Needs *n, float *mood);
float needs_vote_pressure(const Needs *n);
```

Se `needs.h` não incluir `stdbool.h`, adicionar `#include <stdbool.h>` no header ou manter o include já existente no `.c`.

## 3. Verificação headless

Compilar o projeto completo com stub SDL:

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
echo "rc=$?"
```

Compilar e executar teste de limites do módulo de necessidades:

```sh
cat > /tmp/needs_test.c <<'EOF'
#include "needs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    Needs n;
    int i;

    needs_init(&n);
    assert(needs_is_valid(&n));

    for (i = 0; i < 100000; i++) needs_tick(&n);
    assert(needs_is_valid(&n));

    needs_apply_eat(&n, 10000.0f);
    needs_apply_sleep(&n, 10000.0f);
    needs_apply_bath(&n, 10000.0f);
    needs_apply_fun(&n, 10000.0f);
    assert(n.hunger == 100.0f);
    assert(n.sleep == 100.0f);
    assert(n.hygiene == 100.0f);
    assert(n.fun == 100.0f);

    memset(&n, 0, sizeof(n));
    n.hunger = -10.0f;
    n.sleep = 150.0f;
    needs_update(&n, -5.0f);
    assert(needs_is_valid(&n));

    needs_apply_eat(&n, -1000.0f);
    needs_apply_sleep(&n, -1000.0f);
    needs_apply_bath(&n, -1000.0f);
    needs_apply_fun(&n, -1000.0f);
    assert(n.hunger == 0.0f);
    assert(n.sleep == 0.0f);
    assert(n.hygiene == 0.0f);
    assert(n.fun == 0.0f);

    assert(needs_vote_pressure(&n) >= 0.0f);
    assert(needs_vote_pressure(&n) <= 1.0f);

    printf("needs_test: OK\n");
    return 0;
}
EOF
gcc -I src /tmp/needs_test.c src/needs.c -o /tmp/needs_test -lm
/tmp/needs_test
echo "rc=$?"
```

Resultado esperado: compilação com rc `0` e saída `needs_test: OK`.