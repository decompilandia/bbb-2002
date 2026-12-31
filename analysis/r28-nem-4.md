# Análise de Implementação Jogável: BBB 2002 (baseado em `clean-27.c`)

## 1. Mapeamento Função → Módulo `src/`

| Função (Endereço) | Módulo Sugerido (`src/`) | Responsabilidade Principal |
| :--- | :--- | :--- |
| `VideoComponent_ctor` (00428510) | `video/video_component.c` | Inicialização do dispositivo de vídeo, superfícies, paletas e buffers. |
| `VideoComponent_Reset` (00428760) | `video/video_component.c` | Reset de estado (troca de resolução, modo janela/tela cheia, loss de device). |
| `VideoComponent_Destroy` (00429230) | `video/video_component.c` | Liberação de recursos gráficos (VRAM, surfaces, DCs). |
| `Convert8bppBlock_To16bpp` (00429340) | `video/convert.c` | Blitting software: conversão 8bpp (indexado/paleta) → 16bpp (565/555). |
| `Convert8bppBlock_To16bpp_Reverse` (004293a0) | `video/convert.c` | Versão espelhada/horizontal-flip do conversor acima (sprites virados). |
| `MemPool_ctor` (00429400) | `memory/mempool.c` | Inicialização de arena/pool de memória fixa (linear/stack-like). |
| `MemPool_AlignSize` (00429450) | `memory/mempool.c` | Utilitário de alinhamento (potência de 2) para alocações SIMD/GPU. |
| `MemPool_Alloc` (00429480) | `memory/mempool.c` | Alocação rápida (bump pointer) com alinhamento. |
| `MemPool_Free` (00429a40) | `memory/mempool.c` | **Provavelmente no-op ou reset total** (pool estilo frame/arena). |
| `MemPool_CheckExisting` (00429ca0) | `memory/mempool.c` | Debug/Integridade: verifica se ponteiro pertence ao pool. |
| `MemPool_Helper` (00429e00) | `memory/mempool.c` | Função interna (expandir pool? alocar bloco grande?). |
| `ErrorLog_Add` (00429e30) | `core/errorlog.c` | Logging de erros/warnings em arquivo/console/OutputDebugString. |

---

## 2. Estruturas de Dados Inferidas (Headers Necessários)

```c
// src/video/video_component.h
typedef struct VideoComponent VideoComponent;
struct VideoComponent {
    // Device/Window
    HWND            hWnd;
    HINSTANCE       hInstance;
    IDirectDraw*    lpDD;           // (inferência) DirectDraw 1/2/7
    IDirectDrawSurface* lpPrimary;
    IDirectDrawSurface* lpBackBuffer;
    
    // Formato
    int             width, height;
    int             bpp;            // Target: 16 (565/555)
    DDPIXELFORMAT   pixelFormat;    // Máscaras R/G/B confirmadas no conversor
    
    // Paleta (essencial para 8bpp source)
    IDirectDrawPalette* lpPalette;  // 256 entradas
    PALETTEENTRY    palette[256];   // Cópia CPU para conversão software
    
    // Software Rendering Support
    void*           sysMemBackBuffer; // Buffer RAM 16bpp (se blit software)
    int             sysMemPitch;
    
    // Estado
    bool            isFullscreen;
    bool            isInitialized;
};

// src/memory/mempool.h
typedef struct MemPool MemPool;
struct MemPool {
    uint8_t*        baseAddr;       // Início do bloco bruto (VirtualAlloc/malloc)
    size_t          totalSize;      // Tamanho total da arena
    uint8_t*        currentPtr;     // Bump pointer (próximo byte livre)
    uint8_t*        endPtr;         // baseAddr + totalSize
    // (inferência) Bloco de metadados para debug/leak detection
    void*           debugListHead;  
};

// src/core/errorlog.h
typedef struct ErrorLog ErrorLog;
struct ErrorLog {
    FILE*           logFile;
    char            buffer[1024];
    int             errorCount;
};
```

---

## 3. O Que Falta Para Implementação Jogável (Gaps Críticos)

