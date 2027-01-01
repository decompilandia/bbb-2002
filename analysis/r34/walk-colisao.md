# Relatório — Rodada 34 (walk.c)

## 1) O que já funciona de verdade

- Movimento linear em direção ao alvo a `WALK_SPEED = 120.0f` px/s, com normalização do vetor deslocamento.
- Chegada ao alvo: snap para `(tx,ty)` quando `dist <= WALK_ARRIVE (1.0f)` ou quando o passo cobre a distância restante; limpa `has_target` e volta estado para `PARTICIPANT_STATE_ALIVE` se estava `WALKING`.
- Clamp nas bordas da tela `0..639` / `0..479`.
- Separação entre participantes não eliminados com raio `WALK_SEP = 16.0f`, empurrão mútuo de `overlap * 0.5`.
- Resolução de índice por posição ou por `id` (`resolve_index`).
- Reset de slots quando `participant_count` muda ou quando `participant_id` não confere.
- Inicialização lazy da posição a partir de `g->participants[i].x/y`.
- Respeito a `g->paused` e a participantes `ELIMINATED`.
- Sincronização de volta para `g->participants[i].x/y` via `sync_participant`.

## 2) Lacunas concretas rumo a jogável completo

- **Colisão com móveis/paredes: inexistente.** Apenas bordas da tela e separação entre participantes; qualquer retângulo interno é atravessado (inferência: a casa terá paredes/móveis).
- **Sem mapa de colisão / pathfinding.** Se o alvo ficar atrás de um obstáculo, o participante empurra contra ele indefinidamente ou desliza; não há replanejamento (inferência).
- **Chegada ao alvo não valida o ponto.** `walk_order` aceita qualquer `(x,y)` clampado na tela, inclusive dentro de um móvel (inferência).
- **SDL apenas stub (`-DBBB_SDL_STUB`):** sem janela real, render, input, timing real (inferência a partir da flag de compilação).
- **Sem áudio, sem save/load, sem paredão/votação/eliminação real** (inferência: não presentes neste arquivo).
- **Estado estático global (`ws[]`, `last_count`)** não é reentrante/thread-safe (inferência).
- **Sem sincronização com render** além de `sync_participant` (inferência).

## 3) Patch exato e pequeno (colisão com móveis/paredes + chegada válida)

Trecho para inserir no topo de `walk.c` (após os `#define`):

```c
typedef struct { float x, y, w, h; } WalkRect;

static const WalkRect WALK_OBSTACLES[] = {
    { 120.0f,  90.0f,  90.0f,  50.0f },
    { 300.0f, 180.0f,  70.0f,  70.0f },
    { 500.0f, 320.0f,  60.0f,  40.0f }
};
#define WALK_OBSTACLE_COUNT 3

static int point_in_obstacle(float x, float y)
{
    for (int k = 0; k < WALK_OBSTACLE_COUNT; ++k) {
        WalkRect r = WALK_OBSTACLES[k];
        if (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h)
            return 1;
    }
    return 0;
}

static void resolve_obstacles(float *x, float *y)
{
    for (int k = 0; k < WALK_OBSTACLE_COUNT; ++k) {
        WalkRect r = WALK_OBSTACLES[k];
        if (*x < r.x || *x > r.x + r.w || *y < r.y || *y > r.y + r.h)
            continue;
        float dl = *x - r.x;
        float dr = (r.x + r.w) - *x;
        float dt = *y - r.y;
        float db = (r.y + r.h) - *y;
        float m = dl; int side = 0;
        if (dr < m) { m = dr; side = 1; }
        if (dt < m) { m = dt; side = 2; }
        if (db < m) { m = db; side = 3; }
        if (side == 0) *x = r.x - 1.0f;
        else if (side == 1) *x = r.x + r.w + 1.0f;
        else if (side == 2) *y = r.y - 1.0f;
        else *y = r.y + r.h + 1.0f;
    }
}
```

Substituir `walk_order` por:

```c
void walk_order(int idx, int x, int y)
{
    GameState *g = game_get_state();
    if (!g || g->paused)
        return;

    int i = resolve_index(g, idx);
    if (i < 0 || i >= g->participant_count)
        return;
    if (g->participants[i].state == PARTICIPANT_STATE_ELIMINATED)
        return;

    if (last_count != g->participant_count) {
        memset(ws, 0, sizeof(ws));
        last_count = g->participant_count;
    }
    if (ws[i].participant_id != g->participants[i].id)
        reset_slot(i, g);

    if (!ws[i].initialized) {
        ws[i].x = (float)g->participants[i].x;
        ws[i].y = (float)g->participants[i].y;
        ws[i].initialized = true;
    }

    float tx = clampf((float)x, 0.0f, WALK_MAX_X);
    float ty = clampf((float)y, 0.0f, WALK_MAX_Y);
    if (point_in_obstacle(tx, ty)) {
        /* empurra alvo para fora do obstaculo mais proximo */
        resolve_obstacles(&tx, &ty);
        tx = clampf(tx, 0.0f, WALK_MAX_X);
        ty = clampf(ty, 0.0f, WALK_MAX_Y);
    }
    ws[i].tx = tx;
    ws[i].ty = ty;
    ws[i].has_target = true;
    g->participants[i].state = PARTICIPANT_STATE_WALKING;
}
```

Na `walk_update`, após o bloco de movimento (dentro do `if (ws[i].has_target ...)`) e antes do clamp final, adicionar:

```c
            resolve_obstacles(&ws[i].x, &ws[i].y);
```

E após cada push de separação, manter as chamadas existentes de `resolve_obstacles` para `i` e `j`:

```c
            resolve_obstacles(&ws[i].x, &ws[i].y);
            resolve_obstacles(&ws[j].x, &ws[j].y);
```

(inferência: os obstáculos são constantes de exemplo; devem ser substituídos pelo mapa real da casa quando existir.)

## 4) Como testar headless

```sh
gcc -DBBB_SDL_STUB src/*.c -lm -ldl -o bbb_headless
./bbb_headless
```

Cenário de verificação (inferência de API de teste existente): ordenar um participante para um ponto além de um obstáculo (ex.: `(150,110)` dentro do retângulo `(120,90,90,50)`), chamar `walk_update(0.016f)` em loop e confirmar que a posição final não entra no retângulo e que, para alvo livre (ex.: `(50,50)`), converge com erro `< WALK_ARRIVE` e estado `ALIVE`. Se houver dump de estado, conferir `participants[i].x/y` sincronizados. (inferência: nomes de binário/entrada podem variar.)