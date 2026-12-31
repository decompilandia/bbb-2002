# Relatório de Análise de Código Descompilado - BBB 2002

## 1. Visão Geral

Este relatório analisa um conjunto de funções descompiladas (provavelmente via Ghidra/IDA/Hex-Rays) originárias de um executável Windows (convenção `__fastcall`/`__thiscall`, ponteiros `this`, strings de caminho `E:\WORK\VSS\Game\Components\...`). O código pertence a dois subsistemas principais:
- **MoveComponent**: Gerenciamento de movimento/entidades (estrutura grande, offsets altos como `0x306f0`).
- **Video/VideoPlayer**: Sistema de reprodução de vídeo (decodificação, blitting, escalonamento, gerenciamento de buffers YUV/RGB).

**Arquitetura alvo**: x86 32-bit (ponteiros de 4 bytes, `int` de 4 bytes).
**Compilador**: MSVC 6.0 ou 7.0 (layout de vtable, otimizações de loop, `rep stosd` inline).

---

## 2. Análise por Função

### 2.1 `ResetMoveSubcounter` (0x00427230)
```c
void __fastcall ResetMoveSubcounter(int param_1)
{
  *(unsigned int *)(param_1 + 0x306f0) = 0;
}
```
- **Propósito**: Zera um contador/sub-contador de movimento em `this + 0x306F0`.
- **Estrutura**: `MoveComponent` tem tamanho mínimo de **~198 KB** (`0x306F0 + 4`).
- **Reimplementação**:
  ```cpp
  // src/components/move_component.hpp
  struct MoveComponent {
      // ... outros membros ...
      uint32_t move_subcounter; // offset 0x306F0
  };
  inline void ResetMoveSubcounter(MoveComponent* mc) { mc->move_subcounter = 0; }
  ```

---

### 2.2 `MoveComponent_Destroy` (0x00427240)
```c
void __fastcall MoveComponent_Destroy(unsigned int *param_1)
{
  // Libera 5 buffers (índices 0xC0B0 a 0xC1B4) via FUN_00429a40 (free wrapper)
  // Zera regiões da estrutura:
  //   param_1[0x00 .. 0x3F]   (64 dwords = 256 bytes)
  //   param_1[0x40 .. 0x4F]   (16 dwords = 64 bytes)
  //   param_1[0x50 .. 0xAF]   (96 dwords = 384 bytes)
  // Zera campos específicos (0xC0B0..0xC1BC) e shorts em 0x306D6, 0x306DA, 0x306DE.
}
```
- **Observações**:
  - `FUN_00429a40` é o deallocator customizado (recebe pool `DAT_00449350`, ponteiro, arquivo/linha para debug).
  - A estrutura tem **arrays fixos** no início (offsets 0x00–0x2BC) e **handles de recursos** no final (offsets `0x302C0`+).
  - `0xC0B0` = índice de dword → offset `0x302C0`. `0xC1B4` = offset `0x306D0`.
  - Shorts em `0x306D6`, `0x306DA`, `0x306DE` → flags/estados (16-bit).
- **Reimplementação**:
  ```cpp
  // src/components/move_component.cpp
  void MoveComponent_Destroy(MoveComponent* mc) {
      // Libera recursos conhecidos
      for (auto& buf : mc->resource_buffers) MemPool_Free(g_gamePool, buf);
      // Zera arrays fixos (memset)
      memset(mc->fixed_array_1, 0, sizeof(mc->fixed_array_1)); // 256 bytes
      memset(mc->fixed_array_2, 0, sizeof(mc->fixed_array_2)); // 64 bytes
      memset(mc->fixed_array_3, 0, sizeof(mc->fixed_array_3)); // 384 bytes
      // Zera handles e flags
      mc->resource_handles.fill(0);
      mc->flags_16bit.fill(0);
  }
  ```

---

### 2.3 `MoveComponent_Tiny_00427370` (0x00427370)
```c
void __fastcall MoveComponent_Tiny_00427370(unsigned int *param_1)
{
  param_1[0] = param_1[1] = param_1[2] = param_1[3] = param_1[4] = 0;
}
```
- **Propósito**: Inicialização rápida de uma subestrutura de 5 dwords (20 bytes). Provavelmente um `MoveState` ou `TinyMoveData` embutido.
- **Reimplementação**: `struct TinyMove { uint32_t f[5]; }; void TinyMove_Init(TinyMove* t) { t->f.fill(0); }`

---

