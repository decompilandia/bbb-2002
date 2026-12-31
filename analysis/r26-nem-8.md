# Análise de Implementação FSM - BBB 2002 (DirectDraw 2D)

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
|----------|---------------|-------|
| `00423a20` | `ProcessFsmUpdate` | Loop principal de update da FSM: itera slots ativos, processa transições (`FUN_00422970`), executa `OnUpdate` (vtable+0), trata falhas chamando `OnExit` (vtable+8) e `OnEnter` (vtable+4) do próximo estado. |
| `00423b10` | `SlotHelperA` | Itera slots chamando vtable+0xC (provavelmente `OnRender` ou `OnDraw`). |
| `00423b50` | `SlotHelperB` | Chama `FUN_00427230` (global) e itera slots chamando vtable+0x10 (provavelmente `OnInput` ou `OnEvent`). |
| `00423b90` | `SlotHelperC` | Registra ponteiro em array secundário (`offset 0x44`) se slot livre; retorna bool. |
| `00423bc0` | `HandleFsmMessage` | Dispatch de mensagens: aloca slot (param_2=0) ou roteia para slot existente; validações, logging via `FUN_00429e30`, vincula vtable, seta flags, notifica `DAT_00449598` (gerenciador de cenas?) e `FUN_00426e90`. |
| `00423cf0` | `FreeSlot` | Libera slot: chama `FUN_00422840` (cleanup), log, zera entrada no array `0x40`, decrementa contador `0x48`. |
| `00423d40` | `SlotHelperD` | Shutdown: itera slots chamando vtable+4 (`OnEnter`?) e vtable+8 (`OnExit`?) com stack local, depois `FreeSlot` em todos. |
| `00423dd0` | `DestroyFsmArrays` | Libera arrays `0x40`, `0x44`, `0x28` via `FUN_00429a40` (free tracked), zera ponteiros e contador. |
| `00423ec0` | `InitFsmSlot` | Inicializa struct de slot (vtable `PTR_FUN_00442464`, ID, flags, ponteiro de dados de `DAT_0044958c`). |
| `00423f10` | `IsSlotActive` | Verifica flag `0xE == 1` se `param_1[0] == 1`. |
| `00423f30` | `Noop` | Placeholder vazio. |
| `00423f40` | `ActivateSlot` | Ativa slot (`0xE=1`, flag bit 2), notifica `DAT_00449598`+0x48 e `FUN_00426f40` se bit 2 não setado. |

---

## 2. Estruturas/Globais com Offsets Observados

### `FsmManager` (this em `ProcessFsmUpdate`, `HandleFsmMessage`, etc.)
| Offset | Tipo | Significado |
|--------|------|-------------|
| `+0x00` | `void**` | VTable do manager (aponta para `PTR_FUN_00442464` em `InitFsmSlot`? **Inferência**: este offset é do *slot*, não do manager). |
| `+0x28` | `void*` | Contexto compartilhado passado para callbacks (provavelmente `GameContext*` ou `SceneContext*`). |
| `+0x38` | `uint32_t` | Capacidade total de slots (`max_slots`). |
| `+0x3C` | `uint32_t` | Capacidade do array secundário (`0x44`). |
| `+0x40` | `uint32_t*` | Array de ponteiros para `FsmSlot*` (tamanho `max_slots+1`, índice 1-based). |
| `+0x44` | `uint32_t*` | Array auxiliar de ponteiros (tamanho `max_slots_aux+1`), usado por `SlotHelperC`. |
| `+0x48` | `int32_t` | Contador de slots ativos (`active_count`). |

### `FsmSlot` (elementos do array `0x40`)
| Offset | Tipo | Significado |
|--------|------|-------------|
| `+0x00` | `void**` | VTable do estado (funções virtuais). |
| `+0x04` | `void*` | Dados específicos do estado (vem de `DAT_0044958c[slot_id]`). |
| `+0x08` | `uint16_t` | Slot ID (`param_1` de `InitFsmSlot`). |
| `+0x0A` | `uint16_t` | Índice no array manager (setado em `HandleFsmMessage`). |
| `+0x0C` | `uint16_t` | Desconhecido (zero init). |
| `+0x0E` | `uint16_t` | Flag `active` (1 = ativo). |
| `+0x10` | `uint16_t` | Desconhecido (zero init). |
| `+0x12` | `uint8_t` | Flags: bit 0 (0x01) = ?; bit 1 (0x02) = ?; bit 2 (0x04) = `activated`; bit 3 (0x08) = ?. |