| Sistema | Status em `clean-27.c` | Ação Necessária |
| :--- | :--- | :--- |
| **Game Loop Principal** | ❌ Ausente | `WinMain`, `PeekMessage`, `Game_Update`, `Game_Render`. |
| **Input System** | ❌ Ausente | `src/input/` (DirectInput 8: teclado, mouse, joystick). |
| **Audio System** | ❌ Ausente | `src/audio/` (DirectSound: mixer, streaming, SFX, música). |
| **Resource Manager** | ❌ Ausente | `src/resource/` (Carregar .PAK/.DAT, sprites 8bpp, paletas, maps). |
| **Scene/State Manager** | ❌ Ausente | `src/game/` (Menu, Gameplay, Cutscene, Pause stack). |
| **Entity/ECS System** | ❌ Ausente | `src/game/entity.c` (Player, NPCs, Câmera, Colisão). |
| **Scripting/Logic** | ❌ Ausente | `src/script/` (Bytecode VM ou Lua para lógica de missões BBB). |
| **Renderer High-Level** | Parcial (Low-level apenas) | `src/video/renderer.c` (DrawSprite, DrawTilemap, DrawText, Present). |
| **Palette Management** | Implícito | `video/palette.c` (Fade in/out, troca de paleta por nível/hora). |
| **Save/Load** | ❌ Ausente | `src/save/` (Serialização de estado do jogo). |
| **Config/INI** | ❌ Ausente | `src/core/config.c` (Resolução, volume, controles). |

---

## 4. Pseudocódigo C: Núcleo Faltante (Playable Skeleton)

### 4.1. `src/main.c` — Entry Point & Loop
```c
#include "core/errorlog.h"
#include "video/video_component.h"
#include "memory/mempool.h"
#include "game/game.h"       // NOVO
#include "input/input.h"     // NOVO
#include "audio/audio.h"     // NOVO

// Pools Globais (estilo engine 2002)
MemPool g_SystemPool;   // 4-8 MB: Engine, Video, Audio
MemPool g_LevelPool;    // 16-32 MB: Assets do nível atual (texturas, mapas, scripts)
MemPool g_FramePool;    // 1-2 MB: Alocações por frame (partículas, sort lists)

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    ErrorLog_Init("bbb2002.log");
    
    // 1. Init Memory
    MemPool_ctor(&g_SystemPool, 8 * 1024 * 1024);
    MemPool_ctor(&g_LevelPool, 32 * 1024 * 1024);
    MemPool_ctor(&g_FramePool, 2 * 1024 * 1024);

    // 2. Init Subsystems
    VideoComponent video;
    if (!VideoComponent_ctor(&video, hInst, 640, 480, 16, TRUE)) { // Fullscreen
        ErrorLog_Add("FALHA: VideoComponent_ctor");
        return -1;
    }
    Input_Init(video.hWnd);
    Audio_Init(video.hWnd);

    // 3. Load Initial State (Menu Principal)
    GameState* state = GameState_Create(GAME_STATE_MENU); // Aloca em g_SystemPool
    ResourceManager_PreloadMenuAssets(); // Carrega fontes, bg menu, cursor

    // 4. Main Loop
    MSG msg = {0};
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    const double targetDt = 1.0 / 60.0; // 60 FPS fixo (lógica)

    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            QueryPerformanceCounter(&now);
            double dt = (double)(now.QuadPart - last.QuadPart) / freq.QuadPart;
            
            if (dt >= targetDt) {
                last = now;
                
                // --- FRAME START ---
                MemPool_Reset(&g_FramePool); // Frame pool é resetado todo frame
                
                Input_Poll();
                GameState_Update(state, (float)dt); // Lógica, IA, Física
                
                VideoComponent_BeginScene(&video);  // Lock backbuffer / Clear
                GameState_Render(state, &video);    // Draw calls -> Convert8bpp...
                VideoComponent_EndScene(&video);    // Unlock / Flip / Present
                // --- FRAME END ---
                
                // State transition check (ex: Menu -> Gameplay)
                if (state->requestedNextState != GAME_STATE_NONE) {
                    GameState_Destroy(state);
                    MemPool_Reset(&g_LevelPool); // Limpa assets do nível anterior
                    state = GameState_Create(state->requestedNextState);
                    ResourceManager_LoadLevelAssets(state->levelID);
                }
            } else {
                Sleep(1); // Yield CPU
            }
        }
    }

    // 5. Shutdown
    GameState_Destroy(state);
    Audio_Shutdown();
    Input_Shutdown();
    VideoComponent_Destroy(&video);
    MemPool_Destroy(&g_FramePool);
    MemPool_Destroy(&g_LevelPool);
    MemPool_Destroy(&g_SystemPool);
    ErrorLog_Close();
    return 0;
}
```