### 2.4 `MoveComponent_InitOrLoad` (0x00427390) — **Crítica**
```c
unsigned int __thiscall MoveComponent_InitOrLoad(void *this, unsigned int param_1, unsigned char *param_2)
```
- **Fluxo**:
  1. `Video_FreeBuffers(this)` → limpa buffers de vídeo anteriores.
  2. `FUN_0042a170(param_1, param_2)` → abre arquivo (provavelmente `fopen` wrapper). `param_1` = hash/ID, `param_2` = path/extensão.
  3. Lê **header** (3 `uint32_t`): `this+0xC` (count), `this+0x10` (dim?), `local_8` (size).
  4. Aloca 3 buffers via pool (`FUN_00429480`):
     - `this+0x0`  = `count * 12` bytes (array de 12 bytes/entrada).
     - `this+0x4`  = `local_8` bytes (dados brutos).
     - `this+0x8`  = `dim << 10` bytes (buffer de frames? `dim * 1024`).
  5. Lê array de entradas (12 bytes cada) do arquivo para `this+0x0`.
  6. **Pós-processa cada entrada** (loop `count`):
     - `entry[0] += this+0x4` (relocação de ponteiro/offset).
     - `entry[1] = entry[1] * 0x400 + this+0x8` (cálculo de endereço de textura/frame).
     - `entry[2]` (ushort) e `entry[3]` (ushort) → **conversão de formato de cor 16-bit** (BGR555 ↔ BGR565 ↔ RGB555) baseada em globals `DAT_0044b9fc + 0x15c54..0x15c64` (config de vídeo/bpp).
  7. Lê buffer `this+0x8` (`dim << 10` bytes) e aplica mesma conversão de cor em cada `uint16_t`.
  8. Lê buffer `this+0x4` (`local_8` bytes) raw.
  9. Fecha arquivo, retorna `1` (sucesso) ou `0` (falha).
- **Formato de Arquivo (inferência)**:
  ```c
  struct MoveFileHeader { uint32_t entry_count; uint32_t frame_dim; uint32_t raw_data_size; };
  struct MoveEntry { uint32_t ptr_offset; uint32_t tex_coord; uint16_t color1; uint16_t color2; uint16_t pad[2]; }; // 12 bytes
  ```
- **Globals de Vídeo** (`DAT_0044b9fc` + offsets):
  - `0x15c54`: flag "conversão ativa".
  - `0x15c64`: modo (6 = 565, else 555).
  - `0x15c58/5C/60`: shifts para R/G/B.
- **Reimplementação**:
  ```cpp
  // src/video/video_format.cpp
  uint16_t ConvertColor16(uint16_t c, const VideoMode& vm) {
      if (!vm.convert) return c;
      uint32_t r, g, b;
      if (vm.bpp == 16 && vm.mode == 6) { // 565
          r = (c >> 11) & 0x1F; g = (c >> 5) & 0x3F; b = c & 0x1F;
      } else { // 555
          r = (c >> 10) & 0x1F; g = (c >> 5) & 0x1F; b = c & 0x1F;
      }
      return (r << vm.r_shift) | (g << vm.g_shift) | (b << vm.b_shift);
  }
  ```

---

### 2.5 `Video_BlitRowsA` / `Video_BlitRowsB` (0x00427670, 0x004276C0)
```c
void __thiscall Video_BlitRowsA(void *this, int row, int x, int y, int dst_base, int stride, int height)
void __thiscall Video_BlitRowsB(void *this, int row, int x, int y, int dst_base, int stride, int height)
```
- **Diferença**: `BlitRowsA` passa `unsigned int*` para `FUN_00429340`, `BlitRowsB` passa `int` (ponteiro bruto) para `FUN_004293a0`. Provavelmente **A = com alpha/blend**, **B = cópia direta (opaque)**.
- **Cálculo de endereço destino**: `dst_base + (y + (row * stride + x * 4) * 12) * 2`.
  - `*2` → bytes (16-bit pixels).
  - `*4` → `x` em unidades de 4 pixels? Ou `x` é índice de tile 4x4.
  - `*12` → `stride` em tiles? `row * stride` sugere `stride` = largura em tiles.
