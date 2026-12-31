# Análise Técnica: Subsistema FSM & Pool (BBB 2002)

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
|----------|---------------|-------|
| `004228b0` | `Pool_GetBlock` | Aloca bloco do pool *free-list* (+0x10), copia payload, move para *recycled-list* (+0x20). Retorna 1 se ok. |
| `00422970` | `Pool_FreeBlock` | Remove bloco da *used-list* (+0x18), copia payload p/ saída, move p/ *recycled-list* (+0x20). Retorna 1 se ok. |
| `00422a20` | `Pool_IsBlockLocked` | Verifica flag 0x80 no 1º byte do payload do bloco na *free-list* (+0x10). |
| `00422a60` | `Component_FreeTwoAllocs` | Libera 2 buffers rastreados (debug `FUN_00429a40`) e zera 10 campos da struct. |
| `00422ac0` | `Object_InitVtable` | Seta vtable `PTR_LAB_00442404` e zera campos finais (índices 0x8001, 0x8002, 0x8003, 0x8005, 0x8006). |
| `00423730` | `FsmComponent_Destroy` | Libera 2 allocs grandes (offsets 0x20004, 0x20008) via debug allocator; zera 5 campos FSM. |
| `004237a0` | `FsmComponent_Init` | Chama `FUN_004226d0` (pool init base), zera 4 campos de bookkeeping FSM (slots, contadores). |
| `004237c0` | `FsmComponent_LoadData` | Alloca 3 arrays (slots handlers, slots data, state pool), zera, chama `FUN_004226f0` (pool init payload), copia 5 params de config. |
| `004238a0` | `Fsm_ProcessEvent` | Executa handler do slot; se handler retorna erro -> falha. Se próximo estado existe -> `ResetStateSlot`. Se estado atual < max -> `FUN_004227b0` (alloc next state), incrementa contador. |
| `00423940` | `Fsm_ResetStateSlot` | Chama `FUN_00422840` (pool free bloco do slot), zera contador de estado do slot. |
| `00423980` | `Fsm_UpdateSlotState` | Se slot tem estado pendente (>0), chama `Pool_GetBlock` c/ flag de lock do slot; decrementa contador. |
| `004239e0` | `Fsm_SlotHelperSmall` | Retorna lock state do bloco se slot ativo E flag 0x1 no slot; senão 0. |

---

## 2. Estruturas / Globais com Offsets Observados

### `PoolManager` (embutido em `FsmComponent` no offset 0)
| Offset | Tipo | Nome | Uso |
|--------|------|------|-----|
| +0x00 | `PoolBlockHeader*` | `blocks` | Array de headers (8 bytes cada: `short id`, `ushort size`, `int next`). |
| +0x04 | `uint8_t*` | `payload_base` | Base do pool de payloads contíguos. |
| +0x08 | `int` | `payload_stride` | Tamanho fixo de cada payload (bytes). |
| +0x10 | `int` | `free_list_head` | Índice cabeça da lista *free/locked* (busca em `GetBlock`, `IsLocked`). |
| +0x14 | `int` | `free_list_tail` | Índice cauda da *free-list*. |
| +0x18 | `int` | `used_list_head` | Índice cabeça da lista *used/active* (busca em `FreeBlock`). |
| +0x1c | `int` | `used_list_tail` | Índice cauda da *used-list*. |
| +0x20 | `int` | `recycled_list_head` | Índice cabeça da lista *recycled* (para onde `GetBlock`/`FreeBlock` movem nós). |
| +0x24 | `int` | `used_count` | Contador de blocos na *used-list* (decrementado em Get/Free). |

### `FsmComponent` (this das funções 00423730+)
| Offset | Tipo | Nome | Notas |
|--------|------|------|-------|
| +0x00 | `PoolManager` | `pool` | Embedded pool manager (ver acima). |
| +0x28 | `void**` | `state_pool` | Array de ponteiros p/ payloads de estado (alloc `param_1[0]` bytes). |
| +0x2c | `uint32_t[5]` | `config` | Cópia de `param_1[0..4]`: [0]=total_blocks, [1]=?, [2]=max_states, [3]=slot_handlers_count, [4]=slot_data_count. |
| +0x40 | `SlotHandler**` | `slot_handlers` | Array size `config[3]`. Cada entry aponta para `SlotInfo`. |
| +0x44 | `void**` | `slot_data` | Array size `config[4]`. Dados extras por slot. |

