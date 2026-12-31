# Relatório de Análise: BBB 2002 - Save/Object System (0x004215e0–0x00421d60)

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x004215e0` | `ObjMgr_AppendRecord` | Seleciona/substitui slot de objeto baseado em timestamp (LRU temporal). Retorna índice do slot. |
| `0x00421690` | `ObjMgr_FreeData` | Libera dois buffers de objetos (array principal + auxiliar?) e zera estado do manager. |
| `0x004216f0` | `Save_MakeFilename` | Formata path completo do save (`%s\\Savegame.sav`) e grava magic `0xABC00DEF` em `buf+0x100`. |
| `0x00421720` | `Save_Validate` | Verifica existência (`FindFirstFileA`) e magic do header (4 bytes) no disco. |
| `0x004217b0` | `Save_LoadGame` | **Carrega** save completo: header (0x88), estado global, blocos A/B, shorts, e itera agents (offsets 4..0x30) chamando `Agent_Load` (`FUN_00421da0`). |
| `0x00421900` | `Save_SaveGame` **(inferência: nome original `BBB_LoadGameState` está invertido)** | **Salva** jogo: escreve header (0x88), estado global, blocos A/B, shorts, itera agents chamando `Agent_Save` (`FUN_00422080`). Pós-save inicializa agents carregados (`FUN_00423940`). |
| `0x00421bc0` | `SaveBlkA_Read` | Lê bloco A (0x88 bytes: 0x34+0x34+0x1A+4) de `FILE*` para struct. |
| `0x00421c10` | `SaveBlkA_Write` | Escreve bloco A de struct para `FILE*`. |
| `0x00421c60` | `SaveBlkB_Read` | Lê bloco B (0x118 bytes: 0x80+0x34+0x34+0x34 @ offsets 0x14, 0x94, 0xC8, 0xFC) de `FILE*`. |
| `0x00421cc0` | `SaveBlkB_Write` | Escreve bloco B. |
| `0x00421d20` | `SaveShort_Read` | Lê `short` @ +0x44 e `int` @ +0x58. |
| `0x00421d60` | `SaveShort_Write` | Escreve `short` @ +0x44 e `int` @ +0x58. |

---

## 2. Estruturas/Globais com Offsets Observados

> **Convenção:** `g_` = global endereço fixo. `p_` = ponteiro global. Offsets relativos à base da struct.

| Símbolo / Endereço | Tipo Provável | Offsets Relevantes | Notas |
| :--- | :--- | :--- | :--- |
| `DAT_004495c0` | `GameContext*` | `+0x4B0` (`uint32_t time_threshold_ms`) | Usado em `ObjMgr_AppendRecord`. |
| `DAT_0044ba00` | `Timer*` | — | Passado a `Time_GetCurrent` (`FUN_0042b660`). |
| `DAT_004495ac` | `RNGState*` | — | Passado a `RNG_RandRange` (`FUN_004378e0`). |
| `DAT_00449350` | `MemHeap*` | — | Passado a `Mem_Free` (`FUN_00429a40`). |
| `DAT_004495bc` | `SaveBlockA*` | Ver `SaveBlockA` abaixo | Instância global do bloco A. |
| `DAT_0044958c` | `GameScene*` | `+0x40` → `AgentArray*` | Raiz para acesso a agents/objetos. |
| `DAT_004491c8` | `GlobalState` | `size=0x88` | Buffer temporário de load/save (header). |
| `DAT_0044befc` | `int16_t[11]` | — | Carregado de `Agent+0x54` (loop 0..0x2C step 4). |
| `DAT_0044bf30` | `int16_t[11]` | — | Carregado de `Agent+0x56`. |
| `DAT_0044bef8` | `SaveBlockA_Part` | `size=0x34` | Parte do bloco A (posição?).
| `DAT_0044bf2c` | `SaveBlockA_Part` | `size=0x34` | Parte do bloco A (target?). |
| `DAT_0044bf60` | `SaveBlockA_Part` | `size=0x34` | **Escrito** no Save (estado atual). |
| `DAT_0044bf94` | `SaveBlockA_Part` | `size=0x34` | **Escrito** no Save (estado alvo?). |
| `DAT_004491cc`..`DAT_0044924c` | `GameGlobals` | Múltiplos `uint32_t`/`uint16_t` | Estado persistente copiado do header (0x88 bytes). |

### Layouts de Struct (Inferidos)

```c
// Tamanho total: 0x88 (136) bytes
typedef struct SaveBlockA {
    uint8_t  data0[0x34];   // +0x00
    uint8_t  data1[0x34];   // +0x34
    uint8_t  data2[0x1A];   // +0x68
    uint32_t checksum;      // +0x84 (inferência: último dword)
} SaveBlockA;