- **Fonte**: `this[row*12]` → ponteiro para dados da linha; `this[row*12+4]` → largura em pixels.
- **Reimplementação**:
  ```cpp
  // src/video/video_blit.cpp
  void Video_BlitRows(VideoSurface* surf, int row, int tile_x, int tile_y, uint16_t* dst, int dst_stride_px, int h, bool alpha) {
      uint16_t* src = surf->row_ptrs[row];
      int src_w = surf->row_widths[row];
      int dst_x = tile_x * 4; // (inferência)
      int dst_y = tile_y + row * dst_stride_px / 12; // (inferência complexa)
      // Chama blitter ASM/C otimizado
      if (alpha) BlitRows_Alpha(src, src_w, dst + dst_y * dst_stride_px + dst_x, h);
      else       BlitRows_Opaque(src, src_w, dst + dst_y * dst_stride_px + dst_x, h);
  }
  ```

---

### 2.6 `Video_FreeBuffers` (0x00427710)
```c
void __fastcall Video_FreeBuffers(int *param_1)
```
- Libera 3 buffers (`param_1[0]`, `[1]`, `[2]`) via pool.
- Zera `param_1[0..4]`.
- **Estrutura `VideoBuffers`**: 3 ponteiros + 2 ints (provavelmente `width`, `height` ou `format`, `size`).

---

### 2.7 `VideoPlayer_ctor` (0x00427780)
```c
void __fastcall VideoPlayer_ctor(unsigned int *param_1)
```
- Inicializa **vtable** (`PTR_LAB_00442610`).
- Zera índices `1, 2` e `0x403 .. 0x417` (≈ 1040 bytes = 260 dwords).
- **Tamanho do objeto**: ~`0x1060` bytes (4192 bytes) — bate com offsets em `UpdateFrame` (`0x100c`, `0x1044`, `0x1060`).
- **Campos conhecidos (offsets relativos a `this`)**:
  - `+0x0000`: vtable
  - `+0x0004`, `+0x0008`: ponteiros internos
  - `+0x000C` .. `+0x040B`: tabelas de escalonamento (256 ints cada? `0x400` bytes = 256*4)
  - `+0x040C` .. `+0x080B`: mais tabelas
  - `+0x080C` .. `+0x0C0B`: tabelas Y
  - `+0x0C0C` .. `+0x100B`: tabelas X
  - `+0x100C`: buffer 1 handle
  - `+0x1010`: buffer 2 handle
  - `+0x1014`, `+0x1018`: contadores/offsets
  - `+0x101C`, `+0x1020`: margens calculadas
  - `+0x1024` .. `+0x103C`: retângulo destino (x,y,w,h) + fonte?
  - `+0x1044`: `dst_h` (altura destino)
  - `+0x1048`: `dst_w` (largura destino)
  - `+0x104C`: `frame_count` / `num_buffers`
  - `+0x1050`: `param_1[0xB]`
  - `+0x1054`: `frame_stride` / `line_size`
  - `+0x105C`: `param_1[0xD]`
  - `+0x1060`: `short` flag (loop?).

---

### 2.8 `VideoPlayer_UpdateFrame` (0x00427810) — **Núcleo do Player**
```c
unsigned int __thiscall VideoPlayer_UpdateFrame(void *this, int *param_1)
```
**Parâmetro `param_1` (array de 15 ints)**:
| Índice | Uso | Significado (inferência) |
|--------|-----|--------------------------|
| 0, 1   | `dst_x`, `dst_y` | Posição topo-esquerdo destino |
| 2, 3   | `dst_w`, `dst_h` | Tamanho destino |
| 4, 5   | `src_x`, `src_y` | Posição fonte no frame |
| 6, 7   | `src_w`, `src_h` | Tamanho fonte (recorte) |
| 8, 9   | `?` | Possivelmente `uv_offset` ou `palette_idx` |
| 0xA(10)| `this+0x104C` | `frame_count` / `num_lines` |
| 0xB(11)| `this+0x1050` | `param_1[0xB]` |
| 0xC(12)| `this+0x1054` | `frame_stride` / `bytes_per_line` |
| 0xD(13)| `this+0x105C` | `param_1[0xD]` |
| 0xE(14)| `this+0x1060` | `short` flag (loop/alpha) |

**Lógica Principal**:
1. **Chama vtable[0x34/4 = 13]** → `VideoPlayer_BeginFrame` ou `LockSurface`.
2. **Calcula tabelas de escalonamento (Fixed-point 16.16)**:
   - `this+0x80C` (256 entries): `y_src_step = (src_h << 16) / dst_h` → mapeia linha destino → linha fonte.
   - `this+0xC0C`: `x_src_step = (src_w << 16) / dst_w` → mapeia coluna destino → coluna fonte.
   - `this+0x00C`: `y_dst_step = (dst_h << 16) / src_h` → inverso (para clipping?).
   - `this+0x40C`: `x_dst_step = (dst_w << 16) / src_w`.