### `SlotInfo` (pointado por `slot_handlers[i]`)
| Offset | Tipo | Nome |
|--------|------|------|
| +0x00 | `int (*handler)(uint8_t*, uint32_t)` | `func` |
| +0x0c | `int16_t` | `state_counter` |
| +0x12 | `uint8_t` | `flags` (bit 0: auto-lock?, bit 1: lock-on-get?) |

### Globals / Debug Allocator
- `DAT_00449350`: Contexto do allocator debug (passado p/ `FUN_00429480`/`FUN_00429a40`).
- `s_E__WORK_VSS_Game_Components_fsm__00444a2c`: String de arquivo/linha para debug alloc.
- `PTR_LAB_00442404`: VTable base de `FsmComponent` (ou `GameObject` base).

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Módulo | Funções / Structs | O que Falta (Stubs) |
|--------|-------------------|---------------------|
| **fsm/pool.c** | `Pool_GetBlock`, `Pool_FreeBlock`, `Pool_IsBlockLocked`, `Pool_InitBase` (`FUN_004226d0`), `Pool_InitPayload` (`FUN_00423dd0`), `Pool_AllocBlocks` (`FUN_004226f0`), `Pool_AllocNextState` (`FUN_004227b0`), `Pool_FreeSlotBlock` (`FUN_00422840`) | **Todas as 7 funções acima** — só assinaturas conhecidas. Precisam implementar lógica de listas ligadas (free/used/recycled), alloc de `blocks` + `payload_base`, stride, contadores. |
| **fsm/component.c** | `FsmComponent_Init`, `FsmComponent_LoadData`, `FsmComponent_Destroy`, `Fsm_ProcessEvent`, `Fsm_ResetStateSlot`, `Fsm_UpdateSlotState`, `Fsm_SlotHelperSmall` | Implementação pronta (pseudocódigo abaixo). Precisa de `SlotInfo` struct def e integração com `pool.c`. |
| **object/base.c** | `Object_InitVtable`, `Component_FreeTwoAllocs` | `Object_InitVtable` ok. `Component_FreeTwoAllocs` usa `Mem_DebugFree` (ver `mem/debug.c`). |
| **mem/debug.c** | `Mem_DebugAlloc` (`FUN_00429480`), `Mem_DebugFree` (`FUN_00429a40`) | Wrappers `malloc`/`free` com rastreamento (file, line, tag). |
| **dat/fsm.c** | Loader de `param_1` (uint32_t[5]) do .DAT | Formato do blob FSM no disco; `FsmComponent_LoadData` espera ponteiro para 5 u32s. |

> **Nota**: `main/game/scene/menu/window/input/interf/needs/save/sound/graph/dat/iso/font/move` não tocados por este trecho.

---

## 4. Pseudocódigo C99 Limpo (Pronto p/ Integrar)

