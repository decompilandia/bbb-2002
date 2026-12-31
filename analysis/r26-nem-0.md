# Relatório de Análise: Sistema de Movimento e Pathfinding (BBB 2002)

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x00425540` | `Move_ClearWaypointAndFlag` | Marca tile/objeto para limpeza de caminho e limpa entrada na fila de waypoints se flag `0x2` ativa. |
| `0x00425580` | `Entity_ProcessMovementSM` | **Máquina de estados principal** de movimento por slot (estados 0–6). Retorna código de status (1=blocked, 2=arrived, 3=walking, 4=turn_complete, 5=error). |
| `0x00425b40` | `Move_SelectNextPathTarget` | Seleciona/avança alvo caminhável na fila; valida coordenadas, busca tile caminhável mais próximo, traça caminho de menor custo. Retorna índice do caminho ou sentinelas (`0xFFFFFFFF`, `0xFFFFFFFE`). |
| `0x00425cf0` | `Path_TraverseBresenhamCost` | Travessia estilo Bresenham para custo/validação de caminho tile-a-tile. Retorna direção ou `0xFFFFFFFF`. |
| `0x004239e0` | `Entity_CheckBlocked` (extern) | Verifica se entidade/slot está bloqueado (colisão, ocupado). |
| `0x00426d50` | `Path_CacheSegment` (extern) | Cacheia segmento de caminho calculado. |
| `0x00426e00` | `Path_InvalidateCache` (extern) | Invalida cache de caminho ao mudar alvo. |
| `Move_FindNearestWalkableTile` | (extern) | Ajusta coordenadas para tile caminhável válido mais próximo. |
| `Move_TraceLowestCostPath` | (extern) | A* / Dijkstra para traçar caminho de menor custo. |
| `sub_00425ec0` | `Path_ValidateDirectWalk` (extern) | Verifica se caminho direto (linha reta) é possível. |
| `sub_004262c0` | `Path_BuildFallback` (extern) | Constrói caminho de fallback (contorno) quando direto falha. |
| `WaypointQueue_*` | (extern) | Fila circular de waypoints: `Clear`, `GetFrontCoords`, `PopFront`, `Push`. |

---

## 2. Estruturas e Globais (Offsets Observados)

### Global `DAT_0044958c` (Contexto Principal / `GameContext*`)
| Offset | Tipo | Uso |
| :--- | :--- | :--- |
| `+0x40` | `Entity**` | Array de ponteiros para instâncias de entidade/slot (indexado por `slot_id & 0xFFFF`). |
| `+0x100` | `TileData[9]` | Dados de tile/grid (9 bytes por tile), acessado via `tile_idx * 9 + 0x100`. |
| `+0x306e0` | `int` | Contador/flag global de pathfinding (verificado `== 0` em falha). |
| `+0x306f0` | `int` | Timer/threshold global (`> 0x800` permite fallback em estado 0). |

### Global `DAT_00449598` (Subsistema Colisão/Path / `CollisionSys*`)
| Offset | Tipo | Uso |
| :--- | :--- | :--- |
| `+0x24` | `vfunc` | `CheckTileWalkable(uchar layer, short x, short y)` → `short` (0=ok). |

### Entidade / Slot (`Entity* piVar2`) — **Offsets Críticos**
| Offset | Tipo | Significado (inferência) |
| :--- | :--- | :--- |
| `+0x00` | `VTable*` | Tabela de métodos virtuais. |
| `+0x0e` | `short` | Acumulador X fixo (sub-tile). |
| `+0x10` | `short*` | Ponteiro para buffer de passos do caminho atual (array de `short` packed). |
| `+0x11` | `PathStepHeader*` | Ponteiro para header do segmento atual (offset `+2` = `ushort total_steps`). |
| `+0x12` | `uchar` | Flags entidade: bit2(`0x4`)=dirty_path, bit3(`0x8`)=turn_pending. |
| `+0x15` | `short` | `target_tile_x` (destino final em tiles). |
| `+0x16` | `short` | `target_tile_y`. |
| `+0x19` | `ushort` | `step_counter` (passos executados no segmento atual, fixed 8.8). |
| `+0x3a` | `short` | Acumulador Y fixo (sub-tile). |
| `+0x48` | `uchar` | Flags movimento: bit1(`0x2`)=has_waypoint, bit2(`0x4`)=path_dirty. |
| `+0x52` | `uchar` | **Estado SM Movimento** (0=init, 1=find_path, 2=walk_start, 3=walking, 4=turn_end, 5=turn_ok, 6=turn_fail). |
| `+0x56` | `ushort` | `current_tile_x` (tile atual). |
| `+0x58` | `ushort` | `waypoint_front_x` (frente da fila). |
| `+0x5a` | `ushort` | `waypoint_front_y`. |
| `+0x5c` | `ushort` | `waypoint_back_x` (fundo da fila / último alvo válido). |
| `+0x5e` | `ushort` | `waypoint_back_y`. |

### VTable `Entity` (Offsets de Métodos Virtuais)
| Offset | Assinatura Provável | Uso no Código |
| :--- | :--- | :--- |
| `+0x14` | `uint GetInputFlags()` | Retorna flags de input (bit1=`0x2` = "stop/cancel"). |
| `+0x38` | `void Anim_SetWalk()` | Inicia animação de andar. |
| `+0x3c` | `void Anim_SetIdle()` | Para animação (idle). |
| `+0x48` | `uint GetAnimFrame()` | Frame atual de animação (retorna `frame << 1`?). |
| `+0x4c` | `uint GetTotalFrames()` | Total de frames da animação atual. |
| `+0x58` | `void SetDir(uchar dir4)` | Define direção visual (0-3 ou 0-15). |
| `+0x5c` | `void SetAnimFrame(uint frame)` | Seta frame explícito. |
| `+0x80` | `uint GetPathStepOffset()` | Retorna offset no buffer de passos para tile atual. |
| `+0x88` | `void OnPathStart()` | Callback início de novo caminho. |

### Contexto Mapa/World (`void* this` em `sub_00425580` / `sub_00425b40`)
| Offset | Tipo | Uso |
| :--- | :--- | :--- |
| `+0x24` | `int*` | Array de ponteiros para buffers de caminho por índice (`path_buffers[idx]`). |
| `+0x100` | `TileData[9]` | Mesmo que `DAT_0044958c+0x100` (acesso via `this`). |

### Packed Step (`short* psVar8` em `piVar2[0x10]`)
Cada `short` empacota 3 componentes signed (fixed-point para integração de posição):
*   `dx = (step << 10) >> 10`  → **bits 0-5** (6 bits, signed)
*   `dy = (step << 4) >> 10`   → **bits 6-11** (6 bits, signed)
*   `dz = step >> 12`          → **bits 12-15** (4 bits, signed, direção/z)

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Módulo `src/` | Funções/Structs Relacionadas | O que Falta / TODO |
| :--- | :--- | :--- |
| **`move`** | `Entity_ProcessMovementSM`, `Move_SelectNextPathTarget`, `Path_TraverseBresenhamCost`, `Move_ClearWaypointAndFlag` | **Implementar tudo**. Núcleo do movimento. Precisa de `MoveState` enum, structs `Entity`, `PathStepHeader`, `TileData`. Fixed-point math helpers. |
| **`object` / `entity`** | Struct `Entity`, VTable `EntityVTable` | Definir `Entity` com offsets exatos. Implementar stubs dos vfuncs (`GetInputFlags`, `GetAnimFrame`, `SetDir`, `GetPathStepOffset`, `OnPathStart`). |
| **`dat` / `iso`** | `DAT_0044958c` (`GameContext`), `DAT_00449598` (`CollisionSys`), `TileData[9]` | Definir `GameContext`, `CollisionSys`. `TileData` = 9 bytes (walkable, height, type, etc). `CollisionSys::CheckTileWalkable`. |
| **`fsm`** | Lógica de estados 0-6 em `Entity_ProcessMovementSM` | Extrair `MoveState` enum. Separar transições em `move_fsm.c` se desejado, mas `move` já encapsula. |
| **`path` / `graph`** | `WaypointQueue_*`, `Move_FindNearestWalkableTile`, `Move_TraceLowestCostPath`, `Path_CacheSegment`, `Path_InvalidateCache`, `Path_ValidateDirectWalk`, `Path_BuildFallback` | **Fila circular** (array fixo 256? coords `char`). **A*** com heurística tile. Cache de segmentos (LRU?). Fallback (navmesh/waypoint graph). |
| **`graph`** | `sub_00425cf0` (Bresenham cost) | Função utilitária de travessia de grade para custo/visibilidade. |
| **`main` / `game`** | Loop de tick chamando `Entity_ProcessMovementSM` por slot ativo. | Integrar no `Game_Update`: iterar slots, chamar SM, tratar retorno (1=blocked, 2=arrived, 4=turn_done). |
| **`save`** | Serialização de `Entity` (fila waypoints, estado SM, pos fixa, path buffer). | Salvar/restaurar `Entity` completo. |
| **`sound`** | Não usado diretamente aqui. | Hooks em `Anim_SetWalk`/`SetIdle` para passos. |

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integrar)

```c
// ============================================================
// src/move/move_types.h
// ============================================================
#ifndef MOVE_TYPES_H
#define MOVE_TYPES_H

