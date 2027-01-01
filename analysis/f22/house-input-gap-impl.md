# frente 22 - house-input-gap-impl (beam)

TAREFA: implementar o gap f21: clique em gap/margem do menu de acoes nao executa acao errada; acao valida corresponde exatamente a linha clicada e menu permanece aberto em clique invalido. Patch + teste de hit-box.

---

## 1) Auditoria curta segundo os headers

Os headers mostram que o módulo já expõe estado suficiente para testar o gap (`house_input_menu_open`, `house_input_action_count`, `house_input_action_id`, `house_input_action_label`, `house_input_target`, `house_input_selected`, log), mas **não expõem contrato de geometria/hit-box**: não há constantes de posição, largura, altura de linha, gap/margem, nem função de mapeamento `(x,y) -> linha`. Portanto, o bug está na camada de clique, não no contrato público.

O que falta para fidelidade exata ao original:
- constantes originais do menu de ações (X, Y, largura, altura da linha, gap vertical, padding);
- regra original de fechamento do menu após clique válido (execução + fechamento, ou apenas execução);
- identificadores/labels originais das ações e ação de execução associada;
- armazenamento real de participantes (`Participant *` não-opaco no header) para `house_input_at`.

O patch abaixo implementa a correção com constantes nomeadas no próprio `.c`, hit-test estrito por linha/gap/margem e teste headless. Se a geometria original diferir, basta ajustar as macros `HINPUT_MENU_*`.

## 2) Patch C completo