### VTable do Estado (`FsmStateVTable`) - offsets chamados
| Offset | Função | Assinatura Inferida |
|--------|--------|---------------------|
| `+0x00` | `OnUpdate` | `int (__fastcall*)(void* ctx, void* slot_ctx)` |
| `+0x04` | `OnEnter` | `void (__fastcall*)(void* ctx, void* slot_ctx)` |
| `+0x08` | `OnExit` | `void (__fastcall*)(void* ctx, void* slot_ctx)` |
| `+0x0C` | `OnRender` | `void (__fastcall*)(void* slot_ctx)` (SlotHelperA) |
| `+0x10` | `OnInput` | `void (__fastcall*)(void* slot_ctx)` (SlotHelperB) |

### Globais Referenciados
| Símbolo | Endereço | Papel Provável |
|---------|----------|----------------|
| `DAT_0044958c` | `0x0044958c` | Array global de dados por slot ID (`void**`). |
| `DAT_00449598` | `0x00449598` | Gerenciador de cenas/janelas (vtable com `+0x44`, `+0x48`). |
| `DAT_004495b8` | `0x004495b8` | Contexto global de input/sistema (passado para `FUN_00427230`, `FUN_00426e90`, `FUN_00426f40`). |
| `DAT_00449350` | `0x00449350` | Heap/Allocator tracker para `FUN_00429a40` (free). |
| `DAT_004495d0` | `0x004495d0` | Logger/Assert context para `FUN_00429e30`. |
| `PTR_FUN_00442464` | `0x00442464` | VTable base do `FsmSlot` (setado em `InitFsmSlot`). |
| `s_E__WORK_VSS_Game_Components_fsm__00444a2c` | `0x00444a2c` | String de caminho fonte para logs/asserts. |

### Funções Externas (assinaturas inferidas)
| Endereço | Nome | Assinatura |
|----------|------|------------|
| `00422970` | `Fsm_FindTransition` | `int __fastcall(FsmManager*, ushort, byte*, ushort*)` |
| `00422840` | `Fsm_SlotCleanup` | `void __fastcall(FsmManager*, ushort)` |
| `00423980` | `Fsm_ResolveNextState` | `int __fastcall(FsmManager*, ushort, byte*, ushort*)` |
| `00427230` | `Sys_PreInput` | `void __cdecl(void* sys_ctx)` |
| `00426e90` | `Scene_OnStateEnter` | `int __cdecl(void* sys_ctx, ushort slot_idx)` |
| `00426f40` | `Scene_ActivateSlot` | `void __cdecl(void* sys_ctx, ushort slot_idx)` |
| `00429a40` | `Mem_TrackedFree` | `void __cdecl(void* heap, void* ptr, char* file, int line)` |
| `00429e30` | `Log_AssertFail` | `uint __cdecl(void* logger, char* file, int line, int code, ...)` |

---

## 3. Mapeamento para Módulos `src/`