3. **Aloca 2 buffers de frame** (`FUN_0042d6e0` → `VideoAllocFrameBuffer`):
   - `this+0x100C`, `this+0x1010` (double buffering).
4. **Chama vtable[0]** → `VideoPlayer_DecodeFrame` / `UpdateTexture`.
5. **Preenche estado**: retângulos, strides, flags.
6. **Calcula margens** (`0x101C`, `0x1020`) baseadas em `src_w/0x30` e `src_h/0x18` (tamanho de macrobloco/MPEG?).
7. **Aloca array de ponteiros** `this+0x4` (`frame_count * 4`).
8. **Aloca array de ponteiros** `this+0x8` (`frame_count * 4`).
9. **Para cada frame** (`0 .. frame_count-1`): aloca sub-buffer `frame_stride * 6` bytes em `this+0x4[i]`.

**Reimplementação Estruturada**:
```cpp
// src/video/video_player.hpp
struct VideoPlayer {
    // VTable
    void (*vtable[16])(VideoPlayer*);

    // Tabelas de escalonamento (fixed 16.16)
    int32_t y_src_map[256];   // +0x00C
    int32_t x_src_map[256];   // +0x40C
    int32_t y_dst_map[256];   // +0x80C
    int32_t x_dst_map[256];   // +0xC0C

    // Buffers de frame (double buffer)
    void* frame_buf[2];       // +0x100C, +0x1010

    // Estado de render
    Rect dst_rect;            // +0x1024
    Rect src_rect;            // +0x1034 (inferido)
    int16_t flags;            // +0x1060
    int   margin_y;           // +0x101C
    int   margin_x;           // +0x1020
    int   frame_count;        // +0x104C
    int   param_B;            // +0x1050
    int   line_stride;        // +0x1054
    int   param_D;            // +0x105C

    // Arrays dinâmicos por frame
    void** frame_ptrs_A;      // +0x4  (size frame_count)
    void** frame_ptrs_B;      // +0x8  (size frame_count)
    // frame_ptrs_A[i] = buffer de linha (line_stride * 6)
};

bool VideoPlayer_UpdateFrame(VideoPlayer* vp, const VideoFrameParams* p) {
    vp->vtable[13](vp); // BeginFrame

    // 1. Build scaling tables (16.16 fixed point)
    BuildScaleTable(vp->y_src_map, 256, p->src_h, p->dst_h); // (src << 16) / dst
    BuildScaleTable(vp->x_src_map, 256, p->src_w, p->dst_w);
    BuildScaleTable(vp->y_dst_map, 256, p->dst_h, p->src_h); // inverse
    BuildScaleTable(vp->x_dst_map, 256, p->dst_w, p->src_w);

    // 2. Alloc double buffers
    vp->frame_buf[0] = Video_AllocFrame(p->dst_w, p->dst_h);
    vp->frame_buf[1] = Video_AllocFrame(p->dst_w, p->dst_h);
    if (!vp->frame_buf[0] || !vp->frame_buf[1]) return false;

    // 3. Decode / Upload
    vp->vtable[0](vp); // DecodeFrame

    // 4. Store params
    vp->dst_rect = {p->dst_x, p->dst_y, p->dst_w, p->dst_h};
    vp->src_rect = {p->src_x, p->src_y, p->src_w, p->src_h};
    vp->flags = p->flags;
    vp->frame_count = p->frame_count;
    vp->line_stride = p->line_stride;
    vp->param_B = p->param_B;
    vp->param_D = p->param_D;

    // 5. Margins (macroblock 0x30x0x18 = 48x24)
    vp->margin_y = ((p->src_x / 48 + 2) * p->dst_h) / vp->video_height + 2;
    vp->margin_x = ((p->src_y / 24 + 2) * p->dst_w) / vp->video_width + 2;

    // 6. Alloc frame pointer arrays
    vp->frame_ptrs_A = MemPool_Alloc(g_pool, p->frame_count * sizeof(void*));
    vp->frame_ptrs_B = MemPool_Alloc(g_pool, p->frame_count * sizeof(void*));
    memset(vp->frame_ptrs_A, 0, p->frame_count * sizeof(void*));
    memset(vp->frame_ptrs_B, 0, p->frame_count * sizeof(void*));

    // 7. Alloc per-frame line buffers
    for (int i = 0; i < p->frame_count; ++i) {
        vp->frame_ptrs_A[i] = MemPool_Alloc(g_pool, p->line_stride * 6);
        if (!vp->frame_ptrs_A[i]) return false;
    }
    return true;
}
```

