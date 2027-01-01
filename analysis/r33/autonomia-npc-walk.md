Diagnóstico (anchors por grep, porque os trechos completos não foram fornecidos):

- `grep -n "autonomy_update(" src/*.c` → chamada única para o participante ativo (ex.: `autonomy_update(&players[selected].needs, dt);`). Participantes não ativos nunca recebem update autônomo.
- `grep -n "walk_order(" src/*.c` → chamada apenas no input do jogador. `walk_update(dt)` existe, mas não há scheduler periódico nem distinção manual/automático.
- `grep -n "walk_active\|target_x\|target_y" src/walk.c` → estado de movimento atual; precisa ganhar flag `manual`.

Patch pronto (APIs novas marcadas com `/* NOVA */`).

1) `src/needs.h` — adicionar timer persistente no estado de needs (evita array paralelo e índice):

```c
/* src/needs.h */
typedef struct {
    /* campos existentes... */
    float hunger;
    float thirst;
    float bladder;
    float energy;
    float social;

    /* NOVA: timer de ordem autônoma */
    float auto_walk_timer;
} Needs;
```

2) `src/autonomy.h` — mudar retorno para “é hora de andar para qual ponto?”:

```c
/* src/autonomy.h */
#ifndef BBB_AUTONOMY_H
#define BBB_AUTONOMY_H

#include "needs.h"

enum {
    AUTO_SPOT_NONE = -1,
    AUTO_SPOT_KITCHEN = 0,
    AUTO_SPOT_BATHROOM,
    AUTO_SPOT_BEDROOM,
    AUTO_SPOT_LIVING,
    AUTO_SPOT_YARD,
    AUTO_SPOT_COUNT
};

/* Agora retorna AUTO_SPOT_* quando deve emitir ordem autônoma; -1 caso contrário.
 * Chamada antiga "autonomy_update(&needs, dt);" continua válida (resultado descartado). */
int autonomy_update(Needs *needs, float dt);

#endif
```

3) `src/autonomy.c` — manter o update de needs existente; adicionar scheduler + necessidade dominante:

```c
/* src/autonomy.c */
#include "autonomy.h"

#define AUTO_WALK_INTERVAL 10.0f

static int dominant_spot(const Needs *n)
{
    /* AJUSTE os nomes dos campos conforme needs.h */
    float scores[5] = {
        n->hunger,
        n->thirst,
        n->bladder,
        100.0f - n->energy,
        100.0f - n->social
    };
    int best = 0;
    for (int i = 1; i < 5; i++) {
        if (scores[i] > scores[best]) best = i;
    }

    static const int map[5] = {
        AUTO_SPOT_KITCHEN,   /* fome */
        AUTO_SPOT_KITCHEN,   /* sede */
        AUTO_SPOT_BATHROOM,  /* bexiga/higiene */
        AUTO_SPOT_BEDROOM,   /* cansaço */
        AUTO_SPOT_LIVING     /* social */
    };
    return map[best];
}

int autonomy_update(Needs *needs, float dt)
{
    if (!needs) return AUTO_SPOT_NONE;

    /* normaliza timer se struct não foi zerada na criação */
    if (needs->auto_walk_timer < 0.0f || needs->auto_walk_timer > 3600.0f) {
        needs->auto_walk_timer = 0.0f;
    }

    /* MANTENHA AQUI O UPDATE EXISTENTE DE NEEDS (decaimento etc.) */
    /* needs_update(needs, dt);  // se já existir; senão deixe o código atual */

    needs->auto_walk_timer += dt;
    if (needs->auto_walk_timer < AUTO_WALK_INTERVAL) {
        return AUTO_SPOT_NONE;
    }

    needs->auto_walk_timer = 0.0f;
    return dominant_spot(needs);
}
```

4) `src/walk.h` — distinguir ordem manual de ordem automática:

```c
/* src/walk.h */
#ifndef BBB_WALK_H
#define BBB_WALK_H

void walk_update(float dt);
void walk_order(int idx, int x, int y);          /* manual do jogador */
int walk_is_active(int idx);                    /* NOVA */
int walk_is_manual(int idx);                    /* NOVA */
void walk_order_auto(int idx, int x, int y);    /* NOVA */

#endif
```

