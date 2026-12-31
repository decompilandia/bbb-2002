# Análise de Implementação: BBB 2002 - ErrorLog & Hotspot System

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x00429ef0` | `ErrorLog_Copy` | Copia buffer circular de erros (0x880 DWORDs) e retorna handle armazenado. Thread-safe (CriticalSection). |
| `0x00429f30` | `ErrorLog_DumpToFile` | Serializa log de erros em arquivo texto formatado (cabeçalho, entradas, rodapé overflow). Thread-safe. |
| `0x0042a040` | `Mem_ClearPair` (inferência) | Zera dois DWORDs consecutivos (inicialização de struct simples). |
| `0x0042a050` | `Hotspot_LoadData` | Carrega blob bruto de hotspots (contagem + array de DWORDs) do arquivo. Aloca buffer em `this+0`. |
| `0x0042a110` | `Hotspot_Helper` | Libera buffer principal (`this+0`) via allocator custom e zera contador (`this+4`). |
| `0x0042a210` | `Hotspot_GetField` | Zera estado completo do gerenciador (0xA83 DWORDs + campos de controle nos índices 0x883-0x888). |
| `0x0042a260` | `Hotspot_Load` | Carrega estrutura completa: header, records (0x3F bytes cada), índices (DWORDs), tabela fixa (0x100 pares), bitmap de flags. Faz fixup de ponteiros relativos. |
| `0x0042a470` | `Hotspot_Reset` | Libera 3 buffers alocados (indices 0x883, 0x884, 0x885) e zera estado (igual a `GetField`). |
| `0x0042a510` | `Hotspot_Process` | **Core de gameplay**: Processa input (x,y,btn) -> busca hotspot (`FUN_0042ab60`) -> máquina de estados (tipos 0-4) -> callback `FUN_0042aa50` para ações/scripts. |
| `0x0042a7b0` | `Hotspot_FindOrUpdate` | Busca/atualiza entrada por nome/ID (código truncado). |

---

## 2. Estruturas / Globais com Offsets Observados

### `ErrorLog` (passado como `LPCRITICAL_SECTION` / `void* this`)
| Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `+0x0000` | `CRITICAL_SECTION` | Lock de thread (tamanho 0x18 em x86). |
| `+0x0018` | `uint32_t[0x880]` | Buffer circular de entradas de erro (raw DWORDs). |
| `+0x2218` | `HANDLE` | Handle armazenado (retornado por `Copy`). |
| `+0x221C` | `int` (`LockSemaphore`) | Contador de entradas válidas no buffer (usado em `Dump`). |
| `+0x2220` | `int` (`SpinCount`) | Flag/contador de overflow (usado em `Dump`). |

### `HotspotManager` (`uint32_t* this` - array base de DWORDs)
| Índice / Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `0` (`+0x0000`) | `char*` | Ponteiro para buffer de records brutos (alocado em `LoadData`/`Load`). |
| `1` (`+0x0004`) | `uint32_t` | Contagem de records no buffer principal. |
| `2` .. `0x682` | `uint32_t[0x681]` | Área de estado genérica zerada (`GetField`/`Reset`). |
| `0x683` .. `0x882` | `uint32_t[0x200]` | Segunda área de estado zerada. |
| `0x883` (`+0x220C`) | `char*` | **Records Array**: Ponteiro para array de structs `HotspotRecord[0x3F]` (carregado em `Load`). |
| `0x884` (`+0x2210`) | `uint32_t*` | **Index Array**: Ponteiro para array de DWORDs (offsets/ponteiros relativos, fixados em `Load`). |
| `0x885` (`+0x2214`) | `uint32_t*` | **Bitmap/Flags**: Buffer alocado (`local_4` bytes), zerado. |
| `0x886` (`+0x2218`) | `uint32_t` | `num_records` (lido do arquivo). |
| `0x887` (`+0x221C`) | `int32_t` | `field_221C` (lido do arquivo, `local_8`). |
| `0x888` (`+0x2220`) | `int32_t` | `last_processed_id` (inicializado `-1` / `0xFFFFFFFF`). |
| `+0x1A0C` | `int[0x100][2]` | **Fixed Table**: 256 pares de `int` (lidos do arquivo, fixados com `Index Array`). |

### Globais Referenciados
*   `DAT_004495d0`: Contexto do ErrorLog (provavelmente `ErrorLog*` global).
*   `DAT_00449350`: Handle do allocator custom (`MemAlloc`/`MemFree`).
*   `DAT_00444ddc` (`byte[]`): Tabela de lookup `char` indexada por `param_1[2]` (botão/ação).
*   `DAT_00444de0` (`byte[]`): Tabela de lookup `flags` indexada por `param_1[2]`.
*   `s_E__WORK_VSS_API_base_General_cpp_00444db8`: String path para relatório de erro.
*   `s_E__WORK_VSS_API_base_hotspot_cpp_00444dec`: String path para relatório de erro (hotspot).
*   `FUN_0042aa50`: **Callback crítico** `Hotspot_Callback(manager, id, event_type, flags, bool, param_1)`.

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Função | Módulo Alvo | O que Falta no Módulo (`src/`) |
| :--- | :--- | :--- |
| `ErrorLog_Copy`, `ErrorLog_DumpToFile` | **`src/dat`** (ou `src/main`) | Struct `ErrorLog`; `ErrorLog_Init`/`AddEntry`/`Shutdown`; Integração com `FUN_00438ff5` (fopen wrapper), `FUN_00439141` (fprintf wrapper), `FUN_00429e30` (ErrorReporter). |
| `Hotspot_LoadData`, `Hotspot_Helper` | **`src/object`** | Wrapper de arquivo `Dat_Open`/`Dat_Read`/`Dat_Close` (substituem `FUN_0042a170`, `FUN_00438791`, `FUN_004388a8`). Allocator `Mem_Alloc`/`Mem_Free` (substituem `FUN_00429480`, `FUN_00429a40`). |
| `Hotspot_GetField`, `Hotspot_Reset`, `Hotspot_Load` | **`src/object`** | Definição de `HotspotRecord` (0x3F bytes), `HotspotManager` struct. Parser de formato de arquivo (header: count, idx_count, table_count, bitmap_size). Lógica de fixup de ponteiros (relativo -> absoluto). |
| `Hotspot_Process` | **`src/object`** / **`src/input`** | `Hotspot_FindAtCoord` (`FUN_0042ab60`). `Hotspot_GetLinked` (`FUN_0042b060`). **Sistema de Script/Ação** (`FUN_0042aa50`). Tabelas globais `g_HotspotActionMap` (`DAT_00444ddc`), `g_HotspotFlagsMap` (`DAT_00444de0`). Integração com `Input_MouseState`. |
| `Hotspot_FindOrUpdate` | **`src/object`** | Hash map ou busca linear por nome/ID. Persistência de estado dinâmico. |

> **Nota de Arquitetura**: Hotspots são **entidades de mundo interativas** (clickáveis), não UI (`interf`) nem pathfinding (`move`). Encaixam em `src/object` (lógica de entidade) consumidos por `src/input` (mouse) e `src/fsm`/`script` (ações).

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integração)

```c
// ============================================================================
// src/dat/errorlog.h / .c
// ============================================================================
#define ERRORLOG_BUFFER_DWORDS 0x880

