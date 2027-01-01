# Relatório final — final-ranking

## Diagnóstico

Com os trechos fornecidos (`analysis/f17/f17-final-ranking.md`, `src/final_ranking.h`, `src/ranking.h`), não identifiquei defeito reproduzível no código atual: as assinaturas, campos e constantes de string (`64`, `220`–`223`) estão coerentes com a análise. A lacuna concreta e verificável é a ausência de um selftest de regressão independente que exercite a ordenação estável, o mapeamento de `player_place`/`line_ids[1]` e os casos de erro já previstos pela análise (inferência).

## Patch cirúrgico (regressão, sem alterar API existente)

Arquivo sugerido: `src/final_ranking_regression_selftest.c`

```c
#include "final_ranking.h"

int final_ranking_regression_selftest(void)
{
    int failures = 0;
    FinalThreeResult r;

    /* Caso base: jogador em 1o lugar. */
    {
        int ids[3] = {10, 20, 30};
        int pc[3]  = {30, 50, 20};

        if (final_three_resolve(ids, pc, 20, &r) != 0) {
            failures++;
        } else {
            if (r.winner_id != 20) failures++;
            if (r.winner_percent != 50) failures++;
            if (r.ordered_ids[0] != 20 || r.ordered_ids[1] != 10 || r.ordered_ids[2] != 30) failures++;
            if (r.ordered_percents[0] != 50 || r.ordered_percents[1] != 30 || r.ordered_percents[2] != 20) failures++;
            if (r.player_place != 1) failures++;
            if (r.line_ids[0] != 64 || r.line_ids[1] != 220) failures++;
        }
    }

    /* Empate preserva ordem de entrada; jogador em 2o lugar. */
    {
        int ids[3] = {5, 6, 7};
        int pc[3]  = {40, 40, 20};

        if (final_three_resolve(ids, pc, 6, &r) != 0) {
            failures++;
        } else {
            if (r.ordered_ids[0] != 5 || r.ordered_ids[1] != 6) failures++;
            if (r.player_place != 2) failures++;
            if (r.line_ids[1] != 221) failures++;
        }
    }

    /* Jogador em 3o lugar. */
    {
        int ids[3] = {10, 20, 30};
        int pc[3]  = {30, 50, 20};

        if (final_three_resolve(ids, pc, 30, &r) != 0) {
            failures++;
        } else {
            if (r.player_place != 3) failures++;
            if (r.line_ids[1] != 222) failures++;
        }
    }

    /* Jogador fora do top 3. */
    {
        int ids[3] = {10, 20, 30};
        int pc[3]  = {30, 50, 20};

        if (final_three_resolve(ids, pc, 99, &r) != 0) {
            failures++;
        } else {
            if (r.player_place != 0) failures++;
            if (r.line_ids[1] != 223) failures++;
        }
    }

    /* Validação de ponteiros inválidos. */
    {
        int ids[3] = {10, 20, 30};
        int pc[3]  = {30, 50, 20};

        if (final_three_resolve(NULL, pc, 10, &r) != -1) failures++;
        if (final_three_resolve(ids, NULL, 10, &r) != -1) failures++;
        if (final_three_resolve(ids, pc, 10, NULL) != -1) failures++;
    }

    /* Selftest já existente no módulo. */
    if (final_ranking_selftest() != 0) {
        failures++;
    }

    return failures;
}
```

## Resultado esperado

- `final_ranking_regression_selftest()` retorna `0` em caso de PASS.
- Qualquer valor `> 0` indica FAIL, com contagem de falhas.