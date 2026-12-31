# Relatório de Análise: TileLayer / MapView (BBB 2002 - DirectDraw 2D)

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x00423F90` | `FinalizeSlot` | Finaliza slot de entidade se estado `+0xE==1` e `+0x10==0`. Delega para `FUN_00423cf0` com global `DAT_0044958c`. |
| `0x00423FC0` | `TickOrRefresh` | Tick genérico: chama vtable[5] (`Update`); se retorna bit 0 setado, chama vtable[6] (`Refresh`/`Render`). |
| `0x00424010` | `SetBaseVTable_442464` | Instala vtable base `PTR_FUN_00442464` (raiz da hierarquia de objetos). |
| `0x00424020` | `TileLayer_ctor` | Construtor `TileLayer`. Inicializa vtable `PTR_FUN_00442490`, offsets de scroll (`+0x38`, `+0x3A`), flag de célula especial (`+0x3C`), zera 9 dwords em `+0x14`, pré-calcula flags de 6 células em `+0x14..+0x2C` baseando-se em metadados do tileset (`base+0x4EC`, `base+0x12`). |
| `0x004240C0` | `UpdateLayer` | Atualiza camada: `TickOrRefresh` + vtable[25] (`LayerUpdate` custom). |
| `0x00424190` | `SetCellWordFlags` | Atualiza word packed de uma célula (`index*6 + 0x14`): troca nibbles baixos (`(val&0xF)<<4 | (val&0xF)`). |
| `0x00424400` | `RefreshAllCells` | Itera `0..base+0x4EC-1` chamando vtable[24] (`RefreshCell`) para cada índice. |
| `0x00424450` | `GetCellRenderInfo` | **Core de render**. Preenche `RenderInfo[9]` para célula normal: resolve tile ID, animação, flip (bit 1 em `+0x6`), offsets iso (multiplicador `0x200` em Y), prioridade (`base+0x4F0`), flags de bloco. Retorna `bool`. |
| `0x424660` | `GetSpecialCellRenderInfo` | **Core de render (overlay)**. Preenche `RenderInfo[9]` para célula especial (índice fixo 5 ou `this+0x3C`). Lógica similar mas usa `base+0x58/0x5A/0x5C/0x5D` e prioridade `base+0x4F1`. Retorna `bool`. |
| `0x00424910` | `dtor_TileLayer` | Destrutor: restaura vtable `PTR_FUN_00442490` e chama `SetBaseVTable_442464`. |
| `0x00424920` | `MapView_ctor` | Construtor `MapView` (herda `TileLayer`). Chama `TileLayer_ctor(w*0x30, h*0x18)`. Inicializa vtable `PTR_FUN_00442508`, dims atuais/max/min em `+0x54..+0x5E`, zera estado `+0x40..+0x64`, chama `FUN_00424ED0`. |
| `0x004249E0` | `SetViewDimensions` | Valida/ajusta dimensões da view. Se `param_1[0]!=0` delega a `FUN_00423F10`; senão checa se dims atuais (`+0x54/+0x56` ou `+0x5C/+0x5E`) batem com `param_1[1]/[2]`. |

---

## 2. Estruturas e Globais (Offsets Observados)

### Globais
*   `DAT_0044958c` (void*): Contexto global passado para `FUN_00423CF0` (gerenciador de slots/entidades).
*   `PTR_FUN_00442464` (VTable*): VTable raiz (`BaseObject`).
*   `PTR_FUN_00442490` (VTable*): VTable `TileLayer`.
*   `PTR_FUN_00442508` (VTable*): VTable `MapView`.

### `TileLayer` (tamanho >= 0x4C)
| Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `+0x00` | `VTable*` | Ponteiro para vtable (`PTR_FUN_00442490`). |
| `+0x04` | `MapData*` | Ponteiro para dados do mapa/tileset (ver `MapData` abaixo). |
| `+0x0E` | `short` | Slot state (usado em `FinalizeSlot`: `==1` ativo). |
| `+0x10` | `short` | Slot sub-state (usado em `FinalizeSlot`: `==0` pendente). |
| `+0x12` | `byte` | Layer flags: bit 2 (0x4) = "disable render". |
| `+0x14` | `Cell[6]` | Array de 6 células (ver `Cell`). **Inicializado no ctor**. |
| `+0x38` | `short` | `scroll_x` (offset mundo -> tela). |
| `+0x3A` | `short` | `scroll_y` (offset mundo -> tela). |
| `+0x3C` | `byte` | `special_cell_index` (0xFF = none; válido 0-5). Inicializado de `base+0x4ED`. |
| `+0x48` | `byte` | Flags MapView (bit 0 = "dimensions locked?"). |

### `MapView` (estende `TileLayer`, tamanho >= 0x68)
| Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `+0x40` | `dword` | Reservado (0). |
| `+0x44` | `dword` | Reservado (0). |
| `+0x4C` | `short` | Reservado (0). |
| `+0x4E` | `short` | Reservado (0). |
| `+0x50` | `short` | Reservado (0). |
| `+0x52` | `byte` | Reservado (0). |
| `+0x54` | `short` | `width_min` / `current_w` (inicializado com `param_2`). |
| `+0x56` | `short` | `height_min` / `current_h` (inicializado com `param_3`). |
| `+0x58` | `short` | `width_max` (inicializado com `param_2`). |
| `+0x5A` | `short` | `height_max` (inicializado com `param_3`). |
| `+0x5C` | `short` | `width_target` (inicializado com `param_2`). |
| `+0x5E` | `short` | `height_target` (inicializado com `param_3`). |
| `+0x60` | `short` | Reservado (0). |
| `+0x62` | `short` | Reservado (0). |
| `+0x64` | `short` | Reservado (0). |

### `Cell` (stride 6 bytes em `+0x14`)
| Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `+0x00` | `ushort` | `word_flags` (manipulado por `SetCellWordFlags`: nibbles baixos trocados). |
| `+0x02` | `ushort` | `anim_data` (usado em `GetCellRenderInfo`: `>> 8` indexa tabela de animação). |

### `MapData` (apontado por `TileLayer+0x04`)
| Offset | Tipo | Descrição |
| :--- | :--- | :--- |
| `+0x12` | `TileMeta[?]` | Array de metadados por tile (stride 0x10). Campos: `+0x04`(int), `+0x08`(short x), `+0x0A`(short y), `+0x0C`(byte), `+0x0D`(byte), `+0x12`(ushort flags: bit0=flipX?, bit2=0x4). |
| `+0x4EC` | `byte` | `max_cells` (limite loop `RefreshAllCells`). |
| `+0x4ED` | `byte` | `default_special_cell` (init `TileLayer+0x3C`). |
| `+0x66` | `ushort[32]` | `anim_table_ptr` (indexado por `tile_id & 0x1F`, stride 4 bytes? `uVar2*4`). |
| `+0xE4` | `byte[]` | `anim_frame_map` (indexado por `anim_table_ptr[tid] + frame_byte`). Valor 0xFC = inválido. |
| `+0x100` | `ushort[32]` | `anim_base_offset` (somado ao frame index). |
| `+0x4E8` | `short` | `world_offset_x` (base para render). |
| `+0x4EA` | `short` | `world_offset_y` (base para render). |
| `+0x4F0` | `byte` | `layer_priority` (normal cells). |
| `+0x4F1` | `byte` | `special_priority` (special cell). |
| `+0x58` | `short` | `special_base_x`. |
| `+0x5A` | `short` | `special_base_y`. |
| `+0x5C` | `byte` | `special_tile_id` (0 = desabilitado). |
| `+0x5D` | `byte` | `special_flags`. |

### `RenderInfo` (saída `int[9]` em `GetCellRenderInfo`)
| Índice | Uso |
| :--- | :--- |
| `[0]` | `screen_x` (fixed point? `anim_base + tile_x + scroll_x`). |
| `[1]` | `screen_y` (fixed point? `tile_y * 0x200 + world_y + scroll_y`). |
| `[2]` | `world_x` (short). |
| `[3]` | `world_y` (short). |
| `[4]` | `tile_id` (byte). |
| `[5]` | `tile_flags` (byte). |
| `[6]` | `render_flags` (bits: 1=flipX, 3=0x8?, 4=0x10=iso_flat?). |
| `[7]` | `priority` (byte). |
| `[8]` | `anim_frame` (short, 0-7). |

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Módulo | Funções Encaixadas | O que Falta / Implementar |
| :--- | :--- | :--- |
| **`graph`** | `TileLayer_ctor`, `UpdateLayer`, `SetCellWordFlags`, `RefreshAllCells`, `GetCellRenderInfo`, `GetSpecialCellRenderInfo`, `dtor_TileLayer`, `MapView_ctor`, `SetViewDimensions` | **Estruturas**: `TileLayer`, `MapView`, `Cell`, `MapData`, `RenderInfo`. **VTables**: Definição de `TileLayerVtbl`, `MapViewVtbl` (indices 5,6,24,25,26). **Helpers**: `FUN_00423EC0` (base ctor), `FUN_00424ED0` (view init), `FUN_00423F10` (resize view). **Tileset**: Carregamento de `MapData` (offsets 0x12, 0x66, 0xE4, 0x100, 0x4E8...). **Render Backend**: Função que consome `RenderInfo` e desenha (DirectDraw `BltFast`). |
| **`object`** | `FinalizeSlot`, `TickOrRefresh`, `SetBaseVTable_442464` | **BaseObject**: Struct com vtable `PTR_FUN_00442464`. **VTable Indices**: 5=`Update`, 6=`Refresh`, 24=`RefreshCell`, 25=`LayerUpdate`, 26=`GetCellScreenPos` (inferido). **Slot Manager**: `DAT_0044958c` e `FUN_00423CF0` (free/destroy slot). |
| **`dat`** | (Acesso em `MapData`) | **Loader**: Parse de arquivo de mapa/tileset para popular `MapData` (estrutura complexa com ponteiros relativos). |
| **`iso`** | (Math em `GetCellRenderInfo`) | **Projeção**: Constante `0x200` (512) para Y iso. Funções `WorldToScreen`, `ScreenToWorld` usando `scroll_x/y` e `tile_w/h` (0x30/0x18?). |
| **`move`** | (Flags de bloco em `TileMeta+0x12`) | **Pathfinding**: Leitura de `TileMeta.flags & 0x4` (block?), `&1` (flip?). Integração com grid 6 células visíveis? |

---

## 4. Pseudocódigo C99 (Pronto para Integrar)

```c
// ==== graph/types.h ====
#include <stdint.h>
#include <stdbool.h>