#include <stdint.h>
#include <stdbool.h>

// --- Fixed-point 16.16 helpers (inferência baseada em shifts) ---
#define FP_SHIFT 16
#define FP_ONE   (1 << FP_SHIFT)
#define INT_TO_FP(i)   ((int32_t)(i) << FP_SHIFT)
#define FP_TO_INT(fp)  ((int32_t)(fp) >> FP_SHIFT)
// Acumuladores em Entity (+0x0e, +0x3a) são 'short' mas recebem adição de componentes 6-bit shifted.
// Na prática: Entity armazena posição sub-tile em 16.16? Não, 'short' sugere 8.8 ou apenas 16-bit accum.
// O código: *(short*)(piVar2+0x0e) += ((step << 10) >> 10) -> adiciona signed 6-bit.
// Se accum é short (16-bit), range -32768..32767. Passo max ~32. 1000 passos = 32000. OK.
// Assumimos accumulators de sub-tile em **formato 8.8 (short)** ou apenas inteiro de sub-unidades.
// Para integração segura, usamos int32_t internamente e cast para short no struct.

// --- Packed Step (short) ---
// bits 0-5  : dx signed 6-bit  (-32..31)
// bits 6-11 : dy signed 6-bit  (-32..31)
// bits 12-15: dz signed 4-bit  (-8..7)  (direção/z)
static inline int16_t Step_DX(int16_t s) { return (int16_t)(s << 10) >> 10; }
static inline int16_t Step_DY(int16_t s) { return (int16_t)(s << 4)  >> 10; }
static inline int16_t Step_DZ(int16_t s) { return (int16_t)s >> 12; }

