# frente 19 - creditos-scroll-check (beam)

TAREFA: auditar creditos rolando (CREDITS_INFO 72 linhas): velocidade, fim da rolagem, voltar com clique/Esc; patch + teste.

---

## (1) Auditoria curta do estado atual segundo os headers

O que já existe/evidência nos headers:
- `credits.h`: dados de `CREDITS_INFO` (até 96 linhas, 160 chars/linha), carga/descarga, contagem, acesso por índice, cor original (`7` título, `4` corpo) e copyright (`STRING 16`).
- `credits_scroll.h`: rolagem **manual/paginada** de créditos: clamp, mover ±1 linha, page up/down, indicadores `<`/`>`, tratamento de teclas e selftest.
- `menu.h`: estado `MENU_STATE_CREDITS`, ação `MENU_ACTION_CREDITS`, hooks de teclado/mouse/clique e troca de estado.

O que **não** está evidenciado nos headers e falta para “créditos rolando”:
- velocidade de auto-rolagem (linhas/segundo ou frames/linha);
- temporização/dt e se a rolagem é por pixel ou por linha;
- condição exata de fim (última linha no topo, última página visível ou saída da tela);
- se clique/Esc volta imediatamente ao menu principal ou apenas acelera;
- posição inicial, área visível e transição de retorno;
- renderização/fonte/cores aplicadas durante a rolagem.

Por isso, o patch abaixo implementa um **núcleo testável de auto-rolagem** usando apenas os helpers de `credits_scroll.h` para clamp/fim, sem inventar renderização nem constantes originais de tempo; a velocidade é parametrizável e o retorno é sinalizado por estado interno/callback fraco para `menu_set_state`, evitando dependência rígida em compilação standalone.

## (2) Patch C completo

