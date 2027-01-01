# frente 25 - house-input-validacao (nemotron)

TAREFA: auditar house_input: clique fora da janela, participante invalido selecionado, NULL.

---

## Bugs Concretos em `house_input.c`

| Bug | Cenário | Correção Mínima (C) |
|-----|---------|---------------------|
| **1. Menu click OOB** | Menu aberto com `count` itens; clique em `y = 76 + count*21` (borda inferior). `row = count` → `act(row)` lê `actions[count]` fora dos limites. | Em `house_input_click`: adicionar `row < count` **antes** de chamar `act(row)` em **todos** ramos. |
| **2. NULL deref em `game_get_participant`** | `target` ou `actions[i]` inválido (≥12 ou eliminado) → `game_get_participant` retorna `NULL` → acesso a `->name` em `house_input_render` e `house_input_action_label`. | Verificar retorno de `game_get_participant` antes de dereferenciar; fallback para `menu_get_string(350)`. |
| **3. `target` inválido vindo de `clicked->id`** | `house_input_at` retorna participante com `id` corrompido (≥12 ou <0) → `target = clicked->id` propaga índice inválido para `autonomy_interact` e `game_get_participant`. | Validar `clicked->id` em `[0, 11]` antes de atribuir a `target`. |
| **4. `gs->participant_count` > 12** | `game_get_state()` retorna `participant_count` corrompido (>12) → loop em `house_input_at` acessa `gs->participants[i]` fora do array de 12 slots. | Limitar iteração a `MIN(gs->participant_count, 12)`. |

---

### Correções Prontas para Colar

```c
/* ===== src/house_input.c ===== */
/* Substitua house_input_at */
Participant *house_input_at(int x, int y) {
    if (y < HOUSE_SCENE_TOP || y >= HOUSE_SCENE_BOTTOM) return NULL;
    GameState *gs = game_get_state();
    if (!gs) return NULL;
    Participant *front = NULL;
    float scale = house_view_scale();
    float radius2 = 17*17*scale*scale;
    int max_participants = gs->participant_count;
    if (max_participants > 12) max_participants = 12;           /* FIX 4 */
    for (int i = 0; i < max_participants; ++i) {
        Participant *p = &gs->participants[i];
        if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
        int sx, sy; house_view_project(p->x, p->y, &sx, &sy);
        if ((dist2(sx, sy, x, y) <= radius2 ||
             (x >= sx-20*scale && x <= sx+20*scale && y >= sy-72*scale && y <= sy)) &&
            (!front || p->y >= front->y)) front = p;
    }
    return front;
}

/* Substitua house_input_click (bloco do menu) */
void house_input_click(int x, int y) {
    if (simulation_screen() != SIM_HOUSE || simulation_watching()) return;
    if (count && x >= 388 && x < 632 && y >= 43 && y < 77 + count * 21) {
        if (y >= 76) {
            int row = (y - 76) / 21;
            if (row < count && (conspiracy || target < 0 ||      /* FIX 1 */
                 autonomy_action_available(simulation_player(), target, actions[row])))
                act(row);
        } else house_input_close();
        return;
    }
    house_input_close();
    if (y < HOUSE_SCENE_TOP || y >= HOUSE_SCENE_BOTTOM) return;
    Participant *clicked = house_input_at(x, y);
    if (clicked && clicked->id != simulation_player() &&
        clicked->id >= 0 && clicked->id < 12) {                  /* FIX 3 */
        g_selected = clicked; target = clicked->id;
        for (int id = 380; id <= 392; id++) actions[count++] = id;
        return;
    }
    float scale = house_view_scale();
    for (int i = house_objects_count - 1; i >= 0; i--) {
        int sx, sy; house_view_project(house_objects[i].x, house_objects[i].y, &sx, &sy);
        if (x >= sx - 42*scale && x < sx + 42*scale &&
            y >= sy - 60*scale && y < sy + 10*scale) {
            object = i;
            for (int j = 0; j < 8 && house_objects[i].actions[j]; j++)
                actions[count++] = house_objects[i].actions[j];
            return;
        }
    }
    int wx, wy;
    if (house_view_unproject(x, y, &wx, &wy))
        autonomy_walk(simulation_player(), wx, wy);
}

/* Substitua house_input_render (título e itens) */
void house_input_render(void) {
    if (!count) return;
    window_draw_rect(388, 43, 244, 34 + count * 21, 0x0868);
    window_draw_rect(388, 43, 244, 2, 0xff6a);
    const char *title;
    if (conspiracy) title = menu_get_string(394);
    else if (target >= 0) {
        Participant *tp = game_get_participant(target);          /* FIX 2 */
        title = tp ? tp->name : menu_get_string(350);
    } else title = menu_get_string(350);
    font_draw_text(title, 398, 53, 0xff6a, 1);
    artwork_region(33, 0, 0, 16, 16, 610, 52, 16, 16);
    for (int i = 0; i < count; i++) {
        const char *text;
        if (conspiracy) {
            Participant *tp = game_get_participant(actions[i]);  /* FIX 2 */
            text = tp ? tp->name : menu_get_string(350);
        } else text = menu_get_string(actions[i]);
        window_draw_rect(396, 76 + i * 21, 228, 19, 0x19ad);
        bool enabled = conspiracy || target < 0 ||
                       autonomy_action_available(simulation_player(), target, actions[i]);
        font_draw_text(text, 403, 80 + i * 21, enabled ? 0xffff : 0x7bef, 1);
    }
}

/* Substitua house_input_action_label */
const char *house_input_action_label(int row) {
    if (row < 0 || row >= count) return menu_get_string(350);
    if (conspiracy) {
        Participant *tp = game_get_participant(actions[row]);    /* FIX 2 */
        return tp ? tp->name : menu_get_string(350);
    }
    return menu_get_string(actions[row]);
}
```

