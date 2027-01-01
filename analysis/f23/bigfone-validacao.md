# frente 23 - bigfone-validacao (beam)

TAREFA: auditar bigfone: participante invalido/eliminado nao atende, efeito aplicado uma vez por chamada. Patch + teste.

---

## 1) Auditoria curta (segundo os headers)

Os headers expõem a API do Big Fone, mas não mostram implementação, armazenamento, catálogo de mensagens, semântica do efeito nem convenção de retorno de `bigfone_answer`. Pelo que está visível:

- Existe ciclo de vida: `bigfone_init`, `bigfone_shutdown`, `bigfone_clear`.
- Existe disparo/estado: `bigfone_ring(day, hour, message_id)`, `bigfone_is_ringing`.
- Existe atendimento: `bigfone_answer(participant_id)`, `bigfone_last_answerer`.
- Existem contadores: `bigfone_ring_count`, `bigfone_message_count`.
- Existem mensagens por id: `bigfone_message_text(message_id)`.
- `game.h` permite validar participante via `game_get_participant` e `Participant.state`, inclusive `PARTICIPANT_STATE_ELIMINATED`.

O que falta nos headers/evidência disponível:

- A implementação atual de `bigfone.c` não foi fornecida.
- Não há tabela/catálogo de mensagens nem formato de texto.
- Não há definição exata do “efeito” nem quando ele deve ser aplicado.
- Não há convenção documentada de retorno de `bigfone_answer` (sucesso/falha).
- Não há limite/capacidade, política de fila ou regra para anelar enquanto já está tocando.
- Não há evidência de quais estados além de eliminado podem atender.

Por isso, o patch abaixo implementa o comportamento mínimo auditável e não inventa conteúdo de mensagens: `bigfone_message_text` retorna `NULL` até existir catálogo real.

## 2) Patch C completo