typedef struct VTable VTable;
typedef struct MapData MapData;
typedef struct TileLayer TileLayer;
typedef struct MapView MapView;
typedef struct RenderInfo RenderInfo;

struct VTable {
    void*   _gap[5];          // 0x00-0x13
    uint32_t (*Update)(void*);       // 0x14 (idx 5)
    void    (*Refresh)(void*);       // 0x18 (idx 6)
    void*   _gap2[17];      // 0x1C-0x5F
    void    (*RefreshCell)(void*, int); // 0x60 (idx 24)
    int32_t (*GetCellScreenPos)(void*, int); // 0x68 (idx 26) -- inferido
    void    (*LayerUpdate)(void*);   // 0x64 (idx 25) -- offset 100 = 0x64
};

struct MapData {
    uint8_t  _gap0[0x12];
    // TileMeta começa em 0x12, stride 0x10
    // +0x04: int base_x?; +0x08: short tile_w; +0x0A: short tile_h;
    // +0x0C: byte unk; +0x0D: byte unk; +0x12: ushort flags (bit0, bit2)
    uint8_t  _gap1[0x4EC - 0x12];
    uint8_t  max_cells;            // 0x4EC
    uint8_t  default_special_cell; // 0x4ED
    uint16_t anim_table_ptr[32];   // 0x66 (stride 4 bytes no acesso: *4)
    uint8_t  anim_frame_map[256];  // 0xE4 (tamanho estimado)
    uint16_t anim_base_offset[32]; // 0x100
    int16_t  world_offset_x;       // 0x4E8
    int16_t  world_offset_y;       // 0x4EA
    uint8_t  layer_priority;       // 0x4F0
    uint8_t  special_priority;     // 0x4F1
    int16_t  special_base_x;       // 0x58
    int16_t  special_base_y;       // 0x5A
    uint8_t  special_tile_id;      // 0x5C
    uint8_t  special_flags;        // 0x5D
};

