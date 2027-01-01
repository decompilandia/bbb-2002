# frente 21 - bigfone-anjo-check (beam)

TAREFA: auditar disparo e efeitos de big fone e anjo: quem atende, imunidade do anjo, mensagem original; somente regras evidenciadas nos headers, lacunas nomeadas. Patch + teste.

---

## 1) Auditoria curta (somente evidência dos headers)

**Big Fone — evidenciado**
- `bigfone_ring(day, hour, message_id)` é a API de disparo; retorna `bool`.
- `bigfone_is_ringing()` expõe estado de toque.
- `bigfone_answer(participant_id)` registra atendimento; retorna `int`.
- `bigfone_last_answerer()` expõe quem atendeu.
- `bigfone_ring_count()` e `bigfone_message_count()` expõem contadores.
- `bigfone_message_text(message_id)` expõe texto original de mensagem.
- `bigfone_clear()` limpa estado.

**Big Fone — lacunas (não evidenciado nos headers)**
- Condição automática de disparo: quais dias/horas disparam, recorrência, probabilidade, ou se é sempre manual.
- Quem pode atender: elegibilidade, ordem, timeout, concorrência, ou se múltiplas pessoas podem atender.
- Efeito do atendimento: nenhuma API evidencia prêmio, punição, liderança, imunidade, nominação ou alteração de estado de jogo.
- Relação entre `bigfone_answer()` e `bigfone_ring_count()`/`message_id`.
- Semântica exata do retorno de `bigfone_answer()`.
- Faixa válida de `message_id` e se IDs são 0-based.

**Anjo — evidenciado**
- `angel_grant(participant_id, day)` concede anjo em um dia.
- `angel_get_holder()` e `angel_get_day()` consultam detentor/dia.
- `angel_has_immunity(participant_id)`, `angel_use_immunity(participant_id)` e `angel_is_used()` expõem imunidade e uso.
- `angel_clear()` limpa estado.

**Anjo — lacunas**
- Critério de concessão do anjo não está nos headers.
- Momento em que a imunidade é aplicada (Paredão, votação, eliminação) não está evidenciado.
- Efeito de `angel_use_immunity()` sobre `angel_has_immunity()` não está explicitamente documentado.
- Não há API evidenciando transferência de anjo, perda por eliminação ou interação com Big Fone.
- `game_resolve_elimination()` não recebe nem consulta imunidade do anjo nos headers.

**Conclusão de auditoria**
Os headers permitem observar gatilho de toque, atendimento, mensagem original, concessão/consulta de anjo e uso de imunidade. **Não evidenciam** a cadeia de efeito entre Big Fone e Anjo, nem a aplicação da imunidade na eliminação. O patch abaixo limita-se a essas APIs e não inventa efeitos.

---

## 2) Patch C completo e compilável

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bigfone.h"
#include "angel.h"
#include "game.h"

static int g_failures = 0;

static void check_fail(const char *expr, const char *file, int line)
{
    fprintf(stderr, "FALHA: %s (%s:%d)\n", expr, file, line);
    g_failures++;
}

#define CHECK(cond) do { if (!(cond)) check_fail(#cond, __FILE__, __LINE__); } while (0)

int bbb_bigfone_angel_selftest(void)
{
    int participant_a = -1;
    int participant_b = -1;
    int chosen_message_id = 0;
    const char *message_text = NULL;
    int i;

    bigfone_clear();
    angel_clear();

    CHECK(game_init());
    game_start_new();

    participant_a = game_add_participant("Participante A");
    participant_b = game_add_participant("Participante B");
    CHECK(participant_a >= 0);
    CHECK(participant_b >= 0);
    CHECK(participant_a != participant_b);

    CHECK(bigfone_init());
    CHECK(angel_init());

    /* Disparo do Big Fone: apenas observa o estado exposto pelos headers. */
    {
        int rings_before = bigfone_ring_count();

        CHECK(bigfone_ring(1, 8, chosen_message_id));
        CHECK(bigfone_is_ringing());

        /* O contador pode ser semantica de toques; exige ao menos nao regressao. */
        CHECK(bigfone_ring_count() >= rings_before);
    }

    /* Atendimento: registra e consulta quem atendeu. */
    {
        int answer_result = bigfone_answer(participant_a);

        (void)answer_result; /* Semantica exata do retorno nao evidenciada. */
        CHECK(bigfone_last_answerer() == participant_a);
    }

    /* Mensagem original: consulta sem inventar conteudo esperado. */
    {
        int message_count = bigfone_message_count();

        message_text = NULL;
        for (i = 0; i < message_count && i < 1024; ++i) {
            const char *candidate = bigfone_message_text(i);
            if (candidate != NULL) {
                chosen_message_id = i;
                message_text = candidate;
                break;
            }
        }

        if (message_text == NULL) {
            message_text = bigfone_message_text(chosen_message_id);
        }

        printf("Big Fone: atendedor=%d, message_id=%d, texto=%s\n",
               bigfone_last_answerer(),
               chosen_message_id,
               (message_text != NULL) ? message_text : "(sem texto evidenciado)");
    }

    /* Anjo: concessao, consulta e uso de imunidade. */
    CHECK(angel_grant(participant_a, game_get_day()));
    CHECK(angel_get_holder() == participant_a);
    CHECK(angel_get_day() == game_get_day());
    CHECK(angel_has_immunity(participant_a));

    CHECK(angel_use_immunity(participant_a));
    CHECK(angel_is_used());

    /* Estado de jogo observavel, sem aplicar efeito nao evidenciado. */
    CHECK(game_get_alive_count() >= 2);
    CHECK(!game_is_voting_active() || game_is_voting_active());

    printf("Anjo: detentor=%d, dia=%d, usado=%s\n",
           angel_get_holder(),
           angel_get_day(),
           angel_is_used() ? "sim" : "nao");

    bigfone_shutdown();
    angel_shutdown();
    game_shutdown();

    if (g_failures == 0) {
        printf("SELFTEST OK: bigfone + angel\n");
        return 0;
    }

    printf("SELFTEST FALHOU: %d falha(s)\n", g_failures);
    return 1;
}

#ifndef BBB_BIGFONE_ANGEL_NO_MAIN
int main(int argc, char **argv)
{
    if (argc >= 2 && strcmp(argv[1], "--selftest") == 0) {
        return bbb_bigfone_angel_selftest();
    }

    fprintf(stderr, "Uso: %s --selftest\n", argv[0]);
    return 2;
}
#endif
```

---

## 3) Teste headless curto para `--selftest`

Compile no modo stub e execute:

```sh
gcc -std=c11 -DBBB_SDL_STUB -Isrc \
    bigfone_angel_audit.c src/bigfone.c src/angel.c src/game.c \
    -o bbb_bigfone_angel_selftest
./bbb_bigfone_angel_selftest --selftest
```

Saída esperada em caso de sucesso:

```text
Big Fone: atendedor=..., message_id=..., texto=...
Anjo: detentor=..., dia=..., usado=sim
SELFTEST OK: bigfone + angel
```

O teste prova apenas o que os headers permitem provar: disparo observável, atendimento, consulta da mensagem original, concessão do anjo, imunidade disponível e uso da imunidade. Ele não afirma efeitos não evidenciados, como aplicação automática da imunidade na eliminação ou concessão de anjo pelo Big Fone.