typedef struct ErrorLog {
    CRITICAL_SECTION cs;
    uint32_t buffer[ERRORLOG_BUFFER_DWORDS];
    HANDLE stored_handle;
    int entry_count;        // Offset 0x221C (LockSemaphore)
    int overflow_count;     // Offset 0x2220 (SpinCount)
} ErrorLog;

// Copia buffer interno para array externo. Retorna handle armazenado.
HANDLE ErrorLog_Copy(ErrorLog* log, uint32_t* out_buffer) {
    EnterCriticalSection(&log->cs);
    if (out_buffer) {
        memcpy(out_buffer, log->buffer, sizeof(log->buffer));
    }
    HANDLE h = log->stored_handle;
    LeaveCriticalSection(&log->cs);
    return h;
}

// Volca log para arquivo texto. Retorna 1=sucesso, 0=falha fopen.
int ErrorLog_DumpToFile(ErrorLog* log, const char* filename) {
    FILE* f = Dat_FOpen(filename, "wb"); // FUN_00438ff5
    if (!f) return 0;

    // Headers estáticos (strings em .rdata)
    Dat_FWriteStr(f, "_______________________\n");
    Dat_FWriteStr(f, "Application Error Log\n");
    Dat_FWriteStr(f, "_______________________\n");
    Dat_FWriteStr(f, "__________________________________\n");
    Dat_FWriteStr(f, "Code  Code  Aux  Line  Source File\n");
    Dat_FWriteStr(f, "__________________________________\n");

    EnterCriticalSection(&log->cs);
    for (int i = 0; i < log->entry_count; ++i) {
        // Formato: "%8d %8d %6d %s\n" (FUN_00439141)
        // Inferência: buffer armazena 4 DWORDs por entrada? 
        // Código usa loop simples sobre entry_count. Assumindo formatação externa.
        Dat_FPrintf(f, "%8d %8d %6d %s\n", 
            log->buffer[i*4], log->buffer[i*4+1], log->buffer[i*4+2], 
            (char*)&log->buffer[i*4+3]); // (inferência: layout da entrada)
    }

    if (log->overflow_count < 1) {
        Dat_FWriteStr(f, "[No Overflow]\n"); // DAT_00444cb4
    } else {
        Dat_FPrintf(f, "Error Overflow: %d errors discarded\n", log->overflow_count);
    }
    LeaveCriticalSection(&log->cs);

    Dat_FClose(f); // FUN_004388a8
    return 1;
}

