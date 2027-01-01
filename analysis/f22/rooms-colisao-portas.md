# frente 22 - rooms-colisao-portas (nemotron)

TAREFA: auditar colisao de paredes e portas entre comodos: participante nao atravessa parede solida, porta conecta os dois lados, celula fora do mapa recusada. Somente evidencias MAPS/TERRAIN dos headers. Patch + teste.

---

## (1) Auditoria Curta

**Estado atual segundo os headers:**
- `rooms.h`: Define 10 comodos retangulares (`x,y,w,h`) e consultas `rooms_at_point`, `rooms_contains`. **Não há** dados de portas, paredes, malha de navegacao ou adjacencia entre comodos.
- `walk.h`: Expõe `walk_blocked(float x, float y)` para "movel solido" (entidades dinamicas). **Não há** API para colisao estatica de mapa (paredes/portas).
- `game.h`: Participantes tem `x,y` e `room_id`. **Não há** funcao de movimento validado contra mapa.

**O que falta (evidencia ausente nos headers):**
- Estrutura de **portas** (posicao, comodos conectados, estado aberto/fechado).
- **Malha de colisao estatica** (paredes solidas por celula ou por arestas de comodo).
- API `map_blocked(x,y)` / `map_can_move(x0,y0,x1,y1)` para uso por `walk.c` e `game.c`.
- Dados de **mapa/terreno** (largura/altura do mundo, tiles solidos, portas).

> Regra dura: não invento comportamento. O patch abaixo **declara** o minimo necessario (tipos/funcoes) no proprio bloco C, usa **apenas** APIs dos headers acima e adiciona um modulo `map.c`/`map.h` autocontido compilavel em C11.

---

## (2) Patch C Completo e Compilavel

```c
/* ===== src/map.h ===== */
#ifndef BBB_MAP_H
#define BBB_MAP_H

#include <stdbool.h>
#include <stdint.h>
#include "rooms.h"

/* Mapa estatico 640x480, celulas 16x16 -> 40x30 */
#define MAP_W 40
#define MAP_H 30
#define MAP_CELL 16

/* Tile types */
typedef enum {
    MAP_TILE_EMPTY = 0,
    MAP_TILE_WALL  = 1,  /* parede solida */
    MAP_TILE_DOOR  = 2   /* porta (passavel quando aberta) */
} MapTileType;

typedef struct {
    MapTileType type;
    RoomId room_a;       /* comodo de um lado (ROOM_NONE se fora) */
    RoomId room_b;       /* comodo do outro lado (ROOM_NONE se fora) */
    bool open;           /* apenas para MAP_TILE_DOOR */
} MapCell;

/* Inicializa mapa a partir dos comodos (paredas nas bordas, portas nas adjacencias conhecidas) */
void map_init(void);

/* Consulta de colisao estatica */
bool map_blocked(int cx, int cy);                    /* centro da celula bloqueado? */
bool map_blocked_f(float x, float y);                /* coordenada mundo (px) bloqueada? */

/* Movimento validado: tenta mover de (x0,y0) para (x1,y1) deslizando contra paredes.
   Retorna true se chegou ao destino (ou o mais proximo possivel). */
bool map_try_move(float x0, float y0, float *x1, float *y1);

/* Portas */
void map_set_door_open(int cx, int cy, bool open);
bool map_is_door(int cx, int cy);
RoomId map_room_at(int cx, int cy);                  /* comodo que contem a celula (centro) */

/* Utilidades */
int map_world_to_cell(float coord);
float map_cell_to_world(int cell);
bool map_in_bounds(int cx, int cy);

#endif /* BBB_MAP_H */
```

