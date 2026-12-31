# Análise de Implementação: BBB 2002 (DirectDraw 2D) - `0040e490..0040ea10`

> **Contexto**: Trecho de `main.cpp` / `interf.cpp` (engine core). Foco em bootstrap, janela, alocador, renderer global e limpeza de recursos de interface.

---

## 1. Funções Presentes

| Endereço | Nome Provável | Papel (Resumo) |
| :--- | :--- | :--- |
| `0040e490` | `Utility_TransformSurface` | Ajusta rect de superfície (`param_1+0x10`) com offset global (`+0x39c`), chama **Renderer->VMethod_13** (SetClipper/Blt), faz unlock/log. |
| `0040e500` | `Utility_ScaleSurface` | Pega superfície (`param_1+0x14`), obtém rect, faz unlock/log. Sem transformação visível aqui. |
| `0040e540` | `Utility_OffsetBlit` | Chama **Renderer->VMethod_13** com coords de `param_1+0x18/0x1c` e resolução de `DAT_004495c0`; depois **TargetSurface_Blit** (`FUN_0042f020`) com ajuste de `-0x39c`. |
| `0040e5a0` | `Utility_CompareBlit` | **TargetSurface_Blit** calculando pos via campos do **Renderer** (`+0x2b8, +0x2bc, +0x2c0, +0x2c4`) + args `param_1+0x18/0x1c`. |
| `0040e5f0` | `Utility_SelectColorPulse` | **Puro math**: entrada `0..1000` → cor RGB565/888 pulsante (fade in/out). Usa multiplicação por `0x10624dd3` (aprox `1/500` fixed-point). |
| `0040e670` | `Utility_BlockCopy_Cleanup` | **Shutdown de módulo Interface**: libera 6 ponteiros em `param_1` (array), chama `FUN_00406d30`, descarrega resource IDs `0x25-0x27`, `0x47-0x51`, `0x52-0x58` do `ResourceMgr`. |
| `0040e7b0` | `InitMemoryAllocator` | Inicializa allocator global (`DAT_00449350`) com **8 MB** (`0x800000`). |
| `0040e830` | `InitGlobalState` | Zera **GlobalState** (`DAT_00448fb8` / `DAT_00449250`, 0x298 bytes). |
| `0040e860` | `AppMain` | **Entry point**: `InitApplication` → `MainLoop` (`FUN_0040f270`) → `Shutdown` (`FUN_0040fa10`). |
| `0040e8a0` | `ClearGlobalState` | `memset(DAT_00448fb8, 0, 0xA6 * 4)`. **Alias**: `DAT_00449250 == DAT_00448fb8`. |
| `0040e8c0` | `InitApplication` | Copia title/class para GlobalState, resolve pasta do exe, monta path `BBB.DAT`, `DD_Init` (`FUN_00423fe0`), `RegisterWindowClass`, `CreateWindow` (`FUN_0040ead0`), `ShowWindow`, `HideCursor`, `GameInit` (`FUN_0040eb30`). |
| `0040ea10` | `RegisterWindowClass` | `RegisterClassExA`: `WndProc=FUN_0040fe50`, ícones `IDI_ICON1`(0x96)/`IDI_ICON2`(0x97), cursor arrow, bg `COLOR_WINDOW`. |

---

## 2. Estruturas / Globais com Offsets Observados