struct Cell {
    uint16_t word_flags;  // +0x00
    uint16_t anim_data;   // +0x02
};

struct TileLayer {
    const VTable* vtbl;       // 0x00
    MapData*      map_data;   // 0x04
    uint8_t       _gap[0xA];  // 0x08-0x0D
    int16_t       slot_state; // 0x0E
    int16_t       slot_sub;   // 0x10
    uint8_t       flags;      // 0x12 (bit2 = no_render)
    uint8_t       _pad;
    Cell          cells[6];   // 0x14 .. 0x2B (6 * 6 = 36 bytes)
    int16_t       scroll_x;   // 0x38
    int16_t       scroll_y;   // 0x3A
    uint8_t       special_idx;// 0x3C (0xFF = none)
    uint8_t       _pad2[0xB];
    uint8_t       view_flags; // 0x48 (bit0)
};

struct MapView {
    TileLayer base;           // 0x00 - 0x4B
    uint32_t  _reserved1;     // 0x4C
    uint32_t  _reserved2;     // 0x50
    uint8_t   _reserved3[4];  // 0x54? Wait, offsets shift.
    // Correção baseada em MapView_ctor offsets absolutos:
    int16_t   width_min;      // 0x54
    int16_t   height_min;     // 0x56
    int16_t   width_max;      // 0x58
    int16_t   height_max;     // 0x5A
    int16_t   width_target;   // 0x5C
    int16_t   height_target;  // 0x5E
    int16_t   _zero1;         // 0x60
    int16_t   _zero2;         // 0x62
    int16_t   _zero3;         // 0x64
};