| Função | Módulo Alvo | O que Falta / Ação Necessária |
|--------|-------------|-------------------------------|
| `ProcessFsmUpdate` | `fsm/fsm_manager.c` | Implementar loop principal; integrar `Fsm_FindTransition`, `Fsm_ResolveNextState`; expor `FsmManager_Update`. |
| `SlotHelperA` | `fsm/fsm_manager.c` | Renomear `FsmManager_Render`; iterar slots ativos chamando `vtable->render`. |
| `SlotHelperB` | `fsm/fsm_manager.c` | Renomear `FsmManager_Input`; chamar `Sys_PreInput` global antes. |
| `SlotHelperC` | `fsm/fsm_manager.c` | Função interna `FsmManager_RegisterAuxSlot`; array `aux_slots`. |
| `HandleFsmMessage` | `fsm/fsm_manager.c` | **Core**: `FsmManager_SendMessage(msg_id, param)`; alocação de slot (index 1-based), validação, logging, binding vtable, notificação `SceneManager`. |
| `FreeSlot` | `fsm/fsm_manager.c` | `FsmManager_FreeSlot(idx)`; cleanup, free tracked, decremento contador. |
| `SlotHelperD` | `fsm/fsm_manager.c` | `FsmManager_Shutdown`; chamar `OnEnter`/`OnExit` com contexto de stack (estranho), depois `FreeSlot` all. |
| `DestroyFsmArrays` | `fsm/fsm_manager.c` | `FsmManager_Destroy`; liberar 3 arrays tracked, zerar struct. |
| `InitFsmSlot` | `fsm/fsm_slot.c` | `FsmSlot_Init(slot, id)`; set vtable `g_FsmSlotVTable`, copiar `g_SlotDataTable[id]` para `slot->data`. |
| `IsSlotActive` | `fsm/fsm_slot.c` | `FsmSlot_IsActive(slot, flag_ptr)`; checar `slot->active == 1` se `*flag == 1`. |
| `ActivateSlot` | `fsm/fsm_slot.c` | `FsmSlot_Activate(slot, flag_ptr)`; set `active=1`, flag bit2, notificar `SceneManager` se não ativo. |
| `Noop` | `fsm/fsm_state.c` | Placeholder para vtable default. |
| `Fsm_FindTransition` (`00422970`) | `fsm/fsm_transition.c` | **Falta**: lógica de transição baseada em `byte* ctx` e `ushort* out_next_idx`. |
| `Fsm_ResolveNextState` (`00423980`) | `fsm/fsm_transition.c` | **Falta**: resolução de próximo estado após falha de `OnUpdate`. |
| `Fsm_SlotCleanup` (`00422840`) | `fsm/fsm_slot.c` | **Falta**: cleanup específico do slot antes do free. |
| `Scene_OnStateEnter` (`00426e90`) | `scene/scene_manager.c` | **Falta**: hook de cena ao entrar estado. |
| `Scene_ActivateSlot` (`00426f40`) | `scene/scene_manager.c` | **Falta**: ativação visual/lógica de slot na cena. |
| `Sys_PreInput` (`00427230`) | `input/input_system.c` | **Falta**: preparação de input global por frame. |

**Globais a definir em `fsm/fsm_globals.h`**:
- `FsmSlotData* g_SlotDataTable` (`DAT_0044958c`)
- `SceneManager* g_SceneManager` (`DAT_00449598`)
- `InputSystem* g_InputSystem` (`DAT_004495b8`)
- `MemHeap* g_FsmHeap` (`DAT_00449350`)
- `Logger* g_FsmLogger` (`DAT_004495d0`)
- `FsmSlotVTable g_FsmSlotBaseVTable` (`PTR_FUN_00442464`)

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integrar)