| Símbolo (Ghidra) | Tipo Inferido | Offsets Relevantes | Notas |
| :--- | :--- | :--- | :--- |
| `DAT_00448fb4` | `CRenderer*` (C++ vtable) | `+0` vptr; **VMethod[13] (0x34)**: `Transform/Clip/Blt(x,y,w,h)`; `+0x2B8` `camX`; `+0x2BC` `camY`; `+0x2C0` `scaleXDenom`; `+0x2C4` `scaleYDenom` | Usado em `Utility_Transform`, `Offset`, `Compare`. |
| `DAT_00448fb8` | `GlobalState` (struct) | `+0x00` `char title[128]`; `+0x80` `char className[128]`; **Size=0x298** (0xA6 dwords) | `DAT_00449250` é mesmo endereço. Zerado em `ClearGlobalState`. |
| `DAT_004495c0` | `CScreenInfo*` (C++ vtable) | `+0x3E4` `short screenW`; `+0x3E6` `short screenH` | Lido em `Utility_OffsetBlit`. |
| `DAT_0044b9fc` | `IDirectDrawSurface7*` / `CRenderTarget*` | Alvo de `FUN_0042f020` (Blit). | Recebe src, dstX, dstY, flags=0x21. |
| `DAT_00449350` | `CMemoryAllocator*` | `FUN_00429400`(init, size), `FUN_004366f0`(free), `FUN_00429a40`(debugTrack). | Pool 8MB. |
| `DAT_00449590` | `CResourceManager*` | `FUN_0042adf0`(mgr, id, 4, 1) → `ReleaseResource(id)`. | IDs hardcoded em `Utility_BlockCopy_Cleanup`. |
| `DAT_004491b8` | `HINSTANCE` | `hInst` global. | |
| `DAT_004491bc` | `HWND` | `hWnd` global. | |
| `DAT_004490b8` | `char[260+]` | Buffer path `BBB.DAT`. | `FUN_004381e5(buf, "%s\\BBB.DAT", exeDir)`. |
| `DAT_004495d0` | `CErrorLog*` | `FUN_00429e30`(log, file, line, type, err). | |
| `param_1` (Utils) | `CInterfaceContext*` (inferência) | `+0x10` `surfTransform`; `+0x14` `surfScale`; `+0x18` `x`; `+0x1C` `y`; `+0x20` `srcSurf`; `+0x39C` `globalOffset` | Layout deduzido por uso consistente. |

---

## 3. Mapeamento para Módulos `src/` (O que Falta)

| Módulo | Funções/Globais Encaixam | O que Falta Implementar (Stub) |
| :--- | :--- | :--- |
| **`main`** | `AppMain`, `InitApplication`, `InitMemoryAllocator`, `InitGlobalState` | `MainLoop` (`FUN_0040f270`), `Shutdown` (`FUN_0040fa10`), `GameInit` (`FUN_0040eb30`). |
| **`window`** | `RegisterWindowClass`, `DAT_004491b8`, `DAT_004491bc` | `CreateWindow` (`FUN_0040ead0`), `WndProc` (`FUN_0040fe50`), message pump. |
| **`graph` / `render`** | `Utility_TransformSurface`, `Utility_ScaleSurface`, `Utility_OffsetBlit`, `Utility_CompareBlit`, `Utility_SelectColorPulse`, `DAT_00448fb4`, `DAT_0044b9fc`, `DAT_004495c0` | **`CRenderer` class** (vtable + estado camera/scale), **`Surface` wrapper** (`GetRect` `FUN_00436cd0`, `Unlock/Log` `FUN_00436b50`), **`Blit`** (`FUN_0042f020`), **`DD_Init`** (`FUN_00423fe0`). |
| **`dat` / `resource`** | `Utility_BlockCopy_Cleanup`, `DAT_00449590`, `DAT_004490b8` (path) | `CResourceManager::ReleaseResource`, `LoadBBB_DAT`, `ResourceID` enum para ranges `0x25..0x58`. |
| **`memory`** | `DAT_00449350`, `InitMemoryAllocator` | `CMemoryAllocator` (pool 8MB, `Alloc`/`Free`/`Track`), `FUN_00429a40` (debug log alloc). |
| **`interf` / `object`** | `Utility_BlockCopy_Cleanup` (param_1 array), `Utility_SelectColorPulse` | `CInterfaceContext` struct, `Interface_Shutdown`, `UI_PulseColor`. |
| **`iso` / `move`** | — | Não tocados aqui. |
| **`sound` / `save` / `needs` / `fsm` / `scene` / `menu` / `font`** | — | Não tocados aqui. |

---

## 4. Pseudocódigo C99 Limpo (Pronto para Integrar)

