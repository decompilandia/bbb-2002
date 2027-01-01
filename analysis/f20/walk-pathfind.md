# Auditoria Walk/Pathfinding

## Evidências (funções/linhas)

| Função/Linha | Descrição |
|--------------|-----------|
| `load_collision_map` (45-68) | Carrega `map_flags` bit 4 (passabilidade) do DAT `[MAPS]`; assume layout x-major (`cx*map_rows+cy`). |
| `walk_blocked` (95-110) | Verifica limites do mapa, flag bit 4 e **todos** os obstáculos elípticos (inclui alvos de interação). |
| `plan_path` (115-175) | BFS 4-dir em grid 6×6 (half-cell). Reconstrói caminho `best→start`, inverte, **adiciona `start` duplicado no final** (linha 168). Define `tx,ty` como centro da `start` cell (linha 173). |
| `walk_step` (200-285) | Movimento com desvio angular (`turns[]`), chegada (`WALK_ARRIVE`), transição de waypoints, separação entre participantes. |
| `walk_update` (300-308) | Subdivide `dt` em passos ≤ 0.01s para evitar tunneling. |
| `walk_order` (180-200) | Clampa alvo em `WALK_MAX_X/Y` (671×479) — **menor que mapa máximo** (1536×768). |
| `resolve_index` (78-90) | Busca por `participant_id`; `ws` indexado por índice do array `participants` — **desync se array reordenar**. |

---

## Gaps ordenados por impacto jogável

1. **Portas dinâmicas inexistentes** — `map_flags` estático; sem API para abrir/fechar portas em runtime. Participante atravessa porta fechada ou fica preso em porta aberta.
2. **Alvos de interação bloqueiam pathfinding** — `obstacles[]` inclui piscina, confessionário, vassoura, banheiro (comentário: "não sólidos"), mas `walk_blocked` trata todos como bloqueio. Impede chegar neles para interagir.
3. **Caminho retorna à célula inicial** — `plan_path` linha 168: `if (w->path[w->path_count-1] != start) w->path[w->path_count++] = start;` após inverter. Path vira `[start,…,best,start]`; `path_next=1` faz ir `start→…→best→start`.
4. **Recálculo de caminho ausente** — Porta fecha/obstáculo móvel aparece: participante tenta `clear_segment` no desvio, falha, zera `has_target` e para no meio do nada.
5. **Detour ao centro da `start` cell** — Linha 173: `tx,ty = centro(start)` mesmo se participante já estiver ao lado. Movimento desnecessário à grade.
6. **Chegada em alvo bloqueado ambígua** — Linha 212: `(!blocked_position(tx,ty) || walk_blocked(x,y))` permite "chegar" em alvo bloqueado se posição atual também bloqueada; zera `has_target` no local errado.
7. **Separação empurra para dentro de sólidos** — Linha 270: reverta só se `!blocked_position(origem)`. Se origem já bloqueada, aceita nova posição bloqueada.
8. **Clamping em `WALK_MAX_X/Y`** — Limita a 671×479; mapa real até 1536×768. Bordas inalcançáveis.
9. **Reset total ao mudar `participant_count`** — `last_count` zera **todo** `ws` (linha 190, 208). Perde caminhos de todos ao entrar/sair um participante.
10. **BFS só 4-direções** — Caminhos em "escada"; sem diagonal (`dx,dy` ±1,±1) movimento menos natural e mais longo.

---

## Patch C mínimo (aplicar no arquivo)

