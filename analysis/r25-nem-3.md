# Relatório de Análise e Reimplementação: BBB 2002 (Engine Core)

## 1. Visão Geral
O código descompilado revela um **motor de jogo 2D baseado em DirectDraw/Direct3D Immediate Mode** (era Windows 98/2000/XP), escrito em C++ (MSVC 6.0), com foco em:
- **Parsing de scripts/configuração** (`StrTokenizer`): Formato tipo `<tag=valor,valor...>`.
- **Timekeeping de alta precisão**: `QueryPerformanceCounter` com fallback `GetTickCount`.
- **Sistema de Fontes Bitmap**: Carregamento de arquivo binário `.hi`, geração de paletas 16-bit (5:6:5 / 5:5:5) em tempo de execução, renderização com suporte a alinhamento, sombra/outline e múltiplas paletas.
- **Gerenciamento de Texturas/Paletas**: `TexturePalette_Build16BitLookup` constrói LUTs de 256 cores para 16 níveis de "intensidade" (0-15), sugerindo sistema de iluminação/fade por vértice ou paleta.

> **Nota**: `Font_DrawText` está truncado no source fornecido; a análise cobre apenas a porção presente.

---

## 2. Estruturas de Dados Reconstruídas (Inferência de Offsets)

```cpp
// src/core/StrTokenizer.h
#pragma once
#include <cstdint>

struct StrTokenizer {
    // 0x0000 - 0x03FF: Buffer principal (1024 bytes) - usado para input/tokens
    char mainBuffer[0x400];           // +0x0000
    // 0x0400 - 0x07FF: Buffer de delimitadores (1024 bytes)
    char delimiterBuffer[0x400];      // +0x0400
    uint8_t  pad_0x7FF;               // +0x07FF (sempre 0)
    uint32_t parseIndex;              // +0x0804 - índice atual de leitura no mainBuffer
    uint32_t delimiterLength;         // +0x080C - comprimento da string de delimitadores

    // --- Estado de Font Engine (início em +0x28060) ---
    // Provavelmente parte de uma struct maior "FontEngine" ou "GameContext"
    // Mantido aqui por proximidade no 'this' original.
    uint32_t* fontGlyphDataPtr;       // +0x28060 - ponteiro para array de GlyphHeader
    uint32_t  fontGlyphCount;         // +0x28064 - número de fontes/tamanhos carregados
    uint32_t  fontSystemInitialized;  // +0x28068 - flag booleana

    // --- Buffers Grandes (Helper6f0/Helper870) ---
    // 0x4010 * 4 = 64KB + 0x6008 * 4 = 96KB + 3*4 = ~160KB
    uint32_t largeBuffer1[0x4010];    // +0xA018? (offsets relativos ao this base)
    uint32_t largeBuffer2[0x6008];
    uint32_t largeBufferPtrs[3];      // +0xA018, +0xA01C, +0xA020
};

// src/render/FontTypes.h
#pragma once
#include <cstdint>

// Tamanho = 0x118 (280 bytes)
struct GlyphHeader {
    uint32_t textureIdOrPtr;          // +0x00 - ID da textura/sprite (passado para FUN_0042f260)
    uint32_t glyphWidth;              // +0x04 - Largura base do glifo (usado em MeasureText)
    uint32_t advanceWidth;            // +0x0C - Avanço horizontal (kerning fixo)
    uint8_t  charWidths[256];         // +0x10 - Largura individual por char (0xFF = 255 entries?)
    uint32_t paletteTextureIndex;     // +0x114 - Índice da paleta/textura ativa (setado em Helper730)
    // Padding até 0x118
};

// src/render/VideoSettings.h (Global DAT_0044b9fc)
struct VideoSettings {
    // Offsets relativos a DAT_0044b9fc
    uint32_t bitDepthIndex;           // +0x15C50 - Índice do modo de cor (ex: 0=15bpp, 1=16bpp, 6=16bpp 565?)
    uint32_t trueColorFlag;           // +0x15C54 - Se != 0, usa shifts customizados (High Color)
    uint32_t shiftRed;                // +0x15C58 - Shift p/ Vermelho (ex: 11 para 565, 10 para 555)
    uint32_t shiftGreen;              // +0x15C5C - Shift p/ Verde  (ex: 5 para 565, 5 para 555)
    uint32_t shiftBlue;               // +0x15C60 - Shift p/ Azul   (ex: 0 para ambos)
    uint32_t pixelFormat;             // +0x15C64 - 6 = 565, outro = 555 (inferência)
    // ... ponteiros para superfícies DirectDraw, etc.
};
```

