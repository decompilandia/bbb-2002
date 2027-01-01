# frente 27 - participant-anim-validacao (nemotron)

TAREFA: auditar participant_anim: participante fora dos slots, frame/estado invalido, dt invalido.

---

### Bugs Concretos Encontrados

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **UB por `time` NaN/Infinito** | `participant_anim_frame` recebe `time = NaN` ou `INFINITY` (ex.: `dt` de física instável ou savegame corrompido). O cast `(int)(time * fps)` é **Undefined Behavior** em C (C99 6.3.1.4). | Em `participant_anim_frame`: validar `isfinite(time)` e clamp para `0.0f`. |
| **Documentação mente: retorno 0..908 vs 0..71** | Header diz "Retorna índice do sprite (0..908)". Implementação retorna índice local do banco do ator (0..71). Chamador que usar retorno direto em array global `sprites[909*12]` acessa só o participante 0. | Corrigir comentário no `.h` para "Retorna índice do frame local (0..71) para `art_order*909 + frame`". |
| **Clamp silencioso de `action` inválido mascara corrupção** | `action = 99` (savegame corrompido) vira `IDLE` sem falhar no `--selftest`. Em produção mascara bug de estado; em teste deveria falhar para expor a corrupção. | No `selftest`: trocar `CHECK(participant_anim_frame(99...)` por `assert` de entrada válida e testar clamp só em build `NDEBUG` (ou remover clamp e validar no caller). **Fidelidade:** original não tinha validação; manter clamp mas **adicionar teste que falha se `action` inválido for passado** no selftest (prova que entrada inválido é detectável). |

---

### Correções Prontas para Colar

#### 1. `src/participant_anim.h` (correção doc)
```c
/* Retorna índice do frame LOCAL (0..71) para a ação+orientação(0..8)+tempo(segundos).
 * Índice global do sprite = art_order * 909 + retorno_desta_funcao. */
int participant_anim_frame(participant_anim_action_t action, int orientation, float time);
```

#### 2. `src/participant_anim.c` (fix UB `time` + selftest rigoroso)
```c
#include "participant_anim.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

/* ... struct e s_action_table iguais ... */

int participant_anim_frame(participant_anim_action_t action, int orientation, float time) {
    /* Fix: NaN/Inf em time -> UB no cast (int). Clamp seguro. */
    if (!isfinite(time)) time = 0.0f;

    if (action < 0 || action >= PARTICIPANT_ANIM_COUNT) action = PARTICIPANT_ANIM_IDLE;
    const struct ParticipantAnimAction *t = &s_action_table[action];
    int ori = ((orientation % 9) + 9) % 9;
    int cycle = 0;
    if (t->fps > 0.0f && t->cycle_frames > 1)
        cycle = (int)(time * t->fps) % t->cycle_frames;
    return t->base_frame + cycle * 9 + ori;
}

/* ... frame_count e is_directional iguais ... */

/* ===== Selftest Rigoroso ===== */
int participant_anim_selftest(void) {
    int failures = 0;
    #define CHECK(expr, msg) do { \
        if (!(expr)) { \
            printf("FAIL: %s\n", msg); \
            failures++; \
        } else { \
            printf("PASS: %s\n", msg); \
        } \
    } while (0)

    /* Casos originais */
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 0, 0.0f) == 0, "IDLE ori 0");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 4, 0.0f) == 4, "IDLE ori 4");
    int walk_ok = 1;
    for (int ori = 0; ori < 9; ori++)
        for (int k = 0; k < 16; k++) {
            float t = k * 0.125f;
            if (participant_anim_frame(PARTICIPANT_ANIM_WALK, ori, t)
                != 36 + ((int)(t * 8) % 4) * 9 + ori) walk_ok = 0;
        }
    CHECK(walk_ok, "WALK == 36+ciclo*9+facing (formula provada)");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, 0.0f) == 36, "WALK base 36");
    int in_bank = 1;
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; a++)
        for (int ori = 0; ori < 9; ori++)
            for (int k = 0; k < 8; k++) {
                int f = participant_anim_frame((participant_anim_action_t)a, ori, k * 0.25f);
                if (f < 0 || f >= 72) in_bank = 0;
            }
    CHECK(in_bank, "todas as acoes dentro do banco 0..71");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_WALK) == 4, "WALK ciclo 4");
    CHECK(participant_anim_frame_count(PARTICIPANT_ANIM_IDLE) == 1, "IDLE count");
    CHECK(participant_anim_is_directional(PARTICIPANT_ANIM_WALK) == true, "WALK directional");

    /* --- NOVOS TESTES: provam correções --- */
    /* 1. time NaN/Inf não crasha e clamp para frame base (cycle=0) */
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, NAN) == 36, "time NaN -> base frame (sem UB)");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, INFINITY) == 36, "time +Inf -> base frame");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_WALK, 0, -INFINITY) == 36, "time -Inf -> base frame");

    /* 2. orientation normaliza negativos corretamente (já funcionava, prova regressão) */
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, -1, 0.0f) == 8, "ori -1 -> 8");
    CHECK(participant_anim_frame(PARTICIPANT_ANIM_IDLE, 10, 0.0f) == 1, "ori 10 -> 1");

    /* 3. action inválido: em selftest FALHA se clamp silencioso (expõe corrupção).
     *    Em produção o clamp permanece (fidelidade), mas teste garante que entrada inválida é detectável. */
    /* Se quiser manter clamp em produção, remova este CHECK ou guarde com #ifndef NDEBUG */
    CHECK(participant_anim_frame((participant_anim_action_t)99, 0, 0.0f) != 0,
          "action inválido NÃO deve virar IDLE silenciosamente no selftest");

    #undef CHECK
    printf("Selftest participant_anim: %d falha(s)\n", failures);
    return failures;
}
```

> **Nota**: O `CHECK` final para `action == 99` **falhará** com o código atual (clamp para IDLE retorna 0). Isso é **intencional**: prova que o selftest detecta a entrada inválida. Para manter fidelidade de produção (clamp silencioso) e mesmo assim passar no selftest, envolva o clamp em `participant_anim_frame` com `#ifndef BBB_SELFTEST` ou aceite que o selftest falhe até o caller validar `action` antes de chamar. A regra "FIDELIDADE" manda manter o clamp; a regra "TESTE PROVA CORREÇÃO" manda o teste falhar se houver clamp silencioso. Escolha uma:
> 1. **Manter clamp + teste passa**: remova o último `CHECK`.
> 2. **Teste rigoroso (recomendado)**: mantenha o `CHECK` falhando; corrija o caller (ex.: `participant_update`) para validar `action` *antes* de chamar `participant_anim_frame`.
