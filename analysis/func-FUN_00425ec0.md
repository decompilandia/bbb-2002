# Relatório de decompilação — `FUN_00425ec0` @ `0x00425ec0`

## Nome provável
`AStarPathfind` / `FindPath` (inferência): busca de caminho em grade 256×256 com custo de terreno e heurística direcional.

## Assinatura observada
```c
int __thiscall FUN_00425ec0(void *this, int *param_2, uint targetX, uint targetY);
```

## Parâmetros
- `this`: estado/objeto de pathfinding; contém grades, fila aberta e metadados da busca.
- `param_2`: tratado como índice de entidade via `param_2 & 0xffff`; usado para obter posição inicial e tipo/custo de movimento (inferência).
- `targetX`, `targetY`: coordenadas de destino na grade (usadas em comparações assinadas no código).

## Retorno
- `1` se o destino foi alcançado durante a busca; `0` caso contrário (inferência a partir de `local_10`).

## Visão geral passo a passo
1. Obtém a entidade em `DAT_0044958c + 0x40` usando `param_2 & 0xffff`.
2. Lê da entidade:
   - `local_4 = byte em entidade+0x4f8` (inferência: índice de tabela de custo/movimento);
   - `startX = short em entidade+0x58`;
   - `startY = short em entidade+0x5a`.
3. Inicializa a grade de distâncias em `this+0x2c0` com `0xffffffff` (INF) e a grade de direção/pai em `this+0x202c0`.
4. Define distância do nó inicial como `0`.
5. Zera estruturas auxiliares em `this+0x302d0` e `this+0x304d0`.
6. Inicializa a lista encadeada/fila aberta apontada por `this+0x302cc`, com capacidade `this+0x306da`.
7. Calcula `local_8`, um índice de octante/direção preferencial baseado na relação entre início e destino.
8. Expande os 8 vizinhos iniciais:
   - testa movimento com `FUN_00426b50`;
   - calcula custo com byte do mapa e heurística de `DAT_00444ac0`;
   - grava distância e direção;
   - insere na fila aberta com `FUN_00426be0`;
   - marca encontrado se o vizinho for o destino.
9. Enquanto houver nós na fila aberta e o destino não foi encontrado:
   - remove o melhor nó com `FUN_00426c80`;
   - recalcula o octante preferencial;
   - para cada uma das 8 direções, se o movimento for permitido pela máscara `DAT_00444aa0`, calcula custo candidato;
   - se melhorar a distância do vizinho, atualiza grade, direção e fila aberta;
   - marca encontrado se o vizinho for o destino.
10. Incrementa contador em `this+0x306f0` a cada expansão.
11. Retorna se o destino foi encontrado.

## Globais relevantes
| Símbodo | Uso inferido |
|---|---|
| `DAT_0044958c` | ponteiro para estado global; `+0x40` é tabela de entidades |
| `DAT_00444a80` | início de tabela de 8 direções/deltas; fim em `0x444aa0` |
| `DAT_00444aa0` | tabela de máscaras de passabilidade por direção |
| `DAT_00444ac0` | tabela de custos/heurísticas indexada por `(direção + octante*8)` |

## Estrutura de `this` (offsets observados)
| Offset | Tipo/uso |
|---|---|
| `+0x2c0` | grade de distâncias, 65536 `short` (INF inicial) |
| `+0x202c0` | grade de direção/pai, 65536 `char` |
| `+0x302c0` | ponteiro para grade/mapa de custo de terreno |
| `+0x302cc` | ponteiro para array/fila aberta |
| `+0x302d0` | 0x80 `int` zerados (auxiliar) |
| `+0x304d0` | 0x80 `int` zerados (auxiliar) |
| `+0x306da` | `ushort`, capacidade/quantidade da fila aberta |
| `+0x306de` | `ushort`, definido como `1` |
| `+0x306e0` | `int`, custo/distância do nó atual |
| `+0x306e8` | `int`, quantidade de nós na fila aberta |
| `+0x306ec` | `int`, definido como `1` |
| `+0x306f0` | `int`, contador de iterações/expansões |

## Chamadas importantes
| Função | Uso inferido |
|---|---|
| `FUN_00426b50(x, y, dir, entidade)` | testa se o movimento inicial é permitido |
| `FUN_00426a80(&x, &y, dir)` | aplica delta de direção às coordenadas |
| `FUN_00426be0(this, x, y, custo)` | insere/atualiza nó na fila aberta |
| `FUN_00426c80(this, &x, &y)` | remove o nó de menor custo da fila aberta |

## Pseudocódigo limpo
```c
int Pathfind(void *self, int *entityHandle, uint targetX, uint targetY)
{
    Entity *ent = globalState->entities[entityHandle & 0xffff];

    uint moveType = ent->byte_4f8;
    int startX = ent->short_58;
    int startY = ent->short_5a;

    // grades
    for (i = 0; i < 65536; i++) dist[i] = INF;
    for (i = 0; i < 65536; i++) dirGrid[i] = 0;
    dist[startX * 256 + startY] = 0;

    self->openCount = 0;
    self->found = 0;
    self->currentCost = 0;
    self->stateFlag = 1;
    self->searching = 1;

    // inicializa fila aberta
    InitOpenList(self);

    int octant = ComputeOctant(startX, startY, targetX, targetY);

    // expansão inicial dos 8 vizinhos
    for (dir = 0; dir < 8; dir++) {
        if (CanMove(startX, startY, dir, entityHandle)) {
            int nx = startX, ny = startY;
            ApplyDirection(&nx, &ny, dir);

            int cost = map[(moveType * 512 + 256 + nx) * 256 + ny]
                     + heuristic[dir + octant * 8];

            dist[nx * 256 + ny] = cost;
            dirGrid[nx * 256 + ny] = (char)dir;
            PushOpen(self, nx, ny, cost);
            self->currentCost = cost;

            if (nx == targetX && ny == targetY)
                self->found = 1;
        }
    }

    // busca principal
    while (self->openCount > 0 && !self->found) {
        int cx, cy;
        PopOpen(self, &cx, &cy);

        octant = ComputeOctant(cx, cy, targetX, targetY);

        int curIndex = cx * 256 + cy;
        self->currentCost = dist[curIndex];
        int parentDir = dirGrid[curIndex];

        for (dir = 0; dir < 8; dir++) {
            if ((passMask[dir] & map[(moveType * 512 + cx) * 256 + cy]) == 0) {
                int nx = cx, ny = cy;
                ApplyDirection(&nx, &ny, dir);

                int nIndex = nx * 256 + ny;
                int cand = map[(moveType * 512 + 256 + nx) * 256 + ny]
                         + heuristic[dir + octant * 8]
                         + self->currentCost;

                if (cand < dist[nIndex]) {
                    dist[nIndex] = cand;
                    dirGrid[nIndex] = (char)parentDir;
                    PushOpen(self, nx, ny, cand - self->currentCost);

                    if (nx == targetX && ny == targetY)
                        self->found = 1;
                }
            }
        }

        self->expansions++;
    }

    return self->found;
}
```