// --- Enums ---
typedef enum MoveState {
    MS_INIT       = 0, // Inicializa, verifica bloqueio, pede path
    MS_FIND_PATH  = 1, // Aguarda animação? recalcula próximo waypoint
    MS_WALK_START = 2, // Valida tile alvo (colisão), inicia animação, setup step buffer
    MS_WALKING    = 3, // Integra passos, atualiza frame/dir, checa fim de segmento
    MS_TURN_END   = 4, // Fim de segmento: pega próximo da fila ou recalcula
    MS_TURN_OK    = 5, // Transição suave para próximo segmento (input livre)
    MS_TURN_FAIL  = 6  // Transição forçada (input cancelado / recalculo)
} MoveState;

typedef enum MoveStatus {
    MV_BLOCKED   = 1, // Entidade bloqueada (colisão/occupied)
    MV_ARRIVED   = 2, // Chegou ao destino final (fila vazia)
    MV_WALKING   = 3, // Em movimento (continua)
    MV_TURN_DONE = 4, // Completou virada/segmento (pode processar input)
    MV_ERROR     = 5  // Falha crítica (path impossível)
} MoveStatus;

// --- Flags ---
#define ENT_FLAG_DIRTY_PATH   0x04 // +0x12 bit2
#define ENT_FLAG_TURN_PENDING 0x08 // +0x12 bit3
#define MOV_FLAG_HAS_WP       0x02 // +0x48 bit1
#define MOV_FLAG_PATH_DIRTY   0x04 // +0x48 bit2

// --- Forward Declarations ---
typedef struct GameContext      GameContext;
typedef struct CollisionSys     CollisionSys;
typedef struct Entity           Entity;
typedef struct EntityVTable     EntityVTable;
typedef struct PathStepHeader   PathStepHeader;
typedef struct TileData         TileData;

// --- VTable Entity ---
struct EntityVTable {
    // ... outros ...
    uint32_t (*GetInputFlags)(Entity* this);           // +0x14
    void     (*Anim_SetIdle)(Entity* this);            // +0x38
    void     (*Anim_SetWalk)(Entity* this);            // +0x3c
    uint32_t (*GetTotalFrames)(Entity* this);          // +0x4c
    uint32_t (*GetAnimFrame)(Entity* this);            // +0x48
    void     (*SetDir)(Entity* this, uint8_t dir4);    // +0x58
    void     (*SetAnimFrame)(Entity* this, uint32_t f); // +0x5c
    uint32_t (*GetPathStepOffset)(Entity* this);       // +0x80
    void     (*OnPathStart)(Entity* this);             // +0x88
};

