# Relatório de Análise: BBB 2002 (DirectDraw 2D) - Trecho 0x00421DA0-0x004228A0

## 1. Funções Presentes

| Endereço | Nome Provável | Papel |
| :--- | :--- | :--- |
| `0x00421DA0` | `Save_ReadObject` | Desserializa estado de um objeto "GameObject" principal (provavelmente `GameContext` ou `LevelState`) a partir de stream de save. |
| `0x00422080` | `Save_WriteObject` | Serializa o mesmo objeto para stream de save. Espelha `Read` exatamente. |
| `0x00422360` | `MarkerObj_Ctor` | Construtor de `MarkerObj` (marcadores de UI/mapa). Seta VTable `0x0044238C`. |
| `0x00422380` | `BBB_DrawAgentMarkers` | Desenha marcadores de todos os agentes ativos (loop 1..12). Destaca agente atual (amarelo `0xFFFF`) vs outros (branco `0x1F` ou azul `0xF800`). Usa VTable offset `0x1C` (DrawRect). |
| `0x00422420` | `AgentObj_Ctor` | Construtor de `AgentObj`. Seta VTable `0x004423C4`. Zera campos `+0x2D0..+0x2DC` (provavelmente `needs`/timers). Seta `+0x2DC = 1` (flag ativo?). |
| `0x00422590` | `BBB_TakeScreenshot` | Captura tela: itera `Shot_%04d.bmp` até achar slot livre (max 10000), trava surface (`FUN_0042d8c0`), salva BMP (`FUN_0042f570`). |
| `0x00422600` | `BBB_UpdateCameraScroll` | Calcula `camera_x/y` e `camera_tile_x/y` centrado no agente atual (`DAT_004491DC`). Offsets hardcoded: centro tela `0x128`/`0xA4` (296/164), tile `48x24` (`0x30`/`0x18`). |
| `0x00422680` | `PresentFrame` | Apresenta frame: `IDirectDrawSurface::Blt`/`Flip` (offset `0x24` no VTable `DAT_0044B9F8`) + `WaitForVerticalBlank`/Flip (offset `0x2C`). Usa `camera_x/y` como offset de origem. |
| `0x004226D0` | `InitBaseObject` | Zera struct base (10 dwords). Provavelmente base de `PoolBlock` ou `GameObject`. |
| `0x004226F0` | `Pool_InsertBlock` | Inicializa pool de blocos fixos (`block_size`, `block_count`). Aloca array de headers (`count * 8`) + data (`count * size`). Inicializa free-list encadeada. Retorna `bool`. |
| `0x004227B0` | `Pool_LookupBlock` | Aloca bloco do pool (pop free-list), escreve `id` (u16), `size` (u16), copia `param_3` bytes de `param_2` para data. Retorna `bool`. |
| `0x00422840` | `Pool_RemoveBlock` | Libera bloco por `id` (u16): remove da used-list, push no free-list. Atualiza head/tail/count. Retorna `bool`. |

---

## 2. Estruturas/Globais com Offsets Observados

### `GameContext` / `SaveObject` (`this` em `Save_ReadObject`/`WriteObject`, tamanho ~0x264)
| Offset | Tamanho | Tipo Provável | Nota |
| :--- | :--- | :--- | :--- |
| `+0x68` | 0x40 (64) | `char[64]` | Nome / String ID |
| `+0xA8` | 0x80 (128) | `char[128]` | Descrição / Path |
| `+0x128` | 0x34 (52) | `AgentState[?]` | Estado agente 1? |
| `+0x15C` | 0x34 (52) | `AgentState[?]` | Estado agente 2? |
| `+0x190` | 0x34 (52) | `AgentState[?]` | Estado agente 3? (offset 400 dec) |
| `+0x1C4` | 0x0D (13) | `uint8_t[13]` | Flags / Inventário pequeno |
| `+0x1D1` | 0x0D (13) | `uint8_t[13]` | Flags / Inventário pequeno |
| `+0x1E0` | 0x10 (16) | `uint32_t[4]` | Timers / Counters |
| `+0x1F0` | 0x04 | `uint32_t` | `current_agent_idx` / `turn` |
| `+0x1F4` | 0x04 | `uint32_t` | `frame_count` / `time` |
| `+0x1F8`..`+0x250` | 0x04 c/u | `uint32_t[23]` | Array de variáveis globais / flags de missão |
| `+0x254` | 0x02 | `uint16_t` | `camera_tile_x` (inferência) |
| `+0x256` | 0x02 | `uint16_t` | `camera_tile_y` (inferência) |
| `+0x258` | 0x02 | `uint16_t` | `screen_w` / `map_w` (600 dec) |
| `+0x25A` | 0x01 | `uint8_t` | Flag `paused` / `menu_open` |
| `+0x25B` | 0x01 | `uint8_t` | Flag `sound_on` |
| `+0x25C` | 0x01 | `uint8_t` | Flag `music_on` |
| `+0x260` | 0x04 | `uint32_t` | `rng_seed` / `checksum` |