---

## 3. Análise Detalhada das Funções

### 3.1 Módulo: String Tokenizer & Script Parser (`StrTokenizer`)

#### `StrTokenizer_SetDelimiters(this, char* delims)`
- Copia `delims` para `this+0x400` (buffer de 1024 bytes).
- Calcula comprimento real (excluindo terminador) e armazena em `this+0x80C`.
- Zera `parseIndex` (`this+0x804`) e byte de sentinela `this+0x7FF`.

#### `StrTokenizer_ParseToUIntArray(this, uint32_t* outArray[289])` **Lógica Crítica**
- **Entrada**: Buffer em `this+0x400` (apontado por `parseIndex`).
- **Saída**: Array `outArray` de **289 `uint32_t`** (zerado inicialmente). Layout de saída (inferido):
  - `outArray[0]`: Flag "Tag Mode" (1 se começa com `<`, 0 caso contrário).
  - **Modo Tag (`<tag=val1,val2,val3,val4,val5>`)**:
    - `outArray[1..0x100]` (256): Nome da Tag (chars válidos `!`..`Z` exceto delimitadores).
    - `outArray[0x101..0x108]` (8): Valor 1 (após `=`).
    - `outArray[0x109..0x110]` (8): Valor 2 (após `,`).
    - `outArray[0x111..0x118]` (8): Valor 3.
    - `outArray[0x119..0x120]` (8): Valor 4.
    - Termina em `>`. Retorna `true`.
  - **Modo Texto Livre**: Copia chars `> 0x20` para `outArray[1..]` sequencialmente até `<` ou `\0`. `outArray[0]` permanece 0. Retorna `true` se leu algo.
- **Validação**: Exige mínimo 3 chars no nome da tag (`iVar4 < 3` falha). Delimitadores permitidos: `,`, `=`, `<`, `>`.

#### `StrTokenizer_Helper6f0(this)` / `Helper870(this)`
- **Inicialização/Limpeza** dos buffers grandes (`largeBuffer1`, `largeBuffer2`, `largeBufferPtrs`).
- `Helper870` libera `largeBufferPtrs[0]` via `FUN_00429a40` (free custom) se alocado.

---

### 3.2 Módulo: High-Resolution Timer (`StrTokenizer` - Misnomer, é Timer Global)

> **Observação**: Funções `Helper660`, `Helper6b0`, `Helper6d0`, `ResetLargeBuffer` usam o mesmo `this` (provavelmente `GameContext` ou `TimerContext`), mas foram renomeadas com prefixo `StrTokenizer` pelo script de limpeza. **Devem ser movidas para `Timer`**.

#### `Timer_Initialize(timerCtx)` -> `StrTokenizer_ResetLargeBuffer`
- Captura `GetTickCount()` base (`tickBase`).
- Captura `GetSystemTimeAsFileTime()` -> `fileTimeBase`.
- Calcula offset 100ns: `fileTimeBase - tickBase * 10000`. Armazena em `timerCtx[2..3]` (64-bit).
- Tenta `QueryPerformanceCounter` + `QueryPerformanceFrequency`. Sucesso -> `timerCtx[8] = 1` (usa QPC), Falha -> `timerCtx[8] = 0` (usa GetTickCount ajustado).

#### `Timer_GetTicks(timerCtx)` -> `Helper660`
- **Modo Fallback (GetTickCount)**:
  - Lê `GetTickCount()` atual.
  - Detecta *wrap-around* (32-bit): se `current < tickBase`, incrementa `timerCtx[3]` (high dword do tempo 100ns).
  - Atualiza `tickBase`.
  - Retorna `(current * 10000) + offset100ns` (tempo em 100ns desde init).