```c
/* ==== 1. Portas dinâmicas ==== */
void walk_set_door(int cell_x, int cell_y, bool open)
{
    if (!map_cols || cell_x < 0 || cell_x >= (int)map_cols ||
        cell_y < 0 || cell_y >= (int)map_rows) return;
    if (open) map_flags[cell_x*map_rows + cell_y] |= 4;
    else      map_flags[cell_x*map_rows + cell_y] &= ~4;
}

/* ==== 2. Separar obstáculos sólidos vs alvos de interação ==== */
typedef struct { float x, y, rx, ry; } Obstacle;
static const Obstacle solid_obstacles[] = {
    {145,119,20,9},{177,106,20,9},{207,92,20,9},      /* camas */
    {250,151,22,10},{282,169,22,10},                  /* sofas */
    {346,148,24,11},                                  /* mesa/cozinha */
    {157,207,18,9},{180,215,18,9},                    /* academia */
    {378,125,12,8},                                   /* frigobar */
    {330,232,16,7},{352,222,14,7},{309,212,14,7},{283,226,14,7} /* bancos/espreguicadeira */
};
static const Obstacle interaction_targets[] = {
    /* piscina, confessionario, vassoura, banheiro — coordenadas originais */
    { /* preencher coords reais */ }
};

int walk_blocked(float x, float y)
{
    if (map_cols) {
        if (x < 0 || y < 0 || x >= map_cols*12 || y >= map_rows*6) return 1;
        unsigned cx = (unsigned)(x/12), cy = (unsigned)(y/6);
        if (!(map_flags[cx*map_rows+cy] & 4)) return 1;
    }
    for (size_t i = 0; i < sizeof solid_obstacles / sizeof solid_obstacles[0]; ++i) {
        float dx = (x - solid_obstacles[i].x) / solid_obstacles[i].rx;
        float dy = (y - solid_obstacles[i].y) / solid_obstacles[i].ry;
        if (dx * dx + dy * dy < 1.0f) return 1;
    }
    return 0;
}

/* Helper: alvo está dentro de área de interação? */
static bool target_in_interaction(float tx, float ty)
{
    for (size_t i = 0; i < sizeof interaction_targets / sizeof interaction_targets[0]; ++i) {
        float dx = (tx - interaction_targets[i].x) / interaction_targets[i].rx;
        float dy = (ty - interaction_targets[i].y) / interaction_targets[i].ry;
        if (dx * dx + dy * dy < 1.0f) return true;
    }
    return false;
}

/* ==== 3. Corrigir plan_path: remover start duplicado, evitar detour, permitir alvo em interação ==== */
static void plan_path(WalkState *w) {
    w->path_count = w->path_next = 0;
    bool target_is_interaction = target_in_interaction(w->tx, w->ty);
    if (clear_segment(w->x,w->y,w->tx,w->ty) || target_is_interaction) return;

    int start = -1;
    float closest = INFINITY;
    for (int cell = 0; cell < NAV_CELLS; cell++) {
        float x = (cell%NAV_COLS)*6+3, y = (cell/NAV_COLS)*6+3;
        float d = (x-w->x)*(x-w->x)+(y-w->y)*(y-w->y);
        if (d < closest && !blocked_position(x,y)) { closest = d; start = cell; }
    }
    if (start < 0) { w->has_target = false; return; }

    int parent[NAV_CELLS], queue[NAV_CELLS];
    for (int i = 0; i < NAV_CELLS; i++) parent[i] = -1;
    int head = 0, tail = 0, best = start;
    queue[tail++] = start; parent[start] = start; closest = INFINITY;

    while (head < tail) {
        int cell = queue[head++], cx = cell%NAV_COLS, cy = cell/NAV_COLS;
        float x = cx*6+3, y = cy*6+3;
        float d = (x-w->tx)*(x-w->tx)+(y-w->ty)*(y-w->ty);
        if (d < closest) { closest = d; best = cell; }
        static const int dx[] = {-1,1,0,0}, dy[] = {0,0,-1,1};
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx+dx[dir], ny = cy+dy[dir];
            if (nx < 0 || nx >= NAV_COLS || ny < 0 || ny >= NAV_ROWS) continue;
            int next = ny*NAV_COLS+nx;
            if (parent[next] >= 0 || !clear_segment(x,y,nx*6+3,ny*6+3)) continue;
            parent[next] = cell; queue[tail++] = next;
        }
    }

    int cell = best;
    do { w->path[w->path_count++] = (unsigned short)cell; cell = parent[cell]; } while (cell != parent[cell]);
    /* REMOVIDO: duplicação do start no final */

    for (int i = 0; i < w->path_count/2; i++) {
        unsigned short tmp = w->path[i];
        w->path[i] = w->path[w->path_count-1-i];
        w->path[w->path_count-1-i] = tmp;
    }
    /* path[0] == start, path[last] == best */

    float bx = (best%NAV_COLS)*6+3, by = (best/NAV_COLS)*6+3;
    if (!clear_segment(bx,by,w->tx,w->ty) && !target_is_interaction) {
        w->goal_x = bx; w->goal_y = by;
    } else {
        w->goal_x = w->tx; w->goal_y = w->ty;
    }
    /* Primeiro waypoint = path[1] se existe, senão goal direto */
    if (w->path_count > 1) {
        int c1 = w->path[1];
        w->tx = (c1%NAV_COLS)*6+3; w->ty = (c1/NAV_COLS)*6+3;
        w->path_next = 2;
    } else {
        w->tx = w->goal_x; w->ty = w->goal_y;
        w->path_next = 1; /* path_count == 1 (só start) */
    }
}

/* ==== 4. Clamping nos limites do mapa, não em constantes fixas ==== */
static float clampf_map(float v, float lo, float hi)
{
    if (map_cols) {
        float max_x = map_cols * 12.0f;
        float max_y = map_rows * 6.0f;
        if (v < lo) return lo;
        if (v > max_x) return max_x; /* para x */
        if (v > max_y) return max_y; /* para y — ajustar chamada */
    }
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
/* Substituir chamadas clampf(ws[i].x, 0, WALK_MAX_X) por clampf_map(ws[i].x, 0, map_cols*12) etc. */

/* ==== 5. Chegada: não zerar has_target se alvo bloqueado e não interação ==== */
            if (dist <= WALK_ARRIVE ||
                (WALK_SPEED * dt >= dist &&
                 (!blocked_position(ws[i].tx, ws[i].ty) || target_in_interaction(ws[i].tx, ws[i].ty)))) {
                if (!blocked_position(ws[i].tx, ws[i].ty) || target_in_interaction(ws[i].tx, ws[i].ty)) {
                    ws[i].x = ws[i].tx;
                    ws[i].y = ws[i].ty;
                }
                /* ... resto igual ... */
```