// Base 'this' aponta para início do bloco B lógico.
// Offsets absolutos no arquivo/stream: +0x14, +0x94, +0xC8, +0xFC
// Tamanho lido: 0x80 + 0x34 + 0x34 + 0x34 = 0x118 (280) bytes
typedef struct SaveBlockB {
    uint8_t  pad[0x14];     // +0x00 (não lido/escrito aqui)
    uint8_t  section0[0x80];// +0x14
    uint8_t  section1[0x34];// +0x94
    uint8_t  section2[0x34];// +0xC8
    uint8_t  section3[0x34];// +0xFC
} SaveBlockB;

// Usado em Save_ReadShortInt/WriteShortInt
// 'this' aponta para base da struct do agent/objeto
typedef struct SaveShortInt {
    uint8_t  pad[0x44];     // +0x00
    uint16_t value_short;   // +0x44
    uint8_t  pad2[0x12];    // +0x46
    uint32_t value_int;     // +0x58
} SaveShortInt;

// Manager de Objetos (param_1 em ObjMgr_*)
// param_1[0] = ptr array principal
// param_1[1] = ptr array auxiliar (free list?)
// param_1[2] = count? (zerado no Free)
// param_1[3] = capacity_total? (usado como limite superior + 0xC)
typedef struct ObjManager {
    void*    main_array;      // +0x0
    void*    aux_array;       // +0x4
    uint32_t count;           // +0x8
    uint32_t capacity_plus_c; // +0xC (capacidade real = this - 0xC)
} ObjManager;
```

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Módulo `src/` | Funções Encaixadas | O que Falta / Implementar |
| :--- | :--- | :--- |
| **`save/save.c`** | `Save_MakeFilename`, `Save_Validate`, `Save_LoadGame`, `Save_SaveGame`, `SaveBlkA_Read/Write`, `SaveBlkB_Read/Write`, `SaveShort_Read/Write` | **Crítico:** Abstração `FileIO` (abrir/ler/escrever/fechar) sem `FILE*` exposto. Structs `SaveHeader` (magic, version, timestamp), `SaveBlockA`, `SaveBlockB` tipadas. Versionamento de save. CRC/Checksum no bloco A (`+0x84`). `Save_SaveGame` abre arquivo com mode `"rb"` no original (bug provável) — corrigir para `"wb"`/`"r+b"`. |
| **`object/obj_mgr.c`** | `ObjMgr_AppendRecord`, `ObjMgr_FreeData` | **Crítico:** Definição `ObjManager` e `ObjectRecord` (tamanho 0x10 bytes: `uint32_t timestamp_hi`, `uint32_t timestamp_lo`, `uint32_t data[2]`?). Lógica de `AppendRecord`: calcula `threshold = current_time - (global_threshold * 1e7)` (100ns units?). Busca slot com timestamp mais antigo que threshold. Se não acha, retorna índice aleatório? (`RNG_RandRange`). `FreeData` usa heap custom (`MemHeap_Free`). |
| **`game/game_state.c`** | Lógica de `Save_LoadGame` / `Save_SaveGame` que manipula `DAT_004491c8`, `DAT_0044befc`, `DAT_0044bf30`, `DAT_004491cc`... | **Alto:** Struct `GameState` (0x88 bytes) mapeada. Struct `AgentRuntimeState` (arrays `DAT_0044befc`/`bf30` = 11 shorts cada). Funções `GameState_ReadHeader`, `GameState_WriteHeader`, `GameState_ApplyLoaded`, `GameState_CaptureCurrent`. Ponteiros para `Agent` array via `GameScene->agent_array` (`DAT_0044958c+0x40`). |
| **`agent/agent.c`** | `FUN_00421da0` (Load), `FUN_00422080` (Save), `FUN_00423940` (PostLoadInit) | **Alto:** Interface `AgentVTable`: `+0x24` = `OnLoadComplete`/`Init`, `+0x7C` = `SetPositionTarget(x, y, flags)`. `Agent_Load(SaveShortInt* this, FileIO* f)`, `Agent_Save(SaveShortInt* this, FileIO* f)`. Loop em `Save_LoadGame` itera offsets `4, 8, ... 0x30` (12 agents?) no array `GameScene+0x40`. |
| **`dat/mem.c`** | `FUN_00429a40` (Free) | `MemHeap_Free(heap, ptr, debug_file, debug_line)`. |
| **`dat/time.c`** | `FUN_0042b660` (GetTime) | `Time_GetTicks64(timer, out_hi, out_lo)` ou `uint64_t Time_GetTicks(timer)`. Unidade: 100ns (FILETIME) ou ticks perf counter? `__allmul` sugere 64-bit math. |
| **`dat/rng.c`** | `FUN_004378e0` (RandRange) | `uint32_t RNG_RandRange(rng_state, max_exclusive)`. |
| **`dat/str.c`** | `FUN_004381e5` (Format) | `void Str_FormatPath(char* dst, const char* fmt, ...)` (provavelmente `sprintf`). |
| **`iso/fs.c`** | `FUN_00438ff5` (Open), `FUN_00438791` (Write), `FUN_00439008` (Read), `FUN_004388a8` (Close) | **Crítico:** Wrapper `FileIO` opaco. `File_Open(path, mode)`, `File_Read(ptr, size, count, f)`, `File_Write(ptr, size, count, f)`, `File_Close(f)`. Modos: `"rb"`, `"wb"`. |

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integrar)

```c
// ============================================================
// save/save_types.h
// ============================================================
#pragma once
#include <stdint.h>
#include <stdbool.h>