// ============================================================================
// src/object/hotspot.h
// ============================================================================
#pragma pack(push, 1)
typedef struct HotspotRecord {
    uint8_t type;           // +0: 0,1,2,3,4
    uint8_t state;          // +1: 0,1,2,3
    uint16_t flags;         // +2: bitmask (usado em case 0,1,4)
    uint32_t data_ptr;      // +4: offset relativo (fixado no Load para absoluto)
    uint8_t  field_8;       // +8
    uint8_t  field_9;       // +9
    uint16_t field_A;       // +A
    // ... total 0x3F (63) bytes. Padding desconhecido.
    uint8_t  padding[0x3F - 0xC];
} HotspotRecord;
#pragma pack(pop)

typedef struct HotspotManager {
    // Estado Genérico (zerado em Reset/GetField)
    uint32_t gen_state[0x883]; // Índices 0..0x882

    // Ponteiros Gerenciados (Índices 0x883..0x888)
    HotspotRecord* records;      // [0x883] Array de 'num_records'
    uint32_t*      index_table;  // [0x884] Array de 'idx_count' DWORDs
    uint32_t*      bitmap;       // [0x885] Buffer de 'bitmap_size' bytes
    uint32_t       num_records;  // [0x886]
    int32_t        idx_count;    // [0x887] (local_8)
    int32_t        last_id;      // [0x888] Inicializado -1

    // Tabela Fixa (Offset 0x1A0C do base 'this' uint32_t*)
    // Acessado via (int(*)[2])((uint8_t*)this + 0x1A0C)
    int fixed_table[0x100][2];   
} HotspotManager;

// Callbacks Externos (Implementar em src/object/hotspot_callbacks.c)
extern void Hotspot_Callback(HotspotManager* mgr, int id, int event, uint32_t flags, int unk, int* input_params);
extern int  Hotspot_FindAtCoord(HotspotManager* mgr, int x, int y); // FUN_0042ab60
extern int  Hotspot_GetLinked(HotspotManager* mgr, uint8_t link_idx); // FUN_0042b060

// Tabelas Globais (Definir em .data ou carregar de .dat)
extern const uint8_t g_HotspotActionMap[256]; // DAT_00444ddc
extern const uint8_t g_HotspotFlagsMap[256];  // DAT_00444de0

// ============================================================================
// src/object/hotspot_load.c
// ============================================================================
void Hotspot_Helper(HotspotManager* mgr) {
    if (mgr->records) {
        Mem_Free(&g_Allocator, mgr->records); // FUN_00429a40
        mgr->records = NULL;
    }
    mgr->num_records = 0;
}