### `Pool` (`this` em `Pool_*`)
| Offset | Tipo | Campo |
| :--- | :--- | :--- |
| `+0x00` | `PoolHeader*` | `headers` (array `[count]` de `{uint16_t id; uint16_t size; uint32_t next;}`) |
| `+0x04` | `void*` | `data_blocks` (array `[count]` de `block_size`) |
| `+0x08` | `uint32_t` | `block_size` |
| `+0x0C` | `uint32_t` | `block_count` |
| `+0x10` | `uint32_t` | `used_head` (index 1-based) |
| `+0x14` | `uint32_t` | `used_tail` (index 1-based) |
| `+0x20` | `uint32_t` | `free_head` (index 1-based, 0 = vazio) |
| `+0x24` | `uint32_t` | `used_count` |

### `Agent` (apontado por `DAT_0044958C+0x40` -> `Agent*[13]`)
| Offset | Tipo | Campo |
| :--- | :--- | :--- |
| `+0x38` | `int16_t` | `world_x` |
| `+0x3A` | `int16_t` | `world_y` |
| `+0x54` | `int16_t` | `screen_x` (projetado) |
| `+0x56` | `int16_t` | `screen_y` (projetado) |

### `CameraContext` (`param_1` em `BBB_UpdateCameraScroll`/`PresentFrame`)
| Offset | Tipo | Campo |
| :--- | :--- | :--- |
| `+0x2B8` | `int32_t` | `camera_x` (pixel) |
| `+0x2BC` | `int32_t` | `camera_y` (pixel) (700 dec) |
| `+0x2C0` | `int32_t` | `camera_tile_x` |
| `+0x2C4` | `int32_t` | `camera_tile_y` |

### Globais Críticos
| Endereço | Nome Sugerido | Tipo | Uso |
| :--- | :--- | :--- | :--- |
| `0x004491CC` | `g_agent_active_flags` | `uint8_t[13]` | Flag ativo por slot agente (1..12). |
| `0x004491DC` | `g_current_agent_idx` | `uint16_t` | Índice do agente controlado (0..12). |
| `0x0044958C` | `g_game_ptr` | `void*` | Ponteiro base para `Agent*[13]` em `+0x40`. |
| `0x0044B9F8` | `g_dd_surface_vtable` | `IDirectDrawSurfaceVtbl*` | VTable da surface primária/backbuffer. |
| `0x0044B9FC` | `g_dd_surface` | `IDirectDrawSurface*` | Surface alvo para screenshot/present. |
| `0x00449350` | `g_mem_allocator` | `MemAllocator*` | Contexto do allocator custom (`FUN_00429480`). |

---

## 3. Mapeamento para Módulos `src/` e Lacunas