```c
/* ==== fsm/pool.h ==== */
#ifndef FSM_POOL_H
#define FSM_POOL_H
#include <stdint.h>
#include <stddef.h>

typedef struct PoolBlockHeader {
    int16_t id;
    uint16_t payload_size;
    int32_t next;          /* índice do próximo bloco (-1 = null) */
} PoolBlockHeader;

typedef struct PoolManager {
    PoolBlockHeader *blocks;      /* +0x00 */
    uint8_t *payload_base;        /* +0x04 */
    int32_t payload_stride;       /* +0x08 */
    int32_t free_list_head;       /* +0x10 */
    int32_t free_list_tail;       /* +0x14 */
    int32_t used_list_head;       /* +0x18 */
    int32_t used_list_tail;       /* +0x1c */
    int32_t recycled_list_head;   /* +0x20 */
    int32_t used_count;           /* +0x24 */
} PoolManager;

/* Inicializa listas (zera heads/tails/count). Chamado por FsmComponent_Init. */
void Pool_InitBase(PoolManager *pool);

/* Alloca arrays 'blocks' (count) e 'payload_base' (count * stride). Retorna 1 se ok. */
int Pool_InitPayload(PoolManager *pool, int32_t block_count, int32_t stride, void *debug_ctx, const char *file, int line);

/* Preenche pool com 'total_blocks' índices ligados na free-list. Retorna 1 se ok. */
int Pool_AllocBlocks(PoolManager *pool, int32_t total_blocks, int32_t param2, void *debug_ctx, const char *file, int line);

/* --- API pública --- */

/* Busca bloco 'id' na free-list (+0x10). Se achado e não locked (ou force=1):
 * copia payload p/ 'out_payload', retorna size em 'out_size', move nó p/ recycled-list (+0x20).
 * Retorna 1 se sucesso, 0 se não achado ou locked. */
int Pool_GetBlock(PoolManager *pool, int16_t id, uint8_t *out_payload, uint16_t *out_size, int force);

/* Busca bloco 'id' na used-list (+0x18). Se achado:
 * copia payload p/ 'out_payload', retorna size em 'out_size', move nó p/ recycled-list (+0x20).
 * Retorna 1 se sucesso, 0 se não achado. */
int Pool_FreeBlock(PoolManager *pool, int16_t id, uint8_t *out_payload, uint16_t *out_size);

/* Verifica flag 0x80 no 1º byte do payload do bloco 'id' na free-list. Retorna 1 se locked. */
int Pool_IsBlockLocked(PoolManager *pool, int16_t id);

/* Interno: aloca próximo estado para slot (move free->used?). Chamado por Fsm_ProcessEvent. */
int Pool_AllocNextState(PoolManager *pool, int16_t slot_id, uint32_t *payload_ptr, uint32_t param3);

/* Interno: libera bloco do slot (move used->recycled). Chamado por Fsm_ResetStateSlot. */
int Pool_FreeSlotBlock(PoolManager *pool, int16_t slot_id);

#endif
```

```c
/* ==== fsm/component.h ==== */
#ifndef FSM_COMPONENT_H
#define FSM_COMPONENT_H
#include <stdint.h>
#include "fsm/pool.h"

typedef int (*FsmHandler)(uint8_t *payload, uint32_t param3);

typedef struct SlotInfo {
    FsmHandler handler;       /* +0x00 */
    int32_t _pad[2];          /* +0x04, +0x08 */
    int16_t state_counter;    /* +0x0c */
    int16_t _pad2;            /* +0x0e */
    uint8_t flags;            /* +0x10: bit0=auto_lock, bit1=lock_on_get */
    uint8_t _pad3[3];
} SlotInfo;                   /* size >= 0x14 */

typedef struct FsmComponent {
    PoolManager pool;         /* +0x00  (size 0x28) */
    void *state_pool;         /* +0x28  (alloc'd array of ptrs) */
    uint32_t config[5];       /* +0x2c..0x3c: [0]=total_blocks, [1]=?, [2]=max_states, [3]=slot_h_count, [4]=slot_d_count */
    SlotInfo **slot_handlers; /* +0x40  (array[config[3]]) */
    void **slot_data;         /* +0x44  (array[config[4]]) */
    /* +0x48 onwards: vtable ptr at [0] if Object_InitVtable used */
} FsmComponent;

/* Inicializa base (pool + zera bookkeeping). */
FsmComponent *FsmComponent_Init(FsmComponent *c);

/* Carrega config (uint32_t[5]) e alloca estruturas. Retorna 1 se ok. */
int FsmComponent_LoadData(FsmComponent *c, const uint32_t *config);

/* Libera allocs grandes (state_pool, slot_handlers, slot_data) via debug alloc. */
void FsmComponent_Destroy(FsmComponent *c);

/* Processa evento no slot 'slot_id'. 'payload' é buffer de entrada/saída. Retorna 1 se avançou estado. */
int Fsm_ProcessEvent(FsmComponent *c, uint16_t slot_id, uint8_t *payload, uint32_t param3);

/* Reseta slot: libera bloco pool, zera state_counter. Retorna 1 se ok. */
int Fsm_ResetStateSlot(FsmComponent *c, uint16_t slot_id);

/* Atualiza slot: se state_counter>0, pega bloco do pool (respeita lock flag do slot).
 * Decrementa counter. Retorna 1 se pegou bloco. */
int Fsm_UpdateSlotState(FsmComponent *c, uint16_t slot_id, uint8_t *out_payload, uint16_t *out_size);

/* Helper: retorna lock state do bloco se slot ativo E flag auto-lock (bit0). */
int Fsm_SlotHelperSmall(FsmComponent *c, uint16_t slot_id);

#endif
```