void Hotspot_Reset(HotspotManager* mgr) {
    // Libera os 3 buffers gerenciados
    if (mgr->index_table) Mem_Free(&g_Allocator, mgr->index_table);
    if (mgr->bitmap)      Mem_Free(&g_Allocator, mgr->bitmap);
    if (mgr->records)     Mem_Free(&g_Allocator, mgr->records); // Redundante se Helper chamado, mas seguro

    // Zera estado genérico (0x883 + 0x200 = 0xA83 DWORDs)
    memset(mgr->gen_state, 0, sizeof(mgr->gen_state));
    
    // Zera ponteiros/controle
    mgr->records = NULL;
    mgr->index_table = NULL;
    mgr->bitmap = NULL;
    mgr->num_records = 0;
    mgr->idx_count = 0;
    mgr->last_id = -1;
}

// Carrega blob simples (usado em LoadData? Diferente do Load completo)
int Hotspot_LoadData(HotspotManager* mgr, int archive_id, const uint8_t* filename) {
    Hotspot_Helper(mgr);
    FILE* f = Dat_Open(archive_id, filename); // FUN_0042a170
    if (!f) return Error_Report(GetLastError(), 43000); // FUN_00429e30

    uint32_t count;
    Dat_Read(f, &count, 4, 1); // FUN_00438791
    mgr->num_records = count;

    mgr->records = Mem_Alloc(&g_Allocator, count * 4); // FUN_00429480 (inferência: aloca DWORDs?)
    if (!mgr->records) { Dat_Close(f); return Error_Report(GetLastError(), 0xA7F9); }

    Dat_Read(f, mgr->records, 4, count);
    Dat_Close(f);
    return 1;
}

// Carrega estrutura completa com fixups
int Hotspot_Load(HotspotManager* mgr, int archive_id, const uint8_t* filename) {
    Hotspot_Reset(mgr);
    FILE* f = Dat_Open(archive_id, filename);
    if (!f) return Error_Report(0, 44000);

    // Header
    Dat_Read(f, &mgr->num_records, 4, 1);
    Dat_Read(f, &mgr->idx_count, 4, 1);
    Dat_Read(f, (void*)&mgr->gen_state[0x887], 4, 1); // bitmap_size (local_4)

    // Records Array (0x3F bytes cada)
    if (mgr->num_records > 0) {
        size_t sz = mgr->num_records * sizeof(HotspotRecord); // 0x3F
        mgr->records = Mem_Alloc(&g_Allocator, sz);
        if (!mgr->records) { Dat_Close(f); return Error_Report(0, 0xABE1); }
        Dat_Read(f, mgr->records, sizeof(HotspotRecord), mgr->num_records);
    }

    // Index Table (DWORDs)
    if (mgr->idx_count > 0) {
        mgr->index_table = Mem_Alloc(&g_Allocator, mgr->idx_count * 4);
        if (!mgr->index_table) { Dat_Close(f); return Error_Report(0, 0xABE1); }
        Dat_Read(f, mgr->index_table, 4, mgr->idx_count);
    }

    // Fixed Table (0x100 pares de int = 0x800 bytes) -> Offset 0x1A0C
    Dat_Read(f, (uint8_t*)mgr + 0x1A0C, 8, 0x100);

    // Bitmap
    if (mgr->gen_state[0x887] > 0) { // bitmap_size
        mgr->bitmap = Mem_Alloc(&g_Allocator, mgr->gen_state[0x887]);
        if (!mgr->bitmap) { Dat_Close(f); return Error_Report(0, 0xABE1); }
        memset(mgr->bitmap, 0, mgr->gen_state[0x887]);
    }

    Dat_Close(f);

    // --- FIXUP PHASE ---
    // 1. Records: se type==4, data_ptr (offset +7) é relativo à index_table
    for (uint32_t i = 0; i < mgr->num_records; ++i) {
        HotspotRecord* r = &mgr->records[i];
        if (r->type == 4) { // Case 4 em Process usa +7
            // Inferência: data_ptr está em offset +4 ou +7? 
            // Código: *(int*)(pcVar4 + 7) += index_table_base.
            // pcVar4 = record base. +7 aponta para meio de campo.
            // Assumindo struct packing 1, +7 é byte 7.
            uint32_t* rel_ptr = (uint32_t*)((uint8_t*)r + 7);
            *rel_ptr += (uint32_t)mgr->index_table;
        }
    }

    // 2. Fixed Table: segundo int de cada par (piVar6[1]) é relativo à index_table
    for (int i = 0; i < 0x100; ++i) {
        if (mgr->fixed_table[i][1] > 0) {
            mgr->fixed_table[i][0] += (int)mgr->index_table; // *piVar6 += index_table
        }
    }

    return 1;
}