#define SAVE_MAGIC 0xABC00DEF
#define SAVE_FILENAME_FMT "%s\\Savegame.sav"
#define MAX_AGENTS 12 // Inferido: loop 4..0x30 step 4 = 12 iterações

// Forward declarations
typedef struct FileIO FileIO;
typedef struct MemHeap MemHeap;
typedef struct RNGState RNGState;
typedef struct Timer Timer;
typedef struct GameScene GameScene;
typedef struct Agent Agent;
typedef struct AgentVTable AgentVTable;

// --- Save Blocks ---
typedef struct SaveBlockA {
    uint8_t  unk0[0x34];
    uint8_t  unk1[0x34];
    uint8_t  unk2[0x1A];
    uint32_t checksum; // +0x84
} SaveBlockA;

typedef struct SaveBlockB {
    uint8_t  pad[0x14];
    uint8_t  sec0[0x80];
    uint8_t  sec1[0x34];
    uint8_t  sec2[0x34];
    uint8_t  sec3[0x34];
} SaveBlockB;

typedef struct SaveShortInt {
    uint8_t  pad[0x44];
    uint16_t val_short; // +0x44
    uint8_t  pad2[0x12];
    uint32_t val_int;   // +0x58
} SaveShortInt;

// --- Global State (0x88 bytes header + runtime) ---
typedef struct GameStateHeader {
    uint32_t magic; // SAVE_MAGIC
    uint8_t  data[0x84]; // Restante do header (DAT_004491c8)
} GameStateHeader;