#### `Timer_GetCounter(timerCtx)` -> `Helper6b0`
- Se `timerCtx[8]` (QPC OK): Retorna `QueryPerformanceCounter()` raw (64-bit).
- Senão: Retorna `Timer_GetTicks()` (100ns units).

#### `Timer_GetFrequency(timerCtx)` -> `Helper6d0`
- Se QPC OK (`timerCtx[8]`): Retorna `timerCtx[0x18]` (QuadPart da Frequency, salvo em init? Código lê `param_1+0x20` flag e `param_1+0x18` valor).
- Senão: Retorna constante `10,000,000` (ticks/sec para unidade 100ns).

---

### 3.3 Módulo: Font Engine (`FontEngine`)

#### `FontEngine_LoadFont(this, int fontId, byte* filename)` -> `Helper730`
1.  Chama `Helper870` (Cleanup anterior).
2.  Abre arquivo via `FUN_0042a170` (fopen wrapper).
3.  Lê `uint32_t count` (4 bytes) -> `fontGlyphCount`.
4.  Aloca array `GlyphHeader[count]` via `FUN_00429480` (malloc wrapper, size `count * 0x118`). Ponteiro salvo em `fontGlyphDataPtr`.
5.  Lê `count` structs `GlyphHeader` do arquivo (280 bytes cada).
6.  **Fixup Pós-Carga**: Para cada glifo `i`:
     - `glyph[i].paletteTextureIndex = *(DWORD*)(VideoSettings + 0x1480c + VideoSettings->bitDepthIndex * 0x144 + 4 + glyph[i].textureIdOrPtr * 0x14)`
     - **Significado**: `textureIdOrPtr` é índice em uma tabela de texturas por modo de vídeo. O engine resolve o ponteiro/ID real da textura/paleta para o modo atual.
7.  **Gera Paletas 16-bit**: Para `paletteIndex = 0..15`: Chama `TexturePalette_Build16BitLookup(this, paletteIndex, 0xFF, 255, 0xFF, 0, 0, 0)`.
     - Cria 16 LUTs de "iluminação" (0=escuro, 15=brilhante) para a paleta padrão (branco/alpha).
8.  Retorna 1 (sucesso) ou 0 (erro alloc/leitura).

#### `FontEngine_Unload(this)` -> `Helper870`
- Libera buffer de glifos (`fontGlyphDataPtr`).
- Zera buffers grandes (`Helper6f0` logic).

#### `Font_MeasureTextWidth(this, fontId, text)` -> `Font_MeasureTextWidth`
- Itera bytes da string (`text`).
- Para char `c`: `width += glyph[fontId].charWidths[c] + glyph[fontId].advanceWidth`.
- Retorna largura total em pixels.

#### `Font_DrawText(this, fontId, text, x, color, flags, ...)` -> `Font_DrawText` (Parcial)
- **Inicialização Lazy**: Chama `FUN_0042b260`/`FUN_00438bbd` uma vez (setup DirectDraw/State).
- **Processamento de Tags**: Chama `FUN_0042ca40` (parser de tags inline? `<c=FF0000>` vermelho?). Atualiza buffer `DAT_0044d1b8`.
- **Alinhamento Horizontal** (`flags & 0xC0`):
  - `0x00` (Left): `x` direto.
  - `0x80` (Center): `x - width/2`.
  - `0x40` (Right): `x - width`.
- **Estilos de Render** (`flags & 0x1F`):
  - `0,1,4,5`: Normal. Chama `FUN_0042f260` (DrawSprite) p/ char > 0x20. Avança `x` pela largura.
  - `2,3,6,7`: **Sombra/Outline**. Chama `FUN_0042f260` com flags modificadas (`| 8`) e offset de paleta `param_7 * 0x200` (paleta de sombra?).
- **Loop Principal**: `do { ... } while(true);` (Truncado - provavelmente loop de linhas/word-wrap).

---

### 3.4 Módulo: Texture Palette Builder (`RenderUtil`)