---

## 3. Lógica de Jogo / Sistema Identificada

1. **Sistema de Pool de Memória Customizado** (`DAT_00449350`, `FUN_00429480`, `FUN_00429a40`):
   - Alocações marcadas com arquivo/linha (`s_E__WORK_VSS_Game_Components_vide_00444c70`, linha `0x2b`, `0x2c`...).
   - Necessário reimplementar `MemPool` com rastreamento de debug.

2. **Formato de Vídeo Próprio (VSS?)**:
   - Arquivo contém: Header → Array de Entradas (12 bytes) → Buffer de Índices/Frames (`dim << 10`) → Buffer Raw.
   - Entradas têm **relocação de ponteiros** (`+= base`) e **conversão de cor 16-bit** em tempo de load.
   - Indica engine **software rendering** com suporte a múltiplos formatos de pixel (555/565).

3. **VideoPlayer = Decoder + Scaler + Double Buffer**:
   - Não usa DirectDraw/D3D diretamente aqui (provém em vtable).
   - Faz **escalonamento arbitrário** (fixed-point 16.16) com tabelas de lookup.
   - Suporta **recorte (src_rect)** e **posicionamento (dst_rect)**.
   - Double buffering manual (`frame_buf[2]`).
   - Macroblocos de **48x24** (padrão MPEG-1/2?).

4. **MoveComponent = Entidade/Animação**:
   - Estrutura massiva (200KB+).
   - Carrega "moves" (animações/estados) de arquivo.
   - Gerencia buffers de vídeo próprios (`Video_FreeBuffers` chamado no init).

---

## 4. Plano de Reimplementação em `src/`

### 4.1 Estrutura de Diretórios
```
src/
├── core/
│   ├── mem_pool.hpp/.cpp       // Pool allocator com debug (file/line)
│   ├── fixed_point.hpp         // 16.16 math, scale tables
│   └── file_system.hpp         // Wrapper fopen/fread/close
├── video/
│   ├── video_format.hpp/.cpp   // Color16 conversion (555/565), file loader
│   ├── video_surface.hpp/.cpp  // BlitRowsA/B, buffers, YUV/RGB16
│   ├── video_player.hpp/.cpp   // VideoPlayer class, vtable, UpdateFrame
│   └── mpeg_decoder.hpp/.cpp   // (Stub) vtable[0] / vtable[13] implementation
├── components/
│   ├── move_component.hpp/.cpp // MoveComponent, InitOrLoad, Destroy
│   └── tiny_move.hpp           // TinyMove struct
└── game/
    └── globals.hpp             // DAT_0044b9fc (video mode), DAT_00449598 (screen res)
```

### 4.2 Prioridades de Implementação

| Prioridade | Módulo | Funções Chave | Notas |
|------------|--------|---------------|-------|
| **P0** | `core/mem_pool` | `Alloc`, `Free`, `SetDebugInfo` | Base para tudo. |
| **P0** | `video/video_format` | `ConvertColor16`, `LoadMoveFile` | Carrega assets. |
| **P1** | `video/video_surface` | `BlitRowsA`, `BlitRowsB`, `FreeBuffers` | Render software. |
| **P1** | `components/move_component` | `InitOrLoad`, `Destroy`, `ResetMoveSubcounter` | Gameplay logic. |
| **P2** | `video/video_player` | `ctor`, `UpdateFrame`, vtable stubs | Requer decoder. |
| **P3** | `video/mpeg_decoder` | `DecodeFrame`, `BeginFrame` | Pode usar `libmpeg2` ou `ffmpeg` como backend moderno. |

### 4.3 Mapeamento de Globals (Endereços → Símbolos)