// ============================================================================
// src/object/hotspot_process.c
// ============================================================================
// input_params: [0]=x, [1]=y, [2]=button/action_index
void Hotspot_Process(HotspotManager* mgr, int* input_params) {
    uint32_t flags = 0;
    uint8_t new_state = 0;
    uint32_t local_flags = 0; // local_4

    // 1. Busca Hotspot sob coordenadas
    int id = Hotspot_FindAtCoord(mgr, input_params[0], input_params[1]);
    if (id == -1) goto UPDATE_LAST;

    HotspotRecord* r = &mgr->records[id];
    uint8_t current_state = r->state;

    // 2. Máquina de Estados por Tipo
    if (current_state != 3) { // Estado 3 = Desabilitado/Ignorado?
        switch (r->type) {
            case 0: // Tipo 0: Ação Simples
                new_state = g_HotspotActionMap[input_params[2]];
                flags = g_HotspotFlagsMap[input_params[2]] & r->flags;
                break;

            case 1: // Tipo 1: Ação + Flags Especiais (2, 8)
                new_state = g_HotspotActionMap[input_params[2]];
                flags = g_HotspotFlagsMap[input_params[2]] & r->flags;
                if (flags & 2) local_flags |= 4;
                if (flags & 8) local_flags |= 8;
                break;

            case 2: // Tipo 2: Toggle / Desativar Outro
                if (current_state == 2) {
                    new_state = 2; // Mantém ativo?
                } else {
                    if (g_HotspotFlagsMap[input_params[2]] & 2) {
                        flags = 2; new_state = 2;
                        // Desativa hotspot linkado (indexado por r->field_9 ?)
                        int linked_id = Hotspot_GetLinked(mgr, r->field_9); // puVar4[4] == field_9
                        if (linked_id != -1) {
                            mgr->records[linked_id].state = 0;
                            Hotspot_Callback(mgr, linked_id, 2, 0, 0, NULL);
                        }
                    } else {
                        new_state = 1; // Ativa simples
                    }
                }
                break;

            case 3: // Tipo 3: Toggle Condicional
                if (current_state == 2) {
                    if (!(g_HotspotFlagsMap[input_params[2]] & 2)) new_state = 2;
                    else { new_state = 1; flags = 2; }
                } else {
                    if (!(g_HotspotFlagsMap[input_params[2]] & 2)) new_state = 1;
                    else { flags = 2; new_state = 2; }
                }
                break;

            case 4: // Tipo 4: Ação com Flag 2 obrigatória
                if (current_state == 2) new_state = 2;
                else {
                    new_state = g_HotspotActionMap[input_params[2]];
                    flags = g_HotspotFlagsMap[input_params[2]] & r->flags & 2; // Apenas bit 1
                }
                break;
        }
    }

    // 3. Lógica de Saída do Hotspot Anterior (mgr->last_id)
    int prev_id = mgr->last_id;
    if (prev_id != -1 && prev_id != id) {
        HotspotRecord* prev_r = &mgr->records[prev_id];
        bool should_reset = false;
        switch (prev_r->type) {
            case 0: case 1: if (prev_r->state == 3) goto SKIP_PREV; should_reset = true; break;
            case 2: case 3: case 4: 
                if (prev_r->state == 3 || prev_r->state == 2) goto SKIP_PREV; 
                should_reset = true; break;
        }
        if (should_reset) {
            prev_r->state = 0;
            Hotspot_Callback(mgr, prev_id, 2, 0, 1, input_params); // Event 2 = Leave/Reset
        }
    }
SKIP_PREV:

    // 4. Aplica Novo Estado no Hotspot Atual
    if (id != -1 && current_state != 3) {
        bool changed = (id != prev_id) || (new_state != current_state);
        bool has_action = (flags != 0);
        
        if (changed || has_action) {
            local_flags |= (changed ? 2 : 0) | (has_action ? 1 : 0);
            r->state = new_state;
            Hotspot_Callback(mgr, id, local_flags, flags, 1, input_params);
        }
    }

UPDATE_LAST:
    mgr->last_id = id;
}
```

---

## 5. Riscos e Inferências Marcadas

1.  **Layout `HotspotRecord` (Inferência Crítica)**:
    *   Tamanho `0x3F` confirmado. Offsets internos (`type`+0, `state`+1, `flags`+2, `data_ptr`+4/+7) baseados em acesso `puVar4[1]`, `*(short*)(puVar4+5)`, `*(int*)(pcVar4+7)`.
    *   **Risco**: Alinhamento (`#pragma pack(1)`) assumido. Se compilador original usou align 4, offsets mudam. `data_ptr` em `+7` é **estranho** (não alinhado). Pode ser `union` ou struct com `char[7]` antes. **Validar com dump de memória real**.

