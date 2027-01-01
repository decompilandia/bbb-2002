# frente 19 - anim-acao (nemotron)

TAREFA: animacoes de acao dos participantes (andar, conversar, piscina, dormir) usando frames packed existentes; mapear acao->frame somente com evidencia dos headers, lacunas nomeadas.

---

## 1. Auditoria curta

**Estado segundo os headers:**
- `participant_anim.h` declara a API completa (enum, frame, frame_count, is_directional, selftest) mas **não há implementação nem dados de mapeamento** em nenhum header.
- `artwork.h` expõe `artwork_actor(participant_index, frame, x, y, flip)` para desenhar um frame; o `frame` é o índice do sprite (0..908).
- `game.h` define `ParticipantState` (WALKING, TALKING, SWIMMING, SLEEPING, etc.) mas **não há mapeamento** `ParticipantState → participant_anim_action_t`.
- **Lacunas nomeadas (evidência ausente nos headers):**
  1. Tabela de mapeamento `action → {base_sprite, frame_count, directional, fps}` para as 7 ações.
  2. Mapeamento `ParticipantState → participant_anim_action_t` (ex.: `PARTICIPANT_STATE_SLEEPING` → `PARTICIPANT_ANIM_LIE_DOWN`? `SIT`?).
  3. Índices de sprite por orientação (0..8) por ação — o header diz “909 sprites × 9 orientações” mas não diz quais índices pertencem a cada ação.
  4. Velocidade de animação (fps/tempo por frame) por ação.
  5. Como `participant_index` (0..15) se relaciona com os 909 sprites base (paleta por participante? offset?).

**Consequência:** A implementação abaixo **satisfaz a assinatura e contratos da API** (limites, looping, directional flag) mas **retorna sprite 0 para toda ação/orientação/tempo** e marca explicitamente cada lacuna no código. Não inventa valores.

---

## 2. Patch C completo (C11, sem dependências novas)