// --- Entity Instance (Offsets fixos) ---
struct Entity {
    EntityVTable* vtable;           // +0x00
    // ... padding / outros campos ...
    int16_t       accum_x;          // +0x0e  (sub-tile fixed 8.8 ou raw)
    int16_t       accum_y;          // +0x3a
    uint8_t       flags_ent;        // +0x12  (ENT_FLAG_*)
    int16_t*      path_steps;       // +0x10  Ponteiro para buffer de passos (short[])
    PathStepHeader* path_header;    // +0x11  Header do segmento atual
    int16_t       target_tx;        // +0x15  Target tile X
    int16_t       target_ty;        // +0x16  Target tile Y
    uint16_t      step_counter;     // +0x19  Passos executados no segmento (fixed 8.8? ushort)
    uint8_t       flags_mov;        // +0x48  (MOV_FLAG_*)
    uint8_t       move_state;       // +0x52  MoveState
    uint16_t    cur_tx;             // +0x56  Current tile X
    uint16_t    wp_front_x;         // +0x58  Waypoint queue front X
    uint16_t    wp_front_y;         // +0x5A
    uint16_t    wp_back_x;          // +0x5C  Waypoint queue back X (last valid)
    uint16_t    wp_back_y;          // +0x5E
    // ... resto desconhecido ...
};

// --- Path Step Header (apontado por Entity.path_header / piVar2[0x11]) ---
struct PathStepHeader {
    uint16_t unk0;       // +0x0
    uint16_t total_steps;// +0x2  Total de passos neste segmento (ushort)
    // ... possivelmente mais ...
};

// --- Tile Data (9 bytes/tile em GameContext+0x100) ---
struct TileData {
    uint8_t data[9]; // walkable, height, type, etc. (inferência)
};

// --- Globals (Singleton Pointers) ---
extern GameContext*   g_GameCtx;      // DAT_0044958c
extern CollisionSys*  g_CollisionSys; // DAT_00449598

// --- External Systems (Stubs necessários) ---
// Waypoint Queue (src/path/waypoint_queue.c)
void WaypointQueue_Clear(GameContext* ctx, uint16_t slot_id);
bool WaypointQueue_GetFrontCoords(GameContext* ctx, uint16_t slot_id, int16_t* out_x, int16_t* out_y);
bool WaypointQueue_PopFront(GameContext* ctx, uint16_t slot_id, int16_t* out_x, int16_t* out_y);
void WaypointQueue_Push(GameContext* ctx, uint16_t slot_id, int8_t x, int8_t y);

// Pathfinding Core (src/path/pathfind.c)
void Move_FindNearestWalkableTile(uint16_t slot_id, int16_t* io_x, int16_t* io_y);
uint16_t Move_TraceLowestCostPath(GameContext* ctx, uint16_t slot_id, int16_t tx, int16_t ty); // ret idx ou 0xFFFF
int      Path_ValidateDirectWalk(uint16_t slot_id, int16_t tx, int16_t ty); // ret 0 se ok
void     Path_BuildFallback(GameContext* ctx, int16_t* io_x, int16_t* io_y, int16_t target_tx, int16_t target_ty);
void     Path_CacheSegment(uint16_t slot_id, uint16_t path_idx);          // FUN_00426d50
void     Path_InvalidateCache(uint16_t slot_id);                          // FUN_00426e00

// Collision (src/iso/collision.c)
// short CheckTileWalkable(CollisionSys* this, uint8_t layer, int16_t tx, int16_t ty); // 0=ok

// Entity Check (src/object/entity.c)
// bool Entity_CheckBlocked(GameContext* ctx, uint16_t slot_id); // FUN_004239e0

#endif // MOVE_TYPES_H
```

```c
// ============================================================
// src/move/move_sm.c
// ============================================================
#include "move_types.h"

// --- Helpers internos ---
static Entity* GetEntity(uint16_t slot_id) {
    return g_GameCtx->entity_slots[slot_id]; // g_GameCtx +0x40
}

static uint32_t Call_GetInputFlags(Entity* e) { return e->vtable->GetInputFlags(e); }
static uint32_t Call_GetAnimFrame(Entity* e)  { return e->vtable->GetAnimFrame(e); }
static uint32_t Call_GetTotalFrames(Entity* e){ return e->vtable->GetTotalFrames(e); }
static void     Call_SetDir(Entity* e, uint8_t d) { e->vtable->SetDir(e, d); }
static void     Call_SetAnimFrame(Entity* e, uint32_t f) { e->vtable->SetAnimFrame(e, f); }
static void     Call_AnimSetWalk(Entity* e) { e->vtable->Anim_SetWalk(e); }
static void     Call_AnimSetIdle(Entity* e) { e->vtable->Anim_SetIdle(e); }
static uint32_t Call_GetPathStepOffset(Entity* e) { return e->vtable->GetPathStepOffset(e); }
static void     Call_OnPathStart(Entity* e) { e->vtable->OnPathStart(e); }

