# Relatório — Frente 17: Big Fone / Anjo no calendário semanal

## 1. API pública exata do módulo embutido

Nenhuma `struct` pública aparece no trecho; o estado é estático interno.

```c
bool bigfone_init(void);
void bigfone_shutdown(void);
void bigfone_clear(void);

bool bigfone_ring(int day, int hour, int message_id);
bool bigfone_is_ringing(void);

int bigfone_answer(int participant_id);
int bigfone_last_answerer(void);

int bigfone_ring_count(void);
int bigfone_message_count(void);
const char *bigfone_message_text(int message_id);
```

Observações fiéis ao código:

- `bigfone_message_total()` é `static`, retorna `0`.
- `bigfone_message_count()` retorna `0`.
- `bigfone_message_text()` sempre retorna `NULL`.
- `bigfone_ring()` exige `message_id >= 0` e falha se já estiver tocando.
- `bigfone_answer()` retorna `-1` se não estiver tocando ou `participant_id < 0`; caso contrário retorna o `message_id` ativo e limpa o toque.

## 2. Onde ligar no jogo real

Inferências marcadas como tal.

- `main.c`: chamar `bigfone_init()` na inicialização global e `bigfone_shutdown()` no encerramento. (inferência)
- `game.c`: chamar `bigfone_clear()` ao iniciar/reiniciar partida. (inferência)
- `simulation.c`: ponto principal. No avanço do calendário semanal, avaliar `day`/`hour` e chamar `bigfone_ring(day, hour, message_id)` apenas se `!bigfone_is_ringing()`. O mesmo padrão deve ser usado para o anjo, se existir módulo/API equivalente; não inventar API do anjo. (inferência)
- `hud.c`: consultar `bigfone_is_ringing()` para indicador/interação; ao atender, chamar `bigfone_answer(participant_id)`; não dereferenciar `bigfone_message_text()` porque retorna `NULL`. (inferência)
- `house_render.c`: pode usar `bigfone_is_ringing()` para estado visual do telefone. (inferência)
- `autonomy.c`: pode fornecer `participant_id` para `bigfone_answer()` em atendimento automático. (inferência)
- `menu.c`: apenas se o menu controlar início/fim de partida; então chamar clear/init indiretamente via game/simulation. (inferência)

Horários/condições: usar somente dias/horas já presentes no calendário semanal/DAT original. Não hardcode inventado.

## 3. Patch mínimo sugerido em C

Compatível com `gnu99`; não altera o caminho `-DBBB_SDL_STUB`.

```c
/* simulation.c */
#include "bigfone.h"

static void simulation_fire_weekly_phone_events(int day, int hour)
{
    if (bigfone_is_ringing()) {
        return;
    }

    /* Substituir a condicao abaixo pelos slots reais do calendario semanal/DAT. */
    if (/* CONDICAO_ORIGINAL_BIGFONE */) {
        (void)bigfone_ring(day, hour, 0);
    }

    /* Anjo: usar a mesma estrutura, com sua API real quando existir. */
    /* if (CONDICAO_ORIGINAL_ANJO) { angel_... } */
}
```

Chamada no tick de calendário existente:

```c
simulation_fire_weekly_phone_events(current_day, current_hour);
```

Integração de ciclo de vida:

```c
/* main.c */
bigfone_init();

/* game.c / reset de partida */
bigfone_clear();

/* main.c / encerramento */
bigfone_shutdown();
```

## 4. Asserts de selftest nomeados

```c
SELFTEST_BIGFONE_INIT_TRUE
SELFTEST_BIGFONE_CLEAR_NOT_RINGING
SELFTEST_BIGFONE_RING_REJECTS_NEGATIVE_MESSAGE
SELFTEST_BIGFONE_RING_SETS_STATE
SELFTEST_BIGFONE_ANSWER_RETURNS_MESSAGE_AND_CLEARS
SELFTEST_BIGFONE_LAST_ANSWERER_UPDATED
SELFTEST_BIGFONE_RING_COUNT_INCREMENTS
SELFTEST_BIGFONE_MESSAGE_TEXT_NULL
SELFTEST_SIMULATION_WEEKLY_SLOT_CALLS_BIGFONE_RING
```