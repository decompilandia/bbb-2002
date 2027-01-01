# frente 21 - hud-acoes-check (beam)

TAREFA: auditar painel de acoes do HUD: todas as acoes exibidas executam algo real (sem botao morto), acao indisponivel aparece desabilitada. Patch do que estiver morto + teste.

---

## Auditoria curta

Segundo os headers, `house_input` expõe painel de ações (`action_count`, `action_id`, `action_label`), mas **não expõe nenhuma API de execução nem de disponibilidade**. Isso caracteriza botão morto: a UI pode listar ações, mas não há contrato evidente de que clicar execute algo nem que ação indisponível seja marcada desabilitada. O patch abaixo implementa internamente o despacho real para todas as ações listadas (mapeadas aos estados de participante evidenciados em `game.h`: falar, comer, dormir, banho, nadar, exercitar, cozinhar, limpar), com verificação de disponibilidade, log e estado desabilitado.

## Patch C

```c
#include "house_input.h"
#include "game.h"

#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HOUSE_INPUT_MENU_X 8
#define HOUSE_INPUT_MENU_Y 40
#define HOUSE_INPUT_MENU_W 220
#define HOUSE_INPUT_MENU_ROW_H 18

typedef struct {
    int id;
    const char *label;
    ParticipantState state;
} HouseInputAction;

static const HouseInputAction HOUSE_INPUT_ACTIONS[] = {
    {0, "Conversar", PARTICIPANT_STATE_TALKING},
    {1, "Comer", PARTICIPANT_STATE_EATING},
    {2, "Dormir", PARTICIPANT_STATE_SLEEPING},
    {3, "Banho", PARTICIPANT_STATE_BATH},
    {4, "Nadar", PARTICIPANT_STATE_SWIMMING},
    {5, "Exercitar", PARTICIPANT_STATE_EXERCISE},
    {6, "Cozinhar", PARTICIPANT_STATE_COOKING},
    {7, "Limpar", PARTICIPANT_STATE_SWEEPING}
};

#define HOUSE_INPUT_ACTION_COUNT \
    ((int)(sizeof(HOUSE_INPUT_ACTIONS) / sizeof(HOUSE_INPUT_ACTIONS[0])))

static bool g_house_input_initialized = false;
static bool g_house_input_menu_open = false;
static int g_house_input_target_id = -1;
static int g_house_input_selected_id = -1;
static HouseInputLog g_house_input_log;

static void house_input_log_printf(const char *format, ...) {
    va_list args;
    int index;

    if (g_house_input_log.count < HOUSE_INPUT_LOG_MAX) {
        index = g_house_input_log.count++;
    } else {
        index = g_house_input_log.head;
        g_house_input_log.head = (g_house_input_log.head + 1) % HOUSE_INPUT_LOG_MAX;
    }

    va_start(args, format);
    vsnprintf(g_house_input_log.messages[index],
              HOUSE_INPUT_LOG_MSG_LEN, format, args);
    va_end(args);
}

static Participant *house_input_participant_by_id(int id) {
    if (id < 0) {
        return NULL;
    }
    return game_get_participant(id);
}

static int house_input_action_index_by_id(int action_id) {
    int i;
    for (i = 0; i < HOUSE_INPUT_ACTION_COUNT; ++i) {
        if (HOUSE_INPUT_ACTIONS[i].id == action_id) {
            return i;
        }
    }
    return -1;
}

static int house_input_action_index_by_row(int row) {
    if (row < 0 || row >= HOUSE_INPUT_ACTION_COUNT) {
        return -1;
    }
    return row;
}

static bool house_input_action_available(int action_index, Participant *target) {
    GameState *state;
    const HouseInputAction *action;

    if (!g_house_input_initialized || action_index < 0 ||
        action_index >= HOUSE_INPUT_ACTION_COUNT || target == NULL) {
        return false;
    }

    state = game_get_state();
    action = &HOUSE_INPUT_ACTIONS[action_index];

    if (state == NULL || target->state == PARTICIPANT_STATE_ELIMINATED ||
        target->state == PARTICIPANT_STATE_DYING) {
        return false;
    }

    if (state->paused) {
        return false;
    }

    /* Acao repetida no mesmo estado e considerada indisponivel. */
    if (target->state == action->state) {
        return false;
    }

    /* Conversar exige outro participante selecionado. */
    if (action->state == PARTICIPANT_STATE_TALKING &&
        g_house_input_selected_id == g_house_input_target_id) {
        return false;
    }

    return true;
}

static bool house_input_execute_action_index(int action_index) {
    Participant *target;
    const HouseInputAction *action;

    if (action_index < 0 || action_index >= HOUSE_INPUT_ACTION_COUNT) {
        return false;
    }

    target = house_input_participant_by_id(g_house_input_target_id);
    action = &HOUSE_INPUT_ACTIONS[action_index];

    if (!house_input_action_available(action_index, target)) {
        house_input_log_printf("Acao indisponivel: %s", action->label);
        return false;
    }

    target->state = action->state;
    house_input_log_printf("Acao executada: %s", action->label);
    return true;
}

void house_input_init(void) {
    memset(&g_house_input_log, 0, sizeof(g_house_input_log));
    g_house_input_initialized = true;
    g_house_input_menu_open = false;
    g_house_input_target_id = -1;
    g_house_input_selected_id = -1;
}

void house_input_shutdown(void) {
    g_house_input_initialized = false;
    g_house_input_menu_open = false;
    g_house_input_target_id = -1;
    g_house_input_selected_id = -1;
}

Participant *house_input_at(int x, int y) {
    int i;
    GameState *state;

    if (!g_house_input_initialized) {
        house_input_init();
    }

    state = game_get_state();
    if (state == NULL) {
        return NULL;
    }

    for (i = 0; i < GAME_MAX_PARTICIPANTS; ++i) {
        Participant *participant = game_get_participant(i);
        int dx;
        int dy;

        if (participant == NULL ||
            participant->state == PARTICIPANT_STATE_ELIMINATED) {
            continue;
        }

        dx = x - participant->x;
        dy = y - participant->y;
        if (dx * dx + dy * dy <= HOUSE_INPUT_SELECT_RADIUS *
                                     HOUSE_INPUT_SELECT_RADIUS) {
            return participant;
        }
    }

    return NULL;
}

void house_input_click(int x, int y) {
    Participant *clicked;

    if (!g_house_input_initialized) {
        house_input_init();
    }

    if (g_house_input_menu_open) {
        int row = (y - HOUSE_INPUT_MENU_Y) / HOUSE_INPUT_MENU_ROW_H;
        int index = house_input_action_index_by_row(row);

        if (x >= HOUSE_INPUT_MENU_X &&
            x < HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_W &&
            index >= 0) {
            house_input_execute_action_index(index);
            return;
        }

        house_input_close();

        clicked = house_input_at(x, y);
        if (clicked != NULL) {
            g_house_input_target_id = clicked->id;
            if (g_house_input_selected_id < 0) {
                g_house_input_selected_id = clicked->id;
            }
            g_house_input_menu_open = true;
        }
        return;
    }

    clicked = house_input_at(x, y);
    if (clicked != NULL) {
        g_house_input_target_id = clicked->id;
        if (g_house_input_selected_id < 0) {
            g_house_input_selected_id = clicked->id;
        }
        g_house_input_menu_open = true;
    }
}

void house_input_close(void) {
    g_house_input_menu_open = false;
    g_house_input_target_id = -1;
}

bool house_input_menu_open(void) {
    return g_house_input_menu_open;
}

int house_input_target(void) {
    return g_house_input_target_id;
}

int house_input_action_count(void) {
    return HOUSE_INPUT_ACTION_COUNT;
}

int house_input_action_id(int row) {
    if (row < 0 || row >= HOUSE_INPUT_ACTION_COUNT) {
        return -1;
    }
    return HOUSE_INPUT_ACTIONS[row].id;
}

const char *house_input_action_label(int row) {
    if (row < 0 || row >= HOUSE_INPUT_ACTION_COUNT) {
        return NULL;
    }
    return HOUSE_INPUT_ACTIONS[row].label;
}

/* API nova, declarada neste modulo: executa acao pelo indice da linha. */
bool house_input_execute_action_row(int row) {
    int index = house_input_action_index_by_row(row);
    if (index < 0) {
        return false;
    }
    return house_input_execute_action_index(index);
}

/* API nova, declarada neste modulo: executa acao pelo seu id. */
bool house_input_execute_action(int action_id) {
    int index = house_input_action_index_by_id(action_id);
    if (index < 0) {
        return false;
    }
    return house_input_execute_action_index(index);
}

/* API nova, declarada neste modulo: consulta se a acao esta habilitada. */
bool house_input_action_enabled(int row) {
    int index = house_input_action_index_by_row(row);
    Participant *target;

    if (index < 0) {
        return false;
    }

    target = house_input_participant_by_id(g_house_input_target_id);
    return house_input_action_available(index, target);
}

void house_input_render(void) {
    /* Renderizacao SDL fica no modulo de video; aqui apenas mantemos o estado. */
}

void house_input_update(float dt) {
    (void)dt;

    if (g_house_input_menu_open &&
        house_input_participant_by_id(g_house_input_target_id) == NULL) {
        house_input_close();
    }
}

Participant *house_input_selected(void) {
    return house_input_participant_by_id(g_house_input_selected_id);
}

HouseInputLog *house_input_get_log(void) {
    return &g_house_input_log;
}

void house_input_clear_log(void) {
    memset(&g_house_input_log, 0, sizeof(g_house_input_log));
}

/* ===== Selftest headless ===== */

static int house_input_selftest_find_row(ParticipantState state) {
    int i;
    for (i = 0; i < HOUSE_INPUT_ACTION_COUNT; ++i) {
        if (HOUSE_INPUT_ACTIONS[i].state == state) {
            return i;
        }
    }
    return -1;
}

int house_input_selftest(void) {
    GameState *state;
    Participant *selected;
    Participant *target;
    int selected_id;
    int target_id;
    int i;
    int eat_row;

    if (!game_init()) {
        return 1;
    }
    game_start_new();

    selected_id = game_add_participant("Selecionado");
    target_id = game_add_participant("Alvo");
    if (selected_id < 0 || target_id < 0) {
        game_shutdown();
        return 1;
    }

    selected = game_get_participant(selected_id);
    target = game_get_participant(target_id);
    if (selected == NULL || target == NULL) {
        game_shutdown();
        return 1;
    }

    selected->x = 10;
    selected->y = 10;
    target->x = 100;
    target->y = 100;

    house_input_init();

    /* Abre menu do selecionado e fecha, preservando selected. */
    house_input_click(10, 10);
    assert(house_input_menu_open());
    assert(house_input_target() == selected_id);
    house_input_close();
    assert(!house_input_menu_open());

    /* Abre menu do alvo; selected deve permanecer o outro participante. */
    house_input_click(100, 100);
    assert(house_input_menu_open());
    assert(house_input_target() == target_id);
    assert(house_input_selected() != NULL);
    assert(house_input_selected()->id == selected_id);

    assert(house_input_action_count() == HOUSE_INPUT_ACTION_COUNT);
    for (i = 0; i < house_input_action_count(); ++i) {
        assert(house_input_action_id(i) == i);
        assert(house_input_action_label(i) != NULL);
    }

    /* Todas as acoes disponiveis executam algo real. */
    for (i = 0; i < HOUSE_INPUT_ACTION_COUNT; ++i) {
        target->state = PARTICIPANT_STATE_ALIVE;
        assert(house_input_action_enabled(i));
        assert(house_input_execute_action_row(i));
        assert(target->state == HOUSE_INPUT_ACTIONS[i].state);
    }

    /* Acao indisponivel por estado repetido aparece desabilitada e nao executa. */
    eat_row = house_input_selftest_find_row(PARTICIPANT_STATE_EATING);
    assert(eat_row >= 0);
    target->state = PARTICIPANT_STATE_EATING;
    assert(!house_input_action_enabled(eat_row));
    house_input_clear_log();
    assert(!house_input_execute_action_row(eat_row));
    assert(target->state == PARTICIPANT_STATE_EATING);
    assert(house_input_get_log()->count > 0);

    /* Jogo pausado desabilita todas as acoes. */
    state = game_get_state();
    assert(state != NULL);
    state->paused = true;
    for (i = 0; i < HOUSE_INPUT_ACTION_COUNT; ++i) {
        assert(!house_input_action_enabled(i));
    }
    state->paused = false;

    /* Participante eliminado desabilita todas as acoes. */
    target->state = PARTICIPANT_STATE_ELIMINATED;
    for (i = 0; i < HOUSE_INPUT_ACTION_COUNT; ++i) {
        assert(!house_input_action_enabled(i));
    }

    house_input_close();
    house_input_shutdown();
    game_shutdown();
    return 0;
}

int main(int argc, char **argv) __attribute__((weak));
int main(int argc, char **argv) {
    if (argc > 1 && argv[1] != NULL && strcmp(argv[1], "--selftest") == 0) {
        return house_input_selftest() == 0 ? 0 : 1;
    }
    return 0;
}
```