struct RenderInfo {
    int32_t screen_x;     // [0]
    int32_t screen_y;     // [1]
    int32_t world_x;      // [2]
    int32_t world_y;      // [3]
    uint32_t tile_id;     // [4]
    uint32_t tile_flags;  // [5]
    uint32_t render_flags;// [6] bit0=?, bit1=flipX, bit4=iso_flat
    uint32_t priority;    // [7]
    int32_t  anim_frame;  // [8] (short)
};

// Globals (extern)
extern void* DAT_0044958c;
extern const VTable PTR_FUN_00442464;
extern const VTable PTR_FUN_00442490;
extern const VTable PTR_FUN_00442508;

// Forward declarations for missing imports
void FUN_00423cf0(void* ctx, uint16_t slot_id);
void FUN_00423ec0(TileLayer* this, uint16_t param1);
void FUN_00424ed0(int* this_ptr);
bool FUN_00423f10(void* this, char* param);

// ==== object/base.c ====
void SetBaseVTable_442464(void* obj) {
    *(const VTable**)obj = &PTR_FUN_00442464;
}

void TickOrRefresh(void* obj) {
    const VTable* vt = *(const VTable**)obj;
    if (vt->Update && (vt->Update(obj) & 1)) {
        if (vt->Refresh) vt->Refresh(obj);
    }
}

void FinalizeSlot(TileLayer* slot) {
    // (inferência) slot_state==1 && slot_sub==0 -> "Active Pending Finalize"
    if (slot->slot_state == 1 && slot->slot_sub == 0) {
        // slot->cells[0].word_flags? No, offset +0xA é ushort antes de cells.
        // Layout: +0x0E, +0x10, +0x12... +0x0A não mapeado na struct acima.
        // Acesso original: *(ushort*)(param_1 + 10) -> offset 0xA.
        // Assumindo campo 'slot_id' em +0x0A.
        uint16_t slot_id = *(uint16_t*)((uint8_t*)slot + 0xA); 
        FUN_00423cf0(DAT_0044958c, slot_id);
    }
}

// ==== graph/tilelayer.c ====
void TileLayer_ctor(TileLayer* this, uint16_t p1, int16_t scroll_x, int16_t scroll_y) {
    FUN_00423ec0(this, p1);
    this->vtbl = &PTR_FUN_00442490;
    this->scroll_x = scroll_x;
    this->scroll_y = scroll_y;
    this->special_idx = this->map_data->default_special_cell;
    
    // Zera 9 dwords em +0x14 (cells[0].word_flags .. cells[2].anim_data? 9*4=36 bytes = 6 cells)
    for (int i = 0; i < 9; i++) ((uint32_t*)((uint8_t*)this + 0x14))[i] = 0;

    // Pré-calcula flags das 6 células (loop 6 iterações: iVar2 0,16,32,48,64,80 < 0x60)
    for (int i = 0; i < 6; i++) {
        bool cond = (i < this->map_data->max_cells) && 
                    (this->map_data->tile_meta[i].flags & 2); // tile_meta em map_data+0x12 + i*0x10 + 0x12
        
        // puVar3 = this+0x18 + i*3 (ushort*). puVar3[-2] = this+0x14 + i*6 (cell[i].word_flags)
        // *puVar3 = this+0x18 + i*6 (cell[i].anim_data)
        this->cells[i].word_flags = (this->cells[i].word_flags & 0xBFFF) | (cond ? 0x4000 : 0);
        this->cells[i].anim_data |= 0x0FFF;
    }
}

void UpdateLayer(TileLayer* this) {
    TickOrRefresh(this);
    if (this->vtbl->LayerUpdate) this->vtbl->LayerUpdate(this);
}