```c
// fsm/fsm_types.h
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct FsmSlot FsmSlot;
typedef struct FsmManager FsmManager;
typedef struct FsmStateVTable FsmStateVTable;
typedef struct SceneManager SceneManager;
typedef struct InputSystem InputSystem;
typedef struct MemHeap MemHeap;
typedef struct Logger Logger;

struct FsmStateVTable {
    int  (__fastcall *OnUpdate)(void* mgr_ctx, void* slot_ctx); // +0x00
    void (__fastcall *OnEnter)(void* mgr_ctx, void* slot_ctx); // +0x04
    void (__fastcall *OnExit) (void* mgr_ctx, void* slot_ctx); // +0x08
    void (__fastcall *OnRender)(void* slot_ctx);               // +0x0C
    void (__fastcall *OnInput) (void* slot_ctx);               // +0x10
};

struct FsmSlot {
    const FsmStateVTable* vtable;  // +0x00
    void*                 data;    // +0x04 (estado-específico)
    uint16_t              id;      // +0x08 (slot ID)
    uint16_t              index;   // +0x0A (índice no manager 1-based)
    uint16_t              unk_c;   // +0x0C
    uint16_t              active;  // +0x0E (0/1)
    uint16_t              unk_10;  // +0x10
    uint8_t               flags;   // +0x12 bit0=?, bit1=?, bit2=activated, bit3=?
};

struct FsmManager {
    void*           mgr_ctx;        // +0x28 (contexto passado para callbacks)
    uint32_t        max_slots;      // +0x38
    uint32_t        max_aux_slots;  // +0x3C
    FsmSlot**       slots;          // +0x40 [max_slots+1], 1-based
    FsmSlot**       aux_slots;      // +0x44 [max_aux_slots+1], 1-based
    int32_t         active_count;   // +0x48
};

// Globais (definir em fsm/fsm_globals.c)
extern FsmSlotData*       g_SlotDataTable;      // DAT_0044958c
extern SceneManager*      g_SceneManager;       // DAT_00449598
extern InputSystem*       g_InputSystem;        // DAT_004495b8
extern MemHeap*           g_FsmHeap;            // DAT_00449350
extern Logger*            g_FsmLogger;          // DAT_004495d0
extern FsmStateVTable     g_FsmSlotBaseVTable;  // PTR_FUN_00442464

// Forward declarations (implementar nos respectivos módulos)
int  Fsm_FindTransition(FsmManager* mgr, uint16_t slot_idx, uint8_t* ctx, uint16_t* out_next_idx);
int  Fsm_ResolveNextState(FsmManager* mgr, uint16_t slot_idx, uint8_t* ctx, uint16_t* out_next_idx);
void Fsm_SlotCleanup(FsmManager* mgr, uint16_t slot_idx);
void Sys_PreInput(InputSystem* sys);
int  Scene_OnStateEnter(SceneManager* mgr, InputSystem* sys, uint16_t slot_idx);
void Scene_ActivateSlot(SceneManager* mgr, InputSystem* sys, uint16_t slot_idx);
void Mem_TrackedFree(MemHeap* heap, void* ptr, const char* file, int line);
uint32_t Log_AssertFail(Logger* log, const char* file, int line, int code, ...);

// fsm/fsm_slot.c
void FsmSlot_Init(FsmSlot* slot, uint16_t id) {
    slot->vtable = &g_FsmSlotBaseVTable;
    slot->id = id;
    slot->index = 0;
    slot->unk_c = 0;
    slot->active = 0;
    slot->unk_10 = 0;
    slot->data = g_SlotDataTable[id]; // (inferência: DAT_0044958c é array de void*)
    slot->flags &= ~0x08; // limpa bit 3
    slot->flags |= 0x07;  // seta bits 0,1,2 (inferência: init flags)
}

bool FsmSlot_IsActive(const FsmSlot* slot, const char* flag) {
    if (*flag != 1) return true;
    return slot->active == 1;
}

void FsmSlot_Activate(FsmSlot* slot, char* flag) {
    if (*flag != 1) return;
    if ((slot->flags & 0x04) == 0) {
        // SceneManager vtable +0x48
        g_SceneManager->vtable->OnSlotActivate(g_SceneManager, slot->index);
        Scene_ActivateSlot(g_SceneManager, g_InputSystem, slot->index);
    }
    slot->active = 1;
    slot->flags = (slot->flags & ~0x03) | 0x04; // limpa bit0,1; seta bit2
}

// fsm/fsm_manager.c
void FsmManager_Update(FsmManager* mgr) {
    if (mgr->max_slots <= 1) return;
    for (uint16_t idx = 1; idx < mgr->max_slots; ++idx) {
        FsmSlot* slot = mgr->slots[idx];
        if (!slot || (slot->flags & 0x01) == 0) continue; // bit0 = processável?

        uint16_t next_idx = idx;
        uint8_t* ctx = (uint8_t*)mgr->mgr_ctx; // (inferência: param_1+0x28 é mgr_ctx)

        // Loop de transições internas
        while (Fsm_FindTransition(mgr, idx, ctx, &next_idx)) {
            int ret = slot->vtable->OnUpdate(mgr->mgr_ctx, slot->data);
            if (ret == 0) {
                slot->vtable->OnExit(mgr->mgr_ctx, slot->data);
            }
            // next_idx já atualizado por FindTransition
            slot = mgr->slots[next_idx];
            if (!slot) break; // segurança
        }

        // Resolução de próximo estado (pós-transições)
        if (Fsm_ResolveNextState(mgr, idx, ctx, &next_idx)) {
            int ret = slot->vtable->OnUpdate(mgr->mgr_ctx, slot->data);
            if (ret == 0) {
                slot->vtable->OnEnter(mgr->mgr_ctx, slot->data);
                slot->vtable->OnExit(mgr->mgr_ctx, slot->data); // (inferência: chamada dupla no original)
            }
        }
    }
}

void FsmManager_Render(FsmManager* mgr) {
    if (mgr->max_slots <= 1) return;
    for (uint16_t idx = 1; idx < mgr->max_slots; ++idx) {
        FsmSlot* slot = mgr->slots[idx];
        if (slot) slot->vtable->OnRender(slot->data);
    }
}

void FsmManager_Input(FsmManager* mgr) {
    Sys_PreInput(g_InputSystem);
    if (mgr->max_slots <= 1) return;
    for (uint16_t idx = 1; idx < mgr->max_slots; ++idx) {
        FsmSlot* slot = mgr->slots[idx];
        if (slot) slot->vtable->OnInput(slot->data);
    }
}

bool FsmManager_RegisterAuxSlot(FsmManager* mgr, void* ptr, uint16_t aux_idx) {
    aux_idx &= 0xFFFF;
    FsmSlot** target = &mgr->aux_slots[aux_idx];
    if (*target) return false;
    *target = (FsmSlot*)ptr;
    return true;
}

// HandleFsmMessage -> FsmManager_SendMessage
// param_1 = msg_id (ou ponteiro para struct msg com id em +8)
// param_2 = slot_idx (0 = alocar novo)
// param_3 = flags (bit0)
uint16_t FsmManager_SendMessage(FsmManager* mgr, int msg_id, uint16_t slot_idx, int flags) {
    // Alocação de novo slot (slot_idx == 0)
    if (slot_idx == 0) {
        slot_idx = 1;
        if (mgr->max_slots > 1) {
            for (uint16_t i = 1; i < mgr->max_slots; ++i) {
                if (mgr->slots[i] == 0) break;
                slot_idx++;
            }
        }
        if (slot_idx == mgr->max_slots) {
            Log_AssertFail(g_FsmLogger, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x377, 0xC351, 0);
            return 0;
        }
    }
    // Slot já ocupado
    else if (mgr->slots[slot_idx] != 0) {
        Log_AssertFail(g_FsmLogger, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x36F, 50000, slot_idx);
        return 0;
    }

    // Validação de msg_id (ushort em param_1+8)
    uint16_t msg_type = *(uint16_t*)((char*)&msg_id + 8); // (inferência: param_1 é struct)
    if (mgr->aux_slots[msg_type] == 0) {
        Log_AssertFail(g_FsmLogger, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x37C, 0xC352, msg_type);
        return 0;
    }

    // Binding
    FsmSlot* slot = mgr->aux_slots[msg_type];
    mgr->slots[slot_idx] = slot;
    slot->index = slot_idx;
    slot->flags = (slot->flags & ~0xFB) | ((flags & 1) << 2); // seta bit2 se flags&1
    mgr->active_count++;

    if (flags == 0) {
        g_SceneManager->vtable->OnStateEnter(g_SceneManager, slot_idx); // +0x44
        flags = Scene_OnStateEnter(g_SceneManager, g_InputSystem, slot_idx);
    }
    return (uint16_t)flags | (slot_idx << 16); // retorno CONCAT22
}

void FsmManager_FreeSlot(FsmManager* mgr, uint16_t slot_idx) {
    Fsm_SlotCleanup(mgr, slot_idx);
    FsmSlot* slot = mgr->slots[slot_idx];
    Mem_TrackedFree(g_FsmHeap, slot, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x394);
    mgr->slots[slot_idx] = NULL;
    mgr->active_count--;
}

void FsmManager_Shutdown(FsmManager* mgr) {
    if (mgr->max_slots <= 1) return;
    // Primeira passada: OnEnter/OnExit com contexto de stack (estranho, replicado)
    uint8_t dummy_ctx = 0;
    for (uint16_t idx = 1; idx < mgr->max_slots; ++idx) {
        FsmSlot* slot = mgr->slots[idx];
        if (slot) {
            slot->vtable->OnEnter(&dummy_ctx, slot->data); // +4
            slot->vtable->OnExit(&dummy_ctx, slot->data);  // +8 (stack0xfffffff7)
        }
    }
    // Segunda passada: FreeSlot real
    for (uint16_t idx = 1; idx < mgr->max_slots; ++idx) {
        if (mgr->slots[idx]) FsmManager_FreeSlot(mgr, idx);
    }
}

void FsmManager_Destroy(FsmManager* mgr, bool full_cleanup) {
    if (mgr->slots) {
        if (full_cleanup && mgr->max_slots > 1) {
            for (uint16_t i = 1; i < mgr->max_slots; ++i) {
                if (mgr->slots[i]) Mem_TrackedFree(g_FsmHeap, mgr->slots[i], "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x3C0);
            }
        }
        Mem_TrackedFree(g_FsmHeap, mgr->slots, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x3C2);
    }
    if (mgr->aux_slots) {
        if (full_cleanup && mgr->max_aux_slots > 1) {
            for (uint16_t i = 1; i < mgr->max_aux_slots; ++i) {
                if (mgr->aux_slots[i]) Mem_TrackedFree(g_FsmHeap, mgr->aux_slots[i], "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x3CC);
            }
        }
        Mem_TrackedFree(g_FsmHeap, mgr->aux_slots, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x3CF);
    }
    if (mgr->mgr_ctx) {
        Mem_TrackedFree(g_FsmHeap, mgr->mgr_ctx, "E:\\WORK\\VSS\\Game\\Components\\fsm.cpp", 0x3D2);
    }
    mgr->slots = NULL;
    mgr->aux_slots = NULL;
    mgr->mgr_ctx = NULL;
    mgr->active_count = 0;
}
```