// Runtime globals (espelhados em DAT_004491cc...)
typedef struct GameGlobals {
    uint32_t unk_cc, unk_d0, unk_d4;
    uint8_t  unk_d8;
    uint32_t unk_dc[2]; // unk_dc, unk_e0? (shorts copiados como int)
    uint32_t unk_e4, unk_e8;
    uint32_t unk_208, unk_20c, unk_210, unk_214, unk_218, unk_220, unk_224;
    uint32_t unk_24c;
    uint64_t save_timestamp; // DAT_004491f8/FC
    uint32_t unk_200, unk_204;
} GameGlobals;

// --- Object Manager ---
typedef struct ObjectRecord {
    uint32_t timestamp_lo; // +0x0
    uint32_t timestamp_hi; // +0x4
    uint32_t data[2];      // +0x8, +0xC (inferência: tamanho 0x10)
} ObjectRecord;

typedef struct ObjManager {
    ObjectRecord* records;     // +0x0 (param_1[0])
    ObjectRecord* free_list;   // +0x4 (param_1[1]) (inferência)
    uint32_t      count;       // +0x8 (param_1[2])
    uint32_t      cap_plus_c;  // +0xC (param_1[3]) -> capacity = cap_plus_c - 0xC
} ObjManager;

// ============================================================
// save/save_api.c
// ============================================================
#include "save_types.h"
#include "dat/fs.h"     // FileIO
#include "dat/mem.h"    // MemHeap
#include "dat/rng.h"    // RNGState
#include "dat/time.h"   // Timer
#include "game/game_state.h"
#include "agent/agent.h"
#include "object/obj_mgr.h"

// --- Helpers de Blocos ---
bool SaveBlkA_Read(SaveBlockA* blk, FileIO* f) {
    return File_Read(blk->unk0, 0x34, 1, f) &&
           File_Read(blk->unk1, 0x34, 1, f) &&
           File_Read(blk->unk2, 0x1A, 1, f) &&
           File_Read(&blk->checksum, 4, 1, f);
}

bool SaveBlkA_Write(const SaveBlockA* blk, FileIO* f) {
    return File_Write(blk->unk0, 0x34, 1, f) &&
           File_Write(blk->unk1, 0x34, 1, f) &&
           File_Write(blk->unk2, 0x1A, 1, f) &&
           File_Write(&blk->checksum, 4, 1, f);
}

bool SaveBlkB_Read(SaveBlockB* blk, FileIO* f) {
    // Seek implícito via offsets relativos no original? 
    // Original lê sequencialmente mas em offsets fixos da struct.
    // Assumindo File_Read avança cursor. Struct tem pad[0x14] no início.
    // No original: Read(this+0x14, 0x80), Read(this+0x94, 0x34)...
    // Isso implica seeks ou struct layout exato no disco.
    // Aqui assumimos layout contíguo no disco = struct layout.
    return File_Read(blk, sizeof(SaveBlockB), 1, f);
}

bool SaveBlkB_Write(const SaveBlockB* blk, FileIO* f) {
    return File_Write(blk, sizeof(SaveBlockB), 1, f);
}

bool SaveShort_Read(SaveShortInt* s, FileIO* f) {
    return File_Read(&s->val_short, 2, 1, f) &&
           File_Read(&s->val_int, 4, 1, f);
}

bool SaveShort_Write(const SaveShortInt* s, FileIO* f) {
    return File_Write(&s->val_short, 2, 1, f) &&
           File_Write(&s->val_int, 4, 1, f);
}

// --- High Level ---
void Save_MakeFilename(char* dst, const char* base_path) {
    // FUN_004381e5 -> sprintf
    sprintf(dst, SAVE_FILENAME_FMT, base_path);
    *(uint32_t*)(dst + 0x100) = SAVE_MAGIC; // Magic guardado no buffer do path
}

bool Save_Validate(const char* path) {
    // FindFirstFileA + fopen + read magic
    // TODO: Implementar via FileIO ou Win32 direto se necessário
    FileIO* f = File_Open(path, "rb");
    if (!f) return false;
    uint32_t magic = 0;
    bool ok = File_Read(&magic, 4, 1, f) && (magic == SAVE_MAGIC);
    File_Close(f);
    return ok;
}