| Função | Módulo Alvo | O que Falta no Módulo (`src/<mod>/`) |
| :--- | :--- | :--- |
| `Save_ReadObject`, `Save_WriteObject` | **save** | `SaveContext` struct; `save_read_buf`/`save_write_buf` (wrappers de `FUN_00439008`/`FUN_00438791`); `GameState_Save`/`Load` que chamam estes. |
| `MarkerObj_Ctor`, `AgentObj_Ctor` | **object** | Definição `ObjectVTable`, `MarkerObj`, `AgentObj` (herança); `Object_Create` factory; `Object_Destroy`. |
| `BBB_DrawAgentMarkers` | **object** / **scene** | `Scene_RenderMarkers`; `Renderer_DrawRect` (impl. offset `0x1C` VTable); `Agent_GetScreenPos`. |
| `BBB_UpdateCameraScroll` | **move** / **iso** | `Camera_Update(target_x, target_y)`; `WorldToScreen` / `ScreenToWorld`; Constantes `TILE_W=48`, `TILE_H=24`, `SCREEN_CENTER_X=296`, `SCREEN_CENTER_Y=164`. |
| `PresentFrame` | **graph** / **window** | `Graph_Present(camera_x, camera_y)`; `DD_Surface_Blt`/`Flip` wrappers; `VSync_Wait`. |
| `BBB_TakeScreenshot` | **graph** | `Graph_SaveScreenshot(base_name)`; `Surface_Lock`/`Unlock`; `BMP_WriteFile`. |
| `Pool_InsertBlock`, `Lookup`, `Remove` | **fsm** / **dat** | `Pool` struct + API (`Pool_Init`, `Pool_Alloc`, `Pool_Free`, `Pool_Shutdown`); Integração com `MemAllocator` (`FUN_00429480`). |
| `InitBaseObject` | **object** / **fsm** | `Object_ZeroInit` / `PoolHeader_Init`. |

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integrar)

