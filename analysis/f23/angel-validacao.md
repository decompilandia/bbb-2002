# frente 23 - angel-validacao (beam)

TAREFA: auditar anjo: imunidade somente a participante vivo valido, nao acumula em quem ja esta imune de forma inconsistente. Patch + teste.

---

## 1) Auditoria curta do estado atual segundo os headers

Os headers expõem apenas a API pública de `angel`: inicialização/encerramento/limpeza, concessão, consulta de titular/dia, verificação/uso de imunidade e flag de uso. **Não há, nos headers fornecidos, evidência de** armazenamento interno, regra de validade do participante, relação com `game_get_participant`/estado `ALIVE`, expiração por dia, substituição/revogação ao eliminar o titular, nem se imunidade pode ser reatribuída após uso. Por isso, a implementação abaixo assume apenas o que é derivável das APIs visíveis: titular único, dia armazenado, flag de uso, e validade via `game_get_participant` + `PARTICIPANT_STATE_ALIVE`. Não inventa expiração por calendário nem regras de paredão além disso.

## 2) Patch C completo (`src/angel.c`)

```c
#include "angel.h"
#include "game.h"

static bool s_initialized = false;
static int s_holder_id = -1;
static int s_day = 0;
static bool s_used = false;

static bool participant_is_valid_alive(int participant_id)
{
    GameState *state;

    if (!s_initialized) {
        return false;
    }
    if (participant_id < 0 || participant_id >= GAME_MAX_PARTICIPANTS) {
        return false;
    }

    state = game_get_state();
    if (state == NULL) {
        return false;
    }

    {
        Participant *participant = game_get_participant(participant_id);
        if (participant == NULL || participant->id != participant_id) {
            return false;
        }
        if (participant->state != PARTICIPANT_STATE_ALIVE) {
            return false;
        }
    }

    return true;
}

static void revoke_if_invalid(void)
{
    if (s_holder_id < 0) {
        return;
    }
    if (!participant_is_valid_alive(s_holder_id)) {
        s_holder_id = -1;
        s_day = 0;
        s_used = false;
    }
}

bool angel_init(void)
{
    s_holder_id = -1;
    s_day = 0;
    s_used = false;
    s_initialized = true;
    return true;
}

void angel_shutdown(void)
{
    s_holder_id = -1;
    s_day = 0;
    s_used = false;
    s_initialized = false;
}

void angel_clear(void)
{
    s_holder_id = -1;
    s_day = 0;
    s_used = false;
}

bool angel_grant(int participant_id, int day)
{
    if (!s_initialized) {
        return false;
    }
    if (!participant_is_valid_alive(participant_id)) {
        return false;
    }

    revoke_if_invalid();

    /* Nao acumula imunidade em quem ja esta imune e ainda nao a usou. */
    if (s_holder_id == participant_id && !s_used) {
        return false;
    }

    /* Substitui titular anterior, sem somar dias nem manter imunidade antiga. */
    s_holder_id = participant_id;
    s_day = day;
    s_used = false;
    return true;
}

int angel_get_holder(void)
{
    if (!s_initialized) {
        return -1;
    }
    revoke_if_invalid();
    return s_holder_id;
}

int angel_get_day(void)
{
    if (!s_initialized) {
        return 0;
    }
    revoke_if_invalid();
    if (s_holder_id < 0) {
        return 0;
    }
    return s_day;
}

bool angel_has_immunity(int participant_id)
{
    if (!s_initialized) {
        return false;
    }
    revoke_if_invalid();
    if (s_holder_id != participant_id || s_used) {
        return false;
    }
    if (!participant_is_valid_alive(participant_id)) {
        revoke_if_invalid();
        return false;
    }
    return true;
}

bool angel_use_immunity(int participant_id)
{
    if (!s_initialized) {
        return false;
    }
    revoke_if_invalid();
    if (s_holder_id != participant_id || s_used) {
        return false;
    }
    if (!participant_is_valid_alive(participant_id)) {
        revoke_if_invalid();
        return false;
    }

    s_used = true;
    return true;
}

bool angel_is_used(void)
{
    if (!s_initialized) {
        return false;
    }
    revoke_if_invalid();
    return (s_holder_id >= 0 && s_used);
}
```

## 3) Teste headless curto para `--selftest`

```c
#include <stdio.h>

#include "game.h"
#include "angel.h"

#define CHECK(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s\n", #cond); \
        return 1; \
    } \
} while (0)

int main(void)
{
    int a;
    int b;
    Participant *pa;

    CHECK(game_init());
    game_start_new();

    a = game_add_participant("Participante A");
    b = game_add_participant("Participante B");
    CHECK(a >= 0);
    CHECK(b >= 0);
    CHECK(a != b);

    CHECK(angel_init());

    /* Imunidade somente para participante vivo e valido. */
    CHECK(!angel_grant(-1, 1));
    CHECK(!angel_grant(GAME_MAX_PARTICIPANTS + 1, 1));

    pa = game_get_participant(a);
    CHECK(pa != NULL);
    pa->state = PARTICIPANT_STATE_ELIMINATED;
    CHECK(!angel_grant(a, 1));
    pa->state = PARTICIPANT_STATE_ALIVE;

    CHECK(angel_grant(a, 10));
    CHECK(angel_get_holder() == a);
    CHECK(angel_get_day() == 10);
    CHECK(angel_has_immunity(a));
    CHECK(!angel_has_immunity(b));

    /* Nao acumula em quem ja esta imune: segunda concessao ao mesmo titular ativo falha. */
    CHECK(!angel_grant(a, 20));
    CHECK(angel_get_day() == 10);

    /* Uso normal da imunidade. */
    CHECK(angel_use_immunity(a));
    CHECK(!angel_has_immunity(a));
    CHECK(angel_is_used());

    /* Apos uso, pode receber nova imunidade sem acumular estado anterior. */
    CHECK(angel_grant(a, 30));
    CHECK(angel_get_day() == 30);
    CHECK(angel_has_immunity(a));
    CHECK(!angel_is_used());

    /* Titular eliminado perde imunidade de forma consistente. */
    pa->state = PARTICIPANT_STATE_ELIMINATED;
    CHECK(!angel_has_immunity(a));
    CHECK(angel_get_holder() == -1);

    angel_clear();
    CHECK(angel_get_holder() == -1);
    CHECK(!angel_is_used());

    angel_shutdown();
    game_shutdown();

    printf("angel selftest: OK\n");
    return 0;
}
```
