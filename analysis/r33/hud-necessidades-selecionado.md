## Diagnóstico

O HUD já desenha o selecionado, mas **não usa as necessidades reais desse participante**: em `src/hud.c`, dentro de `hud_render`, o código cria um `Needs needs;` local e chama `needs_init(&needs)`, descartando `p->needs` (ou o estado equivalente do selecionado). Resultado: as barras sempre mostram o estado inicial/default, não o estado atual.

Trechos relevantes:

- `src/hud.c` (aprox. bloco do selecionado):  
  ```c
  Needs needs;
  needs_init(&needs);
  ...
  draw_need_bar("Fome", 100.0f - needs.hunger, ...);
  ```
- `src/hud.c` (topo):  
  ```c
  snprintf(top_text, ..., "Dia %d - %s - %s", gs->current_day, day_name, phase_name);
  ```
  Falta hora e líder da semana.

- `src/needs.h`: `Needs` tem `hunger`, `sleep`, `hygiene`, `fun`, onde `0` é crítico. O HUD atual inverte para mostrar urgência (`100 - need`), o que é coerente para barras de “fome/sono/etc.”

## Patch proposto

### 1) `src/hud.c` — usar necessidades reais do selecionado + líder/hora no topo

> Assumptions marcadas: se `Participant` não tiver campo `Needs needs`, adicione em `game.h`/`game.c` ou crie getter `game_get_participant_needs()`. Se `GameState` não tiver `current_hour`/`leader_id`, adicione campos ou getters equivalentes.

```c
/* src/hud.c */
#include <math.h>   /* se ainda nao estiver incluso */

static float hud_clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void hud_render(int selected)
{
    if (!s_hud_initialized)
        return;

    GameState *gs = game_get_state();
    if (!gs)
        return;

    uint16_t *fb = window_get_framebuffer();
    int fw = window_get_width();
    int fh = window_get_height();

    draw_filled_rect(0, 0, fw, HUD_TOP_HEIGHT, HUD_BG_COLOR);
    draw_filled_rect(0, HUD_TOP_HEIGHT, fw, 1, HUD_BAR_BORDER);

    /* Hora: use gs->current_hour se existir; caso contrario, crie campo/getter. */
    int current_hour = gs->current_hour;

    /* Lider da semana: use gs->leader_id se existir; caso contrario, crie campo/getter. */
    const char *leader_name = "Nenhum";
    if (gs->leader_id >= 0 && gs->leader_id < GAME_MAX_PARTICIPANTS) {
        Participant *leader = game_get_participant(gs->leader_id);
        if (leader)
            leader_name = leader->name;
    }

    const char *day_name = game_get_day_name();
    const char *phase_name = game_get_phase_name(gs->current_phase);

    char top_text[128];
    snprintf(top_text, sizeof(top_text),
             "Dia %d %02d:00 - %s - %s | Lider: %s",
             gs->current_day, current_hour, day_name, phase_name, leader_name);
    draw_text_shadowed(top_text, 10, 8, HUD_TEXT_COLOR);

    if (selected >= 0 && selected < GAME_MAX_PARTICIPANTS) {
        Participant *p = game_get_participant(selected);
        if (p && p->state == PARTICIPANT_STATE_ALIVE) {
            /* Usar necessidades reais do selecionado, nao needs_init(). */
            Needs *needs = &p->needs; /* AJUSTAR se o campo tiver outro nome */

            char part_text[64];
            snprintf(part_text, sizeof(part_text), "Participante: %s", p->name);
            draw_text_shadowed(part_text, fw - 240, 8, HUD_TEXT_COLOR);

            draw_need_bar("Fome",
                          hud_clampf(100.0f - needs->hunger, 0.0f, 100.0f),
                          HUD_HUNGER_COLOR, 0);
            draw_need_bar("Sono",
                          hud_clampf(100.0f - needs->sleep, 0.0f, 100.0f),
                          HUD_SLEEP_COLOR, 1);
            draw_need_bar("Higiene",
                          hud_clampf(100.0f - needs->hygiene, 0.0f, 100.0f),
                          HUD_HYGIENE_COLOR, 2);
            draw_need_bar("Social",
                          hud_clampf(100.0f - needs->fun, 0.0f, 100.0f),
                          HUD_SOCIAL_COLOR, 3);
        }
    }
}
```

### 2) Se `Participant` não tiver `Needs needs`, criar campo/getter (marcado como API nova)

Opção A — campo direto em `game.h`:

```c
/* game.h */
typedef struct {
    ...
    char name[...];
    ParticipantState state;
    Needs needs;   /* NOVO CAMPO */
    ...
} Participant;
```

Opção B — getter, se preferir encapsulamento:

```c
/* game.h */
Needs *game_get_participant_needs(int id); /* NOVA API */

/* game.c */
Needs *game_get_participant_needs(int id)
{
    if (id < 0 || id >= GAME_MAX_PARTICIPANTS)
        return NULL;
    return &g_game.participants[id].needs;
}
```

E em `hud.c`, substituir:

```c
Needs *needs = game_get_participant_needs(selected);
if (!needs) return;
```

### 3) Se `GameState` não tiver hora/líder, criar campos/getters (marcados como API nova)

```c
/* game.h */
int game_get_current_hour(void);   /* NOVA API, se nao houver campo */
int game_get_week_leader(void);     /* NOVA API, se nao houver campo */

/* hud.c */
int current_hour = game_get_current_hour();
...
int leader_id = game_get_week_leader();
```

Ou, se preferir campos diretos:

```c
/* game.h dentro de GameState */
int current_hour;
int leader_id;   /* ou week_leader */
```

## Como testar headless

1. Compilar como no comando do repo:

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

2. Rodar selftest e confirmar que continua `26/26`:

```sh
/tmp/bbb --selftest
```

3. Exercitar o HUD com um participante selecionado:
   - Se o programa tiver harness/teste existente que chama `hud_render(id)`, use-o.
   - Caso não exista flag CLI para selecionar, adicione temporariamente no `main.c` ou em um teste headless:

```c
hud_init();
hud_render(0);   /* seleciona participante 0 */
hud_shutdown();
```

4. Verificar visualmente/por framebuffer:
   - Topo deve mostrar `Dia X HH:00 - <dia> - <fase> | Lider: <nome>`.
   - As quatro barras devem variar conforme o estado real do participante selecionado, não ficar sempre no valor inicial.
   - Participante morto/inexistente (`selected < 0` ou estado != vivo) não deve desenhar barras.

5. Teste de regressão mínimo:
   - Selecionar IDs inválidos: `-1`, `GAME_MAX_PARTICIPANTS`.
   - Selecionar participante vivo e alterar necessidades via `needs_apply_*` antes de `hud_render`; confirmar que as barras mudam.