5) `src/walk.c` — adicionar flag manual e bloquear auto durante ordem manual:

```c
/* src/walk.c - trechos a colar junto dos arrays/estado existentes */
static int walk_manual[MAX_PARTICIPANTS]; /* NOVA; use o mesmo MAX do arquivo */

/* na inicialização/zeragem existente: */
/* walk_manual[i] = 0; */

void walk_order(int idx, int x, int y)
{
    if (idx < 0 || idx >= MAX_PARTICIPANTS) return;
    /* código existente de setar target_x/y e walk_active */
    walk_target_x[idx] = x;
    walk_target_y[idx] = y;
    walk_active[idx] = 1;
    walk_manual[idx] = 1; /* NOVA: marca como ordem do jogador */
}

int walk_is_active(int idx)
{
    return idx >= 0 && idx < MAX_PARTICIPANTS && walk_active[idx];
}

int walk_is_manual(int idx)
{
    return idx >= 0 && idx < MAX_PARTICIPANTS && walk_manual[idx];
}

void walk_order_auto(int idx, int x, int y)
{
    if (idx < 0 || idx >= MAX_PARTICIPANTS) return;
    /* nao briga com ordem manual nem com caminhada em andamento */
    if (walk_active[idx] || walk_manual[idx]) return;

    walk_target_x[idx] = x;
    walk_target_y[idx] = y;
    walk_active[idx] = 1;
    walk_manual[idx] = 0;
}

/* dentro de walk_update, no ponto em que o participante chega ao destino: */
/* walk_active[i] = 0; */
/* walk_manual[i] = 0;  // NOVA: libera futuras ordens autonomas */
```

6) Ponto de chamada (main/game loop) — rodar para todos os vivos:

```c
/* substitua o bloco atual que chama autonomy_update só para o ativo */
for (int i = 0; i < PARTICIPANT_COUNT; i++) {   /* AJUSTE nome do contador */
    if (!participants[i].alive) continue;       /* AJUSTE campo alive */

    int spot = autonomy_update(&participants[i].needs, dt);
    if (spot != AUTO_SPOT_NONE) {
        int x = 0, y = 0;
        switch (spot) {
            case AUTO_SPOT_KITCHEN:  x = 10; y = 6;  break; /* AJUSTE tiles reais */
            case AUTO_SPOT_BATHROOM: x = 3;  y = 4;  break;
            case AUTO_SPOT_BEDROOM:  x = 14; y = 9;  break;
            case AUTO_SPOT_LIVING:   x = 8;  y = 8;  break;
            case AUTO_SPOT_YARD:     x = 5;  y = 12; break;
            default: break;
        }
        walk_order_auto(i, x, y);
    }
}

walk_update(dt);
```

O input manual continua chamando `walk_order(selected, mx, my);`; essa ordem seta `walk_manual=1`, então `walk_order_auto` não a sobrescreve até a chegada ao destino.

Como testar headless:

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
/tmp/bbb --selftest
```

Se não houver modo de ticks/posições, adicione temporariamente em `main.c` (guardado por macro):

```c
#ifdef BBB_DEBUG_AUTO
if (frame % 60 == 0) {
    for (int i = 0; i < PARTICIPANT_COUNT; i++) {
        if (!participants[i].alive) continue;
        fprintf(stderr, "p=%d pos=(%d,%d) active=%d manual=%d\n",
                i, participants[i].x, participants[i].y,
                walk_is_active(i), walk_is_manual(i));
    }
}
#endif
```

Compile e rode:

```sh
gcc -DBBB_SDL_STUB -DBBB_DEBUG_AUTO src/*.c -o /tmp/bbb -lm -ldl
/tmp/bbb
```

Critério de sucesso: participantes não selecionados passam a mudar de posição periodicamente; ao clicar/mover o selecionado manualmente, `manual=1` impede que ordens autônomas o desviem até concluir o trajeto.