```c
// ============================================================
// src/save/save.h
// ============================================================
typedef struct SaveContext SaveContext; // Opaco, implementado em save.c

// Primitivas de I/O (implementar sobre FILE* ou buffer)
bool save_read(SaveContext* ctx, void* dst, size_t size, size_t count);
bool save_write(SaveContext* ctx, const void* src, size_t size, size_t count);

// Estrutura do objeto salvo (Tamanho 0x264 = 612 bytes)
#pragma pack(push, 1)
typedef struct GameSaveData {
    char        name[0x40];       // +0x068
    char        desc[0x80];       // +0x0A8
    uint8_t     agent_state_1[0x34]; // +0x128
    uint8_t     agent_state_2[0x34]; // +0x15C
    uint8_t     agent_state_3[0x34]; // +0x190 (offset 400)
    uint8_t     flags_a[0x0D];    // +0x1C4
    uint8_t     flags_b[0x0D];    // +0x1D1
    uint32_t    timers[4];        // +0x1E0
    uint32_t    current_agent;    // +0x1F0
    uint32_t    frame_count;      // +0x1F4
    uint32_t    global_vars[23];  // +0x1F8 .. +0x250 (23 * 4 = 0x5C)
    uint16_t    cam_tile_x;       // +0x254
    uint16_t    cam_tile_y;       // +0x256
    uint16_t    map_width;        // +0x258 (valor 600)
    uint8_t     paused;           // +0x25A
    uint8_t     sound_on;         // +0x25B
    uint8_t     music_on;         // +0x25C
    uint8_t     _pad_25D[3];
    uint32_t    rng_seed;         // +0x260
} GameSaveData;
#pragma pack(pop)

// API Pública
bool GameSave_Load(SaveContext* ctx, GameSaveData* out);
bool GameSave_Save(SaveContext* ctx, const GameSaveData* in);

// ============================================================
// src/save/save.c
// ============================================================
bool GameSave_Load(SaveContext* ctx, GameSaveData* out) {
    // Offsets relativos ao início de GameSaveData (this+0x68 no original)
    // O original lê de this+0x68. Assumimos que 'out' aponta para o início da struct.
    // Ajuste: original this+0x68 == &out->name.
    if (!save_read(ctx, &out->name, 0x40, 1)) return false;
    if (!save_read(ctx, &out->desc, 0x80, 1)) return false;
    if (!save_read(ctx, &out->agent_state_1, 0x34, 1)) return false;
    if (!save_read(ctx, &out->agent_state_2, 0x34, 1)) return false;
    if (!save_read(ctx, &out->agent_state_3, 0x34, 1)) return false;
    if (!save_read(ctx, &out->flags_a, 0x0D, 1)) return false;
    if (!save_read(ctx, &out->flags_b, 0x0D, 1)) return false;
    if (!save_read(ctx, &out->timers, 0x10, 1)) return false; // 16 bytes = 4 u32
    if (!save_read(ctx, &out->current_agent, 4, 1)) return false;
    if (!save_read(ctx, &out->frame_count, 4, 1)) return false;
    
    // Loop 23 vars (0x1F8 a 0x250)
    for (int i = 0; i < 23; ++i) {
        if (!save_read(ctx, &out->global_vars[i], 4, 1)) return false;
    }
    if (!save_read(ctx, &out->cam_tile_x, 2, 1)) return false;
    if (!save_read(ctx, &out->cam_tile_y, 2, 1)) return false;
    if (!save_read(ctx, &out->map_width, 2, 1)) return false;
    if (!save_read(ctx, &out->paused, 1, 1)) return false;
    if (!save_read(ctx, &out->sound_on, 1, 1)) return false;
    if (!save_read(ctx, &out->music_on, 1, 1)) return false;
    if (!save_read(ctx, &out->rng_seed, 4, 1)) return false;
    return true;
}

bool GameSave_Save(SaveContext* ctx, const GameSaveData* in) {
    // Espelha Load com save_write
    if (!save_write(ctx, &in->name, 0x40, 1)) return false;
    if (!save_write(ctx, &in->desc, 0x80, 1)) return false;
    if (!save_write(ctx, &in->agent_state_1, 0x34, 1)) return false;
    if (!save_write(ctx, &in->agent_state_2, 0x34, 1)) return false;
    if (!save_write(ctx, &in->agent_state_3, 0x34, 1)) return false;
    if (!save_write(ctx, &in->flags_a, 0x0D, 1)) return false;
    if (!save_write(ctx, &in->flags_b, 0x0D, 1)) return false;
    if (!save_write(ctx, &in->timers, 0x10, 1)) return false;
    if (!save_write(ctx, &in->current_agent, 4, 1)) return false;
    if (!save_write(ctx, &in->frame_count, 4, 1)) return false;
    for (int i = 0; i < 23; ++i) {
        if (!save_write(ctx, &in->global_vars[i], 4, 1)) return false;
    }
    if (!save_write(ctx, &in->cam_tile_x, 2, 1)) return false;
    if (!save_write(ctx, &in->cam_tile_y, 2, 1)) return false;
    if (!save_write(ctx, &in->map_width, 2, 1)) return false;
    if (!save_write(ctx, &in->paused, 1, 1)) return false;
    if (!save_write(ctx, &in->sound_on, 1, 1)) return false;
    if (!save_write(ctx, &in->music_on, 1, 1)) return false;
    if (!save_write(ctx, &in->rng_seed, 4, 1)) return false;
    return true;
}

// ============================================================
// src/fsm/pool.h
// ============================================================
typedef struct PoolHeader {
    uint16_t id;
    uint16_t data_size;
    uint32_t next; // Index 1-based, 0 = null
} PoolHeader;

typedef struct Pool {
    PoolHeader* headers;   // Array [block_count]
    uint8_t*    data;      // Array [block_count * block_size]
    uint32_t    block_size;
    uint32_t    block_count;
    uint32_t    used_head; // Index 1-based
    uint32_t    used_tail; // Index 1-based
    uint32_t    free_head; // Index 1-based
    uint32_t    used_count;
} Pool;

bool Pool_Init(Pool* p, uint32_t block_size, uint32_t block_count, MemAllocator* alloc);
void Pool_Shutdown(Pool* p, MemAllocator* alloc);
void* Pool_Alloc(Pool* p, uint16_t id, const void* src, uint32_t size); // Retorna ptr para data ou NULL
bool Pool_Free(Pool* p, uint16_t id); // Libera primeira ocorrência do ID

// ============================================================
// src/fsm/pool.c
// ============================================================
bool Pool_Init(Pool* p, uint32_t block_size, uint32_t block_count, MemAllocator* alloc) {
    memset(p, 0, sizeof(Pool));
    p->block_size = block_size;
    p->block_count = block_count;

    // Headers: block_count * sizeof(PoolHeader) -> original alocava block_count * 8
    p->headers = (PoolHeader*)Mem_Alloc(alloc, block_count * sizeof(PoolHeader), __FILE__, __LINE__);
    if (!p->headers) return false;

    // Data: block_count * block_size
    p->data = (uint8_t*)Mem_Alloc(alloc, block_count * block_size, __FILE__, __LINE__);
    if (!p->data) { Mem_Free(alloc, p->headers); return false; }

    // Init Free List (indices 1..block_count-1). Index 0 unused? Original usa 1-based.
    // Original: for uVar3 = 1; uVar3 < count-1; uVar3++ -> headers[uVar3].next = uVar3+1
    // free_head = 1.
    p->free_head = (block_count > 1) ? 1 : 0;
    for (uint32_t i = 1; i < block_count; ++i) {
        p->headers[i].next = (i + 1 < block_count) ? (i + 1) : 0;
        p->headers[i].id = 0;
        p->headers[i].data_size = 0;
    }
    if (block_count > 0) p->headers[0].next = 0; // Sentinela

    p->used_head = 0;
    p->used_tail = 0;
    p->used_count = 0;
    return true;
}

void* Pool_Alloc(Pool* p, uint16_t id, const void* src, uint32_t size) {
    if (p->free_head == 0) return NULL; // Pool cheio

    uint32_t idx = p->free_head;
    p->free_head = p->headers[idx].next;

    // Add to Used List (Tail)
    if (p->used_tail == 0) {
        p->used_head = p->used_tail = idx;
    } else {
        p->headers[p->used_tail].next = idx;
        p->used_tail = idx;
    }
    p->headers[idx].next = 0; // Fim da lista used
    p->headers[idx].id = id;
    p->headers[idx].data_size = (uint16_t)size;
    p->used_count++;

    // Copy Data
    uint8_t* dst = p->data + idx * p->block_size;
    if (src && size > 0) {
        if (size > p->block_size) size = p->block_size; // Clamp (inferência segurança)
        memcpy(dst, src, size);
    }
    return dst;
}

bool Pool_Free(Pool* p, uint16_t id) {
    uint32_t prev = 0;
    uint32_t curr = p->used_head;

    while (curr != 0) {
        if (p->headers[curr].id == id) {
            // Unlink from used list
            if (prev == 0) p->used_head = p->headers[curr].next;
            else p->headers[prev].next = p->headers[curr].next;

            if (curr == p->used_tail) p->used_tail = prev;

            // Push to free list (Head)
            p->headers[curr].next = p->free_head;
            p->free_head = curr;
            p->headers[curr].id = 0;
            p->headers[curr].data_size = 0;
            p->used_count--;
            return true;
        }
        prev = curr;
        curr = p->headers[curr].next;
    }
    return false; // Not found
}

// ============================================================
// src/object/agent.h
// ============================================================
#define MAX_AGENTS 13 // 0..12, 0 unused?

typedef struct Agent {
    int16_t world_x;  // +0x38
    int16_t world_y;  // +0x3A
    int16_t screen_x; // +0x54
    int16_t screen_y; // +0x56
    // ... outros campos ...
} Agent;

typedef struct MarkerObj {
    void* vtable; // 0x0044238C
} MarkerObj;

typedef struct AgentObj {
    void* vtable; // 0x004423C4
    uint32_t field_2D0[4]; // +0x2D0..+0x2DC (zerados no ctor)
    // field_2DC = 1 no final do ctor
} AgentObj;

extern Agent* g_agents[MAX_AGENTS]; // Apontado por DAT_0044958C+0x40
extern uint8_t g_agent_active[MAX_AGENTS]; // DAT_004491CC
extern uint16_t g_current_agent_idx; // DAT_004491DC

void MarkerObj_Ctor(MarkerObj* m);
void AgentObj_Ctor(AgentObj* a);
void Scene_RenderAgentMarkers(Renderer* r); // BBB_DrawAgentMarkers

// ============================================================
// src/object/agent.c
// ============================================================
// VTable offsets (inferência baseada em uso em BBB_DrawAgentMarkers)
// vtable[0x1C/4] -> DrawRect(int surface, int x, int y, uint16_t color, int w, int h)
typedef void (*DrawRectFn)(int surf, int x, int y, uint16_t color, int w, int h);

void Scene_RenderAgentMarkers(Renderer* r) {
    // FUN_004282D0((int)param_1); // Prep markers? Ignorado se não necessário.
    
    for (uint32_t i = 1; i < MAX_AGENTS; ++i) { // Loop 1..12 (0xD)
        if (g_agent_active[i] && i != g_current_agent_idx) {
            Agent* ag = g_agents[i];
            if (!ag) continue;
            
            uint16_t color = (i < 7) ? 0x1F : 0xF800; // Branco/Azul (inferência: 0x1F=Azul escuro? 0xF800=Vermelho? 565 RGB)
            // Original: uVar3 = 0x1F (i<7) else 0xF800.
            // Chamada VTable offset 0x1C (7º entry)
            DrawRectFn draw = (DrawRectFn)r->vtable[7]; // Assumindo renderer compatível
            draw(0, ag->screen_x, ag->screen_y, color, 2, 2);
        }
    }
    
    // Desenha agente atual por último (por cima) em Amarelo (0xFFFF)
    Agent* cur = g_agents[g_current_agent_idx];
    if (cur) {
        DrawRectFn draw = (DrawRectFn)r->vtable[7];
        draw(0, cur->screen_x, cur->screen_y, 0xFFFF, 2, 2);
    }
}

// ============================================================
// src/move/camera.h
// ============================================================
typedef struct Camera {
    int32_t x, y;       // Pixel offset (camera_x, camera_y)
    int32_t tile_x, tile_y; // Tile coords
} Camera;

#define TILE_W 48
#define TILE_H 24
#define SCREEN_CENTER_X 296 // 0x128
#define SCREEN_CENTER_Y 164 // 0xA4

void Camera_Update(Camera* cam, const Agent* target);

// ============================================================
// src/move/camera.c
// ============================================================
void Camera_Update(Camera* cam, const Agent* target) {
    // BBB_UpdateCameraScroll logic
    int32_t target_px = target->world_x;
    int32_t target_py = target->world_y;

    // Camera pixel coords (top-left)
    cam->x = target_px - SCREEN_CENTER_X;
    cam->y = target_py - SCREEN_CENTER_Y;

    // Clamp/Adjust logic original:
    // if (cam->x < 0) cam->x = target_px - 0x158 (344); 
    // Parece ajuste para borda esquerda? Mantido fiel.
    int32_t tile_x_calc = cam->x;
    if (tile_x_calc < 0) tile_x_calc = target_px - 344; // 0x158
    cam->tile_x = tile_x_calc / TILE_W;

    int32_t tile_y_calc = cam->y;
    if (tile_y_calc < 0) tile_y_calc -= 24; // 0x18 (ajuste arredondamento negativo)
    cam->tile_y = tile_y_calc / TILE_H;
}

// ============================================================
// src/graph/present.h
// ============================================================
typedef struct DDSurface DDSurface; // Opaco

void Graph_Present(DDSurface* surf, const Camera* cam);
void Graph_Screenshot(const char* fmt); // Ex: "Shot_%04d.bmp"

// ============================================================
// src/graph/present.c
// ============================================================
// VTable offsets para IDirectDrawSurface7 (inferência)
// 0x24/4 = 9 -> Blt / Render
// 0x2C/4 = 11 -> Flip / Present
typedef HRESULT (*Surf_RenderFn)(DDSurface*, int32_t src_x, int32_t src_y);
typedef HRESULT (*Surf_PresentFn)(DDSurface*);

void Graph_Present(DDSurface* surf, const Camera* cam) {
    Surf_RenderFn render = (Surf_RenderFn)surf->vtable[9];
    Surf_PresentFn present = (Surf_PresentFn)surf->vtable[11];
    
    // Original passa camera_x, camera_y como args para offset 0x24
    render(surf, cam->x, cam->y);
    present(surf);
}

void Graph_Screenshot(const char* fmt) {
    char fname[260];
    int idx = 0;
    WIN32_FIND_DATAA fd;
    HANDLE h;

    do {
        snprintf(fname, sizeof(fname), fmt, idx);
        h = FindFirstFileA(fname, &fd);
        if (h == INVALID_HANDLE_VALUE) break;
        FindClose(h);
        idx++;
    } while (idx < 10000);

    // FUN_0042d8c0 -> Lock/Prepare surface
    // FUN_0042f570 -> Save BMP (surface, filename, palette?)
    Surface_Lock(g_backbuffer); 
    BMP_Save(g_backbuffer, fname, NULL); 
    Surface_Unlock(g_backbuffer);
}

// ============================================================
// src/main/init.c (Exemplo de uso)
// ============================================================
void Game_Init() {
    Pool_Init(&g_fsm_pool, 256, 512, &g_alloc); // Exemplo tamanhos
    Camera_Init(&g_camera);
    // ...
}

void Game_Frame() {
    Agent* player = g_agents[g_current_agent_idx];
    Camera_Update(&g_camera, player);
    Scene_RenderAgentMarkers(&g_renderer);
    Graph_Present(g_backbuffer, &g_camera);
}
```