| Endereço | Uso no Código | Nome Sugerido | Tipo |
|----------|---------------|---------------|------|
| `DAT_00449350` | Pool handle em todas alocações | `g_MainMemPool` | `MemPool*` |
| `DAT_0044b9fc + 0x15c54` | Flag conversão cor | `g_VideoMode.convert_enabled` | `bool` |
| `DAT_0044b9fc + 0x15c64` | Modo cor (6=565) | `g_VideoMode.pixel_format` | `enum` |
| `DAT_0044b9fc + 0x15c58/5C/60` | Shifts R/G/B | `g_VideoMode.r_shift/g_shift/b_shift` | `uint8_t` |
| `DAT_00449598 + 0x20014` | Largura tela/fonte | `g_ScreenWidth` / `g_VideoSrcWidth` | `int` |
| `DAT_00449598 + 0x20018` | Altura tela/fonte | `g_ScreenHeight` / `g_VideoSrcHeight` | `int` |
| `PTR_LAB_00442610` | VTable VideoPlayer | `VideoPlayer_vtable` | `void**` |
| `FUN_00429a40` | Free com debug | `MemPool_FreeDbg` | `void(pool, ptr, file, line)` |
| `FUN_00429480` | Alloc com debug | `MemPool_AllocDbg` | `void*(pool, size, file, line)` |
| `FUN_0042a170` | Abre arquivo | `FS_Open` | `FILE*(id, path)` |
| `FUN_00438791` | Lê arquivo | `FS_Read` | `void(ptr, size, count, FILE*)` |
| `FUN_004388a8` | Fecha arquivo | `FS_Close` | `void(FILE*)` |
| `FUN_00429340` | Blit Alpha | `BlitRows_Alpha` | `void(src, dst, w, h)` |
| `FUN_004293a0` | Blit Opaque | `BlitRows_Opaque` | `void(src, dst, w, h)` |
| `FUN_0042d6e0` | Alloc frame buffer | `Video_AllocFrameBuffer` | `void*(w, h, fmt, flags)` |

### 4.4 Definições de Tipos (Header Unificado)

```cpp
// src/core/types.hpp
#pragma once
#include <cstdint>

using u8  = uint8_t;  using s8  = int8_t;
using u16 = uint16_t; using s16 = int16_t;
using u32 = uint32_t; using s32 = int32_t;
using u64 = uint64_t; using s64 = int64_t;
using f32 = float;    using f64 = double;

// Fixed-point 16.16
using fixed16 = s32;
inline fixed16 ToFixed16(s32 v) { return v << 16; }
inline s32 FromFixed16(fixed16 v) { return v >> 16; }
inline fixed16 MulFixed16(fixed16 a, fixed16 b) { return (s32)(((s64)a * b) >> 16); }
inline fixed16 DivFixed16(fixed16 a, fixed16 b) { return (s32)(((s64)a << 16) / b); }
```

---

## 5. Riscos e Inferências Críticas `(inferência)`

1. **Tamanho de `MoveComponent`**: `0x306F4` bytes assumido pelo maior offset escrito. Pode haver campos além não vistos.
2. **Formato de Entrada (12 bytes)**: Assumido `ptr, tex, c1, c2, pad[2]`. O `ptr` vira offset relativo (`+= base`), `tex` vira endereço absoluto (`*0x400 + base`).
3. **Macroblocos 48x24**: Derivado de `/0x30` e `/0x18` em `UpdateFrame`. Típico de MPEG-1 (16x16) com padding? Ou formato proprietário.
4. **`param_1` de `UpdateFrame`**: 15 ints. Índices 8,9,11,13 não usados visivelmente no trecho — podem ser passados para decoder (vtable[0]).
5. **`FUN_0042d6e0` (Alloc Frame)**: Recebe `dst_w, dst_h, 1, -1`. `1` = double buffer? `-1` = formato default?
6. **VTable Layout**: Apenas índices 0, 13, 34 (0x34/4=13) observados. Índice 0 = `DecodeFrame`, 13 = `BeginFrame/Lock`. Demais desconhecidos.
7. **Endianness**: Little-endian (x86). Conversão de cor usa shifts/masks padrão LE.
8. **Thread Safety**: Não aparente. Pool e globals sugerem single-threaded main loop.

---

## 6. Próximos Passos Recomendados

1. **Extrair strings completas** do binário para confirmar caminhos (`E:\WORK\VSS\Game\Components\move.cpp`, `video.cpp`).
2. **Dump de vtable** `0x00442610` para mapear todos os métodos virtuais do `VideoPlayer`.
3. **Analisar `FUN_0042d6e0`** (alloc frame) e `FUN_00429340/93a0` (blitters) — são o coração do render.
4. **Reimplementar `MemPool`** primeiro — permite testar loaders sem crash.
5. **Escrever loader de arquivo `.mov`/`.vss`** baseado em `MoveComponent_InitOrLoad` e validar com assets originais.
6. **Integrar decoder moderno** (FFmpeg) atrás da interface `vtable[0]` / `vtable[13]`.

---

*Fim do Relatório.*