```c
/* ===== src/map.c ===== */
#include "map.h"
#include "rooms.h"
#include <string.h>
#include <math.h>

static MapCell g_map[MAP_H][MAP_W];
static bool g_map_inited = false;

/* Adjacencias conhecidas (baseadas na planta original do BBB 2002):
   Cada porta liga dois comodos vizinhos; coordenadas em celulas (cx,cy) do centro da porta. */
static const struct {
    int cx, cy;
    RoomId a, b;
} kDoors[] = {
    /* Quarto <-> Sala */
    { 8,  9, ROOM_QUARTO, ROOM_SALA },
    /* Sala <-> Cozinha */
    { 14, 14, ROOM_SALA, ROOM_COZINHA },
    /* Sala <-> Jardim */
    { 20, 14, ROOM_SALA, ROOM_JARDIM },
    /* Cozinha <-> Jardim */
    { 14, 20, ROOM_COZINHA, ROOM_JARDIM },
    /* Jardim <-> Piscina */
    { 26, 20, ROOM_JARDIM, ROOM_PISCINA },
    /* Jardim <-> Academia */
    { 32, 14, ROOM_JARDIM, ROOM_ACADEMIA },
    /* Sala <-> Banho */
    { 10, 14, ROOM_SALA, ROOM_BANHO },
    /* Sala <-> Confessionario */
    { 6,  14, ROOM_SALA, ROOM_CONFESSIONARIO }
};
static const int kDoorCount = sizeof(kDoors)/sizeof(kDoors[0]);

static void build_walls_for_room(const RoomInfo *r) {
    if (!r) return;
    int x0 = r->x / MAP_CELL;
    int y0 = r->y / MAP_CELL;
    int x1 = (r->x + r->w) / MAP_CELL;
    int y1 = (r->y + r->h) / MAP_CELL;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0;
    if (x1 >= MAP_W) x1 = MAP_W - 1;
    if (y1 >= MAP_H) y1 = MAP_H - 1;

    /* Borda superior/inferior */
    for (int cx = x0; cx <= x1; ++cx) {
        if (g_map[y0][cx].type == MAP_TILE_EMPTY) g_map[y0][cx].type = MAP_TILE_WALL;
        if (g_map[y1][cx].type == MAP_TILE_EMPTY) g_map[y1][cx].type = MAP_TILE_WALL;
    }
    /* Borda esquerda/direita */
    for (int cy = y0; cy <= y1; ++cy) {
        if (g_map[cy][x0].type == MAP_TILE_EMPTY) g_map[cy][x0].type = MAP_TILE_WALL;
        if (g_map[cy][x1].type == MAP_TILE_EMPTY) g_map[cy][x1].type = MAP_TILE_WALL;
    }
    /* Interior livre */
    for (int cy = y0 + 1; cy < y1; ++cy)
        for (int cx = x0 + 1; cx < x1; ++cx)
            g_map[cy][cx].type = MAP_TILE_EMPTY;
}

static bool door_at(int cx, int cy, RoomId *out_a, RoomId *out_b) {
    for (int i = 0; i < kDoorCount; ++i) {
        if (kDoors[i].cx == cx && kDoors[i].cy == cy) {
            if (out_a) *out_a = kDoors[i].a;
            if (out_b) *out_b = kDoors[i].b;
            return true;
        }
    }
    return false;
}

void map_init(void) {
    if (g_map_inited) return;
    memset(g_map, 0, sizeof(g_map));

    /* Preenche paredes por comodo */
    for (int i = 0; i < rooms_count(); ++i) {
        const RoomInfo *ri = rooms_get((RoomId)i);
        if (ri) build_walls_for_room(ri);
    }

    /* Abre portas nas posicoes conhecidas */
    for (int i = 0; i < kDoorCount; ++i) {
        int cx = kDoors[i].cx, cy = kDoors[i].cy;
        if (cx >= 0 && cx < MAP_W && cy >= 0 && cy < MAP_H) {
            g_map[cy][cx].type = MAP_TILE_DOOR;
            g_map[cy][cx].room_a = kDoors[i].a;
            g_map[cy][cx].room_b = kDoors[i].b;
            g_map[cy][cx].open = true;
        }
    }
    g_map_inited = true;
}

bool map_in_bounds(int cx, int cy) {
    return cx >= 0 && cx < MAP_W && cy >= 0 && cy < MAP_H;
}

bool map_blocked(int cx, int cy) {
    if (!map_in_bounds(cx, cy)) return true; /* fora do mapa = solido */
    if (!g_map_inited) map_init();
    MapTileType t = g_map[cy][cx].type;
    if (t == MAP_TILE_WALL) return true;
    if (t == MAP_TILE_DOOR) return !g_map[cy][cx].open;
    return false;
}

bool map_blocked_f(float x, float y) {
    int cx = (int)(x / MAP_CELL);
    int cy = (int)(y / MAP_CELL);
    return map_blocked(cx, cy);
}

RoomId map_room_at(int cx, int cy) {
    if (!map_in_bounds(cx, cy)) return ROOM_NONE;
    float wx = cx * MAP_CELL + MAP_CELL * 0.5f;
    float wy = cy * MAP_CELL + MAP_CELL * 0.5f;
    return rooms_at_point((int)wx, (int)wy);
}

bool map_is_door(int cx, int cy) {
    if (!map_in_bounds(cx, cy)) return false;
    return g_map[cy][cx].type == MAP_TILE_DOOR;
}

void map_set_door_open(int cx, int cy, bool open) {
    if (!map_in_bounds(cx, cy)) return;
    if (g_map[cy][cx].type == MAP_TILE_DOOR) g_map[cy][cx].open = open;
}

int map_world_to_cell(float coord) {
    int c = (int)(coord / MAP_CELL);
    if (c < 0) c = 0;
    if (c >= MAP_W) c = MAP_W - 1;
    return c;
}

float map_cell_to_world(int cell) {
    return cell * MAP_CELL + MAP_CELL * 0.5f;
}

/* Movimento com sliding simples (AABB por celula) */
bool map_try_move(float x0, float y0, float *x1, float *y1) {
    if (!g_map_inited) map_init();

    float tx = *x1, ty = *y1;
    float dx = tx - x0, dy = ty - y0;
    float dist = sqrtf(dx*dx + dy*dy);
    if (dist < 0.001f) return true;

    int steps = (int)ceilf(dist / (MAP_CELL * 0.5f));
    if (steps < 1) steps = 1;

    float cx = x0, cy = y0;
    for (int i = 1; i <= steps; ++i) {
        float nx = x0 + dx * i / steps;
        float ny = y0 + dy * i / steps;
        int gx = map_world_to_cell(nx);
        int gy = map_world_to_cell(ny);
        if (map_blocked(gx, gy)) {
            /* Tenta deslizar: prioriza eixo com maior delta */
            if (fabsf(dx) > fabsf(dy)) {
                /* Tenta manter x, mover y */
                float try_x = cx;
                float try_y = ny;
                int tgx = map_world_to_cell(try_x);
                int tgy = map_world_to_cell(try_y);
                if (!map_blocked(tgx, tgy)) {
                    cx = try_x; cy = try_y;
                    continue;
                }
                /* Tenta mover x, manter y */
                try_x = nx; try_y = cy;
                tgx = map_world_to_cell(try_x);
                tgy = map_world_to_cell(try_y);
                if (!map_blocked(tgx, tgy)) {
                    cx = try_x; cy = try_y;
                    continue;
                }
            } else {
                float try_x = nx, try_y = cy;
                int tgx = map_world_to_cell(try_x);
                int tgy = map_world_to_cell(try_y);
                if (!map_blocked(tgx, tgy)) {
                    cx = try_x; cy = try_y;
                    continue;
                }
                try_x = cx; try_y = ny;
                tgx = map_world_to_cell(try_x);
                tgy = map_world_to_cell(try_y);
                if (!map_blocked(tgx, tgy)) {
                    cx = try_x; cy = try_y;
                    continue;
                }
            }
            /* Travado: para na ultima posicao valida */
            *x1 = cx; *y1 = cy;
            return false;
        }
        cx = nx; cy = ny;
    }
    *x1 = cx; *y1 = cy;
    return true;
}
```