### 4.2. `src/video/renderer.c` — High-Level Draw (Usa `Convert8bppBlock`)
```c
#include "video/video_component.h"
#include "video/convert.h"
#include "memory/mempool.h"

// Sprite fonte 8bpp (vindo do ResourceManager)
typedef struct Sprite8bpp {
    int width, height;
    int pitch;          // width alinhado (geralmente width)
    uint8_t* pixels;    // Índices de paleta (alocado no g_LevelPool)
    // Hotspot para rotação/escala futura
    int hotX, hotY;     
} Sprite8bpp;

void Renderer_DrawSprite(VideoComponent* vid, Sprite8bpp* spr, int dstX, int dstY, bool flipH) {
    // Clipping simples
    if (dstX + spr->width <= 0 || dstX >= vid->width) return;
    if (dstY + spr->height <= 0 || dstY >= vid->height) return;

    int srcX = 0, srcY = 0, drawW = spr->width, drawH = spr->height;
    int targetPitch = vid->sysMemPitch; // Pitch do buffer 16bpp (bytes)

    // Ajuste clipping esquerda/topo
    if (dstX < 0) { srcX = -dstX; drawW += dstX; dstX = 0; }
    if (dstY < 0) { srcY = -dstY; drawH += dstY; dstY = 0; }
    // Ajuste clipping direita/base
    if (dstX + drawW > vid->width)  drawW = vid->width - dstX;
    if (dstY + drawH > vid->height) drawH = vid->height - dstY;
    if (drawW <= 0 || drawH <= 0) return;

    // Ponteiros de destino (buffer RAM 16bpp)
    uint16_t* dst = (uint16_t*)((uint8_t*)vid->sysMemBackBuffer + dstY * targetPitch + dstX * 2);
    // Ponteiro de origem (sprite 8bpp)
    uint8_t* src = spr->pixels + srcY * spr->pitch + srcX;

    // Escolhe conversor baseado no flip
    if (flipH) {
        Convert8bppBlock_To16bpp_Reverse(src, spr->pitch, dst, targetPitch / 2, drawW, drawH, vid->palette);
    } else {
        Convert8bppBlock_To16bpp(src, spr->pitch, dst, targetPitch / 2, drawW, drawH, vid->palette);
    }
}

// Blit final: System RAM (16bpp) -> VRAM (Backbuffer)
void VideoComponent_Present(VideoComponent* vid) {
    // Lock VRAM Backbuffer
    DDSURFACEDESC2 desc = { sizeof(desc) };
    vid->lpBackBuffer->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL);
    
    // Memcpy rápido linha a linha (pitches podem diferir)
    uint8_t* vram = (uint8_t*)desc.lpSurface;
    uint8_t* sys  = (uint8_t*)vid->sysMemBackBuffer;
    int vramPitch = desc.lPitch;
    int sysPitch  = vid->sysMemPitch;
    int copyWidth = vid->width * 2; // 16bpp = 2 bytes
    
    for (int y = 0; y < vid->height; y++) {
        memcpy(vram, sys, copyWidth);
        vram += vramPitch;
        sys  += sysPitch;
    }
    
    vid->lpBackBuffer->Unlock(NULL);
    // Flip ou Blt Primary
    if (vid->isFullscreen) vid->lpPrimary->Flip(NULL, DDFLIP_WAIT);
    else vid->lpPrimary->Blt(NULL, vid->lpBackBuffer, NULL, DDBLT_WAIT, NULL);
}
```