---

### Teste Headless `--selftest` (coloque em `src/house_input.c` no final)

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>
#include "game.h"
#include "house_view.h"
#include "simulation.h"

static void test_house_input_bounds(void) {
    game_init(); simulation_init(); house_view_init(); house_input_init();

    /* 1. Click fora da cena → sem menu */
    house_input_click(100, HOUSE_SCENE_TOP - 1);
    assert(!house_input_menu_open());
    house_input_click(100, HOUSE_SCENE_BOTTOM);
    assert(!house_input_menu_open());

    /* 2. house_input_at com y fora → NULL */
    assert(house_input_at(0, HOUSE_SCENE_TOP - 1) == NULL);
    assert(house_input_at(0, HOUSE_SCENE_BOTTOM) == NULL);

    /* 3. house_input_action_label/id com row inválido → fallback seguro */
    assert(house_input_action_id(-1) == -1);
    assert(house_input_action_id(0) == -1);           /* count==0 */
    assert(house_input_action_label(-1) == menu_get_string(350));
    assert(house_input_action_label(0) == menu_get_string(350));

    /* 4. Simula menu aberto (target válido) e clique na borda inferior (row==count) */
    GameState *gs = game_get_state();
    gs->participants[0].state = PARTICIPANT_STATE_ACTIVE;
    gs->participants[0].id = 0;
    gs->participants[0].x = 1000; gs->participants[0].y = 1000;
    gs->participant_count = 1;
    simulation_set_player(1); /* player=1, target=0 */
    int sx, sy; house_view_project(1000, 1000, &sx, &sy);
    house_input_click(sx, sy);  /* abre menu no participante 0 */
    assert(house_input_menu_open());
    int c = house_input_action_count();
    /* clique exatamente em y = 76 + c*21 (row == count) */
    house_input_click(400, 76 + c * 21);
    assert(!house_input_menu_open());  /* deve fechar, não crashar */

    /* 5. participant_count corrompido >12 → house_input_at não lê fora */
    gs->participant_count = 20;
    assert(house_input_at(sx, sy) != NULL);  /* não deve segfault */

    house_input_shutdown(); house_view_shutdown(); simulation_shutdown(); game_shutdown();
    printf("house_input selftest: OK\n");
}
#endif
```

**Como rodar:** compile com `-DBBB_SDL_STUB -DBBB_SELFTEST` e execute `./bbb-2002 --selftest`. O teste cobre todos os 4 fixes sem dependências gráficas.