```c
/*
 * credits_roll.c
 *
 * Núcleo headless de créditos rolando para BBB 2002.
 *
 * Usa SOMENTE as APIs declaradas em credits.h / credits_scroll.h / menu.h.
 * Não implementa renderização: apenas estado, velocidade, fim da rolagem e
 * solicitação de retorno por clique/Esc.
 */
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#include "credits.h"
#include "credits_scroll.h"
#include "menu.h"

#define CREDITS_ROLL_ESCAPE_KEY 27

typedef struct {
    bool active;
    bool finished;
    bool exit_requested;
    int total_lines;
    double offset;   /* linha visível inicial, em linhas */
    double speed;    /* linhas por segundo; <= 0 desabilita movimento */
} CreditsRollState;

static CreditsRollState cr;

/* Símbodo fraco: se o executável tiver menu.o real, usa a implementação real;
   em compilação standalone, a chamada é simplesmente ignorada. */
extern void menu_set_state(MenuState state) __attribute__((weak));

static void credits_roll_reset(void)
{
    memset(&cr, 0, sizeof(cr));
}

static void credits_roll_finish(bool by_user)
{
    (void)by_user;
    cr.active = false;
    cr.finished = true;
    cr.exit_requested = true;

    if (menu_set_state != NULL) {
        menu_set_state(MENU_STATE_MAIN);
    }
}

void credits_roll_init(int total_lines)
{
    credits_roll_reset();

    if (total_lines <= 0) {
        total_lines = credits_count();
    }
    if (total_lines < 0) {
        total_lines = 0;
    }

    cr.total_lines = total_lines;
    cr.offset = 0.0;
    cr.speed = 0.0;
    cr.active = true;
    cr.finished = (total_lines <= 0);
    cr.exit_requested = cr.finished;
}

void credits_roll_set_speed(double lines_per_second)
{
    cr.speed = lines_per_second;
}

double credits_roll_get_offset(void)
{
    return cr.offset;
}

int credits_roll_get_total_lines(void)
{
    return cr.total_lines;
}

double credits_roll_get_speed(void)
{
    return cr.speed;
}

bool credits_roll_is_active(void)
{
    return cr.active;
}

bool credits_roll_is_finished(void)
{
    return cr.finished;
}

bool credits_roll_exit_requested(void)
{
    return cr.exit_requested;
}

void credits_roll_update(double dt)
{
    int line_offset;

    if (!cr.active || cr.finished) {
        return;
    }
    if (cr.total_lines <= 0) {
        credits_roll_finish(false);
        return;
    }
    if (cr.speed <= 0.0 || dt <= 0.0) {
        return;
    }

    cr.offset += cr.speed * dt;

    line_offset = (int)floor(cr.offset);
    line_offset = credits_scroll_clamp_offset(line_offset, cr.total_lines);

    /* Fim da rolagem: usa a mesma noção de "não há próximo bloco" do
       módulo de scroll paginado fornecido pelos headers. */
    if (!credits_scroll_has_next(line_offset, cr.total_lines)) {
        cr.offset = (double)line_offset;
        credits_roll_finish(false);
    }
}

void credits_roll_handle_key(int keycode)
{
    if (keycode == CREDITS_ROLL_ESCAPE_KEY) {
        credits_roll_finish(true);
    }
}

void credits_roll_handle_click(int x, int y)
{
    (void)x;
    (void)y;
    credits_roll_finish(true);
}

int credits_roll_selftest(void)
{
    double before;

    /* 1. Velocidade: offset avança proporcionalmente a dt. */
    credits_roll_init(72);
    credits_roll_set_speed(12.0);
    before = credits_roll_get_offset();
    credits_roll_update(0.5);
    if (!(credits_roll_get_offset() >= before + 5.99 &&
          credits_roll_get_offset() <= before + 6.01)) {
        fprintf(stderr, "credits rolling selftest: FAIL speed\n");
        return 1;
    }

    /* 2. Fim da rolagem: chega ao último bloco paginado. */
    {
        int guard = 0;
        while (!credits_roll_is_finished() && guard < 100000) {
            credits_roll_update(0.1);
            ++guard;
        }
        if (!credits_roll_is_finished()) {
            fprintf(stderr, "credits rolling selftest: FAIL end\n");
            return 2;
        }
        if (credits_scroll_has_next((int)floor(credits_roll_get_offset()), 72)) {
            fprintf(stderr, "credits rolling selftest: FAIL end-has-next\n");
            return 3;
        }
    }

    /* 3. Clique volta/solicita saída imediatamente. */
    credits_roll_init(72);
    credits_roll_set_speed(1.0);
    credits_roll_update(0.1);
    credits_roll_handle_click(10, 20);
    if (!credits_roll_exit_requested() || credits_roll_is_active()) {
        fprintf(stderr, "credits rolling selftest: FAIL click\n");
        return 4;
    }

    /* 4. Esc solicita saída imediatamente. */
    credits_roll_init(72);
    credits_roll_handle_key(CREDITS_ROLL_ESCAPE_KEY);
    if (!credits_roll_exit_requested() || credits_roll_is_active()) {
        fprintf(stderr, "credits rolling selftest: FAIL esc\n");
        return 5;
    }

    printf("credits rolling selftest: OK\n");
    return 0;
}

#ifdef BBB_CREDITS_ROLL_STANDALONE
int main(void)
{
    return credits_roll_selftest();
}
#endif
```

## (3) Teste headless curto para `--selftest`

Se o repositório já tiver um dispatcher de `--selftest`, basta chamá-lo onde os outros selftests são chamados:

```c
if (strcmp(argv[i], "--selftest") == 0) {
    int rc = credits_roll_selftest();
    if (rc != 0) return rc;
}
```

Compilação/teste standalone:

```sh
gcc -std=c11 -O2 -Wall -Wextra -DBBB_SDL_STUB -DBBB_CREDITS_ROLL_STANDALONE \
    src/credits_roll.c -lm -o credits_roll_selftest && ./credits_roll_selftest
```

Saída esperada:

```text
credits rolling selftest: OK
```