### 4.3. `src/memory/mempool.c` — Implementação Crítica (Baseado em padrões 2002)
```c
#include "memory/mempool.h"
#include "core/errorlog.h"

bool MemPool_ctor(MemPool* pool, size_t size) {
    // Reserva espaço de endereço (Windows: VirtualAlloc para páginas guard no final?)
    pool->baseAddr = (uint8_t*)VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!pool->baseAddr) {
        ErrorLog_Add("MemPool_ctor: VirtualAlloc falhou size=%zu", size);
        return false;
    }
    pool->totalSize = size;
    pool->currentPtr = pool->baseAddr;
    pool->endPtr = pool->baseAddr + size;
    pool->debugListHead = NULL;
    return true;
}

void MemPool_Destroy(MemPool* pool) {
    if (pool->baseAddr) VirtualFree(pool->baseAddr, 0, MEM_RELEASE);
    memset(pool, 0, sizeof(MemPool));
}

// Alinhamento potência de 2
size_t MemPool_AlignSize(size_t size, size_t alignment) {
    return (size + alignment - 1) & ~(alignment - 1);
}

void* MemPool_Alloc(MemPool* pool, size_t size, size_t alignment) {
    size_t alignedSize = MemPool_AlignSize(size, alignment);
    uint8_t* alignedPtr = (uint8_t*)MemPool_AlignSize((size_t)pool->currentPtr, alignment);
    
    if (alignedPtr + alignedSize > pool->endPtr) {
        ErrorLog_Add("MemPool_Alloc: OUT OF MEMORY (req %zu, align %zu)", size, alignment);
        // Em engine 2002: costuma travar (DebugBreak) ou retornar NULL
        __debugbreak(); 
        return NULL;
    }
    
    pool->currentPtr = alignedPtr + alignedSize;
    memset(alignedPtr, 0, alignedSize); // Zero-fill padrão segurança
    
    // (inferência) Debug: adiciona à lista ligada se debug ativo
    return alignedPtr;
}

// Frame/Level Pool: Free não faz nada individual. Reset aponta currentPtr para base.
void MemPool_Reset(MemPool* pool) {
    pool->currentPtr = pool->baseAddr;
    // (inferência) Limpa debug list
}

// System Pool (persistente): Free real necessário? Raro. 
// Se implementado: requer header de bloco (size + flags) antes do ptr user.
// Dado FUN_00429a40 ser chamado "Free", mas pool ser linear:
// Provavelmente MemPool_Free == MemPool_Reset OU é um pool "Heap" separado (dlmalloc style).
// Assumindo Arena/Frame Pool: Free é NOP.
void MemPool_Free(MemPool* pool, void* ptr) {
    (void)pool; (void)ptr; 
    // NOP para Arena Allocator. 
    // Se for Heap Pool real, implementar free-list/coalesce aqui.
}
```

### 4.4. `src/game/gamestate.h` — Máquina de Estados Mínima
```c
typedef enum GameStateType {
    GAME_STATE_NONE = 0,
    GAME_STATE_BOOT,      // Splash/Logos
    GAME_STATE_MENU,      // Main Menu
    GAME_STATE_GAMEPLAY,  // Fase BBB (Casa, Provas, Paredão)
    GAME_STATE_CUTSCENE,  // Vídeos/Dialogos
    GAME_STATE_PAUSE,
    GAME_STATE_GAMEOVER
} GameStateType;

typedef struct GameState GameState;
typedef void (*StateUpdateFn)(GameState*, float dt);
typedef void (*StateRenderFn)(GameState*, VideoComponent*);
typedef void (*StateDestroyFn)(GameState*);

struct GameState {
    GameStateType type;
    GameStateType requestedNextState;
    int levelID; // ID do nível/mapa atual
    
    // VTables manuais (C OOP style)
    StateUpdateFn Update;
    StateRenderFn Render;
    StateDestroyFn Destroy;
    
    // Dados específicos (union ou void* para struct derivada)
    void* data; 
};

// Factory
GameState* GameState_Create(GameStateType type); // Aloca em g_SystemPool
void GameState_Destroy(GameState* state);

// Exemplo Gameplay State
typedef struct GameplayData {
    Entity* player;
    EntityList* entities;
    Tilemap* map;
    Camera camera;
    // Script VM context
    ScriptContext* script;
} GameplayData;

void Gameplay_Update(GameState* state, float dt) {
    GameplayData* gd = (GameplayData*)state->data;
    Input_Poll(); // Já polado no main, mas pode checar estado aqui
    Entity_UpdateAll(gd->entities, dt);
    Script_RunFrame(gd->script);
    Camera_Follow(&gd->camera, gd->player);
    // Check win/lose/transition
}

void Gameplay_Render(GameState* state, VideoComponent* vid) {
    GameplayData* gd = (GameplayData*)state->data;
    // 1. Background (Tilemap 8bpp -> 16bpp)
    Tilemap_Render(gd->map, vid, &gd->camera);
    // 2. Entities (Sprites 8bpp)
    Entity_RenderAll(gd->entities, vid, &gd->camera);
    // 3. UI/HUD (Font 8bpp)
    HUD_Render(gd->player, vid);
}
```

