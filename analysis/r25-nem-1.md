# Análise do Módulo de Movimento e Pathfinding - BBB 2002

## 1. Visão Geral

Este módulo implementa o sistema de movimento baseado em grid 8-direções, pathfinding com fila de baldes (bucket queue / Dial's algorithm), detecção de colisão por tiles e gerenciamento de flags de ocupação de tiles. É o core do sistema de navegação de unidades.

**Arquitetura inferida:**
- Grid 2D com coordenadas `unsigned char` (0-255) → mapa máximo 256×256
- 8 direções de movimento (N, NE, E, SE, S, SW, W, NW)
- Unidades referenciadas por índice 16-bit (`unit & 0xffff`)
- Sistema de flags por tile para bloqueio/ocupação
- Fila de prioridade com 256 baldes (custo módulo 256) para pathfinding uniforme

---

## 2. Estruturas de Dados Inferidas

```cpp
// Tabela global de objetos do jogo (inferência)
struct GameObject {
    int* vtable;           // +0  ponteiro para vtable de tile/collision
    // ... outros campos ...
    unsigned char tileFlag; // +0x4f8 flag de tile (passabilidade, tipo)
    short posX;             // +0x54 posição X atual (tile)
    short posY;             // +0x56 posição Y atual
    short prevX;            // +0x58 posição X anterior
    short prevY;            // +0x5a posição Y anterior
    // campos para unidades grandes (flags 2 e 4)
    unsigned char footprint[6][8]; // +0x4f4 matriz 6x8 de ocupação
    unsigned char footprintOriginX; // +0x524
    unsigned char footprintOriginY; // +0x525
    unsigned char footprintFlag;    // +0x526
};

// Estado global do pathfinding/collision (inferência)
struct PathfindState {
    int* collisionVTable;           // DAT_00449598 - vtable de funções de colisão
    int* objectTable;               // DAT_0044958c + 0x40 - tabela de objetos
    unsigned char* tileFlagGrid;    // +0x302c0 grid de flags [width][height] (1 byte por tile)
    unsigned short gridWidth;       // +0x306d4 largura em tiles
    unsigned short gridHeight;      // inferido de 0x8005/0x8006
    // Bucket queue (Dial's algorithm)
    unsigned short* bucketHeads;    // +0x302d0 [256] cabeça de cada balde
    unsigned short* bucketTails;    // +0x304d0 [256] cauda de cada balde
    unsigned short* nodeNext;       // +0x302cc array de next pointers (2 bytes por nó)
    unsigned char* nodeX;           // +0x302cc array de X (1 byte)
    unsigned char* nodeY;           // +0x302cc+1 array de Y (1 byte)
    unsigned short freeListHead;    // +0x306de cabeça da free list
    unsigned int currentBucket;     // +0x306ec balde atual (0-255)
    int nodeCount;                  // +0x306e8 número de nós na fila
    // Tabelas de direção (DAT_00444be0, DAT_00444c00, DAT_00444c20-22, DAT_00444c38, DAT_00444c40)
};
```

**Tabelas de Direção (constantes):**
```cpp
// DAT_00444be0: deltaX[8] = {0, 1, 1, 1, 0, -1, -1, -1}
// DAT_00444c00: deltaY[8] = {-1, -1, 0, 1, 1, 1, 0, -1}
// DAT_00444c20: dirTableLowRatio[12]  - para ratio < 0x34 (52/256 ≈ 0.20)
// DAT_00444c21: dirTableMedRatio[12]  - para ratio < 0xAC (172/256 ≈ 0.67)
// DAT_00444c22: dirTableHighRatio[12] - para ratio >= 0xAC
// DAT_00444c38: adjacentFlagSet[8]    - flags para marcar adjacentes (OR)
// DAT_00444c40: adjacentFlagClear[8]  - flags para limpar adjacentes (AND)
```

---

## 3. Análise Detalhada das Funções

### 3.1 `ApplyDirection8Delta`
```cpp
void ApplyDirection8Delta(int* x, int* y, int direction)
```
**Propósito:** Aplica deslocamento de uma das 8 direções às coordenadas.
**Lógica:** `*x += deltaX[direction]; *y += deltaY[direction];`
**Uso:** Movimento de unidades, cálculo de tiles adjacentes, pathfinding.

---

### 3.2 `Get8WayDirectionFromDelta`
```cpp
unsigned char Get8WayDirectionFromDelta(int x1, int y1, int x2, int y2)
```
**Propósito:** Determina a direção 8-way entre dois tiles.
**Algoritmo:**
1. Calcula `dx = x2-x1`, `dy = y2-y1`
2. Calcula valores absolutos `absDx`, `absDy` via truque de bitwise
3. Se `dx==0 && dy==0` → retorna 0 (Norte, default)
4. Calcula `ratio = min(absDx,absDy)*256 / max(absDx,absDy)` (fixed-point 8.8)
5. Determina quadrante/octante base: `base = (absDy<absDx) + ((dy>0) + (dx>0)*2)*2`
   - Gera índice 0-11 combinando: diagonal vs cardinal + quadrante
6. Seleciona tabela por `ratio`:
   - `< 0x34` (≈20%): movimento predominantemente cardinal → `dirTableLowRatio`
   - `< 0xAC` (≈67%): movimento diagonal suave → `dirTableMedRatio`
   - `≥ 0xAC`: movimento predominantemente diagonal → `dirTableHighRatio`
7. Retorna `table[base * 3]` (3 entradas por caso base?)

**Nota:** O multiplicador `*3` sugere 3 variações por caso base (inferência: talvez para diferentes offsets de precisão).

---

### 3.3 `IsTilePassableAfterMove`
```cpp
unsigned int IsTilePassableAfterMove(int x, int y, int direction, unsigned int unit)
```
**Propósito:** Verifica se o tile de destino após mover na `direction` é passável para a `unit`.
**Lógica:**
1. Aplica delta da direção em `(x,y)`
2. Obtém `tileFlag` da unidade (0 se unit==0, senão flag do objeto)
3. Chama `collisionVTable[0](tileFlag, x, y)` → teste primário
4. Se falhar (retorna 0), chama `collisionVTable[1](tileFlag, y, unaff_ESI)` → teste secundário
5. Retorna 1 se passável, 0 se bloqueado

**Observação:** `unaff_ESI` parece ser registro preservado do caller (contexto de pathfinding). A vtable de colisão tem pelo menos 2 métodos.

---

### 3.4 `BucketQueue_Push` / `BucketQueue_Pop`
**Implementação de Dial's Algorithm (Bucket Queue) para custos inteiros pequenos.**

**Estrutura da fila:**
- 256 baldes circulares (módulo 256)
- Cada nó: `x (u8)`, `y (u8)`, `next (u16)` → 4 bytes/no
- Free list gerenciada em `freeListHead`
- `currentBucket` avança circularmente no Pop

**Push:**
```cpp
bucket = (currentBucket + cost) & 0xFF;
node = freeListHead;
freeListHead = nodeNext[node];
nodeX[node] = x; nodeY[node] = y; nodeNext[node] = 0;
if (bucketTail[bucket] == 0) bucketHead[bucket] = node;
else nodeNext[bucketTail[bucket]] = node;
bucketTail[bucket] = node;
nodeCount++;
```

**Pop:**
```cpp
while (bucketHead[currentBucket] == 0) currentBucket = (currentBucket + 1) & 0xFF;
node = bucketHead[currentBucket];
bucketHead[currentBucket] = nodeNext[node];
if (bucketHead[currentBucket] == 0) bucketTail[currentBucket] = 0;
*x = nodeX[node]; *y = nodeY[node];
nodeNext[node] = freeListHead;
freeListHead = node;
nodeCount--;
```

**Complexidade:** O(1) amortizado para custos limitados (ideal para grid com custo 1).

---

### 3.5 `UpdateCollisionCostMap`
```cpp
void UpdateCollisionCostMap(unsigned int unit, int direction)
```
**Propósito:** Atualiza mapa de custo/colisão quando unidade move.
**Lógica:**
1. Obtém objeto da unidade
2. Salva posição antiga (`oldX`, `oldY` = `prevX`, `prevY`)
3. Calcula nova posição aplicando `direction`
4. Chama `collisionVTable[7]` (offset 0x1c) no tile antigo → **limpa custo/ocupação**
5. Chama `collisionVTable[4]` (offset 0x10) no tile novo → **define custo/ocupação**
6. Atualiza `prevX/prevY` = posição antiga, `posX/posY` = nova posição

**Offsets da vtable inferidos:**
- `[0]`: teste passabilidade primário
- `[1]`: teste passabilidade secundário
- `[4]` (0x10): set tile occupied/cost
- `[6]` (0x18): clear tile occupied/cost (usado em MoveHelper_00426e00)
- `[7]` (0x1c): clear tile occupied/cost (usado aqui)
- `[10]` (0x28): set/clear tile com unit ID

---

### 3.6 `MoveHelper_00426e00`
```cpp
void MoveHelper_00426e00(unsigned int unit)
```
**Propósito:** Finaliza movimento da unidade atualizando grid de ocupação.
**Lógica:**
1. `collisionVTable[10](tileFlag, prevX, prevY, 0)` → limpa tile antigo (unit=0)
2. `collisionVTable[10](tileFlag, posX, posY, unit)` → marca tile novo com unit ID
3. `collisionVTable[6](tileFlag, prevX, prevY)` → limpa custo/flag tile antigo
4. `collisionVTable[3](tileFlag, posX, posY)` → define custo/flag tile novo (offset 0x0c)

**Ordem:** Limpa antigo → marca novo → limpa custo antigo → define custo novo.

---

### 3.7 `MoveHelper_00426e90` / `MoveHelper_00426f40`
**Pares para marcar/limpar flags de tiles adjacentes para unidades grandes (footprint 6×8).**

**Flags do objeto (primeiro byte do vtable do tile):**
- `bit 1 (2)`: unidade simples (single tile)
- `bit 2 (4)`: unidade grande (multi-tile footprint)

**MoveHelper_00426e90 (Mark):**
- Se unidade simples: `MarkAdjacentTileFlags(obj, tileFlag, prevX, prevY)`
- Se unidade grande: itera footprint 6×8, para cada célula não-zero, marca adjacentes na posição correspondente

**MoveHelper_00426f40 (Clear):**
- Mesma lógica mas chama `ClearAdjacentTileFlagsIfPassable`

**Footprint layout:**
- `footprint[6][8]` em `obj+4 + 0x4f4`
- Origem do footprint: `footprintOriginX` (+0x524), `footprintOriginY` (+0x525)
- Flag base do footprint: `footprintFlag` (+0x526)
- Posição base do objeto: `obj+0x40` (X), `obj+0x42` (Y)

---

### 3.8 `MoveHelper_00426ff0`
```cpp
void __fastcall MoveHelper_00426ff0(int state)
```
**Propósito:** Recalcula mapa completo de passabilidade/custo (pathfinding grid refresh).
**Algoritmo:** Varredura completa do grid (exceto bordas).
Para cada tile `(x,y)` e cada direção `0-7`:
1. Calcula tile adjacente `(nx, ny)` via `ApplyDirection8Delta`
2. Shift left 1 no flag do tile atual (`flag <<= 1`) → **histórico de 8 bits?**
3. Testa passabilidade: `collisionVTable[0](tileFlag, nx, ny)` e `collisionVTable[1](...)`
4. Se bloqueado → `flag |= 1` (bit 0 = bloqueado), senão `flag |= 0`
5. Itera `tileFlag` de 0 até `*(short*)(state+0x306d4)` (número de tipos de tile?)

**Inferência:** Constrói um bitmap de direções bloqueadas por tile por tipo de tile. O shift left acumula resultados de múltiplas passagens? Ou prepara para próxima iteração? Parece pré-computar `blockedDirections[tileFlag][x][y]` (8 bits).

**Loops:** `y: 1..height-2`, `x: 1..width-2`, `tileFlag: 0..numTileFlags-1`, `dir: 7..0`

---

### 3.9 `MarkAdjacentTileFlags`
```cpp
void __thiscall MarkAdjacentTileFlags(void* state, int base, int x, int y)
```
**Propósito:** Marca 8 tiles adjacentes a `(x,y)` com flags de ocupação.
**Lógica:** Para cada direção `0-7`:
- Calcula `(ax, ay)` adjacente
- `grid[base][ax][ay] |= adjacentFlagSet[dir]`
- `base` é índice de tileFlag/tipo de unidade → **grid 3D: [tileFlag][x][y]**

**Indexação:** `offset = (base * 0x200 + ax) * 0x100 + ay` → grid 512×256 por base? Ou `width=512, height=256`?

---

### 3.10 `ClearAdjacentTileFlagsIfPassable`
```cpp
void __thiscall ClearAdjacentTileFlagsIfPassable(void* state, unsigned int tileFlag, int x, int y)
```
**Propósito:** Limpa flags de adjacentes se o tile central for passável.
**Lógica:**
1. Testa `collisionVTable[1](tileFlag, x, y)` → se NÃO passável (retorna !=0), faz nada
2. Se passável: para cada direção, `grid[base][ax][ay] &= adjacentFlagClear[dir]`

**Nota:** `unaff_EBP` é o `base` (tileFlag index) passado via registro preservado.

---

## 4. Lógica de Jogo - Insights

### 4.1 Sistema de Movimento
- **Grid discreto 8-dir** com coordenadas byte (0-255)
- Unidades têm `posX/Y` (atual) e `prevX/Y` (anterior) para interpolação/rollback
- Movimento valida passabilidade **antes** de mover (`IsTilePassableAfterMove`)
- Atualização de colisão em duas fases: `UpdateCollisionCostMap` (custo) + `MoveHelper_00426e00` (ocupação)

### 4.2 Pathfinding
- **Dial's Algorithm** com 256 baldes → custo máximo por passo < 256
- Grid de flags por tileFlag permite pathfinding específico por tipo de unidade
- `MoveHelper_00426ff0` pré-computa mapa de direções bloqueadas por tileFlag

### 4.3 Unidades Grandes (Footprint)
- Footprint 6×8 tiles (48 tiles máx)
- Cada célula do footprint pode ter flag diferente (`footprintFlag`)
- Marcação/limpeza de adjacentes para **todos os 8 vizinhos de cada célula ocupada**
- Permite unidades que bloqueiam área ao redor (ex: edifícios, veículos grandes)

### 4.4 Sistema de Flags de Tile
Flags por tile (1 byte) combinam:
- Bits de direção bloqueada (8 bits) - pré-computados
- Bits de ocupação dinâmica (unit ID ou flags de adjacência)
- Tipos de terreno (tileFlag index)

**Tabelas `adjacentFlagSet/Clear`** permitem marcar "esta unidade bloqueia movimento vindo da direção X" nos tiles vizinhos.

---

## 5. Guia de Reimplementação em `src/`

### 5.1 Estrutura de Arquivos Sugerida
```
src/
├── core/
│   ├── types.h           // Tipos fixos, constantes
│   ├── math.h            // Fixed-point, direção 8-way
│   └── memory.h          // Allocators
├── game/
│   ├── object.h/.cpp     // GameObject, Unit, Building
│   ├── tile.h/.cpp       // TileFlag, TerrainType
│   └── collision.h/.cpp  // CollisionVTable, passabilidade
├── pathfinding/
│   ├── bucket_queue.h/.cpp   // Dial's algorithm
│   ├── grid.h/.cpp           // PathfindGrid, flags 3D
│   ├── astar.h/.cpp          // A* usando bucket queue
│   └── direction.h/.cpp      // Tabelas de direção, Get8WayDirection
├── systems/
│   ├── movement_system.h/.cpp   // MoveHelper, UpdateCollisionCostMap
│   └── footprint_system.h/.cpp  // Unidades grandes
└── main.cpp
```

### 5.2 Classes Principais

#### `Direction8` (header-only)
```cpp
struct Direction8 {
    static constexpr int8_t DX[8] = {0, 1, 1, 1, 0, -1, -1, -1};
    static constexpr int8_t DY[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
    static constexpr uint8_t ADJ_SET[8] = { ... };  // DAT_00444c38
    static constexpr uint8_t ADJ_CLEAR[8] = { ... }; // DAT_00444c40
    
    static void apply(int& x, int& y, uint8_t dir) {
        x += DX[dir]; y += DY[dir];
    }
    
    static uint8_t fromDelta(int x1, int y1, int x2, int y2) {
        // Reimplementar Get8WayDirectionFromDelta com tabelas
    }
};
```

#### `BucketQueue` (template para tipo de nó)
```cpp
template<typename Node, uint16_t MAX_NODES = 65535>
class BucketQueue {
    struct BucketNode { uint8_t x, y; uint16_t next; };
    BucketNode nodes[MAX_NODES];
    uint16_t bucketHead[256], bucketTail[256];
    uint16_t freeHead, nodeCount;
    uint8_t currentBucket;
    
public:
    void push(uint8_t x, uint8_t y, uint8_t cost);
    bool pop(uint8_t& x, uint8_t& y);
    bool empty() const { return nodeCount == 0; }
    void clear();
};
```

#### `PathfindGrid`
```cpp
class PathfindGrid {
    static constexpr uint16_t MAX_WIDTH = 256;
    static constexpr uint16_t MAX_HEIGHT = 256;
    static constexpr uint8_t MAX_TILE_FLAGS = 16; // ajustar
    
    // Grid 3D: [tileFlag][y][x] - layout cache-friendly
    std::vector<uint8_t> grid; // size = MAX_TILE_FLAGS * MAX_HEIGHT * MAX_WIDTH
    
    // Tabelas pré-computadas de direções bloqueadas
    std::vector<uint8_t> blockedDirs; // [tileFlag][y][x] = 8-bit mask
    
public:
    void recomputeBlockedDirections(const CollisionSystem& collision);
    bool isPassable(uint8_t tileFlag, uint8_t x, uint8_t y, uint8_t dir) const;
    void markAdjacent(uint8_t baseFlag, uint8_t x, uint8_t y);
    void clearAdjacentIfPassable(uint8_t baseFlag, uint8_t x, uint8_t y, const CollisionSystem& collision);
};
```

#### `CollisionSystem` (interface para vtable)
```cpp
class CollisionSystem {
public:
    virtual bool testPrimary(uint8_t tileFlag, uint8_t x, uint8_t y) const = 0;      // vtable[0]
    virtual bool testSecondary(uint8_t tileFlag, uint8_t x, uint8_t y) const = 0;    // vtable[1]
    virtual void setTileCost(uint8_t tileFlag, uint8_t x, uint8_t y) = 0;            // vtable[4]
    virtual void clearTileCost(uint8_t tileFlag, uint8_t x, uint8_t y) = 0;          // vtable[6/7]
    virtual void setTileOccupant(uint8_t tileFlag, uint8_t x, uint8_t y, uint16_t unitId) = 0; // vtable[10]
};
```

#### `Unit` / `GameObject`
```cpp
struct Unit {
    uint16_t id;
    uint8_t tileFlag;
    uint8_t posX, posY;
    uint8_t prevX, prevY;
    // Para unidades grandes:
    bool isLarge;
    uint8_t footprint[6][8];      // 0 = vazio, !=0 = ocupado
    uint8_t footprintOriginX, footprintOriginY;
    uint8_t footprintFlag;
};
```

#### `MovementSystem`
```cpp
class MovementSystem {
    CollisionSystem& collision;
    PathfindGrid& grid;
    std::vector<Unit> units;
    
public:
    bool canMove(uint16_t unitId, uint8_t dir) const;
    void updateCollisionCostMap(uint16_t unitId, uint8_t dir);
    void commitMove(uint16_t unitId);  // MoveHelper_00426e00
    void markFootprint(uint16_t unitId);  // MoveHelper_00426e90
    void clearFootprint(uint16_t unitId); // MoveHelper_00426f40
    void refreshPathfindGrid();           // MoveHelper_00426ff0
};
```

### 5.3 Algoritmo de Pathfinding (A* com Bucket Queue)
```cpp
struct PathNode {
    uint8_t x, y;
    uint8_t g;      // custo real (0-255)
    uint8_t h;      // heurística (distância Chebyshev * 10)
    uint8_t dir;    // direção de onde veio
    uint16_t parent; // índice no closed set
};

std::vector<PathNode> findPath(
    uint8_t startX, uint8_t startY,
    uint8_t goalX, uint8_t goalY,
    uint8_t tileFlag,
    const PathfindGrid& grid,
    uint8_t maxCost = 255
) {
    BucketQueue<PathNode> open;
    std::array<uint8_t, 256*256> closed; // 0=aberto, 1=fechado, 255=inacessível
    std::vector<PathNode> nodes;
    
    // Inicialização...
    // Loop principal Dial's + A*
}
```

### 5.4 Constantes e Tabelas (extrair do binário)
```cpp
// src/core/tables.cpp
constexpr uint8_t DIR_TABLE_LOW[12]  = { ... };  // DAT_00444c20
constexpr uint8_t DIR_TABLE_MED[12]  = { ... };  // DAT_00444c21
constexpr uint8_t DIR_TABLE_HIGH[12] = { ... };  // DAT_00444c22
constexpr uint8_t ADJ_FLAG_SET[8]    = { ... };  // DAT_00444c38
constexpr uint8_t ADJ_FLAG_CLEAR[8]  = { ... };  // DAT_00444c40
```

---

## 6. Dependências Externas e Globais

| Símbolo | Endereço | Tipo | Descrição |
|---------|----------|------|-----------|
| `DAT_0044958c` | Global | `int*` | Base da tabela de objetos do jogo |
| `DAT_00449598` | Global | `int*` | VTable do sistema de colisão (11+ métodos) |
| `DAT_00444be0` | Const | `int[8]` | Delta X por direção |
| `DAT_00444c00` | Const | `int[8]` | Delta Y por direção |
| `DAT_00444c20` | Const | `uint8_t[12]` | Tabela direção ratio baixo |
| `DAT_00444c21` | Const | `uint8_t[12]` | Tabela direção ratio médio |
| `DAT_00444c22` | Const | `uint8_t[12]` | Tabela direção ratio alto |
| `DAT_00444c38` | Const | `uint8_t[8]` | Flags set para adjacentes |
| `DAT_00444c40` | Const | `uint8_t[8]` | Flags clear para adjacentes |

**Estratégia de integração:**
1. Criar `Globals` singleton ou namespace com ponteiros para dados originais (se hooking)
2. Ou reimplementar totalmente e substituir chamadas originais
3. Para reimplantação standalone: extrair tabelas do binário via script

---

## 7. Pontos de Atenção e Riscos

1. **Coordenadas `unsigned char`** → overflow em mapas >256 tiles. Verificar se jogo usa wrapping ou clamping.
2. **`unaff_ESI/EDI/EBP`** em decompilação → registros preservados do caller. Na reimplementação, passar como parâmetros explícitos.
3. **VTable de colisão** → 11+ métodos. Mapear todos offsets (0, 4, 8, C, 10, 14, 18, 1C, 20, 24, 28).
4. **Footprint 6×8** → origem relativa ao objeto. Verificar se rotação afeta footprint.
5. **`MoveHelper_00426ff0` shift left** → propósito incerto. Testar se é acumulação temporal ou preparação para próxima frame.
6. **Bucket queue 256 baldes** → custo máximo por passo deve ser < 256. Verificar se custos de terreno respeitam isso.
7. **Thread safety** → código original single-threaded. Reimplementação pode paralelizar `refreshPathfindGrid`.

---

## 8. Plano de Implementação Prioritário

| Fase | Entregável | Esforço |
|------|------------|---------|
| 1 | `Direction8`, tabelas constantes, `BucketQueue` | Baixo |
| 2 | `CollisionSystem` interface + implementação stub | Médio |
| 3 | `PathfindGrid` com `recomputeBlockedDirections` | Alto |
| 4 | `Unit` + `MovementSystem` (move, footprint, collision update) | Alto |
| 5 | A* pathfinder integrado | Médio |
| 6 | Testes unitários vs comportamento original | Alto |
| 7 | Otimização (SIMD grid, cache-friendly layout) | Opcional |

---

## 9. Apêndice: Pseudocódigo de `Get8WayDirectionFromDelta` Limpo

```cpp
uint8_t Get8WayDirectionFromDelta(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    if (dx == 0 && dy == 0) return 0; // Norte default
    
    int absDx = std::abs(dx);
    int absDy = std::abs(dy);
    
    // Ratio fixed-point 8.8: min/max * 256
    int ratio = (absDy < absDx) 
        ? (absDy * 256) / absDx 
        : (absDx * 256) / absDy;
    
    // Base index 0-11: (isDiagonal) + (quadrant * 2) + (signDy? + signDx*2?)*2
    // Inferido: base = (absDy < absDx) + ((dy>0) + (dx>0)*2) * 2
    uint8_t base = (absDy < absDx) + ((dy > 0) + (dx > 0) * 2) * 2;
    
    const uint8_t* table;
    if (ratio < 0x34)      table = DIR_TABLE_LOW;
    else if (ratio < 0xAC) table = DIR_TABLE_MED;
    else                   table = DIR_TABLE_HIGH;
    
    return table[base * 3]; // 3 entradas por base - verificar qual usar
}
```

---

*Relatório gerado a partir de código decompilado. Inferências marcadas com (inferência). Validação contra binário original recomendada.*