#### `TexturePalette_Build16BitLookup(this, palIdx, r1, g1, b1, r2, g2, b2)` -> `TexturePalette_Build16BitLookup`
- **Contexto**: `this` aponta para array de 16 `PaletteLUT` (offset `palIdx * 0x1004`).
- **Entrada**: Duas cores base (RGB 8-bit cada, packados em `ushort`/`uint` args) + índice de paleta (0-15).
- **Lógica**:
  1.  Packa cores de entrada em `uVar5` (cor1) e `uVar8` (cor2) formato interno (provavelmente 15/16-bit nativo).
  2.  Se LUT já existe para essa combinação (`*ptr == uVar5 && ptr[1] == uVar8`), **early out**.
  3.  Gera **8 níveis** (`iVar10 = 8..1`) de interpolação entre Cor1 e Cor2.
  4.  Para cada nível, preenche **256 entradas** (`param_1 = 0xFF..0`):
      - Calcula componente R/G/B interpolado.
      - Se `VideoSettings->trueColorFlag`:
        - Aplica shifts `shiftRed`, `shiftGreen`, `shiftBlue` (formato 565 ou 555).
      - Senão: Usa cor packada direta (modo paletizado 8-bit?).
  5.  Armazena `ushort` resultante na LUT `[palIdx][level][256]`.

> **Uso**: Permite `Font_DrawText` renderizar com "iluminação" (palIdx 0-15) e cores custom (tags) sem converter CPU-side por pixel.

---

## 4. Lógica de Jogo / Engine Integrada

1.  **Boot**: `Timer_Initialize` -> `FontEngine_LoadFont` (IDs 0..N para tamanhos/styles).
2.  **Frame Loop**:
    - `Timer_GetCounter` / `Timer_GetFrequency` -> Delta Time -> Update Logic.
    - `Font_DrawText` para HUD, diálogos, menus (suporta tags de cor `<c=RRGGBB>`, alinhamento, sombra).
    - `TexturePalette_Build16BitLookup` chamado on-demand se cor da tag muda (cache 16 níveis x 16 paletas).
3.  **Shutdown**: `FontEngine_Unload`.

**Formato de Arquivo Fonte (`.hi`)**:
```c
struct FontFileHeader { uint32_t glyphCount; };
struct FontFileGlyph  { GlyphHeader data; }; // 280 bytes, count vezes
```

**Sistema de Tags no Texto** (Inferido de `ParseToUIntArray` + `Font_DrawText`):
- Texto: `"Olá <c=FF0000>Mundo</c>"`
- Parser identifica `<tag=val1,val2...>`.
- `Font_DrawText` interpreta tags conhecidas (ex: `c`=cor, `s`=sombra) e muda estado de render (`color`, `paletteIndex`, `flags`) no meio da string.

---

## 5. Plano de Reimplementação (`src/`)

### 5.1 Estrutura de Diretórios
```text
src/
├── core/
│   ├── Config.h           // Definições globais, asserts, logging
│   ├── Memory.h           // Wrappers alloc/free (FUN_00429480, FUN_00429a40)
│   ├── FileSystem.h       // Wrappers fopen/fread (FUN_0042a170, FUN_00438791)
│   ├── StringTokenizer.h  // StrTokenizer (Parser de scripts/tags)
│   └── Timer.h            // High-res Timer (QPC + Fallback)
├── render/
│   ├── Video.h            // VideoSettings, DirectDraw/D3D9 Wrapper (Backend)
│   ├── Texture.h          // Gestão de Texturas/Paletas (LUTs 16-bit)
│   ├── Font.h             // FontEngine, GlyphHeader, Measure/Draw
│   └── Sprite.h           // FUN_0042f260 (DrawSprite) interface
├── game/
│   ├── GameContext.h      // Agregador: Timer, FontEngine, Video, Input
│   └── ScriptManager.h    // Usa StringTokenizer para .scr/.cfg
└── main.cpp               // Entry point, Loop principal
```

### 5.2 Mapeamento de Funções Críticas para Reimplantação

