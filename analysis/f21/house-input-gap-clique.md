# frente 21 - house-input-gap-clique (beam)

TAREFA: clique em gap/margem do menu de acoes nao executa acao errada; acao valida corresponde exatamente a linha clicada e o menu permanece aberto em clique invalido. Patch + teste de hit-box.

---

(1) Auditoria curta segundo os headers

- `house_input.h` define a API pública e o log, mas **não define** a geometria do menu de ações (origem, largura, padding, altura de linha, gap entre linhas). Sem isso, qualquer hit-box é uma convenção local, não evidência do original.
- Também **não define** a tabela de ações (quantidade, IDs, labels), nem como um participante é resolvido por coordenada (`house_input_at`), nem os globals/arrays de participantes de `game.h`.
- `hud.h` só cobre HUD de necessidades; não contém layout do menu de ações.
- Portanto, o patch abaixo implementa de forma autocontida a **lógica de hit-box com rejeição de gap/margem**, usando constantes explicitamente declaradas no código, e deixa a resolução de participante não implementada por falta de evidência nos headers. O teste headless exercita apenas o hit-box.

```c
/* src/house_input.c
 * Implementacao autocontida do modulo de entrada/click no menu de acoes.
 * Compilavel em C11. Usa apenas os headers fornecidos + C standard.
 *
 * Observacao de fidelidade: os headers nao fornecem geometria do menu nem
 * tabela de acoes. As constantes abaixo sao convencoes locais explicitas para
 * o hit-box; se o original tiver outros valores, substitua apenas estas macros.
 */

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "house_input.h"

/* ------------------------------------------------------------------ */
/* Geometria explicita do menu de acoes (nao presente nos headers)     */
/* ------------------------------------------------------------------ */
#define HOUSE_INPUT_MENU_X      220
#define HOUSE_INPUT_MENU_Y      140
#define HOUSE_INPUT_MENU_WIDTH   180
#define HOUSE_INPUT_MENU_PAD      6
#define HOUSE_INPUT_MENU_ROW_H   16
#define HOUSE_INPUT_MENU_ROW_GAP  4

/* ------------------------------------------------------------------ */
/* Tabela minima de acoes para exercitar o hit-box. Os headers nao     */
/* fornecem IDs/labels originais; mantenha esta tabela sincronizada     */
/* com a tabela real do projeto quando ela for conhecida.               */
/* ------------------------------------------------------------------ */
#define HOUSE_INPUT_ACTION_TABLE_COUNT 5

static const int g_action_ids[HOUSE_INPUT_ACTION_TABLE_COUNT] = {
    10, 11, 12, 13, 14
};

static const char *const g_action_labels[HOUSE_INPUT_ACTION_TABLE_COUNT] = {
    "Acao 0",
    "Acao 1",
    "Acao 2",
    "Acao 3",
    "Acao 4"
};

/* ------------------------------------------------------------------ */
/* Estado interno                                                      */
/* ------------------------------------------------------------------ */
static HouseInputLog g_log;
static bool g_menu_open = false;
static int g_target = -1;
static Participant *g_selected = NULL;
static int g_last_action_row = -1;
static int g_last_action_id = -1;

/* ------------------------------------------------------------------ */
/* Utilitarios internos                                                */
/* ------------------------------------------------------------------ */

static void house_input_log_append(const char *msg)
{
    if (g_log.count < HOUSE_INPUT_LOG_MAX) {
        snprintf(g_log.messages[g_log.head], HOUSE_INPUT_LOG_MSG_LEN, "%s", msg);
        g_log.head = (g_log.head + 1) % HOUSE_INPUT_LOG_MAX;
        g_log.count++;
    } else {
        snprintf(g_log.messages[g_log.head], HOUSE_INPUT_LOG_MSG_LEN, "%s", msg);
        g_log.head = (g_log.head + 1) % HOUSE_INPUT_LOG_MAX;
    }
}

static int house_input_menu_stride(void)
{
    return HOUSE_INPUT_MENU_ROW_H + HOUSE_INPUT_MENU_ROW_GAP;
}

/* Retorna o indice da linha clicada ou -1 se o clique estiver em gap,
 * margem, fora do menu ou fora da tabela. */
static int house_input_menu_row_at(int x, int y)
{
    const int left = HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_PAD;
    const int right = HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_WIDTH - HOUSE_INPUT_MENU_PAD;
    const int top = HOUSE_INPUT_MENU_Y + HOUSE_INPUT_MENU_PAD;
    const int stride = house_input_menu_stride();

    if (x < left || x >= right) {
        return -1;
    }
    if (y < top) {
        return -1;
    }

    const int local_y = y - top;
    const int row = local_y / stride;
    const int remainder = local_y % stride;

    /* Clique na folga vertical entre linhas. */
    if (remainder >= HOUSE_INPUT_MENU_ROW_H) {
        return -1;
    }
    if (row < 0 || row >= HOUSE_INPUT_ACTION_TABLE_COUNT) {
        return -1;
    }

    /* Margem inferior do menu. */
    const int bottom = top + HOUSE_INPUT_ACTION_TABLE_COUNT * stride
                       - HOUSE_INPUT_MENU_ROW_GAP + HOUSE_INPUT_MENU_PAD;
    if (y >= bottom) {
        return -1;
    }

    return row;
}

/* ------------------------------------------------------------------ */
/* API publica                                                         */
/* ------------------------------------------------------------------ */

void house_input_init(void)
{
    memset(&g_log, 0, sizeof(g_log));
    g_menu_open = false;
    g_target = -1;
    g_selected = NULL;
    g_last_action_row = -1;
    g_last_action_id = -1;
}

void house_input_shutdown(void)
{
    house_input_close();
    memset(&g_log, 0, sizeof(g_log));
}

Participant *house_input_at(int x, int y)
{
    (void)x;
    (void)y;
    /* Sem evidencia nos headers sobre armazenamento/posicao de participantes.
       Nao se inventa resolucao de participante. */
    return NULL;
}

void house_input_click(int x, int y)
{
    if (g_menu_open) {
        const int row = house_input_menu_row_at(x, y);

        /* Clique invalido: gap/margem/fora. Nao executa acao e mantem
           o menu aberto. */
        if (row < 0) {
            return;
        }

        /* Acao valida: corresponde exatamente a linha clicada. */
        g_last_action_row = row;
        g_last_action_id = g_action_ids[row];

        char msg[HOUSE_INPUT_LOG_MSG_LEN];
        snprintf(msg, sizeof(msg), "acao=%d linha=%d", g_last_action_id, row);
        house_input_log_append(msg);
        return;
    }

    /* Fora do menu, a resolucao de participante nao esta disponivel nos
       headers fornecidos. */
    (void)x;
    (void)y;
}

void house_input_close(void)
{
    g_menu_open = false;
}

bool house_input_menu_open(void)
{
    return g_menu_open;
}

int house_input_target(void)
{
    return g_target;
}

int house_input_action_count(void)
{
    return HOUSE_INPUT_ACTION_TABLE_COUNT;
}

int house_input_action_id(int row)
{
    if (row < 0 || row >= HOUSE_INPUT_ACTION_TABLE_COUNT) {
        return -1;
    }
    return g_action_ids[row];
}

const char *house_input_action_label(int row)
{
    if (row < 0 || row >= HOUSE_INPUT_ACTION_TABLE_COUNT) {
        return NULL;
    }
    return g_action_labels[row];
}

void house_input_render(void)
{
    /* Renderizacao depende do backend SDL, nao disponivel neste recorte. */
}

void house_input_update(float dt)
{
    (void)dt;
}

Participant *house_input_selected(void)
{
    return g_selected;
}

HouseInputLog *house_input_get_log(void)
{
    return &g_log;
}

void house_input_clear_log(void)
{
    memset(&g_log, 0, sizeof(g_log));
}

/* Funcao auxiliar declarada no codigo para testes headless. */
void house_input_debug_open_menu(int target)
{
    g_target = target;
    g_menu_open = true;
    g_last_action_row = -1;
    g_last_action_id = -1;
}

int house_input_debug_last_action_row(void)
{
    return g_last_action_row;
}

int house_input_debug_last_action_id(void)
{
    return g_last_action_id;
}

/* ------------------------------------------------------------------ */
/* Selftest headless                                                   */
/* ------------------------------------------------------------------ */
int house_input_selftest(void)
{
    house_input_init();
    house_input_clear_log();

    house_input_debug_open_menu(42);
    assert(house_input_menu_open());

    const int count_before = house_input_get_log()->count;

    /* Margem esquerda: nao deve executar acao. */
    house_input_click(HOUSE_INPUT_MENU_X, HOUSE_INPUT_MENU_Y + HOUSE_INPUT_MENU_PAD + 1);
    assert(house_input_menu_open());
    assert(house_input_get_log()->count == count_before);
    assert(house_input_debug_last_action_row() == -1);

    /* Gap vertical entre linhas: nao deve executar acao. */
    house_input_click(HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_PAD + 1,
                     HOUSE_INPUT_MENU_Y + HOUSE_INPUT_MENU_PAD + HOUSE_INPUT_MENU_ROW_H + 1);
    assert(house_input_menu_open());
    assert(house_input_get_log()->count == count_before);
    assert(house_input_debug_last_action_row() == -1);

    /* Linha 0 valida: deve executar exatamente a linha clicada. */
    house_input_click(HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_PAD + 1,
                     HOUSE_INPUT_MENU_Y + HOUSE_INPUT_MENU_PAD + 1);
    assert(house_input_menu_open());
    assert(house_input_get_log()->count == count_before + 1);
    assert(house_input_debug_last_action_row() == 0);
    assert(house_input_debug_last_action_id() == house_input_action_id(0));

    /* Linha 2 valida: deve executar exatamente a linha clicada. */
    house_input_click(HOUSE_INPUT_MENU_X + HOUSE_INPUT_MENU_PAD + 1,
                     HOUSE_INPUT_MENU_Y + HOUSE_INPUT_MENU_PAD +
                     2 * house_input_menu_stride() + 1);
    assert(house_input_menu_open());
    assert(house_input_get_log()->count == count_before + 2);
    assert(house_input_debug_last_action_row() == 2);
    assert(house_input_debug_last_action_id() == house_input_action_id(2));

    house_input_close();
    assert(!house_input_menu_open());
    house_input_shutdown();
    return 0;
}

#ifdef BBB_SELFTEST_MAIN
int main(void)
{
    return house_input_selftest();
}
#endif
```
