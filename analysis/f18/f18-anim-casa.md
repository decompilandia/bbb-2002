# Relatório — Frente 17 / item `anim-casa`

## 1. Conferência contra o código atual

Não foi identificado bug concreto reproduzível apenas com os artefatos fornecidos (`participant_anim.h`, `house_render.h` e a análise da frente 17). A análise contém pontos marcados como **(inferência)** e referências a campos/constantes (`current_action`, `ACTION_*`, `g_game_sim_time`) que não aparecem nos headers atuais; portanto, não há evidência suficiente para afirmar uma falha de implementação no código entregue. A única inconsistência observável é documental: o comentário de `participant_anim.h:25` descreve ação deitada como “frame único”, enquanto a análise descreve `PARTICIPANT_ANIM_LIE_DOWN` com mapeamento de 4 orientações. Isso é tratado aqui como inconsistência de documentação, não como falha funcional comprovada.

## 2. Patch cirúrgico

Nenhum patch de código de produção é necessário com base nos artefatos fornecidos. Mantém-se o uso exclusivo das APIs declaradas em `participant_anim.h` e `house_render.h`.

## 3. Selftest de regressão

```c
#include <stdio.h>

#include "participant_anim.h"

int anim_casa_selftest(void)
{
    int failures = 0;
    int action;
    static const float times[] = { 0.0f, 0.125f, 0.25f, 0.5f, 1.0f };
    size_t ti;

    for (action = 0; action < PARTICIPANT_ANIM_COUNT; ++action) {
        int frame_count = participant_anim_frame_count((participant_anim_action_t)action);

        if (frame_count < 1 || frame_count > 101) {
            printf("FAIL: anim_casa frame_count action=%d (%d)\n", action, frame_count);
            ++failures;
        }

        for (ti = 0; ti < sizeof(times) / sizeof(times[0]); ++ti) {
            int orientation;

            for (orientation = 0; orientation <= 8; ++orientation) {
                int frame = participant_anim_frame((participant_anim_action_t)action,
                                                  orientation,
                                                  times[ti]);

                if (frame < 0 || frame > 908) {
                    printf("FAIL: anim_casa frame range action=%d ori=%d time=%f (%d)\n",
                           action, orientation, (double)times[ti], frame);
                    ++failures;
                }
            }
        }

        (void)participant_anim_is_directional((participant_anim_action_t)action);
    }

    failures += participant_anim_selftest();

    if (failures == 0) {
        printf("PASS: anim_casa_selftest\n");
    } else {
        printf("FAIL: anim_casa_selftest (%d)\n", failures);
    }

    return failures;
}
```