| Original (Offset) | Novo Local | Assinatura Sugerida | Notas |
| :--- | :--- | :--- | :--- |
| `StrTokenizer_SetDelimiters` | `core/StringTokenizer.cpp` | `void SetDelimiters(const char* delims)` | `std::string_view` interno. |
| `StrTokenizer_ParseToUIntArray` | `core/StringTokenizer.cpp` | `bool ParseTagOrText(std::array<uint32_t, 289>& out)` | Retornar `struct ParsedToken { bool isTag; std::string name; std::array<std::string, 5> args; std::string text; }`. |
| `StrTokenizer_ResetLargeBuffer` | `core/Timer.cpp` | `bool Initialize()` | Inicializa QPC/Fallback. |
| `StrTokenizer_Helper6b0` | `core/Timer.cpp` | `uint64_t GetCounter()` | Raw ticks. |
| `StrTokenizer_Helper6d0` | `core/Timer.cpp` | `uint64_t GetFrequency()` | Ticks/sec. |
| `StrTokenizer_Helper730` | `render/Font.cpp` | `bool LoadFont(int id, const char* path)` | Parse `.hi`, alloca `GlyphHeader[]`, resolve texture refs, gera 16 LUTs. |
| `StrTokenizer_Helper870` | `render/Font.cpp` | `void UnloadFont()` | Free buffers. |
| `TexturePalette_Build16BitLookup` | `render/Texture.cpp` | `void BuildPaletteLUT(int palIdx, Color c1, Color c2)` | Gera `uint16_t lut[16][256]`. Usa `Video::GetPixelFormat()`. |
| `Font_MeasureTextWidth` | `render/Font.cpp` | `int MeasureText(int fontId, std::string_view text)` | Iteração simples. |
| `Font_DrawText` | `render/Font.cpp` | `void DrawText(int fontId, std::string_view text, Vec2 pos, Color color, Flags flags)` | **Complexo**: Requer parser de tags inline (recursivo ou state machine), word-wrap, alinhamento, sombra. Separar `DrawTextInternal` para linha única. |
| `FUN_0042f260` | `render/Sprite.cpp` | `void DrawSprite(TextureID id, Vec2 pos, Color color, Flags flags, PaletteLUT* lut)` | Backend agnóstico (DDraw/D3D9/SDL2). |

### 5.3 Dependências Externas (Modernas)
- **SDL2** ou **GLFW** + **OpenGL 3.3+** / **DirectX 11** para backend de video.
- **stb_image** se precisar converter assets originais.
- **fmt** ou `<format>` (C++20) para logging.
- **nlohmann/json** para config modernos (substitui scripts binários).

### 5.4 Passos de Migração (Prioridade)
1.  **Core/Timer**: Base para game loop fixo (60Hz alvo original).
2.  **Core/StringTokenizer**: Testar com scripts originais extraídos.
3.  **Render/Video + Texture**: Abstrair `VideoSettings` (bit depth, shifts). Implementar `BuildPaletteLUT` em Shader (GPU) ou CPU (compatibilidade exata). *Recomendação: CPU para fidelidade visual 1:1 (dithering, banding 16-bit)*.
4.  **Render/Font**: Carregar `.hi`, implementar `MeasureText`.
5.  **Render/Font::DrawText**: O maior esforço. Implementar **Tag Processor** separado:
    ```cpp
    struct DrawState { Color color; int paletteIdx; bool shadow; int fontId; };
    void ProcessTag(const ParsedToken& tok, DrawState& state);
    void DrawGlyphRun(std::string_view run, DrawState state, Vec2& penPos);
    ```
6.  **Game/ScriptManager**: Integrar tokenizer para lógica de missões/diálogos do BBB.