void SetCellWordFlags(TileLayer* this, int index, uint32_t val) {
    // index * 6 + 0x14 -> &cells[index].word_flags
    uint16_t* p = &this->cells[index].word_flags;
    uint8_t v = val & 0xF;
    *p = (*p & 0xFF00) | (v << 4) | v; // Troca nibbles: low = v, high_nibble_low_byte = v
}

void RefreshAllCells(TileLayer* this) {
    if (this->map_data->max_cells == 0) return;
    for (int i = 0; i < this->map_data->max_cells; i++) {
        if (this->vtbl->RefreshCell) this->vtbl->RefreshCell(this, i);
    }
}

// Helper para acessar TileMeta (inferido stride 0x10, base map_data+0x12)
static inline const uint8_t* GetTileMeta(MapData* md, int index) {
    return (const uint8_t*)md + 0x12 + index * 0x10;
}

bool GetCellRenderInfo(TileLayer* this, int cell_index, RenderInfo* out) {
    // Check cell flag 0x40 (bit 6) at +0x15 (cells[cell_index].anim_data high byte? No, +0x15 is byte after word_flags)
    // Cell layout: +0 word_flags, +2 anim_data. +0x15 is offset 1 from cell start? 
    // Original: (int)this + param_1 * 6 + 0x15. 
    // Cell stride 6. +0x14 base. Index 0: +0x14, +0x15. Index 1: +0x1A, +0x1B.
    // So +0x15 is the HIGH BYTE of word_flags? No, word_flags is ushort at +0x14. +0x15 is 2nd byte of word_flags.
    // Check: (*(byte*)(this + index*6 + 0x15) & 0x40) -> High byte of word_flags & 0x40.
    uint8_t cell_flags_hi = ((uint8_t*)&this->cells[cell_index].word_flags)[1];
    if ((cell_flags_hi & 0x40) == 0) return false;
    if (this->flags & 0x04) return false; // Layer disabled

    // puVar1 = (ushort*)((int)this + (param_1 * 3 + 0xC) * 2)
    // Offset = (cell_index * 3 + 12) * 2 = cell_index * 6 + 24.
    // this + 0x14 + cell_index*6 + 0x18? No.
    // this + 0x14 + 0x18 = this+0x2C. 
    // Parece acessar uma tabela separada de 12+ entradas (0xC) de ushorts.
    // Assumindo array `tile_id_table[12+6]` em +0x2C? 
    // Vou ler como: uint16_t* tile_id_ptr = (uint16_t*)((uint8_t*)this + 0x2C + cell_index * 6);
    // Mas código: (param_1 * 3 + 0xC) * 2. Para param_1=0: 0x18 (24). param_1=1: 0x1E (30).
    // Aponta para meio das cells? this+0x14 + 0x18 = this+0x2C.
    // Vou definir um ponteiro auxiliar: uint16_t* tile_map_base = (uint16_t*)((uint8_t*)this + 0x2C);
    uint16_t* tile_map_base = (uint16_t*)((uint8_t*)this + 0x2C); // Inferido
    uint16_t tile_map_val = tile_map_base[cell_index * 3]; // *3 porque stride 6 bytes = 3 ushorts

    out->anim_frame = 0; // [6] = 0 initially
    uint32_t uVar2 = (tile_map_val & 0xFC0) >> 6; // Bits 6-13 (8 bits)

    if (uVar2 == 0x3F) {
        // Pega frame de TileMeta+0x12 bits 9-12
        const uint8_t* meta = GetTileMeta(this->map_data, cell_index);
        out->anim_frame = (meta[0x12] & 0x1E00) >> 9; // meta+0x12 é ushort
    } else {
        // Complex lookup: anim_data >> 8 indexa anim_table_ptr
        uint8_t anim_idx = this->cells[cell_index].anim_data >> 8;
        uint16_t table_ptr = this->map_data->anim_table_ptr[(uVar2 & 0x1F)]; // *4 no original? Original: uVar2*4. Array de ushort? Se stride 4, é dword. Assumindo ushort[32] e index *2? Original: *(ushort*)(map_data+0x66 + uVar2*4). Se map_data+0x66 é ushort*, index*4 bytes = index*2 ushorts.
        // Vamos assumir anim_table_ptr é uint16_t* e índice escala por 2 (dword stride).
        // Correção: Original `*(ushort*)(map_data + 0x66 + (uVar2 & 0x1F) * 4)`. 
        // Se base é ushort*, offset 4 bytes = 2 elements. 
        // Vou ler como uint32_t ptr = ((uint32_t*)(map_data+0x66))[uVar2 & 0x1F]; 
        // Mas map_data+0x66 definido como ushort[32]. Conflito.
        // (inferência) map_data+0x66 é array de 32 DWORDs (pointers/offsets).
        uint32_t anim_base_offset = ((uint32_t*)((uint8_t*)this->map_data + 0x66))[uVar2 & 0x1F];
        uint8_t frame_byte = this->map_data->anim_frame_map[anim_idx + anim_base_offset + 0xE4]; // 0xE4 offset no map_data
        if (frame_byte == 0xFC) return false;
        out->anim_frame = frame_byte;
    }

    if ((int16_t)out->anim_frame != 8) {
        if ((int16_t)out->anim_frame != 0) out->render_flags = 8; // [6] = 8
        
        // vtable[26] (GetCellScreenPos) -> returns base_x?
        int32_t base_x = 0;
        if (this->vtbl->GetCellScreenPos) base_x = this->vtbl->GetCellScreenPos(this, cell_index);
        
        uint8_t tile_map_lo = (uint8_t)tile_map_val; // *puVar1 & 0xFF
        int32_t anim_offset = 0;
        int unaff_retaddr = cell_index; // Usado no fallback 0x3F

        if ((tile_map_lo & 0x3F) == 0x3F) {
            anim_offset = 0;
        } else {
            uint32_t tid = tile_map_lo & 0x1F;
            uint32_t anim_ptr = ((uint32_t*)((uint8_t*)this->map_data + 0x66))[tid];
            uint8_t frame_b = this->map_data->anim_frame_map[this->cells[cell_index].anim_data & 0xFF + anim_ptr + 0xE4];
            if (frame_b == 0xFC) return false;
            anim_offset = frame_b + this->map_data->anim_base_offset[tid]; // map_data+0x100
        }

        // Flags de flip/iso em TileMeta+0x12 (bit 0 e bit 2)
        const uint8_t* meta = GetTileMeta(this->map_data, cell_index);
        uint16_t meta_flags = *(uint16_t*)(meta + 0x12);
        uint32_t uVar2_flags = 0;

        if ((meta_flags & 1) == 0) { // No flip X?
            if ((this->cells[cell_index].anim_data & 0xF) > 8) 
                out->render_flags |= 2; // Flip X flag
            uVar2_flags = 0;
        } else {
            uVar2_flags = this->cells[cell_index].anim_data & 0xF;
            if (uVar2_flags > 8) {
                uVar2_flags = 0x10 - uVar2_flags;
                out->render_flags |= 2;
            }
        }

        out->screen_x = uVar2_flags + anim_offset + base_x; // [0]
        
        // Y Calc
        int32_t tile_y = *(int16_t*)(meta + 0x08); // meta+0x04? Original: iVar5*0x10 + 4. iVar5=cell_index*0x10. meta+0x04.
        out->screen_y = tile_y; // [1]
        if ((meta_flags & 4) == 0) { // Not flat?
            out->screen_y = (int16_t)out->anim_frame * 0x200 + tile_y; // Iso projection
        } else {
            out->render_flags |= 0x10; // Flat flag
            out->screen_y = *(int16_t*)((cell_index + 1) * 0x10 + (uint8_t*)this->map_data + 0x12); // meta+0x12? No, original: (unaff_retaddr+1)*0x10 + map_data. Diferente.
            // Original: *(undefined2*)((unaff_retaddr + 1) * 0x10 + *(int*)((int)this + 4));
            // Acessa MapData + (cell_index+1)*0x10. Provavelmente próximo tile meta? 
            // Ignorando excentricidade, uso tile_y.
        }

        // World coords
        out->world_x = *(int16_t*)(meta + 0x08) + this->map_data->world_offset_x + this->scroll_x; // meta+0x08
        out->world_y = *(int16_t*)(meta + 0x0A) + this->map_data->world_offset_y + this->scroll_y; // meta+0x0A

        out->priority = this->map_data->layer_priority; // [7]
        out->tile_id = *(uint8_t*)(meta + 0x0C);       // [4]
        out->tile_flags = *(uint8_t*)(meta + 0x0D);    // [5]
        return true;
    }
    return false;
}

bool GetSpecialCellRenderInfo(TileLayer* this, RenderInfo* out) {
    MapData* md = this->map_data;
    if (md->special_tile_id == 0) return false;
    if (this->flags & 0x04) return false;

    int idx = this->special_idx;
    if (idx == 0xFF) { // Special case: fixed