---

## 5. Riscos e Inferências

| Item | Risco/Inferência | Impacto |
|------|------------------|---------|
| `param_1 + 8` em `HandleFsmMessage` | **Inferência**: `param_1` é ponteiro para struct `FsmMessage { int unk; uint16_t type; }`. Offset `+8` acessa `type`. | Se errado, validação de `aux_slots` falha. |
| `mgr->mgr_ctx` como `byte*` | **Inferência**: `*(byte**)((int)param_1 + 0x28)` passado para `FindTransition`/`ResolveNextState`. Assumido como `mgr->mgr_ctx`. | Contexto de transição incorreto quebra lógica de mudança de estado. |
| `slot->flags` bitmask | **Inferência**: bit0 (0x01) = "processável", bit1 (0x02) = ?, bit2 (0x04) = "ativado", bit3 (0x08) = ?. `Init` seta 0x07, `Activate` seta bit2 e limpa bit0/1. | Lógica de `ProcessFsmUpdate` checa `bit0`; se semântica diferente, slots não processam. |
| `OnEnter`/`OnExit` com `&local_1` / `&stack0xfffffff7` | **Inferência**: `SlotHelperD` passa endereço de variável local (`undefined1 local_1`) como `ctx` para vtable+4 e vtable+8. **Muito suspeito**. Provavelmente bug do decompilador ou calling convention `__fastcall` usando `ECX/EDX` e stack residual. | Replicar isso é perigoso. Recomendado: passar `mgr->mgr_ctx` ou `NULL` no `Shutdown`. |
| `Fsm_FindTransition` / `Fsm_ResolveNextState` | **Falta implementação**: Lógica de transição baseada em `byte* ctx` e retorno de `next_idx`. São o coração da FSM. | Sem elas, `ProcessFsmUpdate` não muda estados. |
| `DAT_0044958c` (SlotDataTable) | **Inferência**: Array global indexado por `slot->id` retornando `void*` para `slot->data`. | Inicialização de estados dependente de dados externos. |
| `SceneManager` vtable offsets `+0x44`, `+0x48` | **Inferência**: `OnStateEnter` e `OnSlotActivate`. Nomes baseados em uso. | Integração com `scene/` requer vtable compatível. |
| `FUN_00429e30` (Log_AssertFail) | **Inferência**: Retorna `uint`, mas valor ignorado exceto em `HandleFsmMessage` (retorno imediato). Provavelmente aborta ou loga erro crítico. | Tratamento de erro: em falha de assert, FSM retorna 0 (falha). |
| Indexação 1-based | **Confirmado**: Loops iniciam em `uVar2=1`, `uVar3=1`, arrays alocados `max_slots+1`. | **Crítico**: Manter 1-based em todo código C; `slot[0]` nunca usado. |
| `unaff_ESI` em `ProcessFsmUpdate` | **Artefato Ghidra**: Registrador não inicializado na função, passado para `OnExit` na 2ª chamada. Provavelmente lixo de stack/reg. | **Não replicar**. Segunda chamada a `OnExit` no pseudocódigo original parece bug de decompilação (chamada duplicada). Corrigido no C limpo para chamar `OnEnter` depois `OnExit` se `ResolveNextState` falha? Original chama `OnExit` duas vezes. Mantive `OnEnter`+`OnExit` no C limpo como correção lógica. |

---

**Nota Final**: O código original tem indícios de *compilação otimizada* (registradores `ESI/EDI` preservados, loops `do-while` 1-based, passing de `ECX`/`EDX` para `__fastcall`). A estrutura `FsmManager` é o *core* do sistema de cenas/estados. Prioridade de implementação: `FsmManager_Update`, `FsmManager_SendMessage`, `Fsm_FindTransition`, `Fsm_ResolveNextState`.