### 5.5 Estratégia de Assets (`.hi`, texturas)
- **Extrair**: Usar `FUN_0042a170`/`FUN_00438791` logic para dumpar arquivos do `.pak`/`.dat` original (se houver) ou pastas `DATA/`.
- **Converter**: Tool offline (C#/Python) lê `.hi` -> JSON + Atlas PNG (um por `fontId`).
- **Runtime**: `Font::LoadFont` carrega JSON + Atlas -> GPU Texture -> Gera LUTs 16-bit (CPU) -> Upload LUTs para Shader (Uniform Buffer / Texture 1D Array `16x256`).

---

## 6. Riscos e Incertezas (Inferências)

1.  **Truncamento `Font_DrawText`**: Lógica de quebra de linha (`\n`), word-wrap, clipping e loop externo `do...while(true)` **não estão no source**. (inferência: Loop externo itera linhas processadas por `FUN_0042ca40`).
2.  **`FUN_0042ca40` (Tag Processor)**: Não fornecido. Essencial para `DrawText`. (inferência: Escreve buffer processado em `DAT_0044d1b8`, resolve tags `<...>` chamando `ParseToUIntArray`).
3.  **`FUN_0042f260` (DrawSprite)**: Não fornecido. Interface exata desconhecida (parâmetros `param_7`, `paletteOffset`). (inferência: Desenha quad texturizado com LUT de cor).
4.  **Formato `.hi`**: `GlyphHeader` tem 280 bytes. `charWidths[256]` ocupa 256 bytes. Sobram 24 bytes (`textureId`, `width`, `advance`, `paletteIdx`, padding). **Confirmar se `charWidths` é `uint8_t[256]` ou `uint16_t[128]`** (código usa `byte*` e `*(byte*)`).
5.  **Global `DAT_0044b9fc`**: Acesso direto a offsets de video settings. **Encapsular em `Video::GetSettings()`**.
6.  **Endianess/Align**: Código x86 little-endian, packing default (4 bytes). Structs `pragma pack(1)` ou `pack(4)` necessárias para match binário se for carregar saves/assets originais direto.

---

## 7. Exemplo de Header Principal (`src/core/Timer.h`)

```cpp
// src/core/Timer.h
#pragma once
#include <cstdint>
#include <chrono>

class HighResTimer {
    uint64_t qpcFrequency_ = 0;
    uint64_t qpcBase_ = 0;
    uint64_t tickBase_ = 0;       // GetTickCount base
    uint64_t fileTimeOffset_ = 0; // 100ns units offset
    bool     useQPC_ = false;

public:
    bool Initialize() {
        tickBase_ = ::GetTickCount();
        FILETIME ft; ::GetSystemTimeAsFileTime(&ft);
        uint64_t ftNs = (uint64_t(ft.dwHighDateTime) << 32 | ft.dwLowDateTime);
        fileTimeOffset_ = ftNs - tickBase_ * 10000;

        LARGE_INTEGER freq, counter;
        if (::QueryPerformanceFrequency(&freq) && ::QueryPerformanceCounter(&counter)) {
            qpcFrequency_ = freq.QuadPart;
            qpcBase_ = counter.QuadPart;
            useQPC_ = true;
        }
        return true;
    }

    uint64_t GetCounter() const { // Raw ticks (QPC or 100ns)
        if (useQPC_) {
            LARGE_INTEGER c; ::QueryPerformanceCounter(&c); return c.QuadPart;
        }
        // Fallback GetTickCount com wrap-around handling (como Helper660)
        uint32_t tick = ::GetTickCount();
        // Nota: wrap-around logic requer estado mutável (tickBase_), 
        // logo GetCounter() não pode ser const no fallback puro. 
        // Melhor expor GetTimeSeconds() ou GetTimeMicroseconds().
        return (tick * 10000) + fileTimeOffset_; // Simplificado
    }

    uint64_t GetFrequency() const { return useQPC_ ? qpcFrequency_ : 10'000'000; }
    
    double GetTimeSeconds() const { 
        return double(GetCounter() - (useQPC_ ? qpcBase_ : 0)) / double(GetFrequency()); 
    }
};
```

---

## 8. Conclusão
O código revela um engine **surpreendentemente sofisticado para 2002**: parser de tags tipado, timer robusto com fallback, font system com atlas binário, paletas 16-bit pré-calculadas por nível de luz (16 níveis) e suporte a formatos de cor variáveis (555/565). A reimplementação deve separar **Core** (Timer, Parser, Memória) do **Render** (Font, Texture, Video), abstraindo o backend gráfico moderno (SDL2/D3D11/Vulkan) mantendo a **lógica de paleta e layout de fonte idêntica** para fidelidade visual. O maior desafio é `Font_DrawText` completo; recomenda-se reescrever do zero com state machine de tags, usando a assinatura original apenas como guia de features (align, shadow, color tags).