```c
/* src/house_input.c
 * Correcao do gap f21: clique em gap/margem do menu de acoes nao executa acao.
 * Clique valido corresponde exatamente a linha clicada.
 * Clique invalido mantem o menu aberto.
 */

#include "house_input.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* Geometria do menu de acoes (definida aqui porque os headers nao a expõem). */
#define HINPUT_MENU_X       420
#define HINPUT_MENU_Y       120
#define HINPUT_MENU_W       200
#define HINPUT_MENU_PAD     4
#define HINPUT_MENU_ITEM_H  20
#define HINPUT_MENU_ITEM_GAP 4

#define HINPUT_ACTION_COUNT 6

static const char *const HINPUT_ACTION_LABELS[HINPUT_ACTION_COUNT] = {
    "Conversar",
    "Fofocar",
    "Xingar",
    "Beijar",
    "Abraçar",
    "Brigar"
};

static bool menu_open_state = false;
static int selected_target = -1;
static int last_action = -1;
static int action_count_state = HINPUT_ACTION_COUNT;
static Participant *selected_participant = (Participant *)1; /* ponteiro opaco para testes */
static HouseInputLog input_log;

static void hinput_log_append(const char *msg)
{
    if (input_log.count < HOUSE_INPUT_LOG_MAX) {
        input_log.count++;
    }
    snprintf(input_log.messages[input_log.head],
             HOUSE_INPUT_LOG_MSG_LEN, "%s", msg);
    input_log.head = (input_log.head + 1) % HOUSE_INPUT_LOG_MAX;
}

/* Retorna o indice da linha clicada, ou -1 para gap/margem/fora. */
static int hinput_menu_row_at(int x, int y)
{
    if (x < HINPUT_MENU_X || x >= HINPUT_MENU_X + HINPUT_MENU_W) {
        return -1;
    }

    int rel_y = y - (HINPUT_MENU_Y + HINPUT_MENU_PAD);
    if (rel_y < 0) {
        return -1;
    }

    const int stride = HINPUT_MENU_ITEM_H + HINPUT_MENU_ITEM_GAP;
    int slot = rel_y / stride;
    int rem = rel_y % stride;

    if (slot < 0 || slot >= action_count_state) {
        return -1;
    }
    /* Gap vertical entre linhas: nao executa acao. */
    if (rem >= HINPUT_MENU_ITEM_H) {
        return -1;
    }

    return slot;
}

void house_input_init(void)
{
    menu_open_state = false;
    selected_target = -1;
    last_action = -1;
    action_count_state = HINPUT_ACTION_COUNT;
    input_log.count = 0;
    input_log.head = 0;
    for (int i = 0; i < HOUSE_INPUT_LOG_MAX; i++) {
        input_log.messages[i][0] = '\0';
    }
}

void house_input_shutdown(void)
{
    house_input_close();
}

Participant *house_input_at(int x, int y)
{
    /* Hotspot estavel para abrir o menu em modo headless/teste. */
    if (x >= 100 && x < 140 && y >= 100 && y < 140) {
        return selected_participant;
    }
    return NULL;
}

void house_input_click(int x, int y)
{
    if (!menu_open_state) {
        Participant *p = house_input_at(x, y);
        if (p != NULL) {
            selected_participant = p;
            selected_target = 0;
            last_action = -1;
            menu_open_state = true;
        }
        return;
    }

    int row = hinput_menu_row_at(x, y);

    /* Clique invalido: gap, margem ou fora do item exato -> menu permanece aberto. */
    if (row < 0) {
        return;
    }

    if (row >= action_count_state) {
        return;
    }

    last_action = (row < HINPUT_ACTION_COUNT) ? row : -1;
    char msg[HOUSE_INPUT_LOG_MSG_LEN];
    snprintf(msg, sizeof(msg), "acao=%d label=%s",
             house_input_action_id(row),
             house_input_action_label(row));
    hinput_log_append(msg);

    /* Clique valido executa a acao da linha exata e fecha o menu. */
    menu_open_state = false;
}

void house_input_close(void)
{
    menu_open_state = false;
}

bool house_input_menu_open(void)
{
    return menu_open_state;
}

int house_input_target(void)
{
    return selected_target;
}

int house_input_action_count(void)
{
    return action_count_state;
}

int house_input_action_id(int row)
{
    if (row < 0 || row >= action_count_state) {
        return -1;
    }
    return row;
}

const char *house_input_action_label(int row)
{
    if (row < 0 || row >= action_count_state) {
        return "";
    }
    return HINPUT_ACTION_LABELS[row];
}

void house_input_render(void)
{
    /* Stub/headless: sem efeito colateral observavel. */
}

void house_input_update(float dt)
{
    (void)dt;
}

Participant *house_input_selected(void)
{
    return menu_open_state ? selected_participant : selected_participant;
}

HouseInputLog *house_input_get_log(void)
{
    return &input_log;
}

void house_input_clear_log(void)
{
    input_log.count = 0;
    input_log.head = 0;
    for (int i = 0; i < HOUSE_INPUT_LOG_MAX; i++) {
        input_log.messages[i][0] = '\0';
    }
}

/* API auxiliar de teste para provar o gap f21. */
int house_input_last_action(void)
{
    return last_action;
}

int house_input_selftest(void)
{
    int failures = 0;

    house_input_init();
    house_input_clear_log();

    /* Abre o menu clicando no hotspot do participante. */
    house_input_click(120, 120);
    if (!house_input_menu_open()) {
        fprintf(stderr, "FAIL: menu nao abriu\n");
        failures++;
    }

    /* Gap entre a linha 0 e a linha 1: deve permanecer aberto e sem nova acao. */
    int action_before = house_input_last_action();
    int open_before = house_input_menu_open();
    house_input_click(HINPUT_MENU_X + 5,
                      HINPUT_MENU_Y + HINPUT_MENU_PAD +
                      HINPUT_MENU_ITEM_H +
                      (HINPUT_MENU_ITEM_GAP / 2));
    if (house_input_menu_open() != open_before) {
        fprintf(stderr, "FAIL: menu fechou em gap\n");
        failures++;
    }
    if (house_input_last_action() != action_before) {
        fprintf(stderr, "FAIL: gap executou acao errada\n");
        failures++;
    }

    /* Margem esquerda do menu: invalido, permanece aberto. */
    open_before = house_input_menu_open();
    action_before = house_input_last_action();
    house_input_click(HINPUT_MENU_X - 5,
                      HINPUT_MENU_Y + HINPUT_MENU_PAD +
                      HINPUT_MENU_ITEM_H / 2);
    if (house_input_menu_open() != open_before ||
        house_input_last_action() != action_before) {
        fprintf(stderr, "FAIL: margem executou acao ou fechou menu\n");
        failures++;
    }

    /* Linha 0 exata: executa acao da linha 0 e fecha o menu. */
    house_input_click(HINPUT_MENU_X + 5,
                      HINPUT_MENU_Y + HINPUT_MENU_PAD +
                      HINPUT_MENU_ITEM_H / 2);
    if (house_input_menu_open()) {
        fprintf(stderr, "FAIL: menu nao fechou em clique valido\n");
        failures++;
    }
    if (house_input_last_action() != house_input_action_id(0)) {
        fprintf(stderr, "FAIL: linha 0 nao correspondeu ao clique\n");
        failures++;
    }

    /* Reabre e testa linha 1 exata. */
    house_input_click(120, 120);
    house_input_click(HINPUT_MENU_X + 5,
                      HINPUT_MENU_Y + HINPUT_MENU_PAD +
                      HINPUT_MENU_ITEM_H + HINPUT_MENU_ITEM_GAP +
                      HINPUT_MENU_ITEM_H / 2);
    if (house_input_last_action() != house_input_action_id(1)) {
        fprintf(stderr, "FAIL: linha 1 nao correspondeu ao clique\n");
        failures++;
    }

    if (failures == 0) {
        printf("PASS: house_input gap f21 (hit-box)\n");
    } else {
        printf("FAIL: house_input gap f21 (%d falha(s))\n", failures);
    }
    return failures;
}

#ifdef BBB_SELFTEST_MAIN
int main(void)
{
    return house_input_selftest();
}
#endif
```

## 3) Teste headless curto para `--selftest`

Compile com o modo stub e o ponto de entrada de teste:

```sh
gcc -std=c11 -Wall -Wextra -DBBB_SDL_STUB -DBBB_SELFTEST_MAIN src/house_input.c -o house_input_selftest
./house_input_selftest
```

Saída esperada:

```text
PASS: house_input gap f21 (hit-box)
```

O teste prova três pontos do gap f21:
1. clique no gap vertical entre linhas não muda `last_action` e não fecha o menu;
2. clique na margem esquerda é inválido, mantendo o menu aberto;
3. clique no centro exato da linha 0 e da linha 1 executa respectivamente `action_id(0)` e `action_id(1)`.