// CARREGA JOGO (Load)
bool Save_LoadGame(const char* path, GameScene* scene) {
    FileIO* f = File_Open(path, "rb");
    if (!f) return false;

    GameStateHeader hdr;
    if (!File_Read(&hdr, sizeof(hdr), 1, f) || hdr.magic != SAVE_MAGIC) {
        File_Close(f); return false;
    }

    // Aplica header para globais (GameState_ApplyHeader)
    GameState_ApplyHeader(&hdr);

    // Lê arrays de estado dos agents (11 shorts cada @ DAT_0044befc/bf30)
    // Original lê de DAT_0044958c+0x40 (agent array) offsets 0x54, 0x56
    // Aqui assumimos que GameState_LoadAgentRuntimeData faz isso.
    GameState_LoadAgentRuntimeData(f, scene);

    // Lê partes do Bloco A (0x34 cada @ DAT_0044bef8, DAT_0044bf2c)
    uint8_t blkA_part1[0x34], blkA_part2[0x34];
    if (!File_Read(blkA_part1, 0x34, 1, f) || !File_Read(blkA_part2, 0x34, 1, f)) {
        File_Close(f); return false;
    }
    GameState_SetBlockAParts(blkA_part1, blkA_part2);

    // Blocos principais
    extern SaveBlockA g_saveBlockA;
    extern SaveBlockB g_saveBlockB;
    extern SaveShortInt g_saveShort1, g_saveShort2; // Agents? Global?

    if (!SaveBlkA_Read(&g_saveBlockA, f) ||
        !SaveBlkB_Read(&g_saveBlockB, f) ||
        !SaveShort_Read(&g_saveShort1, f) ||
        !SaveShort_Read(&g_saveShort2, f)) {
        File_Close(f); return false;
    }

    // Itera Agents (12 agents: índices 1..12? offsets 4..0x30)
    Agent** agents = scene->agent_array; // scene+0x40
    for (int i = 0; i < MAX_AGENTS; ++i) {
        if (agents[i]) {
            // FUN_00421da0 -> Agent_Load
            if (!Agent_Load(agents[i], f)) {
                File_Close(f); return false;
            }
        }
    }

    File_Close(f);
    return true;
}

// SALVA JOGO (Save) -- Nome original BBB_LoadGameState é ENGANOSO
bool Save_SaveGame(const char* path, GameScene* scene) {
    FileIO* f = File_Open(path, "wb"); // INFERÊNCIA: Original usava "rb" (DAT_00444578) mas escreve! Corrigido para "wb".
    if (!f) return false;

    // Captura estado atual para header
    GameStateHeader hdr;
    hdr.magic = SAVE_MAGIC;
    GameState_CaptureHeader(&hdr); // Preenche hdr.data (0x88 bytes)
    
    // Timestamp atual
    uint64_t now = Time_GetTicks64(g_timer); // FUN_0042b660
    GameGlobals* gg = GameGlobals_Get();
    gg->save_timestamp = now;

    if (!File_Write(&hdr, sizeof(hdr), 1, f)) { File_Close(f); return false; }

    // Salva runtime agents (shorts)
    GameState_SaveAgentRuntimeData(f, scene);

    // Salva partes Bloco A (estado atual)
    uint8_t blkA_part1[0x34], blkA_part2[0x34];
    GameState_GetBlockAParts(blkA_part1, blkA_part2);
    if (!File_Write(blkA_part1, 0x34, 1, f) || !File_Write(blkA_part2, 0x34, 1, f)) {
        File_Close(f); return false;
    }

    // Blocos principais
    extern SaveBlockA g_saveBlockA;
    extern SaveBlockB g_saveBlockB;
    extern SaveShortInt g_saveShort1, g_saveShort2;

    if (!SaveBlkA_Write(&g_saveBlockA, f) ||
        !SaveBlkB_Write(&g_saveBlockB, f) ||
        !SaveShort_Write(&g_saveShort1, f) ||
        !SaveShort_Write(&g_saveShort2, f)) {
        File_Close(f); return false;
    }

    // Itera Agents para Save
    Agent** agents = scene->agent_array;
    for (int i = 0; i < MAX_AGENTS; ++i) {
        if (agents[i]) {
            // FUN_00422080 -> Agent_Save
            if (!Agent_Save(agents[i], f)) {
                File_Close(f); return false;
            }
        }
    }

    File_Close(f);
    return true;
}