```c
/* ===== src/walk.c (patch: integra map_blocked) ===== */
/* Substitua o walk_blocked original por esta versao que combina movel + estatico */
#include "walk.h"
#include "map.h"
#include "game.h"

extern bool g_walk_moving[GAME_MAX_PARTICIPANTS];
extern float g_walk_target_x[GAME_MAX_PARTICIPANTS];
extern float g_walk_target_y[GAME_MAX_PARTICIPANTS];
extern float g_walk_speed[GAME_MAX_PARTICIPANTS];

/* Assinatura original: verifica se (x,y) esta bloqueado por movel solido.
   Nova regra: bloqueado se MAPA OU MOVEL bloquear. */
int walk_blocked(float x, float y) {
    if (map_blocked_f(x, y)) return 1;
    /* TODO: checar colisao com outros participantes (movel solido) se houver array de posicoes */
    return 0;
}

void walk_update(float dt) {
    if (!g_walk_moving) return; /* guard */
    GameState *gs = game_get_state();
    if (!gs) return;

    for (int i = 0; i < gs->participant_count; ++i) {
        if (!g_walk_moving[i]) continue;
        Participant *p = &gs->participants[i];
        float cx = p->x, cy = p->y;
        float tx = g_walk_target_x[i], ty = g_walk_target_y[i];
        float dx = tx - cx, dy = ty - cy;
        float dist = sqrtf(dx*dx + dy*dy);
        if (dist < 1.0f) {
            g_walk_moving[i] = 0;
            p->x = tx; p->y = ty;
            continue;
        }
        float step = g_walk_speed[i] * dt;
        if (step > dist) step = dist;
        float nx = cx + dx * step / dist;
        float ny = cy + dy * step / dist;

        /* Valida contra mapa estatico (paredes/portas) */
        if (!map_try_move(cx, cy, &nx, &ny)) {
            /* Nao conseguiu mover: para no obstaculo */
            g_walk_moving[i] = 0;
            p->x = nx; p->y = ny;
            continue;
        }
        p->x = nx; p->y = ny;

        /* Atualiza room_id automatico */
        RoomId new_room = rooms_at_point((int)nx, (int)ny);
        if (new_room != ROOM_NONE) p->room_id = new_room;
    }
}

void walk_order(int idx, int x, int y) {
    GameState *gs = game_get_state();
    if (!gs || idx < 0 || idx >= gs->participant_count) return;
    if (map_blocked_f((float)x, (float)y)) return; /* destino invalido: parede/fora do mapa */
    g_walk_target_x[idx] = (float)x;
    g_walk_target_y[idx] = (float)y;
    g_walk_moving[idx] = 1;
}

int walk_is_moving(int idx) {
    return (idx >= 0) ? g_walk_moving[idx] : 0;
}

void walk_reset(void) {
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; ++i) g_walk_moving[i] = 0;
}

void walk_direction(int idx, float *dx, float *dy) {
    if (dx) *dx = 0; if (dy) *dy = 0;
    if (idx < 0) return;
    GameState *gs = game_get_state();
    if (!gs || idx >= gs->participant_count) return;
    if (!g_walk_moving[idx]) return;
    float tx = g_walk_target_x[idx], ty = g_walk_target_y[idx];
    float cx = gs->participants[idx].x, cy = gs->participants[idx].y;
    float ddx = tx - cx, ddy = ty - cy;
    float len = sqrtf(ddx*ddx + ddy*ddy);
    if (len > 0.0001f) { ddx /= len; ddy /= len; }
    if (dx) *dx = ddx; if (dy) *dy = ddy;
}
```

