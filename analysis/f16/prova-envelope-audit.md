# Auditoria

O clique do envelope **já está integrado no módulo `prova_screen`**. Em `prova_screen.c`, `prova_screen_click()` implementa a máquina `WAIT_CLICK -> REVEALED -> OK`, com hit-test do envelope e anti-duplo-clique. `paredao_screen.h` não referencia `prova_screen`, portanto não há integração nem necessidade de integração no paredão: o clique do envelope pertence à prova.

Referências (aproximadas, por função/linha do trecho fornecido):

- `prova_screen.c:18-20`: estado global `g_state`, inicializado em `WAIT_CLICK`.
- `prova_screen.c:81-86`: `prova_screen_hit_envelope()` usa `in_rect()` com `230..410, 165..273`.
- `prova_screen.c:95-114`: `prova_screen_click()`:
  - `97-102`: em `WAIT_CLICK`, só muda para `REVEALED` se `hit_envelope` for verdadeiro.
  - `104-108`: em `REVEALED`, segundo clique no envelope é ignorado.
  - `109-112`: confirmação para `OK`.
- `prova_screen.c:116-124`: aliases `handle_click` e `on_click` chamam `prova_screen_click`.
- `prova_screen.c:126-132`: `prova_screen_key()` também confirma após revelado.

Como já está integrado, segue apenas o selftest do clique dentro/fora do retângulo.

## Código para colar

Em `src/prova_screen.h`, após:

```c
void prova_screen_selftest(void);
```

adicione:

```c
int prova_screen_click_selftest(void);
```

Em `src/prova_screen.c`, antes do bloco final `#ifdef BBB_PROVA_SCREEN_SELFTEST`, adicione:

```c
#include <stdio.h>

int prova_screen_click_selftest(void)
{
    int failures = 0;

#define CHECK(cond, name) do { \
        if (cond) { \
            printf("PASS: %s\n", (name)); \
        } else { \
            ++failures; \
            printf("FAIL: %s\n", (name)); \
        } \
    } while (0)

    prova_screen_init();

    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK,
          "estado inicial WAIT_CLICK");
    CHECK(prova_screen_hit_envelope(230, 165),
          "hit envelope canto minimo");
    CHECK(prova_screen_hit_envelope(410, 273),
          "hit envelope canto maximo");
    CHECK(!prova_screen_hit_envelope(229, 165),
          "fora do envelope: x abaixo do minimo");
    CHECK(!prova_screen_hit_envelope(411, 273),
          "fora do envelope: x acima do maximo");
    CHECK(!prova_screen_hit_envelope(230, 164),
          "fora do envelope: y abaixo do minimo");
    CHECK(!prova_screen_hit_envelope(230, 274),
          "fora do envelope: y acima do maximo");

    prova_screen_click(10, 10);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_WAIT_CLICK,
          "clique fora nao abre o envelope");

    prova_screen_click(230, 165);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED,
          "clique no canto minimo revela");

    prova_screen_click(300, 200);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED,
          "anti-duplo-clique no envelope");

    prova_screen_reset();
    prova_screen_click(410, 273);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_REVEALED,
          "clique no canto maximo revela");

    prova_screen_click(10, 10);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_OK,
          "clique fora confirma OK");

    prova_screen_click(300, 200);
    CHECK(prova_screen_state() == PROVA_SCREEN_STATE_OK,
          "idempotencia apos OK");

    prova_screen_shutdown();

    printf("prova_screen_click_selftest: %s (%d falha(s))\n",
           failures == 0 ? "PASS" : "FAIL", failures);

#undef CHECK
    return failures;
}
```

## Onde colar

1. Cole a declaração no header `src/prova_screen.h`.
2. Cole a função em `src/prova_screen.c`, antes do `#ifdef BBB_PROVA_SCREEN_SELFTEST`.
3. Compile com o comando existente; a função pode ser chamada por testes ou guardada por macro própria, se desejado. (inferência)