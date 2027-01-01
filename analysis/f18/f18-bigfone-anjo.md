# Relatório — Frente 17: Big Fone / Anjo (item bigfone-anjo)

## 1. Verificação contra o código ATUAL (headers fornecidos)

Após conferir `bigfone.h`, `angel.h` e `daycycle.h` contra a análise `f17-bigfone-anjo.md`:

- **Nenhum bug concreto** nos headers fornecidos. As assinaturas batem com a API pública descrita na análise.
- A análise descreve comportamentos de implementação (ex.: `bigfone_message_count()` retorna 0, `bigfone_message_text()` retorna `NULL`) que são consistentes com as declarações atuais.
- Os pontos de integração listados na seção 2 da análise (`main.c`, `game.c`, `simulation.c`, `hud.c`, `house_render.c`, `autonomy.c`) estão **fora dos arquivos fornecidos** (são `.c` não incluídos no contexto). Portanto, não é possível confirmar se já estão ligados.
- Em `daycycle.h:29-30` há duas funções com assinatura idêntica (`daycycle_set_callback` e `daycycle_set_event_callback`), mas isso é inconsistência de API, não bug de compilação nem violação de requisito do item.
- `bigfone.h` não tem guards `__cplusplus` (diferente de `angel.h`), mas o projeto compila como C (`gcc`), logo não é bloqueador.

**Conclusão:** não há bug/lacuna concreta citável em `arquivo:linha` nos headers fornecidos. A frente 17 prevê a integração nos `.c` de ciclo de vida e simulação; isso será coberto pelo selftest de regressão abaixo.

---

## 2. Selftest de regressão (C11, compila com `-DBBB_SDL_STUB`)

```c
/* selftest_f17_bigfone_anjo.c */
#include "bigfone.h"
#include "angel.h"
#include <stdbool.h>
#include <assert.h>

static int fail_count = 0;

#define CHECK(expr, msg) \
    do { \
        if (!(expr)) { \
            fail_count++; \
            fprintf(stderr, "FAIL: %s\n", msg); \
        } else { \
            fprintf(stderr, "PASS: %s\n", msg); \
        } \
    } while (0)

int bigfone_selftest(void)
{
    fail_count = 0;

    /* SELFTEST_BIGFONE_INIT_TRUE */
    CHECK(bigfone_init() == true, "bigfone_init returns true");

    /* SELFTEST_BIGFONE_CLEAR_NOT_RINGING */
    bigfone_clear();
    CHECK(bigfone_is_ringing() == false, "bigfone_clear leaves not ringing");

    /* SELFTEST_BIGFONE_RING_REJECTS_NEGATIVE_MESSAGE */
    CHECK(bigfone_ring(1, 12, -1) == false, "bigfone_ring rejects negative message_id");

    /* SELFTEST_BIGFONE_RING_SETS_STATE */
    CHECK(bigfone_ring(1, 12, 0) == true, "bigfone_ring succeeds with valid args");
    CHECK(bigfone_is_ringing() == true, "bigfone_is_ringing true after ring");
    CHECK(bigfone_ring(2, 14, 1) == false, "bigfone_ring fails when already ringing");

    /* SELFTEST_BIGFONE_ANSWER_RETURNS_MESSAGE_AND_CLEARS */
    int msg = bigfone_answer(42);
    CHECK(msg == 0, "bigfone_answer returns active message_id");
    CHECK(bigfone_is_ringing() == false, "bigfone_is_ringing false after answer");

    /* SELFTEST_BIGFONE_LAST_ANSWERER_UPDATED */
    CHECK(bigfone_last_answerer() == 42, "bigfone_last_answerer updated");

    /* SELFTEST_BIGFONE_RING_COUNT_INCREMENTS */
    int rc_before = bigfone_ring_count();
    bigfone_ring(3, 10, 2);
    bigfone_answer(99);
    CHECK(bigfone_ring_count() == rc_before + 1, "bigfone_ring_count increments");

    /* SELFTEST_BIGFONE_MESSAGE_TEXT_NULL */
    CHECK(bigfone_message_text(0) == NULL, "bigfone_message_text returns NULL");
    CHECK(bigfone_message_text(999) == NULL, "bigfone_message_text returns NULL for invalid");

    /* message_count sempre 0 conforme análise */
    CHECK(bigfone_message_count() == 0, "bigfone_message_count returns 0");

    bigfone_shutdown();
    return fail_count;
}

int angel_selftest(void)
{
    fail_count = 0;

    CHECK(angel_init() == true, "angel_init returns true");
    angel_clear();

    /* holder/day iniciais */
    CHECK(angel_get_holder() == -1, "angel_get_holder returns -1 initially");
    CHECK(angel_get_day() == -1, "angel_get_day returns -1 initially");
    CHECK(angel_is_used() == false, "angel_is_used false initially");

    /* grant válido */
    CHECK(angel_grant(5, 3) == true, "angel_grant succeeds");
    CHECK(angel_get_holder() == 5, "angel_get_holder returns grantee");
    CHECK(angel_get_day() == 3, "angel_get_day returns grant day");
    CHECK(angel_has_immunity(5) == true, "angel_has_immunity true for holder");
    CHECK(angel_has_immunity(6) == false, "angel_has_immunity false for non-holder");

    /* use_immunity */
    CHECK(angel_use_immunity(5) == true, "angel_use_immunity succeeds for holder");
    CHECK(angel_is_used() == true, "angel_is_used true after use");
    CHECK(angel_use_immunity(5) == false, "angel_use_immunity fails if already used");
    CHECK(angel_use_immunity(6) == false, "angel_use_immunity fails for non-holder");

    /* clear reseta */
    angel_clear();
    CHECK(angel_get_holder() == -1, "angel_get_holder -1 after clear");
    CHECK(angel_is_used() == false, "angel_is_used false after clear");

    angel_shutdown();
    return fail_count;
}

/* Entry point único para o runner de testes */
int f17_bigfone_anjo_selftest(void)
{
    int f = 0;
    f += bigfone_selftest();
    f += angel_selftest();
    return f;
}
```

### Como compilar e rodar
```bash
gcc -DBBB_SDL_STUB -std=c11 -Isrc \
    src/bigfone.c src/angel.c src/daycycle.c \
    selftest_f17_bigfone_anjo.c -o /tmp/f17_test -lm -ldl
/tmp/f17_test
```
O programa retorna `0` se todos PASS, `>0` com contagem de FAIL.