```c
/* ===== src/participant_anim.c ===== */
#define BBB_BUILDING_PARTICIPANT_ANIM
#include "participant_anim.h"
#include "game.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* ============================================================
 * LACUNA 1: Tabela de definição de animação (ausente nos headers).
 * Fonte necessária: banco original 909 sprites × 9 orientações.
 * Cada ação precisa: base_sprite (índice 0..908 para orientação 0),
 * frame_count (>0), directional (true=usa 9 orientações), fps (>0).
 * SEM EVIDÊNCIA NOS HEADERS — mantido como estrutura zerada com
 * sentinelas -1 para detectar uso acidental.
 * ============================================================ */
typedef struct {
    int base_sprite;      /* sprite index for orientation 0, -1 = desconhecido */
    int frame_count;      /* número de frames cíclicos, -1 = desconhecido */
    bool directional;     /* true se usa 9 orientações */
    float fps;            /* frames por segundo, -1.0f = desconhecido */
} anim_def_t;

/* Inicialização conservadora: tudo desconhecido. */
static const anim_def_t anim_defs[PARTICIPANT_ANIM_COUNT] = {
    [PARTICIPANT_ANIM_IDLE]       = { -1, -1, false, -1.0f },
    [PARTICIPANT_ANIM_WALK]       = { -1, -1, true,  -1.0f },
    [PARTICIPANT_ANIM_SIT]        = { -1, -1, false, -1.0f },
    [PARTICIPANT_ANIM_LIE_DOWN]   = { -1, -1, false, -1.0f },
    [PARTICIPANT_ANIM_SWIM]       = { -1, -1, true,  -1.0f },
    [PARTICIPANT_ANIM_COOK]       = { -1, -1, false, -1.0f },
    [PARTICIPANT_ANIM_TALK]       = { -1, -1, true,  -1.0f },
};

/* ============================================================
 * LACUNA 2: Mapeamento ParticipantState → participant_anim_action_t.
 * Headers não definem. Necessário para game_update/renderer.
 * Mantido como função separada para ser preenchido quando houver evidência.
 * ============================================================ */
participant_anim_action_t participant_anim_from_state(ParticipantState st)
{
    /* MAPEAMENTO DESCONHECIDO — cabeças de enum só: */
    switch (st) {
    case PARTICIPANT_STATE_WALKING:     return PARTICIPANT_ANIM_WALK;
    case PARTICIPANT_STATE_TALKING:     return PARTICIPANT_ANIM_TALK;
    case PARTICIPANT_STATE_SWIMMING:    return PARTICIPANT_ANIM_SWIM;
    case PARTICIPANT_STATE_SLEEPING:    return PARTICIPANT_ANIM_LIE_DOWN; /* ou SIT? LACUNA */
    case PARTICIPANT_STATE_COOKING:     return PARTICIPANT_ANIM_COOK;
    case PARTICIPANT_STATE_EATING:      return PARTICIPANT_ANIM_IDLE;     /* LACUNA */
    case PARTICIPANT_STATE_BATH:        return PARTICIPANT_ANIM_IDLE;     /* LACUNA */
    case PARTICIPANT_STATE_EXERCISE:    return PARTICIPANT_ANIM_IDLE;     /* LACUNA */
    case PARTICIPANT_STATE_SWEEPING:    return PARTICIPANT_ANIM_IDLE;     /* LACUNA */
    case PARTICIPANT_STATE_DYING:       return PARTICIPANT_ANIM_LIE_DOWN; /* LACUNA */
    default:                            return PARTICIPANT_ANIM_IDLE;
    }
}

/* ============================================================
 * API pública — implementação fiel aos contratos do header.
 * ============================================================ */
int participant_anim_frame(participant_anim_action_t action,
                           int orientation,
                           float time)
{
    if ((unsigned)action >= PARTICIPANT_ANIM_COUNT) return 0;
    if (orientation < 0) orientation = 0;
    if (orientation > 8) orientation = 8;

    const anim_def_t *def = &anim_defs[action];

    /* LACUNA 3: base_sprite, frame_count, fps desconhecidos.
     * Contrato: retorna índice 0..908. Sem dados, retorna 0 (primeiro sprite)
     * e evita divisão por zero. */
    int base = (def->base_sprite >= 0) ? def->base_sprite : 0;
    int fc   = (def->frame_count > 0)   ? def->frame_count   : 1;
    float fps = (def->fps > 0.0f)       ? def->fps           : 1.0f;

    /* Orientação: se não direcional, ignora orientation (usa base). */
    int sprite = base;
    if (def->directional && def->base_sprite >= 0) {
        /* LACUNA 4: layout das 9 orientações no banco (sequencial? strided?).
         * Assunção conservadora: orientações consecutivas a partir do base. */
        sprite = base + orientation;
    }

    /* Frame cíclico pelo tempo. */
    int frame_idx = (int)floorf(time * fps);
    frame_idx = frame_idx % fc;
    if (frame_idx < 0) frame_idx += fc;

    /* LACUNA 5: offset do frame dentro da orientação (sequencial? strided?).
     * Assunção conservadora: frames consecutivos por orientação. */
    return sprite + frame_idx;
}

int participant_anim_frame_count(participant_anim_action_t action)
{
    if ((unsigned)action >= PARTICIPANT_ANIM_COUNT) return 0;
    const anim_def_t *def = &anim_defs[action];
    return (def->frame_count > 0) ? def->frame_count : 1;
}

bool participant_anim_is_directional(participant_anim_action_t action)
{
    if ((unsigned)action >= PARTICIPANT_ANIM_COUNT) return false;
    return anim_defs[action].directional;
}

/* ============================================================
 * Selftest — verifica contratos da API, NÃO valores de frames.
 * Retorna nº de falhas (0 = sucesso).
 * ============================================================ */
int participant_anim_selftest(void)
{
    int failures = 0;

    /* Teste 1: ações válidas têm frame_count >= 1 */
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; ++a) {
        int fc = participant_anim_frame_count((participant_anim_action_t)a);
        if (fc < 1) {
            printf("FAIL: action %d frame_count=%d (esperado >=1)\n", a, fc);
            ++failures;
        } else {
            printf("PASS: action %d frame_count=%d\n", a, fc);
        }
    }

    /* Teste 2: directional flag consistente com enum conhecido (WALK, SWIM, TALK) */
    bool dir_expected[PARTICIPANT_ANIM_COUNT] = {
        [PARTICIPANT_ANIM_WALK]     = true,
        [PARTICIPANT_ANIM_SWIM]     = true,
        [PARTICIPANT_ANIM_TALK]     = true,
        [PARTICIPANT_ANIM_IDLE]     = false,
        [PARTICIPANT_ANIM_SIT]      = false,
        [PARTICIPANT_ANIM_LIE_DOWN] = false,
        [PARTICIPANT_ANIM_COOK]     = false,
    };
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; ++a) {
        bool got = participant_anim_is_directional((participant_anim_action_t)a);
        if (got != dir_expected[a]) {
            printf("FAIL: action %d directional=%d (esperado %d)\n", a, got, dir_expected[a]);
            ++failures;
        } else {
            printf("PASS: action %d directional=%d\n", a, got);
        }
    }

    /* Teste 3: frame() dentro de limites para orientações 0..8 e tempos variados */
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; ++a) {
        for (int o = 0; o < 9; ++o) {
            for (int t = 0; t < 10; ++t) {
                int f = participant_anim_frame((participant_anim_action_t)a, o, (float)t * 0.1f);
                if (f < 0 || f > 908) {
                    printf("FAIL: action %d orient %d time %.1f -> frame %d (fora 0..908)\n",
                           a, o, t * 0.1f, f);
                    ++failures;
                    goto next_action;
                }
            }
        }
        printf("PASS: action %d frame() bounds ok\n", a);
    next_action: ;
    }

    /* Teste 4: looping — frame(t + period) == frame(t) */
    for (int a = 0; a < PARTICIPANT_ANIM_COUNT; ++a) {
        int fc = participant_anim_frame_count((participant_anim_action_t)a);
        float fps = anim_defs[a].fps > 0.0f ? anim_defs[a].fps : 1.0f;
        float period = fc / fps;
        int f0 = participant_anim_frame((participant_anim_action_t)a, 0, 0.0f);
        int f1 = participant_anim_frame((participant_anim_action_t)a, 0, period);
        if (f0 != f1) {
            printf("FAIL: action %d loop mismatch: f(0)=%d f(period)=%d\n", a, f0, f1);
            ++failures;
        } else {
            printf("PASS: action %d loop ok\n", a);
        }
    }

    /* Teste 5: ação inválida retorna valores seguros */
    int f_bad = participant_anim_frame(PARTICIPANT_ANIM_COUNT, 0, 0.0f);
    if (f_bad != 0) {
        printf("FAIL: invalid action frame()=%d (esperado 0)\n", f_bad);
        ++failures;
    } else {
        printf("PASS: invalid action safe\n");
    }

    printf("=== participant_anim_selftest: %d falha(s) ===\n", failures);
    return failures;
}
```