---

## 5. Riscos e Inferências (Marcados)

1.  **Layout `GameSaveData`**: Offsets baseados em `this+0x68`. **Assunção**: `this` aponta para struct maior (provavelmente `GameContext` global) e `Save_ReadObject` serializa apenas sub-seção. Se `this` *é* a struct de save, offsets absolutos no relatório estão corretos, mas struct começa em `0x68`. **Risco**: Padding/Alignment entre `flags_b` (0x1D1+0xD=0x1DE) e `timers` (0x1E0) -> 2 bytes padding. `global_vars` count 23 inferido pela contagem de calls (0x1F8 a 0x250 passo 4).
2.  **Pool Header Size**: Original aloca `count * 8` para headers. `PoolHeader` definido como 8 bytes (`u16 id, u16 size, u32 next`). **Confirmado**.
3.  **Pool Indexing**: **Inferência forte**: Pool usa índices **1-based** (0 = NULL). `free_head` inicia em 1. `used_head/tail` 0 = vazio. Lógica `Pool_RemoveBlock` confirma manipulação de lista encadeada via índices.
4.  **VTable Offset 0x1C (Draw)**: **Inferência**: `**(code**)(*param_1 + 0x1C)` chamado com `(surf, x, y, color, w, h)`. Assumido `DrawRect` ou `DrawSprite`. Índice 7 (0x1C/4).
5.  **Cores (0x1F, 0xF800, 0xFFFF)**: **Inferência**: Formato 16-bit RGB565. `0xFFFF`=Branco (originalmente amarelo? `0xFFE0` seria amarelo). `0xF800`=Vermelho. `0x1F`=Azul. Lógica `i<7` separa dois times/grupos.
6.  **Camera Math**: `0x128` (296), `0xA4` (164) -> Centro de tela 592x328? Ou 640x480 com offset UI. `0x158` (344) e `0x18` (24) ajustes de borda/arredondamento. **Risco**: Hardcoded constants. Precisam de `#define` configuráveis.
7.  **`FUN_004282D0` em `DrawAgentMarkers`**: Chamada pré-loop com `param_1` (renderer?). Pode ser `Renderer_BeginMarkers`. **Faltando** no pseudocódigo.
8.  **`AgentObj` fields `+0x2D0`**: Zeros + `+0x2DC=1`. Tamanho `AgentObj` > 0x2DC. **Inferência**: Array de 4 `uint32_t` (needs/timers) + flag ativo.
9.  **`DAT_0044958C + 0x40`**: **Inferência**: `g_game_ptr->agent_slots`. Acesso `g_agents[idx]`.
10. **`PresentFrame` Args**: Passa `camera_x, camera_y` para `Blt`/`Render`. **Inferência**: Engine faz scroll via source rect offset na surface.
11. **`MemAllocator` (`FUN_00429480`)**: Assinatura `(ctx, size, file, line)`. Wrapper `Mem_Alloc` necessário.
12. **`BBB_TakeScreenshot`**: Usa `FindFirstFileA` para achar índice livre. **Risco**: Race condition se múltiplas instâncias. `FUN_0042d8c0`/`FUN_0042f570` são DirectDraw `Lock` + `DIB` write.