// ============================================================
// object/obj_mgr.c
// ============================================================
#include "save_types.h"
#include "dat/time.h"
#include "dat/rng.h"
#include "dat/mem.h"

// Seleciona slot para novo objeto. Substitui o mais antigo se expirado.
uint32_t ObjMgr_AppendRecord(ObjManager* mgr) {
    // Global threshold (ms? 100ns?) @ DAT_004495c0+0x4B0
    extern uint32_t g_objTimeThreshold; 
    uint64_t now = Time_GetTicks64(g_timer); // FUN_0042b660
    uint64_t threshold_ticks = (uint64_t)g_objTimeThreshold * 10000000ULL; // INFERÊNÇA: Conversão para 100ns (FILETIME)
    
    // Diff = now - threshold
    int64_t diff = (int64_t)(now - threshold_ticks);
    uint32_t diff_hi = (uint32_t)(diff >> 32);
    uint32_t diff_lo = (uint32_t)diff;

    int capacity = mgr->cap_plus_c - 0xC; // param_1[3] - 0xC
    if (capacity <= 0) return 0xC; // Retorna base index? Original retorna uVar3 (inicializado com rand)

    // Índice aleatório inicial para busca circular (inferência FUN_004378e0)
    uint32_t start_idx = RNG_RandRange(g_rng, capacity) + 0xC; 
    uint32_t idx = start_idx;

    for (int i = 0; i < capacity; ++i) {
        ObjectRecord* rec = &mgr->records[idx];
        // Compara timestamp do record (hi, lo) com diff
        // Original: if (rec->timestamp_hi < diff_hi || (rec->timestamp_hi == diff_hi && rec->timestamp_lo < diff_lo)) break;
        if ((int32_t)rec->timestamp_hi < (int32_t)diff_hi || 
            ((int32_t)rec->timestamp_hi == (int32_t)diff_hi && rec->timestamp_lo < diff_lo)) {
            return idx; // Slot válido (expirado/vazio)
        }
        idx++;
        if (idx >= (uint32_t)mgr->cap_plus_c) idx = 0xC; // Wrap no offset base
    }
    return start_idx; // Nenhum expirado, retorna aleatório original (overwrite aleatório?)
}

void ObjMgr_FreeData(ObjManager* mgr) {
    if (mgr->free_list) {
        MemHeap_Free(g_heap, mgr->free_list, "E:\\WORK\\VSS\\APP\\BBB\\object.cpp", 0x1884);
        mgr->free_list = NULL;
    }
    if (mgr->records) {
        MemHeap_Free(g_heap, mgr->records, "E:\\WORK\\VSS\\APP\\BBB\\object.cpp", 0x1886);
        mgr->records = NULL;
    }
    mgr->count = 0;
    mgr->cap_plus_c = 0;
}

// ============================================================
// agent/agent.c (Stubs de Integração)
// ============================================================
#include "save_types.h"

struct AgentVTable {
    void* _pad[0x24/4]; // ...
    void (*OnPostLoad)(Agent* this); // +0x24
    void* _pad2[(0x7C-0x24)/4];
    void (*SetPosTarget)(Agent* this, uint32_t x, uint32_t y, int flags); // +0x7C
};

bool Agent_Load(Agent* this, FileIO* f) {
    // Lê SaveShortInt do agent (this+0x44, this+0x58)
    SaveShortInt s;
    if (!SaveShort_Read(&s, f)) return false;
    // Aplica ao agent...
    (void)s; 
    return true;
}