> **Nota**: Preencha `interaction_targets[]` com coordenadas/raios reais de piscina, confessionário, vassoura, banheiro (extraia de `house_objects.c` ou DAT).

---

## Teste headless proposto

```c
/* test_walk.c — compilar com -DTEST_WALK e linkar walk.o game.o simulation.o dat.o */
#include "walk.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

static void setup_empty_map(void) {
    map_cols = 100; map_rows = 100;
    memset(map_flags, 4, sizeof(map_flags)); /* tudo passável */
    memset(ws, 0, sizeof(ws));
    last_count = 0;
}

static GameState *mock_game(int n) {
    static GameState g;
    g.participant_count = n;
    g.paused = 0;
    for (int i = 0; i < n; ++i) {
        g.participants[i].id = i;
        g.participants[i].x = 300;
        g.participants[i].y = 200;
        g.participants[i].state = PARTICIPANT_STATE_ALIVE;
    }
    return &g;
}

#define game_get_state() mock_game(2)

int main(void) {
    setup_empty_map();

    /* Teste 1: porta bloqueia e depois abre */
    walk_order(0, 500, 200);           /* alvo livre */
    walk_set_door(40, 33, false);      /* fecha porta no meio do caminho (célula 40,33 ≈ 480,198) */
    walk_update(0.5f);
    assert(ws[0].has_target);          /* ainda tentando */
    walk_set_door(40, 33, true);       /* abre */
    walk_update(1.0f);
    assert(!ws[0].has_target);         /* chega */
    printf("Teste 1 OK: porta dinâmica\n");

    /* Teste 2: alvo dentro de área de interação (piscina) — preencher interaction_targets[] antes */
    /* walk_order(0, pool_x, pool_y); */
    /* assert(!ws[0].has_target || ws[0].x ≈ pool_x); */

    /* Teste 3: destino inalcançável (cercado por sólidos) */
    for (int x = 30; x < 50; ++x)
        for (int y = 30; y < 50; ++y)
            map_flags[x*map_rows+y] &= ~4; /* bloqueia região */
    walk_order(0, 40*12+6, 40*6+3);  /* centro da região bloqueada */
    walk_update(2.0f);
    assert(!ws[0].has_target);       /* desiste e para no approach point */
    printf("Teste 3 OK: destino inalcançável\n");

    /* Teste 4: loop infinito — path não deve voltar ao start */
    setup_empty_map();
    walk_order(0, 600, 200);
    walk_update(0.1f);
    int prev_cell = -1;
    for (int step = 0; step < 500; ++step) {
        walk_update(0.01f);
        if (!ws[0].has_target) break;
        int cell = ws[0].path[ws[0].path_next-1];
        assert(cell != prev_cell || step < 2); /* não oscila */
        prev_cell = cell;
    }
    assert(!ws[0].has_target);
    printf("Teste 4 OK: sem loop no path\n");

    /* Teste 5: separação não empurra para sólido */
    setup_empty_map();
    map_flags[50*map_rows+33] &= ~4; /* sólido à direita do p0 */
    ws[0].x = 50*12+6; ws[0].y = 33*6+3; ws[0].initialized = 1;
    ws[1].x = 50*12+6; ws[1].y = 33*6+3; ws[1].initialized = 1;
    walk_update(0.01f);
    assert(!walk_blocked(ws[0].x, ws[0].y));
    assert(!walk_blocked(ws[1].x, ws[1].y));
    printf("Teste 5 OK: separação respeita sólidos\n");

    printf("Todos os testes passaram.\n");
    return 0;
}
```

**Como rodar**:
```bash
gcc -DTEST_WALK -I. test_walk.c walk.c game.c simulation.c dat.c -lm -o test_walk && ./test_walk
```

**Critérios de passe**: zero asserts, saída "Todos os testes passaram."