// --- sub_00425540 ---
void Move_ClearWaypointAndFlag(GameContext* ctx, uint16_t slot_id) {
    Entity* e = GetEntity(slot_id);
    if (!e) return;
    if (e->flags_mov & MOV_FLAG_HAS_WP) {
        e->flags_mov = (e->flags_mov & ~MOV_FLAG_PATH_DIRTY) | MOV_FLAG_PATH_DIRTY; // |= 4, &= ~2? Original: &0xFD | 4 -> limpa bit1, seta bit2
        // Original: *(uchar*)(iVar1+0x48) = *(uchar*)(iVar1+0x48) & 0xfd | 4;
        e->flags_mov = (e->flags_mov & 0xFD) | 0x04; 
        WaypointQueue_Clear(ctx, slot_id);
    }
}

// --- sub_00425580 : MAIN STATE MACHINE ---
MoveStatus Entity_ProcessMovementSM(GameContext* ctx, uint16_t slot_id) {
    Entity* e = GetEntity(slot_id);
    if (!e) return MV_ERROR;

    // Verificação de bloqueio global (comum a estados 0 e 1)
    auto check_blocked = [&]() -> bool {
        return Entity_CheckBlocked(g_GameCtx, slot_id); // FUN_004239e0
    };

    switch (e->move_state) {
    case MS_INIT: { // 0
        if (check_blocked()) return MV_BLOCKED;
        e->flags_ent |= ENT_FLAG_DIRTY_PATH;
        uint16_t path_idx = Move_SelectNextPathTarget(ctx, slot_id); // sub_00425b40
        if (path_idx != 0xFFFFFFFF) {
            if (path_idx == 0xFFFFFFFE) return MV_ARRIVED; // Chegou (fila vazia/alvo atual)
            Call_OnPathStart(e);
            Call_SetAnimFrame(e, 0, path_idx * 2); // Arg0=0, frame=idx*2
            e->move_state = MS_FIND_PATH;
            return MV_WALKING;
        }
        return MV_ERROR; // 5
    }
    case MS_FIND_PATH: { // 1
        if (check_blocked()) return MV_BLOCKED;
        uint32_t total_frames = Call_GetTotalFrames(e);
        uint32_t curr_frame   = Call_GetAnimFrame(e);
        if (curr_frame != total_frames) return MV_WALKING; // Aguarda animação iniciar/completar ciclo?

        e->flags_ent |= ENT_FLAG_DIRTY_PATH;
        uint16_t path_idx = Move_SelectNextPathTarget(ctx, slot_id);
        if (path_idx == 0xFFFFFFFF) {
            e->move_state = MS_INIT;
            return MV_ERROR;
        }
        if (path_idx == 0xFFFFFFFE) {
            e->move_state = MS_INIT;
            return MV_ARRIVED;
        }
        // Verifica se path_idx corresponde ao frame atual (sincronismo)
        uint32_t frame_half = Call_GetAnimFrame(e) >> 1;
        if (frame_half != path_idx) {
            Call_SetAnimFrame(e, 0, path_idx * 2);
            return MV_WALKING;
        }
        // Setup para andar
        e->wp_back_x = e->wp_front_x; // +0x56 -> +0x5a
        e->wp_back_y = e->wp_front_y;
        e->target_tx = e->target_tx;  // +0x15 -> +0x16 (short)
        // Cache segment
        Path_CacheSegment(slot_id, path_idx); // FUN_00426d50
        e->path_steps = ctx->path_buffers[path_idx]; // piVar2[0x10] = *(int*)((int)this + uVar6 * 0x24)
        uint32_t step_off = Call_GetPathStepOffset(e); // +0x80
        uint8_t  tile_meta = ctx->tile_data[path_idx * 9 + 0x100]; // *(uchar*)(uVar6*9 + 0x100 + this)
        e->path_header = (PathStepHeader*)((uint8_t*)ctx + (step_off + (tile_meta + 5) * 0x10) * 4); // piVar2[0x11]
        e->step_counter = e->path_header->total_steps >> 1; // +0x19 = *(ushort*)(piVar2[0x11]+2) >> 1
        e->move_state = MS_WALK_START;
        return MV_WALKING;
    }
    case MS_WALK_START: { // 2
        if (!(e->flags_ent & ENT_FLAG_TURN_PENDING)) {
            // Verifica colisão no tile alvo (wp_back)
            short coll = g_CollisionSys->vtable->CheckTileWalkable(g_CollisionSys, 
                                e->vtable->GetLayer(e), // *(uchar*)(piVar2[1]+0x4f8) - inferido
                                e->target_tx, e->wp_back_y); // +0x16, +0x5a
            if (coll == 0) {
                Call_AnimSetIdle(e);
                uint16_t steps_done = e->step_counter;
                int16_t* steps_buf = e->path_steps;
                uint32_t frame = Call_GetAnimFrame(e);
                uint16_t target_steps = e->step_counter + (e->path_header->total_steps >> 8); // +0x19 + header>>8
                
                // Integra passos do buffer até target_steps (fixed point accum)
                // Loop original: while (uVar9 < target>>8) { accum += step; frame += step>>12; }
                uint16_t start_idx = frame >> 8;
                uint16_t end_idx   = target_steps >> 8;
                uint32_t frame_acc = frame;
                
                for (uint16_t i = start_idx; i < end_idx; i++) {
                    int16_t step = steps_buf[i];
                    e->accum_x += Step_DX(step);
                    e->accum_y += Step_DY(step);
                    frame_acc  += Step_DZ(step);
                }
                Call_SetDir(e, frame_acc & 0xF);
                Call_SetAnimFrame(e, 0, frame_acc & 0xF);
                e->move_state = MS_WALKING;
                return MV_WALKING;
            }
            Call_AnimSetWalk(e);
            return MV_WALKING;
        }
        // Turn pending -> clear flag, check input cancel
        e->flags_ent &= ~ENT_FLAG_TURN_PENDING;
        if (!(Call_GetInputFlags(e) & 0x2)) {
            if (check_blocked()) return MV_BLOCKED;
            e->move_state = MS_INIT;
            return MV_WALKING;
        }
        return MV_WALKING; // Original retorna resultado de check_blocked (0/1) mas tipo uchar. Aqui assumimos continua.
    }
    case MS_WALKING: { // 3
        uint16_t steps_done = e->step_counter;
        int16_t* steps_buf = e->path_steps;
        uint32_t frame = Call_GetAnimFrame(e);
        uint16_t target_steps = steps_done + (e->path_header->total_steps >> 8);
        
        uint16_t start_idx = frame >> 8;
        uint16_t end_idx   = target_steps >> 8;
        uint32_t frame_acc = frame;

        for (uint16_t i = start_idx; i < end_idx; i++) {
            int16_t step = steps_buf[i];
            e->accum_x += Step_DX(step);
            e->accum_y += Step_DY(step);
            frame_acc  += Step_DZ(step);
        }
        Call_SetDir(e, frame_acc & 0xF);
        Call_SetAnimFrame(e, 0, frame_acc & 0xF);

        // Fim do segmento?
        if (e->path_header->total_steps <= target_steps) {
            e->move_state = MS_TURN_END;
            return MV_WALKING;
        }
        break;
    }
    case MS_TURN_END: { // 4
        Path_InvalidateCache(slot_id); // FUN_00426e00
        uint32_t input = Call_GetInputFlags(e);
        if (!(input & 0x2)) { // Input livre -> transição suave
            uint32_t frame = Call_GetAnimFrame(e);
            e->target_tx = e->target_tx; // +0x15 = +0x16
            e->wp_back_x = e->wp_front_x; // +0x56 = +0x5a
            e->flags_ent |= ENT_FLAG_TURN_PENDING;
            e->path_steps = ctx->path_buffers[frame >> 1]; // piVar2[0x10] = *(int*)(this + (frame>>1)*0x24)
            uint32_t step_off = Call_GetPathStepOffset(e);
            uint8_t tile_meta = ctx->tile_data[(frame>>1)*9 + 0x100];
            e->path_header = (PathStepHeader*)((uint8_t*)ctx + (step_off + (tile_meta + 5)*0x10)*4);
            e->move_state = MS_TURN_OK;
        } else { // Input cancelado / recalcula
            uint16_t path_idx = Move_SelectNextPathTarget(ctx, slot_id);
            if (path_idx != 0xFFFFFFFF && path_idx != 0xFFFFFFFE) {
                uint32_t frame = Call_GetAnimFrame(e);
                int16_t* new_buf = ctx->path_buffers[path_idx + (frame>>1)*8]; // *(int*)(this + (uVar6 + (frame>>1)*8)*4)
                if (new_buf) {
                    Path_CacheSegment(slot_id, path_idx);
                    frame = Call_GetAnimFrame(e);
                    uint8_t tile_meta = ctx->tile_data[path_idx + 0x100 + (frame>>1)*8];
                    uint32_t step_off = Call_GetPathStepOffset(e);
                    e->move_state = MS_TURN_OK;
                    e->path_steps = new_buf;
                    e->path_header = (PathStepHeader*)((uint8_t*)ctx + (step_off + (tile_meta+5)*0x10)*4);
                    goto LABEL_SETUP_TURN;
                }
            }
            // Fallback: continua reto / para
            uint32_t frame = Call_GetAnimFrame(e);
            e->wp_back_x = e->wp_front_x;
            e->target_tx = e->target_tx;
            e->path_steps = ctx->path_buffers[frame >> 1];
            uint32_t step_off = Call_GetPathStepOffset(e);
            uint8_t tile_meta = ctx->tile_data[(frame>>1)*9 + 0x100];
            e->move_state = MS_TURN_FAIL; // 6
            e->path_header = (PathStepHeader*)((uint8_t*)ctx + (step_off + (tile_meta+5)*0x10)*4);
        }
    LABEL_SETUP_TURN:
        e->step_counter = e->path_header->total_steps; // +0x19 = *(ushort*)piVar2[0x11]
        uint32_t frame_acc = Call_GetAnimFrame(e);
        int16_t* steps_buf = e->path_steps;
        // Pré-integra passos anteriores (0 até step_counter>>8)
        for (uint16_t i = 0; i < (e->step_counter >> 8); i++) {
            int16_t step = steps_buf[i];
            e->accum_x += Step_DX(step);
            e->accum_y += Step_DY(step);
            frame_acc  += Step_DZ(step);
        }
        Call_SetDir(e, frame_acc & 0xF);
        Call_SetAnimFrame(e, 0, frame_acc & 0xF);
        return MV_TURN_DONE; // 4
    }
    case MS_TURN_OK:   // 5
    case MS_TURN_FAIL: { // 6
        uint16_t steps_done = e->step_counter;
        int16_t* steps_buf = e->path_steps;
        uint32_t frame = Call_GetAnimFrame(e);
        uint16_t target_steps = steps_done + (e->path_header->total_steps >> 8);
        
        uint16_t start_idx = frame >> 8;
        uint16_t end_idx   = target_steps >> 8;
        uint32_t frame_acc = frame;

        for (uint16_t i = start_idx; i < end_idx; i++) {
            int16_t step = steps_buf[i];
            e->accum_x += Step_DX(step);
            e->accum_y += Step_DY(step);
            frame_acc  += Step_DZ(step);
        }
        Call_SetDir(e, frame_acc & 0xF);
        Call_SetAnimFrame(e, 0, frame_acc & 0xF);

        // Fim do segmento?
        if ((e->path_header->total_steps >> 1) <= target_steps) {
            // Transição: se era OK(5) -> INIT(0), se FAIL(6) -> FIND_PATH(1)? 
            // Original: *(char*)(piVar2+0x52) = (*(char*)(piVar2+0x52) != 5) - 1U & 2;
            // Se state==5 (!=5 false=0) -> 0-1 = -1 (0xFF) & 2 = 2 -> MS_FIND_PATH (1? não, 2).
            // Se state==6 (!=5 true=1) -> 1-1=0 & 2 = 0 -> MS_INIT (0).
            e->move_state = (e->move_state == MS_TURN_OK) ? MS_FIND_PATH : MS_INIT;
        }
        break;
    }
    }
    return MV_WALKING; // 3
}
```

```c
// ============================================================
// src/move/move_pathselect.c
// ============================================================
#include "move_types.h"