```c
/* ==== fsm/component.c ==== */
#include "fsm/component.h"
#include "fsm/pool.h"
#include "mem/debug.h"   /* Mem_DebugAlloc, Mem_DebugFree */
#include <string.h>      /* memset */

extern void *g_debug_alloc_ctx;          /* DAT_00449350 */
extern const char *g_fsm_debug_file;     /* s_E__WORK_VSS_Game_Components_fsm__00444a2c */

FsmComponent *FsmComponent_Init(FsmComponent *c)
{
    Pool_InitBase(&c->pool);
    c->config[0] = c->config[1] = c->config[2] = 0;
    c->config[3] = c->config[4] = 0;
    c->slot_handlers = NULL;
    c->slot_data = NULL;
    c->state_pool = NULL;
    return c;
}

int FsmComponent_LoadData(FsmComponent *c, const uint32_t *cfg)
{
    Pool_InitPayload(&c->pool, 1, 0, g_debug_alloc_ctx, g_fsm_debug_file, 0x292); /* stride=0? inferido */

    c->slot_handlers = Mem_DebugAlloc(g_debug_alloc_ctx, cfg[3] * sizeof(void*),
                                      g_fsm_debug_file, 0x293);
    if (!c->slot_handlers) return 0;
    memset(c->slot_handlers, 0, cfg[3] * sizeof(void*));

    c->slot_data = Mem_DebugAlloc(g_debug_alloc_ctx, cfg[4] * sizeof(void*),
                                  g_fsm_debug_file, 0x294);
    if (!c->slot_data) return 0;
    memset(c->slot_data, 0, cfg[4] * sizeof(void*));

    if (!Pool_AllocBlocks(&c->pool, cfg[0], cfg[1], g_debug_alloc_ctx, g_fsm_debug_file, 0x295))
        return 0;

    for (int i = 0; i < 5; i++) c->config[i] = cfg[i];
    return 1;
}

void FsmComponent_Destroy(FsmComponent *c)
{
    if (c->state_pool)
        Mem_DebugFree(g_debug_alloc_ctx, c->state_pool, g_fsm_debug_file, 0x26c);
    if (c->slot_handlers)
        Mem_DebugFree(g_debug_alloc_ctx, c->slot_handlers, g_fsm_debug_file, 0x26e);
    c->state_pool = NULL;
    c->slot_handlers = NULL;
    c->slot_data = NULL;
    c->config[0] = c->config[1] = c->config[2] = 0;
    c->config[4] = c->config[5] = 0; /* offsets 0x20014, 0x20018 -> indices 0x8005, 0x8006 */
}

int Fsm_ProcessEvent(FsmComponent *c, uint16_t slot_id, uint8_t *payload, uint32_t param3)
{
    SlotInfo *slot = c->slot_handlers[slot_id];
    if (!slot) return 0;

    /* Executa handler atual */
    if (!(payload[0] & 0x80)) {                 /* se não locked global? */
        if (slot->handler(payload, param3) != 0)
            return 0;                           /* handler falhou */
        if (slot->state_counter != 0)
            Fsm_ResetStateSlot(c, slot_id);     /* reseta se handler sinalizou fim */
    }

    /* Avança estado se counter < max_states */
    if ((uint32_t)slot->state_counter < c->config[2]) {
        if (Pool_AllocNextState(&c->pool, slot_id, (uint32_t*)payload, param3)) {
            slot->state_counter++;
            return 1;
        }
    }
    return 0;
}

int Fsm_ResetStateSlot(FsmComponent *c, uint16_t slot_id)
{
    if (Pool_FreeSlotBlock(&c->pool, slot_id)) {
        c->slot_handlers[slot_id]->state_counter = 0;
        return 1;
    }
    return 0;
}

int Fsm_UpdateSlotState(FsmComponent *c, uint16_t slot_id, uint8_t *out_payload, uint16_t *out_size)
{
    SlotInfo *slot = c->slot_handlers[slot_id];
    if (!slot || slot->state_counter == 0) return 0;

    int force = (slot->flags >> 1) & 1;         /* bit1 = lock_on_get */
    if (Pool_GetBlock(&c->pool, slot_id, out_payload, out_size, force)) {
        slot->state_counter--;
        return 1;
    }
    return 0;
}

int Fsm_SlotHelperSmall(FsmComponent *c, uint16_t slot_id)
{
    SlotInfo *slot = c->slot_handlers[slot_id];
    if (slot && slot->state_counter != 0 && (slot->flags & 1)) { /* bit0 = auto_lock */
        return Pool_IsBlockLocked(&c->pool, slot_id);
    }
    return 0;
}
```

