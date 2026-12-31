# Relatório de Análise: `FUN_00404f40` (Carregamento de Mapa e Assets)

## 1. Identificação
*   **Endereço:** `0x00404F40`
*   **Tamanho:** 5910 bytes
*   **Nome Provável:** `LoadMapAndAssets` / `CarregarMapaEAassets` (inferência)
*   **Tipo de Retorno:** `int` (booleano: 1 = sucesso, 0 = falha) — *O tipo `FILE*` no decompilado é um artefato do Ghidra; a função retorna ponteiros de objeto internos castados para `FILE*` e, no final, `1` ou `0`.*
*   **Convenção de Chamada:** `__cdecl` / `thiscall` (parâmetro em `param_1` / `ECX`)

## 2. Assinatura e Parâmetros
```c
int LoadMapAndAssets(int mapIndex); // param_1 = índice do mapa a carregar
```

## 3. Globais e Estruturas (Offsets Conhecidos)

| Endereço / Símbolo | Tipo Provável | Descrição / Uso |
| :--- | :--- | :--- |
| `DAT_00449598` | `IDirectDraw4*` (vtable) | Interface principal do DirectDraw. Usada para `CreateSurface` (offset `0x3C`) e `RestoreAllSurfaces` (offset `0x40`). |
| `DAT_004495B8` | `void*` | Contexto do gerenciador de memória/arquivos (passado para `FUN_00426FF0` - limpeza/cache). |
| `DAT_004495AC` | `void*` | Handle do arquivo `.PAK` / `.DAT` de mapas (usado em `FUN_004378E0` para contar entradas). |
| `DAT_0044958C` | `AssetManager*` | Gerenciador de assets (texturas/sprites). Método `Add/Register` em `FUN_00423BC0` (retorna `short` bool). |
| `DAT_00449350` | `DebugContext*` | Contexto de debug/log (passado para `FUN_00429480` - alocação rastreada). |
| `DAT_004491CC` | `BYTE[?]` | Array de flags de status de carregamento por ID de asset (índice `uVar8`). |
| `DAT_004440FC` / `DAT_004440FD` | `BYTE[]` | Tabelas de lookup para parâmetros de criação de superfície (largura/altura ou flags) indexadas por `((uVar8 + uVar5) % 12) * 2`. |
| `s__MAPS__0044413c` | `char*` | String `"\\MAPS\\"` (caminho base dos arquivos de mapa). |
| `s__E__WORK_VSS_APP_BBB_game_cpp_00444113` | `char*` | Caminho do arquivo fonte para debug (`E:\WORK\VSS\APP\BBB\game.cpp`). |

**Estrutura de Índice de Mapa (inferida da leitura inicial):**
*   Offset `0`: `int totalMaps` (`local_1c`)
*   Offset `4 + mapIndex * 4`: `int offsetMapData` (`local_18`)
*   Offset `offsetMapData`: `int width` (`local_10`)
*   Offset `offsetMapData + 4`: `int height` (`local_14`)

## 4. Passo a Passo (Lógica Geral)

