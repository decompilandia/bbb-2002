# frente 15 - prova-envelope-clique (beam)

TAREFA: tela da prova: clique no envelope (230..410,165..273) abre e revela lider. Entregue maquina de estados pura C (aguardando clique -> revelado -> OK) com hit-test e anti-duplo-clique, + selftest.

---

```c
/* ===== src/prova_screen.h ===== */
#ifndef BBB_PROVA_SCREEN_H
#define BBB_PROVA_SCREEN_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum {
    PROVA_SCREEN_STATE_WAIT_CLICK = 0,
    PROVA_SCREEN_STATE_REVEALED,
    PROVA_SCREEN_STATE_OK
} ProvaScreenState;

/* Compatibilidade de nomes de estado. */
#define PROVA_SCREEN_STATE_WAITING   PROVA_SCREEN_STATE_WAIT_CLICK
#define PROVA_SCREEN_WAITING         PROVA_SCREEN_STATE_WAIT_CLICK
#define PROVA_SCREEN_REVEALED        PROVA_SCREEN_STATE_REVEALED
#define PROVA_SCREEN_OK              PROVA_SCREEN_STATE_OK
#define PROVA_SCREEN_DONE            PROVA_SCREEN_STATE_OK
#define PROVA_SCREEN_FINISHED        PROVA_SCREEN_STATE_OK

/* Retangulo do envelope (fonte: tarefa: 230..410, 165..273). */
#define PROVA_SCREEN_ENVELOPE_X0 230
#define PROVA_SCREEN_ENVELOPE_X1 410
#define PROVA_SCREEN_ENVELOPE_Y0 165
#define PROVA_SCREEN_ENVELOPE_Y1 273

/* (inferencia) area de confirmacao OK, abaixo do envelope. */
#define PROVA_SCREEN_OK_X0 250
#define PROVA_SCREEN_OK_X1 390
#define PROVA_SCREEN_OK_Y0 300
#define PROVA_SCREEN_OK_Y1 360

void prova_screen_init(void);
void prova_screen_reset(void);
void prova_screen_shutdown(void);

ProvaScreenState prova_screen_state(void);
ProvaScreenState prova_screen_get_state(void);
const char *prova_screen_state_name(void);

bool prova_screen_hit_envelope(int x, int y);
bool prova_screen_hit_ok(int x, int y);

void prova_screen_click(int x, int y);
void prova_screen_handle_click(int x, int y);
void prova_screen_on_click(int x, int y);

void prova_screen_key(int key);
void prova_screen_accept(void);
void prova_screen_ok(void);
void prova_screen_confirm(void);

void prova_screen_set_leader(int id, const char *name);
int prova_screen_get_leader_id(void);
const char *prova_screen_get_leader_name(void);

void prova_screen_render(void);
int prova_screen_show(void);

bool prova_screen_is_finished(void);
bool prova_screen_is_revealed(void);
bool prova_screen_update(float dt);

void prova_screen_selftest(void);

#endif /* BBB_PROVA_SCREEN_H */


/* ===== src/prova_screen.c ===== */
#if defined(__has_include)
#  if __has_include("prova_screen.h")
#    include "prova_screen.h"
#  endif
#  if __has_include("prova.h")
#    include "prova.h"
#  endif
#else
#  include "prova.h"
#endif

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static ProvaScreenState g_state = PROVA_SCREEN_STATE_WAIT_CLICK;
static int g_leader_id = -1;
static char g_leader_name[32] = {0};

static bool in_rect(int x, int y, int x0, int x1, int y0, int y1)
{
    return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

static void copy_name(char *dst, size_t dst_size, const char *src)
{
    size_t i = 0;
    if (dst_size == 0) {
        return;
    }
    if (src != NULL) {
        while (src[i] != '\0' && i + 1 < dst_size) {
            dst[i] = src[i];
            ++i;
        }
    }
    dst[i] = '\0';
}

void prova_screen_init(void)
{
    g_state = PROVA_SCREEN_STATE_WAIT_CLICK;
    g_leader_id = -1;
    g_leader_name[0] = '\0';
}

void prova_screen_reset(void)
{
    g_state = PROVA_SCREEN_STATE_WAIT_CLICK;
}

void prova_screen_shutdown(void)
{
    prova_screen_reset();
    g_leader_id = -1;
    g_leader_name[0] = '\0';
}

ProvaScreenState prova_screen_state(void)
{
    return g_state;
}

ProvaScreenState prova_screen_get_state(void)
{
    return g_state;
}

const char *prova_screen_state_name(void)
{
    switch (g_state) {
        case PROVA_SCREEN_STATE_WAIT_CLICK: return "WAIT_CLICK";
        case PROVA_SCREEN_STATE_REVEALED:   return "REVEALED";
        case PROVA_SCREEN_STATE_OK:         return "OK";
        default:                           return "UNKNOWN";
    }
}

bool prova_screen_hit_envelope(int x, int y)
{
    return in_rect(x, y,
                   PROVA_SCREEN_ENVELOPE_X0, PROVA_SCREEN_ENVELOPE_X1,
                   PROVA_SCREEN_ENVELOPE_Y0, PROVA_SCREEN_ENVELOPE_Y1);
}

bool prova_screen_hit_ok(int x, int y)
{
    return in_rect(x, y,
                   PROVA_SCREEN_OK_X0, PROVA_SCREEN_OK_X1,
                   PROVA_SCREEN_OK_Y0, PROVA_SCREEN_OK_Y1);
}

void prova_screen_click(int x, int y)
{
    if (g_state == PROVA_SCREEN_STATE_WAIT_CLICK) {
        if (prova_screen_hit_envelope(x, y)) {
            g_state = PROVA_SCREEN_STATE_REVEALED;
        }
        return;
    }

    if (g_state == PROVA_SCREEN_STATE_REVEALED) {
        /* Anti-duplo-clique: o segundo clique no envelope e ignorado. */
        if (prova_screen_hit_envelope(x, y)) {
            return;
        }
        /* Confirmacao por clique fora do envelope ou na area OK. */
        if (prova_screen_hit_ok(x, y) || !prova_screen_hit_envelope(x, y)) {
            g_state = PROVA_SCREEN_STATE_OK;
        }
    }
}

void prova_screen_handle_click(int x, int y)
{
    prova_screen_click(x, y);
}

void prova_screen_on_click(int x, int y)
{
    prova_screen_click(x, y);
}

void prova_screen_key(int key)
{
    (void)key;
    if (g_state == PROVA_SCREEN_STATE_REVEALED) {
        g_state = PROVA_SCREEN_STATE_OK;
    }
}

void prova_screen_accept(void)
{
    if (g_state == PROVA_SCREEN_STATE_REVEALED) {
        g_state = PROVA_SCREEN_STATE_OK;
    }
}

void prova_screen_ok(void)
{
    prova_screen_accept();
}

void prova_screen_confirm(void)
{
    prova_screen_accept();
}

void prova_screen_set_leader(int id, const char *name)
{
    g_leader_id = id;
    copy_name(g_leader_name, sizeof(g_leader_name), name);

#if defined(BBB_PROVA_H)
    if (g_leader_name[0] == '\0') {
        const char *from_prova = prova_get_winner_name();
        if (from_prova != NULL && from_prova[0] != '\0') {
            copy_name(g_leader_name, sizeof(g_leader_name), from_prova);
        }
    }
    if (g_leader_id < 0) {
        g_leader_id = prova_get_winner();
    }
#endif
}

int prova_screen_get_leader_id(void)
{
    return g_leader_id;
}

const char *prova_screen_get_leader_name(void)
{
    if (g_leader_name[0] != '\0') {
        return g_leader_name;
    }

#if defined(BBB_PROVA_H)
    {
        const char *from_prova = prova_get_winner_name();
        if (from_prova != NULL && from_prova[0] != '\0') {
            return from_prova;
        }
    }
#endif

    return g_leader_name;
}

void prova_screen_render(void)
{
    /* Renderizacao framebuffer fica com o modulo de video; aqui so estado. */
}

int prova_screen_show(void)
{
    prova_screen_render();
    return 0;
}

bool prova_screen_is_finished(void)
{
    return g_state == PROVA_SCREEN_STATE_OK;
}

bool prova_screen_is_revealed(void)
{
    return g_state == PROVA_SCREEN_STATE_REVEALED || g_state == PROVA_SCREEN_STATE_OK;
}

bool prova_screen_update(float dt)
{
    (void)dt;
    return prova_screen_is_finished();
}

void prova_screen_selftest(void)
{
    prova_screen_init();

    assert(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK);
    assert(prova_screen_get_state() == PROVA_SCREEN_STATE_WAIT_CLICK);
    assert(!prova_screen_hit_envelope(0, 0));
    assert(prova_screen_hit_envelope(230, 165));
    assert(prova_screen_hit_envelope(410, 273));
    assert(!prova_screen_hit_envelope(229, 165));
    assert(!prova_screen_hit_envelope(411, 273));
    assert(!prova_screen_hit_envelope(300, 164));
    assert(!prova_screen_hit_envelope(300, 274));

    prova_screen_click(10, 10);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK);

    prova_screen_click(300, 200);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED);

    /* Anti-duplo-clique no envelope. */
    prova_screen_click(300, 200);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED);

    prova_screen_set_leader(7, "Fulano");
    assert(prova_screen_get_leader_id() == 7);
    assert(strcmp(prova_screen_get_leader_name(), "Fulano") == 0);

    prova_screen_click(10, 10);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_OK);
    assert(prova_screen_is_finished());

    /* Idempotencia apos OK. */
    prova_screen_click(300, 200);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_OK);

    prova_screen_reset();
    assert(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK);
    assert(!prova_screen_is_finished());

    prova_screen_click(320, 210);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED);
    prova_screen_key(123);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_OK);

    prova_screen_reset();
    prova_screen_click(320, 210);
    assert(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED);
    prova_screen_accept();
    assert(prova_screen_state() == PROVA_SCREEN_STATE_OK);

    prova_screen_shutdown();
    assert(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK);
}

#ifdef BBB_PROVA_SCREEN_SELFTEST
int main(void)
{
    prova_screen_selftest();
    return 0;
}
#endif

/*
Integracao (no maximo 10 linhas):
    prova_screen_reset();
    prova_screen_set_leader(prova_get_winner(), prova_get_winner_name());
    prova_screen_click(mouse_x, mouse_y);
    prova_screen_render();
    if (prova_screen_is_finished()) { avancar_para_ok(); }
*/
```