```c
// ============================================================
// src/main/main.c
// ============================================================
#include "main.h"
#include "window.h"
#include "graph/renderer.h"
#include "memory/allocator.h"
#include "dat/resource_mgr.h"
#include "interf/interface.h"

GlobalState g_State;           // 0x00448fb8 / 0x00449250
HINSTANCE   g_hInst = NULL;    // 0x004491b8
HWND        g_hWnd  = NULL;    // 0x004491bc
char        g_DataPath[MAX_PATH]; // 0x004490b8

// Forward declarations (outros módulos)
extern int  MainLoop(void);           // FUN_0040f270
extern void ShutdownApp(void);        // FUN_0040fa10
extern int  GameInit(void);           // FUN_0040eb30
extern int  DD_Init(void);            // FUN_00423fe0
extern int  CreateMainWindow(LPCSTR); // FUN_0040ead0
extern LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); // FUN_0040fe50

void InitMemoryAllocator(void) {
    Mem_Init(&g_Allocator, 0x800000); // 8MB pool
}

void InitGlobalState(void) {
    memset(&g_State, 0, sizeof(g_State)); // 0x298 bytes
}

int AppMain(HINSTANCE hInstance) {
    g_hInst = hInstance;
    InitMemoryAllocator();
    InitGlobalState();

    // InitApplication inline
    strncpy(g_State.title,   "Big Brother Brasil", 127);
    strncpy(g_State.className, "Big Brother Brasil", 127);

    GetModuleFileNameA(NULL, g_DataPath, MAX_PATH);
    PathRemoveFileSpecA(g_DataPath); // strip exe name
    PathAppendA(g_DataPath, "BBB.DAT"); // FUN_004381e5

    if (!DD_Init()) return 0;                 // FUN_00423fe0
    if (!RegisterWindowClass()) return 0;     // 0040ea10
    if (!CreateMainWindow(g_State.className)) return 0; // FUN_0040ead0

    ShowWindow(g_hWnd, SW_SHOW);
    UpdateWindow(g_hWnd);
    ShowCursor(FALSE);

    if (!GameInit()) return 0;                // FUN_0040eb30

    MainLoop();                               // FUN_0040f270
    ShutdownApp();                            // FUN_0040fa10
    return 0;
}

// ============================================================
// src/window/window.c
// ============================================================
#include "window.h"

BOOL RegisterWindowClass(void) {
    WNDCLASSEXA wc = {0};
    wc.cbSize        = sizeof(WNDCLASSEXA);
    wc.style         = CS_HREDRAW | CS_VREDRAW; // 3
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = g_hInst;
    wc.hIcon         = LoadIconA(g_hInst, MAKEINTRESOURCEA(0x96));
    wc.hIconSm       = LoadIconA(g_hInst, MAKEINTRESOURCEA(0x97));
    wc.hCursor       = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH); // 5
    wc.lpszClassName = g_State.className;

    return RegisterClassExA(&wc) != 0;
}

// ============================================================
// src/graph/renderer.h
// ============================================================
#pragma once
#include <stdint.h>
#include <ddraw.h> // Tipos base

typedef struct CRenderer CRenderer;
typedef struct CScreenInfo CScreenInfo;
typedef struct ISurface ISurface; // Wrapper IDirectDrawSurface7

// VTable indices (inferência)
#define RMETHOD_TRANSFORM_CLIP 13 // offset 0x34

struct CRenderer {
    void** vtable;
    int camX;        // +0x2B8
    int camY;        // +0x2BC
    int scaleXDenom; // +0x2C0
    int scaleYDenom; // +0x2C4
};

struct CScreenInfo {
    void** vtable;
    short width;  // +0x3E4
    short height; // +0x3E6
};

// Globals (definidos em graph/renderer.c)
extern CRenderer*      g_Renderer;      // DAT_00448fb4
extern CScreenInfo*    g_ScreenInfo;    // DAT_004495c0
extern ISurface*       g_BackBuffer;    // DAT_0044b9fc (TargetSurface)

// Surface Ops
int  Surface_GetRect(ISurface* surf, int* outLeft, int* outTop, int* outRight, int* outBottom); // FUN_00436cd0
void Surface_UnlockLog(ISurface* surf, uint32_t flags); // FUN_00436b50
void TargetSurface_Blit(ISurface* dst, ISurface* src, int dstX, int dstY, uint32_t flags); // FUN_0042f020

// ============================================================
// src/graph/renderer.c  (Implementação das Utilities)
// ============================================================
#include "renderer.h"
#include "memory/allocator.h" // Para FUN_00429a40 (debug track)
#include "dat/resource_mgr.h" // Para logs de arquivo/linha

// --- Utility_TransformSurface @ 0040e490 ---
void Utility_TransformSurface(InterfaceContext* ctx) {
    int l, t, r, b;
    if (Surface_GetRect(ctx->surfTransform, &l, &t, &r, &b)) {
        l += ctx->globalOffset;
        t += ctx->globalOffset;
        // Renderer->VMethod_13 (SetClipper/BltRect)
        // Args: destLeft, destTop, width, height
        typedef int (*TransformFn)(CRenderer*, int, int, int, int);
        TransformFn fn = (TransformFn)g_Renderer->vtable[RMETHOD_TRANSFORM_CLIP];
        if (fn(g_Renderer, l, t, r - l, b - t)) {
            Surface_UnlockLog(ctx->surfTransform, 0xFFFF, ctx->flags); // 0x37c
        }
    }
}

// --- Utility_ScaleSurface @ 0040e500 ---
void Utility_ScaleSurface(InterfaceContext* ctx) {
    int l, t, r, b;
    if (Surface_GetRect(ctx->surfScale, &l, &t, &r, &b)) {
        Surface_UnlockLog(ctx->surfScale, 0xFFFF, ctx->flags);
    }
}

// --- Utility_OffsetBlit @ 0040e540 ---
void Utility_OffsetBlit(InterfaceContext* ctx) {
    // Renderer->VMethod_13 com coords tela (g_ScreenInfo)
    typedef int (*TransformFn)(CRenderer*, int, int, int, int);
    TransformFn fn = (TransformFn)g_Renderer->vtable[RMETHOD_TRANSFORM_CLIP];
    if (fn(g_Renderer, ctx->x, ctx->y, g_ScreenInfo->width, g_ScreenInfo->height)) {
        // TargetSurface_Blit(dst, src, dstX, dstY, flags)
        // dstX = ctx->x, dstY = ctx->y - globalOffset
        TargetSurface_Blit(g_BackBuffer, ctx->srcSurf, ctx->x, ctx->y - ctx->globalOffset, 0x21);
    }
}

// --- Utility_CompareBlit @ 0040e5a0 ---
void Utility_CompareBlit(InterfaceContext* ctx) {
    // Cálculo complexo usando camera/scale do renderer
    int dstX = g_Renderer->camX + g_Renderer->scaleXDenom * -0x30 + ctx->x;
    int dstY = g_Renderer->camY + g_Renderer->scaleYDenom * -0x18 + ctx->y;
    TargetSurface_Blit(g_BackBuffer, ctx->srcSurf, dstX, dstY, 0x21);
}

// --- Utility_SelectColorPulse @ 0040e5f0 ---
// Retorna cor 32-bit (formato inferido 0xRRGGBB ou 0xAARRGGBB)
// Input: phase 0..1000
uint32_t Utility_SelectColorPulse(int phase) {
    uint8_t r, g, b;
    if (phase < 500) {
        // Fade in 0->255
        int v = (phase * 0xFF) / 500;
        r = g = b = (uint8_t)v;
    } else {
        // Fade out 255->0
        int v = ((1000 - phase) * 0xFF) / 500;
        r = g = b = (uint8_t)v;
    }
    // Empacotamento original: ((byte & 0xF8) << 5 | val & 0xFC) << 3
    // Isso parece RGB565 expandido para 32 bits ou similar.
    // Replicando exatamente a lógica de bits:
    uint32_t packed = ((uint32_t)(r & 0xF8) << 5 | (g & 0xFC)) << 3 | (b & 0xF8) >> 3; // Inferência layout
    // Se for apenas grayscale pulsante:
    return (packed << 16) | (packed << 8) | packed; // 0xRRGGBB
}

// ============================================================
// src/interf/interface.c
// ============================================================
#include "interf/interface.h"
#include "memory/allocator.h"
#include "dat/resource_mgr.h"

void Utility_BlockCopy_Cleanup(InterfaceContext* ctx) {
    // ctx é array de 6 ponteiros [0..5]
    // Ordem de free: 4, 5, 0, 3, 2, 1 (observado no decompilado)
    static const int order[6] = {4, 5, 0, 3, 2, 1};
    for (int i = 0; i < 6; i++) {
        int idx = order[i];
        if (ctx->ptrs[idx]) {
            Mem_Free(ctx->ptrs[idx]); // FUN_004366f0
            Mem_DebugTrack(ctx->ptrs[idx], "E:\\WORK\\VSS\\APP\\BBB\\interf.cpp", 0xE1E + i*6); // FUN_00429a40
            ctx->ptrs[idx] = NULL;
        }
    }

    // FUN_00406d30() - Limpeza extra (fonts? sprites?)
    Interface_ExtraCleanup(); 

    // ResourceMgr: Release IDs 0x25-0x27, 0x47-0x51, 0x52-0x58
    // FUN_0042adf0(mgr, id, 4, 1) -> Res_Release(id)
    for (int id = 0x25; id < 0x28; id++) Res_Release(id);
    for (int id = 0x47; id < 0x52; id++) Res_Release(id);
    for (int id = 0x52; id < 0x59; id++) Res_Release(id);
}

// ============================================================
// src/memory/allocator.c (Stub)
// ============================================================
#include "memory/allocator.h"

CMemoryAllocator g_Allocator; // DAT_00449350

void Mem_Init(CMemoryAllocator* a, size_t size) {
    // FUN_00429400
    a->base = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    a->size = size;
    a->used = 0;
}

void* Mem_Alloc(CMemoryAllocator* a, size_t sz) { /* bump alloc */ return NULL; }
void Mem_Free(void* p) { /* no-op pool ou VirtualFree se bloco inteiro */ }
void Mem_DebugTrack(void* p, const char* file, int line) { /* FUN_00429a40 */ }

// ============================================================
// src/dat/resource_mgr.c (Stub)
// ============================================================
#include "dat/resource_mgr.h"

CResourceManager g_ResMgr; // DAT_00449590

void Res_Release(int id) {
    // FUN_0042adf0(&g_ResMgr, id, 4, 1)
}
```