```c
/* src/bigfone.c
 * Reimplementacao auditavel do modulo Big Fone.
 *
 * Observacao de fidelidade: os headers nao definem catalogo de mensagens nem
 * a semantica exata do efeito. Este modulo implementa apenas o que pode ser
 * derivado da API: validacao de participante, impedimento de eliminado/invalido
 * e aplicacao do efeito uma unica vez por atendimento bem-sucedido.
 */

#include "bigfone.h"
#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BIGFONE_MAX_RINGS 1024

typedef struct {
    int day;
    int hour;
    int message_id;
    bool active;
    bool answered;
    bool effect_applied;
    int answerer;
} BigFoneRing;

static bool g_initialized = false;
static BigFoneRing g_rings[BIGFONE_MAX_RINGS];
static int g_ring_count = 0;
static int g_current_ring = -1;
static bool g_is_ringing = false;
static int g_last_answerer = -1;
static int g_effect_count = 0; /* contador interno de efeitos aplicados */

static void bigfone_reset_state(void)
{
    memset(g_rings, 0, sizeof(g_rings));
    g_ring_count = 0;
    g_current_ring = -1;
    g_is_ringing = false;
    g_last_answerer = -1;
    g_effect_count = 0;
}

bool bigfone_init(void)
{
    bigfone_reset_state();
    g_initialized = true;
    return true;
}

void bigfone_shutdown(void)
{
    if (g_initialized) {
        bigfone_reset_state();
    }
    g_initialized = false;
}

void bigfone_clear(void)
{
    bigfone_reset_state();
}

bool bigfone_ring(int day, int hour, int message_id)
{
    if (!g_initialized) {
        return false;
    }

    if (g_ring_count >= BIGFONE_MAX_RINGS) {
        return false;
    }

    g_rings[g_ring_count].day = day;
    g_rings[g_ring_count].hour = hour;
    g_rings[g_ring_count].message_id = message_id;
    g_rings[g_ring_count].active = true;
    g_rings[g_ring_count].answered = false;
    g_rings[g_ring_count].effect_applied = false;
    g_rings[g_ring_count].answerer = -1;

    g_current_ring = g_ring_count;
    g_ring_count++;
    g_is_ringing = true;

    return true;
}

bool bigfone_is_ringing(void)
{
    if (!g_initialized || !g_is_ringing || g_current_ring < 0 ||
        g_current_ring >= g_ring_count) {
        return false;
    }

    return g_rings[g_current_ring].active && !g_rings[g_current_ring].answered;
}

int bigfone_answer(int participant_id)
{
    if (!g_initialized || !g_is_ringing || g_current_ring < 0 ||
        g_current_ring >= g_ring_count) {
        return -1;
    }

    BigFoneRing *ring = &g_rings[g_current_ring];

    if (ring->answered || ring->effect_applied) {
        return -1;
    }

    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return -1;
    }

    Participant *participant = game_get_participant(participant_id);
    if (participant == NULL ||
        participant->state == PARTICIPANT_STATE_ELIMINATED) {
        return -1;
    }

    /* Efeito aplicado uma unica vez para esta chamada. */
    ring->answered = true;
    ring->effect_applied = true;
    ring->answerer = participant_id;
    g_last_answerer = participant_id;
    g_is_ringing = false;
    g_effect_count++;

    return ring->message_id;
}

int bigfone_last_answerer(void)
{
    return g_last_answerer;
}

int bigfone_ring_count(void)
{
    return g_ring_count;
}

int bigfone_message_count(void)
{
    int count = 0;

    for (int i = 0; i < g_ring_count; i++) {
        bool already_seen = false;

        for (int j = 0; j < i; j++) {
            if (g_rings[j].message_id == g_rings[i].message_id) {
                already_seen = true;
                break;
            }
        }

        if (!already_seen) {
            count++;
        }
    }

    return count;
}

const char *bigfone_message_text(int message_id)
{
    (void)message_id;

    /* Nao ha catalogo de mensagens nos headers fornecidos.
     * Retornar NULL e mais fiel do que inventar texto. */
    return NULL;
}

/* Declaracao em codigo, conforme permitido para suporte de teste. */
int bigfone_selftest(void);

static int bigfone_count_distinct_effect_check(void)
{
    return g_effect_count;
}

int bigfone_selftest(void)
{
#define CHECK(cond) do { \
        if (!(cond)) { \
            fprintf(stderr, "bigfone selftest FAIL: %s\n", #cond); \
            return 1; \
        } \
    } while (0)

    if (!game_init()) {
        fprintf(stderr, "bigfone selftest FAIL: game_init\n");
        return 1;
    }

    game_start_new();

    int valid_id = game_add_participant("Participante Valido");
    int eliminated_id = game_add_participant("Participante Eliminado");

    CHECK(valid_id >= 0);
    CHECK(eliminated_id >= 0);

    Participant *eliminated = game_get_participant(eliminated_id);
    CHECK(eliminated != NULL);
    eliminated->state = PARTICIPANT_STATE_ELIMINATED;

    bigfone_init();
    bigfone_clear();

    CHECK(bigfone_ring(1, 10, 7));
    CHECK(bigfone_is_ringing());
    CHECK(bigfone_ring_count() == 1);
    CHECK(bigfone_message_count() == 1);

    /* Participante invalido nao atende. */
    CHECK(bigfone_answer(-1) == -1);
    CHECK(bigfone_last_answerer() == -1);
    CHECK(bigfone_is_ringing());

    /* Participante eliminado nao atende. */
    CHECK(bigfone_answer(eliminated_id) == -1);
    CHECK(bigfone_last_answerer() == -1);
    CHECK(bigfone_is_ringing());

    {
        int effects_before = bigfone_count_distinct_effect_check();

        /* Atendimento valido aplica o efeito uma vez. */
        CHECK(bigfone_answer(valid_id) == 7);
        CHECK(bigfone_last_answerer() == valid_id);
        CHECK(!bigfone_is_ringing());
        CHECK(bigfone_count_distinct_effect_check() == effects_before + 1);

        /* Segunda chamada para o mesmo anel nao reaplica o efeito. */
        CHECK(bigfone_answer(valid_id) == -1);
        CHECK(bigfone_count_distinct_effect_check() == effects_before + 1);
        CHECK(bigfone_last_answerer() == valid_id);
    }

    CHECK(bigfone_ring(1, 11, 8));
    CHECK(bigfone_answer(valid_id) == 8);

    bigfone_shutdown();
    game_shutdown();

    fputs("bigfone selftest: OK\n", stdout);
    return 0;

#undef CHECK
}

#ifdef BBB_BIGFONE_SELFTEST_MAIN
int main(int argc, char **argv)
{
    if (argc > 1 && argv[1] != NULL &&
        strcmp(argv[1], "--selftest") == 0) {
        return bigfone_selftest();
    }

    return 0;
}
#endif
```

## 3) Teste headless curto para `--selftest`

Compile o módulo em modo stub junto com a implementação existente de `game.c`:

```sh
gcc -std=c11 -Wall -Wextra -DBBB_SDL_STUB -DBBB_BIGFONE_SELFTEST_MAIN \
    src/bigfone.c src/game.c -o bigfone_selftest
./bigfone_selftest --selftest
```

Saída esperada:

```text
bigfone selftest: OK
```

O teste prova exatamente os dois pontos solicitados: participante inválido e eliminado não atendem, e o efeito é contado uma única vez mesmo com chamadas repetidas ao mesmo anel.