```c
/* ==== mem/debug.h ==== */
#ifndef MEM_DEBUG_H
#define MEM_DEBUG_H
#include <stddef.h>
void *Mem_DebugAlloc(void *ctx, size_t size, const char *file, int line);
void Mem_DebugFree(void *ctx, void *ptr, const char *file, int line);
#endif
```

```c
/* ==== object/base.c ==== */
#include "object/base.h"
#include "mem/debug.h"

extern void *g_debug_alloc_ctx;
extern const char *g_fsm_debug_file;

void Object_InitVtable(void *obj)
{
    *(void***)obj = &PTR_LAB_00442404;          /* vtable global */
    uint32_t *u = (uint32_t*)obj;
    u[0x8001] = u[0x8002] = u[0x8003] = 0;
    u[0x8005] = u[0x8006] = 0;
}

void Component_FreeTwoAllocs(uint32_t *c)
{
    if (c[0]) Mem_DebugFree(g_debug_alloc_ctx, (void*)c[0], g_fsm_debug_file, 0x10c);
    if (c[1]) Mem_DebugFree(g_debug_alloc_ctx, (void*)c[1], g_fsm_debug_file, 0x10e);
    c[0] = c[1] = c[2] = c[3] = c[4] = c[5] = c[8] = c[9] = 0;
}
```

---

## 5. Riscos & Inferências

| Item | Risco / Inferência |
|------|-------------------|
| `Pool_InitPayload` stride | Ghidra mostra `param_1[3] << 2` para `slot_handlers` (pointers) e `*param_1` para `state_pool` (bytes?). `Pool_InitPayload` chamado com `1` e stride implícito 0 — **(inferência)**: stride = `config[1]` ou fixo no DAT. |
| `Pool_AllocBlocks` param2 | Passado `cfg[1]` (desconhecido). Pode ser `payload_stride` ou flags. **(inferência)**. |
| `SlotInfo` layout | Offsets +0x0c (counter), +0x12 (flags) confirmados. Handler em +0x00. Tamanho total ≥ 0x14. **(inferência)** padding. |
| `Fsm_ProcessEvent` lock check | Testa `payload[0] & 0x80` **antes** de chamar handler. `payload` vem de fora (input event?). **(inferência)**: payload compartilhado com pool? |
| `Pool_GetBlock` param4 | `force = (slot->flags >> 1) & 1`. Se `force==0` e bloco locked (`payload[0]&0x80`), falha. **(inferência)**: bit1 do slot = "ignore lock". |
| `config[2]` = max_states | Usado em `ProcessEvent` como limite superior do `state_counter`. **(inferência)**. |
| `state_pool` (+0x28) | Allocado com `cfg[0]` bytes (não *count*). Depois não usado no trecho — **(inferência)**: buffer bruto para estados serializados. |
| `FUN_004226d0` / `FUN_00423dd0` | Chamadas em `Init`/`LoadData` antes de allocs. Provavelmente `Pool_InitBase` / `Pool_InitPayload`. Nomes dados no pseudocódigo. |
| Debug allocator | `FUN_00429480`/`FUN_00429a40` assumidos como `Mem_DebugAlloc/Free`. Contexto global `DAT_00449350`. **(inferência)**. |
| VTable `PTR_LAB_00442404` | Métodos virtuais desconhecidos (Update, Render, MsgProc?). **(risco)**: `Object_InitVtable` zera índices altos (0x8001+) — objeto grande (128KB+). |
| `FreeTwoAllocs` struct | Diferente de `FsmComponent` (offsets 0,1,2,3,4,5,8,9). Provavelmente componente simples (UI/Sprite). **(inferência)**. |
| Endian / Alinhamento | Código x86 little-endian. Structs `Packed` não necessárias mas `PoolBlockHeader` 8 bytes alinhado. |
| `param_3` em handlers | Passado direto de `Fsm_ProcessEvent` -> handler -> `Pool_AllocNextState`. Provavelmente `delta_time` ou `event_id`. **(inferência)**. |