bool Agent_Save(Agent* this, FileIO* f) {
    SaveShortInt s = { .val_short = 0, .val_int = 0 }; // Preencher do agent
    return SaveShort_Write(&s, f);
}

void Agent_PostLoadInit(Agent* this, uint32_t x, uint32_t y) {
    // Chamado em Save_LoadGame se flag DAT_004491cc[i] == 0
    // Chama VTable+0x24 e VTable+0x7C
    this->vtable->OnPostLoad(this);
    this->vtable->SetPosTarget(this, x, y, 0);
    // FUN_00423940(scene, agent_index)
    GameScene_NotifyAgentLoaded(g_scene, agent_index); 
}
```

---

## 5. Riscos e Inferências Marcadas

1.  **`BBB_LoadGameState` (0x00421900) é `Save_SaveGame`** (inferência forte).
    *   Abre arquivo com `DAT_00444578` (provavelmente `"rb"`), mas chama `FUN_00438791` (`fwrite`) e `Save_WriteBlock*`.
    *   **Risco:** Crash/UB se modo for `"rb"`. Corrigir para `"wb"` na reimplementação.
2.  **Layout `SaveBlockB` em Disco vs Memória** (inferência).
    *   Código lê em offsets `+0x14, +0x94, +0xC8, +0xFC` relativos a `this`.
    *   Assumi struct contígua `sizeof=0x118` no disco. Se houver padding no disco diferente da struct, `File_Read` único falha. **Verificar alinhamento no arquivo original.**
3.  **Unidade de Tempo `g_objTimeThreshold`** (inferência).
    *   Multiplicado por `10,000,000` (10^7). Sugere conversão segundos -> 100ns (FILETIME) ou ms -> 100ns.
    *   `FUN_0042b660` retorna `uint64_t` (EDX:EAX). Comparação feita com `__allmul` (signed 64-bit).
    *   **Risco:** Signedness do timestamp dos records (`rec->timestamp_hi` comparado com `(int)diff_hi`). Records podem ter timestamp signed?
4.  **`ObjManager` Capacity Calc** (inferência).
    *   `capacity = param_1[3] - 0xC`. Base index `0xC` (12).
    *   Array `records` alocado com `capacity + 12` elementos? Ou `param_1[3]` é tamanho total alocado?
    *   Loop itera `capacity` vezes começando no índice aleatório `>= 0xC`.
5.  **`DAT_004491cc` Array de Flags** (inferência).
    *   Usado em `Save_LoadGame` loop agents: `if ((&DAT_004491cc)[iVar3] == '\0')`.
    *   `iVar3` começa em 1 (contador agents). Array de `uint8_t` ou `bool` size >= 13.
    *   Controla se chama `Agent_PostLoadInit` (SetPosTarget + Notify).
6.  **Globals Hardcoded** (Risco de Portabilidade).
    *   Endereços fixos (`0x004495c0`, `0x0044958c`, `0x0044befc`...).
    *   **Ação:** Encapsular em `Game_GetContext()`, `Game_GetScene()`, `Game_GetGlobals()` no `game/game_state.c`.
7.  **`FUN_00421da0` / `FUN_00422080` Assinaturas** (inferência).
    *   Assumidos `bool (Agent*, FileIO*)`. Podem receber `SaveShortInt*` explicitamente.
    *   `FUN_00423940(DAT_0044958c, (ushort)iVar3)` -> `GameScene_NotifyAgentLoaded(scene, agent_id)`.
8.  **Magic no Buffer de Path** (Curiosidade/Risco).
    *   `Save_MakeFilename` escreve magic em `param_1 + 0x100`.
    *   `Save_Validate` lê de `param_1 + 0x100`.
    *   Buffer do path deve ter >= 0x104 bytes. **Buffer overflow se path longo.** Usar struct separada para `SaveHandle { char path[260]; uint32_t magic; }`.