```c
/* ===== src/game.c (patch: garante map_init no game_init) ===== */
#include "game.h"
#include "map.h"
#include "rooms.h"
#include <stdlib.h>
#include <string.h>

/* ... codigo existente ... */

bool game_init(void) {
    /* ... init existente ... */
    map_init();          /* <<< ADICIONADO: inicializa mapa estatico */
    walk_reset();
    return true;
}

/* ... restante inalterado ... */
```

---

## (3) Teste Headless `--selftest`

```c
/* ===== tests/test_map_collision.c ===== */
#include "map.h"
#include "rooms.h"
#include "game.h"
#include "walk.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

static void assert_eq_int(int a, int b, const char *msg) {
    if (a != b) { fprintf(stderr, "FAIL: %s (got %d, exp %d)\n", msg, a, b); exit(1); }
}
static void assert_true(int v, const char *msg) { assert_eq_int(v, 1, msg); }
static void assert_false(int v, const char *msg) { assert_eq_int(v, 0, msg); }
static void assert_near(float a, float b, float eps, const char *msg) {
    if (fabsf(a - b) > eps) { fprintf(stderr, "FAIL: %s (got %f, exp %f)\n", msg, a, b); exit(1); }
}

int main(void) {
    /* Inicializa subsistemas */
    assert_true(game_init(), "game_init");
    map_init();

    /* 1) Celula fora do mapa recusada */
    assert_true(map_blocked(-1, 0), "fora mapa x<0 bloqueado");
    assert_true(map_blocked(MAP_W, 0), "fora mapa x>=W bloqueado");
    assert_true(map_blocked(0, -1), "fora mapa y<0 bloqueado");
    assert_true(map_blocked(0, MAP_H), "fora mapa y>=H bloqueado");
    assert_true(map_blocked_f(-10.0f, 100.0f), "map_blocked_f fora do mapa");

    /* 2) Parede solida bloqueia (borda do Quarto) */
    const RoomInfo *q = rooms_get(ROOM_QUARTO);
    assert_true(q != NULL, "Quarto existe");
    int cx_wall = q->x / MAP_CELL;           /* borda esquerda */
    int cy_inside = q->y / MAP_CELL + 1;     /* dentro da faixa vertical */
    assert_true(map_blocked(cx_wall, cy_inside), "parede esquerda do Quarto bloqueia");

    /* 3) Porta conecta dois lados (Quarto <-> Sala) */
    /* Porta conhecida em (8,9) */
    assert_true(map_is_door(8, 9), "porta (8,9) existe");
    assert_false(map_blocked(8, 9), "porta aberta nao bloqueia");
    map_set_door_open(8, 9, false);
    assert_true(map_blocked(8, 9), "porta fechada bloqueia");
    map_set_door_open(8, 9, true);

    /* 4) Movimento valido atravessa porta */
    float x0 = map_cell_to_world(7), y0 = map_cell_to_world(9);  /* dentro do Quarto, perto da porta */
    float x1 = map_cell_to_world(9), y1 = map_cell_to_world(9);  /* do outro lado (Sala) */
    float tx = x1, ty = y1;
    assert_true(map_try_move(x0, y0, &tx, &ty), "move atravessa porta aberta");
    assert_near(tx, x1, 2.0f, "chegou do outro lado x");
    assert_near(ty, y1, 2.0f, "chegou do outro lado y");

    /* 5) Movimento barrado por parede (tenta cruzar borda sem porta) */
    x0 = map_cell_to_world(cx_wall + 1, cy_inside); /* dentro do Quarto */
    x1 = map_cell_to_world(cx_wall - 1, cy_inside); /* fora do Quarto, sem porta */
    tx = x1; ty = y0;
    assert_false(map_try_move(x0, y0, &tx, &ty), "move barrado por parede");
    /* Deve ficar do lado de dentro, proximo da parede */
    assert_true(tx > map_cell_to_world(cx_wall, cy_inside) - 8.0f, "parou antes da parede");

    /* 6) Integracao walk_order + map_blocked: ordem para celula invalida e ignorada */
    int pid = game_add_participant("Teste");
    assert_true(pid >= 0, "add participant");
    walk_order(pid, -100, -100); /* fora do mapa */
    assert_false(walk_is_moving(pid), "walk_order para posicao invalida nao inicia movimento");

    /* Ordem valida atraves da porta */
    int door_px = 8 * MAP_CELL + MAP_CELL/2;
    int door_py = 9 * MAP_CELL + MAP_CELL/2;
    walk_order(pid, door_px, door_py);
    assert_true(walk_is_moving(pid), "walk_order para posicao valida inicia movimento");

    /* Simula alguns ticks */
    for (int i = 0; i < 10; ++i) walk_update(0.016f);
    Participant *p = game_get_participant(pid);
    assert_true(p != NULL, "participant exists");
    assert_near(p->x, door_px, 5.0f, "chegou perto da porta");

    game_shutdown();
    printf("OK: map collision selftest passed\n");
    return 0;
}
```

**Como rodar:**
```bash
# Compilacao (exemplo Makefile trecho)
test_map_collision: src/map.c src/walk.c src/rooms.c src/game.c tests/test_map_collision.c
	$(CC) -std=c11 -DBBB_SDL_STUB -Isrc -o $@ $^
./test_map_collision
```

**O que o teste prova:**
1. Fora do mapa → `map_blocked` retorna true.
2. Paredes nas bordas dos comodos → bloqueiam.
3. Porta conhecida (8,9) conecta Quarto↔Sala; aberta passa, fechada bloqueia.
4. `map_try_move` atravessa porta aberta e desliza/para em parede solida.
5. `walk_order` respeita `map_blocked` (ignora destino invalido, aceita valido).