2.  **Formato Entrada ErrorLog (Inferência)**:
    *   `DumpToFile` itera `entry_count` mas formatação `"%8d %8d %6d %s"` sugere 4 DWORDs/entrada (3 ints + ptr/offset string). Buffer tem `0x880` DWORDs = `0x220` entradas. **Confirmar se `AddEntry` empacota assim**.

3.  **`FUN_0042ab60` (`Hotspot_FindAtCoord`)**:
    *   Assinatura inferida: `int(HotspotManager*, int x, int y)`. Retorna índice ou `-1`.
    *   **Risco**: Pode usar `fixed_table` (quadtree/grid 16x16=256?) para aceleração. `fixed_table` lido do arquivo (0x100 entradas).

4.  **`FUN_0042aa50` (`Hotspot_Callback`)**:
    *   **Ponto de Integração Principal**. Parâmetros: `(mgr, id, event_type, flags, bool_unk, input_params)`.
    *   `event_type`: 1=Enter/Update, 2=Leave/Reset. `flags`: bits de ação (1,2,4,8).
    *   **Falta**: Implementação do lado do Script/FSM que recebe isso.

5.  **Tabelas Globais `DAT_00444ddc` / `DAT_00444de0`**:
    *   Indexadas por `param_1[2]` (botão/ação do mouse: 0=LeftDown, 1=LeftUp, 2=Right, etc?).
    *   Precisam ser extraídas do `.rdata` ou reimplementadas como `const` arrays.

6.  **Allocator Custom (`DAT_00449350`)**:
    *   `FUN_00429480` (Alloc), `FUN_00429a40` (Free). Contexto passado como 1º arg.
    *   **Ação**: Wrapear em `Mem_Alloc`/`Mem_Free` no `src/dat/mem.c`.

7.  **`Hotspot_FindOrUpdate` Truncado**:
    *   Função essencial para edição/runtime dinâmico. Código incompleto no dump. **Requer engenharia reversa complementar**.

8.  **`fixed_table` Fixup Logic (Inferência)**:
    *   Código: `*piVar6 = *piVar6 + index_table_base` (apenas se `piVar6[1] > 0`).
    *   `piVar6` aponta para `fixed_table[i]`. `piVar6[0]` é offset alvo, `piVar6[1]` é flag/condição.
    *   **Risco**: `fixed_table` está em `this+0x1A0C` (dentro do bloco `gen_state`? Não, `gen_state` vai até `0x220B`. `0x1A0C` está **dentro** da área zerada em `Reset` (`0x883` DWORDs = `0x220C` bytes). **Conflito**: `Reset` zera `gen_state` (incluindo `fixed_table`), mas `Load` lê `fixed_table` **depois** do `Reset` implícito? Sim, `Load` chama `Reset` no início, depois lê `fixed_table` do arquivo. Correto.

9.  **Tipos de Hotspot (Semântica)**:
    *   `Type 0`: Botão simples (momentâneo).
    *   `Type 1`: Botão com flags extras (travar câmera? som?).
    *   `Type 2`: Toggle (Liga/Desliga) + Desativa par (radio group?).
    *   `Type 3`: Toggle condicional (inverte se segurar shift?).
    *   `Type 4`: Ação contínua/arraste? (Só processa flag 2).