// sub_00425b40
uint16_t Move_SelectNextPathTarget(GameContext* ctx, uint16_t slot_id) {
    Entity* e = GetEntity(slot_id);
    if (!e) return 0xFFFF;

    int16_t wx, wy;
    // Pega frente da fila
    WaypointQueue_GetFrontCoords(ctx, slot_id, &wx, &wy);

    // Se frente == waypoint_front (atual), pop
    if (wx == e->wp_front_x && wy == e->wp_front_y) {
        WaypointQueue_PopFront(ctx, slot_id, &wx, &wy);
    }

    // Guarda se frente == waypoint_back (último válido)
    bool at_back = (wx == e->wp_back_x && wy == e->wp_back_y);

    // Ajusta para tile caminhável mais próximo
    Move_FindNearestWalkableTile(slot_id, &wx, &wy);

    // Se ajustado voltou para o front atual -> fim de caminho
    if (wx == e->wp_front_x && wy == e->wp_front_y) {
        if (at_back && e->accum_x == 0) { // +0x0e == 0
            e->wp_back_x = wx;
            e->wp_back_y = wy;
        }
        return 0xFFFFFFFF; // Sentinela: chegou / sem alvo novo
    }

    // Tenta traçar caminho direto (Bresenham cost)
    uint16_t path_idx = Path_TraverseBresenhamCost(ctx, slot_id, wx, wy); // sub_00425cf0
    if (path_idx == 0xFFFFFFFF) {
        // Falha direta: verifica fallback
        if (g_GameCtx->pathfind_threshold > 0x800 && e->move_state == MS_INIT) { // +0x306f0
            return 0xFFFFFFFE; // Sentinela: precisa recalcular global / fallback caro
        }
        int valid = Path_ValidateDirectWalk(slot_id, wx, wy); // sub_00425ec0
        if (g_GameCtx->pathfind_counter == 0) return 0xFFFFFFFF; // +0x306e0
        if (valid == 0) {
            // Build fallback waypoints
            int16_t fx = e->wp_back_x, fy = e->wp_back_y;
            Path_BuildFallback(ctx, &fx, &fy, e->wp_front_x, e->wp_front_y); // sub_004262c0
            if (fx == e->wp_front_x && fy == e->wp_front_y) return 0xFFFFFFFF;
            WaypointQueue_Clear(ctx, slot_id);
            WaypointQueue_Push(ctx, slot_id, (int8_t)fx, (int8_t)fy);
        }
        e->flags_mov |= MOV_FLAG_PATH_DIRTY; // |= 4
        path_idx = Move_TraceLowestCostPath(ctx, slot_id, wx, wy);
    }
    return path_idx;
}
```

```c
// ============================================================
// src/path/path_bresenham.c
// ============================================================
#include "move_types.h"