1.  **Setup de Exceção:** Instala frame de exceção SEH (`ExceptionList`).
2.  **Abertura do Índice:** Abre o arquivo de índice de mapas (`\\MAPS\\`) via `FUN_0042A170`.
3.  **Validação de Índice:** Lê `totalMaps`. Se `param_1 >= totalMaps`, falha.
4.  **Leitura do Header do Mapa:** Busca (seek) a entrada do mapa `param_1`, lê `offsetMapData`. Busca no offset do mapa, lê `width` (`local_10`) e `height` (`local_14`).
5.  **Criação Superfície Principal:** Chama `IDirectDraw4::CreateSurface` (vtable +0x3C) com `width`/`height`. Se falha, fecha arquivo e retorna 0.
6.  **Restauração de Superfícies:** Chama `IDirectDraw4::RestoreAllSurfaces` (vtable +0x40) passando o `FILE*` do mapa (estranho, provavelmente passa a superfície criada ou contexto). Se falha, limpa e retorna 0.
7.  **Limpeza/Cache:** Chama `FUN_00426FF0(DAT_004495B8)` (libera cache anterior?).
8.  **Contagem de Assets Base:** `FUN_004378E0(DAT_004495AC, 0xC)` retorna contagem base `uVar5` (provavelmente 12 slots fixos).
9.  **Loop de Assets "Comuns" (IDs 1 a 12):**
    *   Itera `uVar8` de 1 a 12 (`0xD` exclusivo).
    *   Aloca objeto via `FUN_00429480` (tamanho `0x264`, tipo "Surface/BaseAsset"?).
    *   Inicializa via `FUN_00417220` passando ID (`uVar8`) e parâmetros das tabelas `DAT_004440FC/FD` indexados por `((uVar8 + uVar5) % 12) * 2`.
    *   Registra no `AssetManager` (`FUN_00423BC0` com ID `uVar8`).
    *   Marca flag `DAT_004491CC[uVar8] = 1`.
10. **Criação de Assets Específicos (IDs 13 a 56 / `0x38`):**
    *   Sequência longa e repetitiva (desenrolada pelo compilador ou escrita manualmente) para ~44 assets específicos.
    *   Para cada ID (`0xD` a `0x38`):
        *   Aloca objeto (`FUN_00429480`, tamanho variável: `0x130`, `0x5C`).
        *   Inicializa via construtor específico:
            *   ID `0xD` (13): `FUN_00416E80` (tamanho `0x130`).
            *   IDs `0x15`..`0x38`: `FUN_00421150` (tamanho `0x5C`), passando 3 parâmetros `ushort` (provavelmente `frameCount`, `cols`, `rows` ou `w, h, frames`).
        *   Registra no `AssetManager` (`FUN_00423BC0` com ID específico).
        *   Qualquer falha -> `goto LAB_004065C1` (Cleanup/Falha).
11. **Loop de Assets Dinâmicos (IDs 0x50 a 0xEA):**
    *   Itera `iVar4` de `0x50` (80) a `0xEA` (234).
    *   Lê ponteiro de uma tabela global `DAT_0044958C + 0x44` (array de ponteiros para structs de definição de asset).
    *   Extrai bytes nos offsets `0x528` e `0x529` da struct de definição.
    *   Aloca (`FUN_00429480`, tamanho `0x44`), Inicializa (`FUN_00421120` com ID e os 2 bytes lidos).
    *   Registra no `AssetManager` (ID 0 = "auto" ou genérico?).
12. **Sucesso:** Retorna `1`.
13. **Falha (Label `LAB_004065C1`):** Retorna `0`.

## 5. Chamadas Importantes (Mapeamento de Funções)

| Endereço | Nome Sugerido | Assinatura Provável | Função |
| :--- | :--- | :--- | :--- |
| `FUN_0042A170` | `PakOpenArchive` | `HANDLE*(char* path, char* filter)` | Abre arquivo de pacote/map index. |
| `FUN_00438791` | `FileRead` | `void(void* buf, int size, int count, HANDLE h)` | Leitura binária do arquivo. |
| `FUN_00438925` | `FileSeek` | `void(HANDLE h, int offset, int origin)` | Posicionamento no arquivo. |
| `FUN_004388A8` | `FileClose` | `void(HANDLE h)` | Fecha handle. |
| `FUN_00426FF0` | `Cache_Purge` / `Mem_FreeAll` | `void(void* ctx)` | Limpa gerenciador de memória/cache. |
| `FUN_004378E0` | `Pak_GetEntryCount` | `int(HANDLE pak, int type)` | Conta assets de um tipo no pacote. |
| `FUN_00429480` | `Mem_AllocTracked` | `void*(DebugCtx*, int size, char* file, int line)` | `new` / `malloc` com debug. |
| `FUN_00417220` | `BaseSurface_Init` | `Asset*(Asset* this, ushort id, ushort p1, ushort p2)` | Construtor genérico de superfície. |
| `FUN_00416E80` | `SpecialAsset_Init_13` | `Asset*(Asset* this, int param)` | Construtor especial para ID 13 (tamanho 0x130). |
| `FUN_00421150` | `SpriteSheet_Init` | `Asset*(Asset* this, ushort frames, ushort cols, ushort rows)` | Inicializa sprite sheet (tamanho 0x5C). |
| `FUN_00421120` | `DynamicAsset_Init` | `Asset*(Asset* this, ushort id, ushort byte528, ushort byte529)` | Inicializa assets do loop final. |
| `FUN_00423BC0` | `AssetManager_Register` | `short(AssetMgr* mgr, Asset* asset, int id, int flags)` | Registra asset no gerenciador global. Retorna `short` (bool). |