---

## 5. Checklist de Integração Imediata (Para Compilar e Rodar "Algo")

1.  **`WinMain`** implementado em `src/main.c`.
2.  **`VideoComponent_ctor`**: Criar janela (`CreateWindowEx`), `DirectDrawCreate`, `SetCooperativeLevel`, `CreateSurface` (Primary + Backbuffer + Z-buffer opcional), `CreatePalette` (carregar `.pal` ou default), alocar `sysMemBackBuffer` (`VirtualAlloc` alinhado 16 bytes).
3.  **`Convert8bppBlock_To16bpp`**: Verificar máscaras `R5G6B5` vs `R5G5B5` (olhar `DDPIXELFORMAT` no `ctor`). O conversor deve ler `palette[src[x]]` e escrever `((r>>3)<<11) | ((g>>2)<<5) | (b>>3)`.
4.  **`MemPool`**: Implementar `ctor`/`Alloc`/`Reset` como acima. `g_FramePool` **deve** ser resetado todo frame.
5.  **`ErrorLog_Add`**: `fprintf` + `OutputDebugStringA` para ver no VS Debug Output.
6.  **Asset Pipeline (Mínimo)**: Um loader `.RAW`/`.BMP` 8bpp + `.PAL` para testar `Renderer_DrawSprite`.
7.  **Input**: `DirectInput8Create`, `CreateDevice` (Teclado/Mouse), `SetDataFormat`, `SetCooperativeLevel`, `Acquire`, `GetDeviceState` no `Input_Poll`.

## 6. Observações Específicas BBB 2002 (Inferência de Contexto)

*   **Paleta Dinâmica**: O jogo provavelmente troca paletas para efeitos de "dia/noite" na casa ou "prova do líder". `VideoComponent` precisa de `SetPalette(newPal, FADE_STEPS)`.
*   **Sprites "Mirror"**: `Convert8bppBlock_To16bpp_Reverse` existe porque a engine **não** vira sprites na VRAM (economia de memória), vira na CPU na hora do draw. Personagens andando para esquerda usam `flipH=true`.
*   **MemPool "Helper" (00429e00)**: Provavelmente `MemPool_Expand` ou `MemPool_AllocAlignedLarge`. Necessário se assets > pool size.
*   **Fixed Timestep**: Lógica de votação/provas BBB costuma ser determinística (fixed step 60Hz). Render interpolado (não implementado acima, mas necessário para suavidade).
*   **Save System**: Provavelmente serializa `GameplayData` + `ScriptContext` (variáveis globais de missão) para slot de save.

---

## 7. Próximos Passos de Engenharia Reversa (Prioridade)

1.  **Analisar `VideoComponent_ctor` (00428510)**: Extrair flags `DirectDraw`, resoluções suportadas, criação de `sysMemBackBuffer`.
2.  **Analisar `Convert8bppBlock` (00429340)**: Confirmar ordem de bytes Little Endian, máscaras 565 vs 555, tratamento de pixel transparente (index 0?).
3.  **Analisar `MemPool_Helper` (00429e00)**: Determinar se é expansão de pool ou allocador de "bloco grande" (texturas).
4.  **Buscar `Game_MainLoop` / `WinMain` original**: Identificar ponteiros para `GameState` vtables e IDs de estado.
5.  **Formato de Arquivo**: Procurar `fopen`/`fread` + magic numbers (`PAK`, `DAT`, `BSP`, `ANM`) para `ResourceManager`.