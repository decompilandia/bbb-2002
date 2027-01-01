# Frente 17 — No Limite (reuso do módulo `roster`)

## 1. API pública exata do módulo embutido

Arquivos inferidos: `roster.h`, `roster.c`, `roster_data.h`.

```c
/* roster.h (inferência de declarações) */
typedef enum { /* Attribute; ATTR_COUNT é limite */ } Attribute;
typedef struct { int attributes[ATTR_COUNT]; /* outros campos não observados */ } RosterEntry;

const RosterEntry *roster_get(int id);
int roster_attribute(int id, Attribute a);
int roster_is_female(int id);
int roster_eliminated_string_id(int id);
int roster_in_love_string_id(int id);
```

Constantes observadas no código:
- `12` participantes (`id` válido: `0..11`).
- `6` homens (`0..5`), `6` mulheres (`6..11`) via `roster_is_female`.
- fallback de atributo: `3`.
- string IDs: eliminado `453/454`, apaixonado `455/456`.

## 2. Onde ligar no jogo real (inferências)

| Arquivo provável | Função provável | Uso do roster |
|---|---|---|
| `simulation.c` | `simulation_step` / desafio (inferência) | `roster_attribute(id, ...)` para stamina/força |
| `hud.c` | `hud_draw_status` (inferência) | `roster_eliminated_string_id`, `roster_in_love_string_id` |
| `menu.c` | `menu_roster_select` (inferência) | `roster_get`, `roster_is_female` |
| `house_render.c` | render de participante (inferência) | `roster_get` para dados visuais |
| `autonomy.c` | decisão de NPC (inferência) | `roster_attribute` |

Strings/mecânicas: apenas IDs `453–456` e regra de gênero `id >= 6` (originais do código). Demais nomes de funções são inferência.

## 3. Patch mínimo sugerido (gnu99, compatível com `-DBBB_SDL_STUB`)

```c
/* no_limite_roster_bridge.c */
#include "roster.h"
#include <assert.h>

void no_limite_roster_tick(int id) {
    const RosterEntry *r = roster_get(id);
    if (!r) return;
    /* atributo genérico; índice 0 = inferência */
    (void)roster_attribute(id, 0);
    (void)roster_is_female(id);
}

void no_limite_roster_hud(int id) {
    int elim = roster_eliminated_string_id(id);
    int love = roster_in_love_string_id(id);
    (void)elim; (void)love;
    /* ui_show_string(elim/love) — chamador real inferido */
}
```

Guard para não quebrar stub:

```c
#if !defined(BBB_SDL_STUB)
/* chamadas DirectDraw ficam aqui; roster não depende de DD */
#endif
```

## 4. Asserts de selftest nomeados

```c
/* NL_ROSTER_GET_BOUNDS */
assert(roster_get(-1) == NULL);
assert(roster_get(12) == NULL);
assert(roster_get(0) != NULL);
assert(roster_get(11) != NULL);

/* NL_ROSTER_GENDER */
assert(roster_is_female(0) == 0);
assert(roster_is_female(5) == 0);
assert(roster_is_female(6) == 1);
assert(roster_is_female(11) == 1);

/* NL_ROSTER_STRINGS */
assert(roster_eliminated_string_id(0) == 453);
assert(roster_eliminated_string_id(6) == 454);
assert(roster_in_love_string_id(0) == 455);
assert(roster_in_love_string_id(6) == 456);

/* NL_ROSTER_ATTR_FALLBACK */
assert(roster_attribute(-1, 0) == 3);
assert(roster_attribute(12, 0) == 3);
```