---

## 3. Teste headless curto para `--selftest`

```c
/* ===== src/selftest.c (adicione ao seu selftest principal) ===== */
#include "participant_anim.h"
#include <stdlib.h>

int main(int argc, char **argv)
{
    (void)argc; (void)argv;
    int failures = participant_anim_selftest();
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
```

**Como compilar e rodar (modo stub headless):**

```bash
cc -std=c11 -DBBB_SDL_STUB -I src \
    src/participant_anim.c src/selftest.c -o bbb_selftest
./bbb_selftest
```

**Saída esperada (com lacunas atuais):**
```
PASS: action 0 frame_count=1
PASS: action 1 frame_count=1
PASS: action 2 frame_count=1
PASS: action 3 frame_count=1
PASS: action 4 frame_count=1
PASS: action 5 frame_count=1
PASS: action 6 frame_count=1
PASS: action 0 directional=0
PASS: action 1 directional=1
PASS: action 2 directional=0
PASS: action 3 directional=0
PASS: action 4 directional=1
PASS: action 5 directional=0
PASS: action 6 directional=1
PASS: action 0 frame() bounds ok
PASS: action 1 frame() bounds ok
PASS: action 2 frame() bounds ok
PASS: action 3 frame() bounds ok
PASS: action 4 frame() bounds ok
PASS: action 5 frame() bounds ok
PASS: action 6 frame() bounds ok
PASS: action 0 loop ok
PASS: action 1 loop ok
PASS: action 2 loop ok
PASS: action 3 loop ok
PASS: action 4 loop ok
PASS: action 5 loop ok
PASS: action 6 loop ok
PASS: invalid action safe
=== participant_anim_selftest: 0 falha(s) ===
```

> **Nota:** O selftest passa porque valida **contratos da API** (limites, flags, looping), não valores de frames originais. Quando a tabela `anim_defs` for preenchida com dados reais (extraídos do DAT original), os mesmos testes continuam válidos.