---

## 5. Riscos / Inferências Marcadas

| Item | Risco / Inferência | Impacto |
| :--- | :--- | :--- |
| `CRenderer` vtable index 13 | **Inferência**: Assumi `VMethod_13` = `Transform/Clip/Blt`. Pode ser `SetClipper` (1 arg) ou `Blt` (5 args). A chamada passa 4 ints. **Verificar** assinatura real em `FUN_00436cd0`/`FUN_0042f020`. | Alto: Quebra render se errado. |
| `Utility_SelectColorPulse` packing | **Inferência**: Lógica de bits `((b&0xF8)<<5 | g&0xFC)<<3 | r>>3` é palpite para RGB565. Original usa `param_1._0_1_` (byte low) e `local_4`. Resultado `return ... << 3`. Provavelmente **RGB565 em 32 bits**. | Médio: Cores erradas na UI. |
| `GlobalState` alias | **Confirmado**: `DAT_00449250 == DAT_00448fb8` (offset 0x298 bytes zerados). `InitApplication` escreve em `this` (0 e 0x80). | Baixo: Apenas nomenclatura. |
| `InterfaceContext` layout | **Inferência**: Offsets `+0x10, +0x14, +0x18, +0x1C, +0x20, +0x39C, +0x37C` deduzidos por uso. `param_1` em utils é sempre mesmo ponteiro. | Alto: Struct errada = crash. |
| `Utility_BlockCopy_Cleanup` order | **Observado**: Ordem de free `4,5,0,3,2,1` e linhas `0xE1E, 0xE24, 0xE2B, 0xE33, 0xE3A, 0xE41`. Hardcoded. | Médio: Vazamento se ordem importar para dependências. |
| Resource IDs ranges | **Hardcoded**: `0x25-0x27`, `0x47-0x51`, `0x52-0x58`. **Inferência**: São assets de Interface (menus, botões, cursores). Precisa mapear em `ResourceID` enum. | Médio: Carrega lixo ou falta assets. |
| `FUN_00406d30` | **Desconhecido**: Chamado no meio do cleanup. Pode ser `Font_Cleanup` ou `Sprite_Flush`. | Médio: Crash no shutdown. |
| `DD_Init` (`FUN_00423fe0`) | **Crítico**: Inicializa DirectDraw, cria `g_Renderer`, `g_BackBuffer`, `g_ScreenInfo`. Sem isso, globais são NULL. | Bloqueante. |
| `FUN_0042f020` (TargetSurface_Blit) | **Assinatura**: `(dst, src, x, y, flags=0x21)`. `flags=0x21` = `DDBLT_WAIT | DDBLT_KEYSRC`? Verificar `ddraw.h`. | Alto: Blit falha silenciosamente. |
| `FUN_00436cd0` (Surface_GetRect) | **Assinatura**: `(surf, &l, &t, &r, &b)`? Retorna `int` (sucesso). Usa `local_10, _c, _8, _4` na stack. | Alto: Rects errados = artefatos. |