## 6. Pseudocódigo Limpo (C Anotado)

```c
// Tipos inferidos
typedef struct IDirectDraw4Vtbl IDirectDraw4Vtbl;
typedef struct IDirectDraw4 { IDirectDraw4Vtbl* lpVtbl; } IDirectDraw4;
typedef struct AssetManager AssetManager;
typedef struct Asset Asset;
typedef struct PakFile PakFile;
typedef struct DebugContext DebugContext;

// Globais (Endereços fixos do executável)
extern IDirectDraw4*       g_pDirectDraw;        // 0x00449598
extern void*               g_MemContext;         // 0x004495B8
extern PakFile*            g_PakMaps;            // 0x004495AC
extern AssetManager*       g_AssetMgr;           // 0x0044958C
extern DebugContext*       g_DebugCtx;           // 0x00449350
extern BYTE                g_AssetLoadFlags[];   // 0x004491CC
extern BYTE                g_SurfaceParamTable1[]; // 0x004440FC
extern BYTE                g_SurfaceParamTable2[]; // 0x004440FD
extern void**              g_DynamicAssetDefs;   // 0x0044958C + 0x44 (Tabela de ponteiros para structs de def)

// -----------------------------------------------------------

int LoadMapAndAssets(int mapIndex)
{
    // 1. SEH Prologue (Omitido no pseudocódigo limpo)
    
    PakFile* pMapIndex = PakOpenArchive(g_MemContext, "\\MAPS\\");
    if (!pMapIndex) return 0;

    int totalMaps;
    FileRead(&totalMaps, 4, 1, pMapIndex);
    
    if (mapIndex >= totalMaps) {
        FileClose(pMapIndex);
        return 0;
    }

    // 2. Ler offset do mapa desejado
    int mapOffset;
    FileSeek(pMapIndex, mapIndex * 4, SEEK_CUR); // Assume ponteiro após totalMaps
    FileRead(&mapOffset, 4, 1, pMapIndex);
    
    // 3. Ler dimensões do mapa (Width, Height)
    int mapWidth, mapHeight;
    FileSeek(pMapIndex, mapOffset - 4 + (totalMaps - mapIndex) * 4, SEEK_SET); // Lógica original confusa, mas busca no offset do mapa
    FileRead(&mapWidth,  4, 1, pMapIndex);
    FileRead(&mapHeight, 4, 1, pMapIndex);

    // 4. Criar Superfície Principal do Mapa (DirectDraw)
    // CreateSurface (vtable + 0x3C)
    HRESULT hr = g_pDirectDraw->lpVtbl->CreateSurface(g_pDirectDraw, 1, 0, mapWidth, mapHeight);
    if (FAILED(hr)) {
        FileClose(pMapIndex);
        return 0;
    }

    // 5. Restaurar Superfícies (vtable + 0x40)
    // Nota: Passar pMapIndex aqui é suspeito, provavelmente era a superfície criada.
    hr = g_pDirectDraw->lpVtbl->RestoreAllSurfaces(g_pDirectDraw, pMapIndex); 
    if (FAILED(hr)) {
        FileClose(pMapIndex);
        return 0;
    }

    FileClose(pMapIndex);

    // 6. Limpar Cache/Memória Anterior
    Cache_Purge(g_MemContext);

    // 7. Carregar Assets Base (Loop 1..12)
    int baseAssetCount = Pak_GetEntryCount(g_PakMaps, 0xC); // Tipo 0xC
    
    for (int assetId = 1; assetId < 13; assetId++) // 1 a 12 (0xD exclusivo)
    {
        Asset* pAsset = (Asset*)Mem_AllocTracked(g_DebugCtx, 0x264, "game.cpp", 0x39F);
        if (!pAsset) return 0;

        // Parâmetros vindos de tabelas circulares baseadas em (assetId + baseAssetCount) % 12
        int tableIdx = ((assetId + baseAssetCount) % 12) * 2;
        ushort param1 = g_SurfaceParamTable1[tableIdx];
        ushort param2 = g_SurfaceParamTable2[tableIdx];

        pAsset = BaseSurface_Init(pAsset, (ushort)assetId, param1, param2);
        if (!pAsset) return 0;

        if (!AssetManager_Register(g_AssetMgr, pAsset, assetId, 0)) return 0;
        
        g_AssetLoadFlags[assetId] = 1;
    }

    // 8. Carregar Assets Específicos Hardcoded (IDs 13 a 56)
    // Formato: ID, SizeAlloc, InitFunc, InitParams...
    // A lista gigante do decompilado é desenrolada aqui.
    
    // ID 13 (0xD) - Tamanho 0x130
    if (!LoadSpecificAsset(0xD, 0x130, SpecialAsset_Init_13, 0xD)) return 0;

    // IDs 0x15..0x38 (21..56) - Tamanho 0x5C - SpriteSheet_Init(frames, cols, rows)
    // Lista extraída do decompilado (ID, Frames, Cols, Rows):
    static const struct { int id; ushort p1, p2, p3; } s_specificAssets[] = {
        {0x15, 0x17, 0x14}, {0x33, 0x03, 0x1F}, {0x30, 0x1B, 0x10}, {0x32, 0x23, 0x17},
        {0x36, 0x08, 0x18}, {0x39, 0x12, 0x09}, {0x3A, 0x13, 0x04}, {0x31, 0x08, 0x23},
        {0x38, 0x27, 0x2A}, {0x3C, 0x12, 0x47}, {0x14, 0x16, 0x10}, {0x00, 0x00, 0x00}, // ID 0? (Original passa 0 para Register)
        {0x14, 0x19, 0x17}, {0x14, 0x17, 0x19}, {0x14, 0x1A, 0x1A}, {0x16, 0x1C, 0x16},
        {0x17, 0x04, 0x21}, {0x18, 0x06, 0x20}, {0x19, 0x06, 0x16}, {0x1A, 0x09, 0x17},
        {0x1B, 0x07, 0x14}, {0x1C, 0x0B, 0x13}, {0x1D, 0x0D, 0x15}, {0x1E, 0x0F, 0x13},
        {0x1F, 0x0E, 0x11}, {0x20, 0x0C, 0x0E}, {0x21, 0x1F, 0x2F}, {0x21, 0x1E, 0x27}, // ID 0x21 repetido?
        {0x21, 0x25, 0x1F}, {0x22, 0x1A, 0x27}, {0x22, 0x27, 0x22}, {0x23, 0x1E, 0x2A},
        {0x23, 0x21, 0x1E}, {0x24, 0x12, 0x29}, {0x24, 0x16, 0x25}, {0x24, 0x19, 0x23},
        {0x25, 0x13, 0x27}, {0x26, 0x14, 0x26}, {0x27, 0x10, 0x14}, {0x28, 0x11, 0x20},
        {0x29, 0x11, 0x21}, {0x2A, 0x12, 0x23}, {0x2B, 0x11, 0x24}, {0x2C, 0x10, 0x25},
        {0x2D, 0x0C, 0x23}, {0x2E, 0x0D, 0x24}, {0x2F, 0x0E, 0x25}, {0x34, 0x0B, 0x11},
        {0x35, 0x11, 0x0D}, {0x37, 0x29, 0x1C}, {0x37, 0x2E, 0x21}, {0x3B, 0x21, 0x28},
        {0x3D, 0x07, 0x38}, {0x3E, 0x03, 0x3B}, {0x24, 0x31, 0x26}
    };

    for (int i = 0; i < COUNT_OF(s_specificAssets); i++) {
        auto& def = s_specificAssets[i];
        Asset* pAsset = (Asset*)Mem_AllocTracked(g_DebugCtx, 0x5C, "game.cpp", 0x3AD + i); // Linhas aproximadas
        if (!pAsset) return 0;
        
        pAsset = SpriteSheet_Init(pAsset, def.p1, def.p2, def.p3);
        if (!pAsset) return 0;

        // O ID de registro parece ser o índice do loop original (uVar8), mas aqui uso def.id
        // No original, o ID de registro incrementa a cada iteração (0xD, 0x15, 0x33...).
        // O array acima mapeia a ordem exata do decompilado.
        if (!AssetManager_Register(g_AssetMgr, pAsset, def.id, 0)) return 0;
    }

    // 9. Carregar Assets Dinâmicos (Loop 0x50 a 0xEA)
    for (int dynId = 0x50; dynId < 0xEB; dynId++) // 80 a 234
    {
        // g_DynamicAssetDefs é um array de ponteiros para structs de definição
        void* pDef = g_DynamicAssetDefs[dynId]; 
        if (!pDef) continue; // Ou erro?

        // Offsets 0x528 e 0x529 na struct de definição
        BYTE byte528 = *(BYTE*)((char*)pDef + 0x528);
        BYTE byte529 = *(BYTE*)((char*)pDef + 0x529);

        Asset* pAsset = (Asset*)Mem_AllocTracked(g_DebugCtx, 0x44, "game.cpp", 0x490);
        if (!pAsset) return 0;

        pAsset = DynamicAsset_Init(pAsset, (ushort)dynId, byte528, byte529);
        if (!pAsset) return 0;

        // Registra com ID 0 (genérico/auto) conforme original: FUN_00423BCO(..., 0, 0)
        if (!AssetManager_Register(g_AssetMgr, pAsset, 0, 0)) return 0;
    }

    return 1; // Sucesso (Original retorna (FILE*)1)
}

// Helper para reduzir repetição do bloco 8
bool LoadSpecificAsset(int id, int allocSize, Asset* (*initFunc)(Asset*, ...), ...)
{
    Asset* pAsset = (Asset*)Mem_AllocTracked(g_DebugCtx, allocSize, "game.cpp", 0);
    if (!pAsset) return false;
    
    // Chamada variádica simplificada - na real cada um tem params diferentes
    // pAsset = initFunc(pAsset, params...); 
    // if (!pAsset) return false;
    // return AssetManager_Register(g_AssetMgr, pAsset, id, 0);
    return true; // Placeholder
}
```

## 7. Observações Finais
*   **Estilo "Spaghetti":** A seção de assets específicos (Passo 8/10) é extremamente repetitiva, sugerindo que foi escrita manualmente em C sem loops (ou otimização agressiva de inlining/desenrolamento de loops pelo compilador MSVC 6.0).
*   **IDs Mágicos:** Os IDs dos assets (0x15, 0x33, 0x30, etc.) não são sequenciais. Eles correspondem a IDs de recurso esperados pela engine (scripts, UI, entidades).
*   **Tipos de Asset:** Existem pelo menos 3 tipos de construtores: `BaseSurface_Init` (genérico), `SpecialAsset_Init_13` (maior, 0x130 bytes), `SpriteSheet_Init` (0x5C bytes, frames/cols/rows), `DynamicAsset_Init` (0x44 bytes, data-driven).
*   **Tratamento de Erro:** Qualquer falha de alocação, inicialização ou registro salta para `LAB_004065C1` (retorno 0). Não há limpeza explícita dos assets já carregados nessa função (provavelmente delegado ao `Cache_Purge` na próxima chamada ou no shutdown).