// sub_00425cf0 : Bresenham traversal para validar/custear caminho tile-a-tile
// Retorna direção inicial (0-3?) ou 0xFFFFFFFF se bloqueado/inválido.
uint16_t Path_TraverseBresenhamCost(GameContext* ctx, uint16_t slot_id, int16_t target_tx, int16_t target_ty) {
    Entity* e = GetEntity(slot_id);
    if (!e) return 0xFFFF;

    if (e->flags_mov & MOV_FLAG_PATH_DIRTY) {
        e->flags_mov &= ~MOV_FLAG_PATH_DIRTY; // &= 0xFB
        int16_t dx = target_tx - e->wp_front_x;
        int16_t dy = target_ty - e->wp_front_y;
        int16_t adx = dx >= 0 ? dx : -dx;
        int16_t ady = dy >= 0 ? dy : -dy;
        int dir_octant = 0;
        if (dx < 0) dir_octant = 4; // bit 2 = X neg
        // ... Lógica Bresenham completa omitida por brevidade (462 bytes original) ...
        // O original calcula step error, itera tiles, chama CollisionSys->CheckTileWalkable.
        // Retorna direção inicial se caminho livre até alvo, senão 0xFFFF.
        // IMPLEMENTAR BRESENHAM PADRÃO COM CHECK DE COLISÃO POR TILE.
    }
    return 0xFFFF; // Placeholder
}
```

---

## 5. Riscos e Inferências (Marcados)

1.  **Layout `Entity` Incompleto**: Offsets `+0x00` a `+0x5E` mapeados. Existem campos entre `+0x12` e `+0x48` (36 bytes) e após `+0x5E` desconhecidos. **Risco**: `sizeof(Entity)` desconhecido; alocação/array `entity_slots` pode quebrar se struct incompleto. *(inferência)*
2.  **Fixed-Point Formato**: Acumuladores `+0x0e`/`+0x3a` são `short` (16-bit). Passos `dx/dy` extraídos são 6-bit signed (-32..31). Soma direta em `short` assume **formato 8.8 implícito** ou unidades de 1/256 tile. **Risco**: Overflow se caminho longo (>1000 passos). Verificar se jogo reseta accumulators em tile boundary. *(inferência)*
3.  **VTable Offsets**: Baseados em desassembly bruto (`+0x14`, `+0x38`, etc). **Risco**: Compilador MSVC pode ter `this` adjustment (multiple inheritance) ou `vtordisp`. Assumimos single inheritance, `this` puro. *(inferência)*
4.  **`DAT_0044958c` vs `this`**: Em `sub_00425580`, `this` é passado como argumento (provavelmente `GameContext*`), mas `DAT_0044958c` é usado para pegar `entity_slots`. Em `sub_00425b40`, `this` é usado para `path_buffers` (`+0x24`) e