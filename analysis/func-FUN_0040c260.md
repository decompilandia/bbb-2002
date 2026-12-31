## Relatório de Análise: `FUN_0040c260` (BBB 2002 / DirectDraw 2D)

### 1. Nome Provável
**`RenderVotingPanel__DrawPlayerStatus`** (inferência)
*   Contexto: Lógica de renderização de painel de votação/eliminação (estados `0x47`–`0x58` correspondem a slots de jogadores/participantes). A função constrói strings formatadas com tags de cor/controle (`<C_14>`, `<C_0>`) e desenha texto e caixas em superfícies DirectDraw.

### 2. Parâmetros
| Registrador/Stack | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `ECX` (`this`) | `CVotingPanel*` | `pPanel` | Ponteiro para o objeto do painel de votação (estado, slots, buffers). |
| `[ESP+4]` (`param_1`) | `POINT*` | `pRenderPos` | Posição base de renderização (x, y) na tela/superfície. |

---

### 3. Globais e Estruturas (Offsets Conhecidos)

#### **Objeto `this` (`CVotingPanel`)**
| Offset | Tipo | Nome Sugerido | Uso Observado |
| :--- | :--- | :--- | :--- |
| `+0x10` | `LPDIRECTDRAWSURFACE*` | `lpPrimaryTextSurface` | Superfície alvo para texto principal (buffer `0x448bbc`). |
| `+0x14` | `LPDIRECTDRAWSURFACE*` | `lpSecondarySurface` | Superfície alvo para caixa/texto secundário (buffer `0x4484b4`). |
| `+0x230` | `int[11]` | `dwSlotFlags1` | Verificado no `case 0x47-0x51` (índice `iVar7`). |
| `+0x2c0` | `int` | `dwFlag_2C0` | Verificado no `case 0x52`. |
| `+0x2c4` | `int` | `dwFlag_2C4` | Verificado no `case 0x52` (passado para `FUN_0040d340`). |
| `+0x2c8` | `int` | `dwSelectedSlotIdx` | Comparado com `iVar7` (slot atual). |
| `+0x2cc` | `int` | `dwHoverSlotIdx` | Comparado com `iVar7`. |
| `+0x2d0` | `int` | `dwFocusSlotIdx` | Comparado com `iVar7`. |
| `+0x2d4` | `int` | `dwActiveSlotIdx` | Comparado com `iVar7`. |
| `+0x2d8` | `int[11]` | `dwSlotFlags2` | Verificado no `case 0x47-0x51` (índice `iVar7`). |
| `+0x304` | `int[11]` | `dwSlotFlags3` | Verificado no `case 0x47-0x51` (índice `iVar7`). |
| `+0x39c` | `int` | `nRenderOffsetX` | Offset X adicionado às coordenadas de renderização final. |
| `+0x3a4` | `int` | `nPanelState` | **Estado Principal**: `2` = Votação Ativa; `4` = Resultado/Outro. |
| `+0x3b8` | `ushort` | `wSubType` | Sub-tipo do painel (usado no estado `4`). |
| `+0x3bc` | `int` | `nCurrentSubState` | **Sub-estado (Switch Principal)**: `0x47`–`0x58` (Slots 0-10 + Especiais). |

#### **Globais de Engine/Recursos**
| Endereço | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `DAT_00448bbc` | `char[?]` | `g_szMainTextBuffer` | Buffer principal de string formatada (tags `<C_XX>`). |
| `DAT_004484b4` | `char[?]` | `g_szPrefixBuffer` | Buffer temporário para prefixo (`<C_0>_s`). |
| `DAT_00448f28` | `char[?]` | `g_szTempStringBuffer` | Buffer temporário para fragmentos de string (nomes, status). |
| `DAT_004491cc` | `BYTE[?]` | `g_abPlayerSlotFlags` | Array de flags por slot (verificado em `case 0x47-0x51`). |
| `DAT_004491dc` | `DWORD` | `g_dwCurrentPlayerInfo` | **LOWORD**: Índice do jogador local/atual. **HIWORD**: ID/Time? (acessado via `._2_2_`). |
| `DAT_00449218` | `int` | `g_bGlobalFlag_9218` | Flag global (se != 0 pula lógica estado 4). |
| `DAT_0044958c` | `void**` | `g_ppGameDataMgr` | Ponteiro para manager de dados de jogo (acesso `+0x40` -> array de structs jogador). |
| `DAT_004495b4` | `CResourceTable*` | `g_pStringResourceTable` | Tabela de strings/recursos. `[4]` = contagem total. `*[0]` = base de dados (offsets `0xE10`+). |
| `DAT_004495c0` | `CScreenMetrics*` | `g_pScreenMetrics` | Métricas de tela. `+0x25e` = `short` (altura de linha/fonte?). |
| `DAT_004495d0` | `char[260]` | `g_szResourcePathBuffer` | Path base: `"E:\\WORK\\VSS\\APP\\BBB\\...\\API_Ba..."` (debug path). |
| `DAT_00448fb4` | `DWORD[?]` | `g_adwViewportParams` | Parâmetros de viewport/render. Índices `0xAE, 0xB0, 0xB1, 0xAF` usados para cálculo de coords. |

---

### 4. Chamadas Importantes (Assinaturas Inferidas)

| Endereço | Nome Sugerido | Assinatura | Descrição |
| :--- | :--- | :--- | :--- |
| `FUN_004381e5` | `StrCopyAppend` | `void __cdecl(char* dest, const char* src)` | Concatena `src` em `dest` (estilo `strcat` seguro). |
| `FUN_00429e30` | `GetFormattedStringResource` | `char* __cdecl(char* pathBuf, const char* basePath, int a3, int resType, int resID)` | Carrega string da tabela `g_pStringResourceTable` (ID `resID`). Se ID >= count, retorna string de fallback/erro. `resType=0xA412`. |
| `FUN_0040d340` | `GetPlayerStatusFlag` | `int __cdecl(int encodedVal)` | Calcula flag/status do jogador a partir de valor codificado. |
| `FUN_0040d3a0` | `GetStringIndexForSlot` | `int __cdecl(ushort slotIndex)` | Retorna índice base na tabela de strings para o slot. |
| `FUN_00436770` | `RenderTextOnSurface` | `BOOL __stdcall(LPDIRECTDRAWSURFACE surf, int x, int y, const char* textBuf, RECT* pOutRect)` | Desenha texto formatado (tags `<C_XX>`) na superfície. Retorna `TRUE` se desenhou. Preenche `pOutRect` com área ocupada. |
| `FUN_00436a70` | `DrawUIBox` | `void __stdcall(LPDIRECTDRAWSURFACE surf, int x1, int y1, int x2, int y2)` | Desenha caixa/retângulo (provavelmente fundo do painel). |
| `*(code**)(*DAT_00448fb4 + 0x30)` | `IDirectDrawSurface::Blt` | `HRESULT __stdcall(LPRECT dst, LPDIRECTDRAWSURFACE src, LPRECT srcrect, DWORD flags, ...)` | Blit da superfície de texto secundária para a primária (vtable offset `0x30` = `Blt`). |

---

### 5. Passo a Passo (Lógica Geral)

1.  **Inicialização**: Zera buffers globais `g_szMainTextBuffer` (`0x448bbc`) e `g_szPrefixBuffer` (`0x4484b4`).
2.  **Máquina de Estados Principal (`this+0x3A4`)**:
    *   **Estado `!= 2` (ex: 4 - Resultados?)**:
        *   Verifica flags globais (`g_bGlobalFlag_9218`, dados do jogador em `g_ppGameDataMgr`).
        *   Se válido, usa `this+0x3B8` (`wSubType`) para indexar dados do jogador.
        *   Constrói string em `g_szTempStringBuffer` (`0x448f28`) baseada em tipo de evento (offsets `+8`, `+0xE`, `+0x44`, `+0x254`, `+0x58` na struct do jogador): **Eliminação (0x15)**, **Voto (0x30)**, **Imunidade (0x33)**, **Outro (0x37/0x38)**.
        *   Carrega strings de recurso (IDs `0x1D1`–`0x1D7`) via `GetFormattedStringResource` ou ponteiro direto da tabela.
        *   Concatena `g_szPrefixBuffer` + `g_szTempStringBuffer` -> `g_szMainTextBuffer`.
    *   **Estado `== 2` (Votação Ativa)**:
        *   **Switch em `this+0x3BC` (`nCurrentSubState`)**:
            *   **Cases `0x47` a `0x51` (Slots 0 a 10 - Jogadores)**:
                *   Calcula índice do slot `iVar7 = state - 0x47`.
                *   Escreve prefixo de formatação `<C_14>_s<C_0>` no `g_szMainTextBuffer`.
                *   **Lógica de Seleção/Hover/Foco**: Compara `iVar7` com `dwSelectedSlotIdx`, `dwHoverSlotIdx`, `dwFocusSlotIdx` (`+0x2C8`, `+0x2CC`, `+0x2D0`).
                *   **Lógica de Time/Jogador Local**: Compara `HIWORD(g_dwCurrentPlayerInfo)` com índice calculado.
                *   Carrega strings de status (IDs `0x1C2` a `0x1C9`, `0x1CA`, `0x1CB`) e **anexa manualmente** (loop `memcpy`/`strcat` inline) ao `g_szMainTextBuffer`.
                *   Verifica flags extras (`dwSlotFlags2` `+0x2D8`, `dwActiveSlotIdx` `+0x2D4`, `g_abPlayerSlotFlags` `0x4491CC`, `dwSlotFlags3` `+0x304`) para adicionar mais fragmentos de string (IDs `0x1C7`+).
            *   **Case `0x52` (Botão "Confirmar"/"Votar"?)**:
                *   Lógica similar, verifica `+0x2BC` (700), `+0x2C0`, `+0x2C4`. Chama `GetPlayerStatusFlag` com `HIWORD(g_dwCurrentPlayerInfo)`.
            *   **Cases `0x53` a `0x57` (Elementos UI Estáticos?)**:
                *   Carrega strings diretas da tabela (índice `state + 0x178`) para `g_szMainTextBuffer`.
            *   **Case `0x58` (Título/Cabeçalho?)**:
                *   Carrega string ID `0x1D0` para `g_szMainTextBuffer`.
3.  **Renderização Final (Comum a todos os caminhos - `switchD_0040c510_default`)**:
    *   Desenha texto principal (`g_szMainTextBuffer`) na superfície `this+0x10` na posição `pRenderPos` ajustada por `this+0x39C`. Obtém retângulo ocupado (`local_10`..`local_4`).
    *   Ajusta coordenadas Y do retângulo (`local_4`, `local_c` += `this+0x39C`).
    *   **Blit**: Copia a superfície de texto secundária (`this+0x14`?) para a primária via `IDirectDrawSurface::Blt` usando o retângulo calculado.
    *   Desenha caixa de fundo (`DrawUIBox`) na superfície `this+0x14` usando coordenadas de viewport calculadas a partir de `g_adwViewportParams` (`0xAE, 0xB0, 0xB1, 0xAF`) e métricas de tela (`g_pScreenMetrics+0x25E`).
    *   Desenha texto secundário (`g_szPrefixBuffer` / `0x4484B4`) na superfície `this+0x14` na posição do viewport ajustada.

---

### 6. Pseudocódigo Limpo (C Anotado)

```c
// ============================================================
// Tipos Auxiliares (Inferidos)
// ============================================================
typedef struct _StringResourceTable {
    int count;              // +0x04: DAT_004495b4[4]
    char** ppStringData;    // +0x00: *DAT_004495b4 (base para offsets 0xE10+)
} StringResourceTable;

typedef struct _ViewportParams {
    int xBase;      // [0xAE]
    int xMul;       // [0xB0]
    int yBase;      // [0xAF]
    int yMul;       // [0xB1]
} ViewportParams;

// ============================================================
// Globais (Resumidos)
// ============================================================
extern char g_szMainTextBuffer[];       // 0x00448BBC
extern char g_szPrefixBuffer[];         // 0x004484B4
extern char g_szTempStringBuffer[];     // 0x00448F28
extern BYTE g_abPlayerSlotFlags[];      // 0x004491CC
extern DWORD g_dwCurrentPlayerInfo;     // 0x004491DC (LOWORD=idx, HIWORD=team/id)
extern int g_bGlobalFlag_9218;          // 0x00449218
extern void** g_ppGameDataMgr;          // 0x0044958C
extern StringResourceTable* g_pStringTable; // 0x004495B4
extern char g_szResourcePath[];         // 0x004495D0
extern ViewportParams* g_pViewport;     // 0x00448FB4 (base)
extern short* g_pScreenLineHeight;      // 0x004495C0 + 0x25E

// ============================================================
// Helpers (Assinaturas Limpas)
// ============================================================
void StrAppend(char* dest, const char* src);                          // FUN_004381e5
char* GetStringRes(int resID);                                        // Wrapper FUN_00429e30
int GetPlayerStatusFlag(int encoded);                                 // FUN_0040d340
int GetStringIndexForSlot(ushort slot);                               // FUN_0040d3a0
BOOL RenderText(IDirectDrawSurface* surf, int x, int y, char* buf, RECT* outRect); // FUN_00436770
void DrawBox(IDirectDrawSurface* surf, int x1, int y1, int x2, int y2);             // FUN_00436a70

// ============================================================
// Estrutura do Painel (this)
// ============================================================
class CVotingPanel {
public:
    IDirectDrawSurface* m_pTextSurf;        // +0x10
    IDirectDrawSurface* m_pBoxSurf;         // +0x14
    int m_dwSlotFlags1[11];                 // +0x230
    int m_dwFlag_2C0;                       // +0x2C0
    int m_dwFlag_2C4;                       // +0x2C4
    int m_dwSelectedSlot;                   // +0x2C8
    int m_dwHoverSlot;                      // +0x2CC
    int m_dwFocusSlot;                      // +0x2D0
    int m_dwActiveSlot;                     // +0x2D4
    int m_dwSlotFlags2[11];                 // +0x2D8
    int m_dwSlotFlags3[11];                 // +0x304
    int m_nRenderOffsetX;                   // +0x39C
    int m_nPanelState;                      // +0x3A4 (2=Voting, 4=Result)
    ushort m_wSubType;                      // +0x3B8
    int m_nCurrentSubState;                 // +0x3BC (0x47-0x58)
};

// ============================================================
// Função Principal
// ============================================================
void __thiscall CVotingPanel::RenderVotingPanel(POINT* pRenderPos)
{
    // 1. Limpa Buffers
    g_szMainTextBuffer[0] = '\0';
    g_szPrefixBuffer[0] = '\0';

    // --------------------------------------------------------
    // ESTADO 4: RESULTADO / EVENTO ESPECÍFICO (Inferência)
    // --------------------------------------------------------
    if (m_nPanelState != 2) 
    {
        if (m_nPanelState == 4 && g_bGlobalFlag_9218 == 0) 
        {
            // Acessa dados do jogador atual via Manager
            int playerIdx = LOWORD(g_dwCurrentPlayerInfo);
            void* pPlayerData = g_ppGameDataMgr[0x40/4 + playerIdx]; // +0x40 offset array
            
            // Verifica flag 0x48 bit 0
            if ( (*(BYTE*)(*(int*)((int)pPlayerData + 0x48)) & 1) == 0 ) 
            {
                ushort subType = m_wSubType;
                if (subType != 0 && (subType != 0xC || subType <= 0xB)) // Check bounds inferido
                {
                    void* pSubData = *(void**)((int)pPlayerData + subType * 4);
                    StrAppend(g_szPrefixBuffer, "<C_0>_s"); // s_<C_0>_s_0044434c

                    short eventType = *(short*)((int)pSubData + 8);
                    char* pStr = NULL;
                    int resID = -1;

                    switch (eventType) 
                    {
                        case 0x15: // Eliminação?
                            if (*(short*)((int)pSubData + 0x44) != 0) {
                                resID = (g_pStringTable->count < 0x1D4) ? 0x1D3 : 0; // ID 0x1D3 ou ptr 0xE98
                                pStr = (resID != -1) ? GetStringRes(resID) : *(char**)(*g_pStringTable->ppStringData + 0xE98);
                            }
                            break;
                        case 0x30: // Voto?
                            if (*(short*)(*(int*)(*(int*)(g_ppGameDataMgr[0x40/4]) + 0x54) + 0x44) != 0) {
                                if (g_pStringTable->count < 0x1D3) resID = 0x1D2;
                                else pStr = *(char**)(*g_pStringTable->ppStringData + 0xE90);
                            }
                            break;
                        case 0x33: // Imunidade?
                            if (*(short*)((int)pSubData + 0x44) != 0) {
                                if (g_pStringTable->count < 0x1D2) resID = 0x1D1;
                                else pStr = *(char**)(*g_pStringTable->ppStringData + 0xE88);
                            }
                            break;
                        case 0x37: // Outro (0x37/0x38)
                            if (*(short*)((int)pSubData + 0xE) == 0x37) {
                                if (*(short*)((int)pSubData + 0x254) == 0x38) {
                                    if (g_pStringTable->count < 0x1D6) resID = 0x1D5;
                                    else pStr = *(char**)(*g_pStringTable->ppStringData + 0xEA8);
                                } else {
                                    if (g_pStringTable->count < 0x1D7) resID = 0x1D6;
                                    else pStr = *(char**)(*g_pStringTable->ppStringData + 0xEB0);
                                }
                            }
                            break;
                    }
                    
                    if (resID != -1) pStr = GetStringRes(resID);
                    if (pStr) StrAppend(g_szTempStringBuffer, pStr);
                }
            }
        }
        // Concatena Prefix + Temp -> Main
        StrAppend(g_szMainTextBuffer, g_szPrefixBuffer);
        StrAppend(g_szMainTextBuffer, g_szTempStringBuffer);
    }
    // --------------------------------------------------------
    // ESTADO 2: VOTAÇÃO ATIVA (Loop de Slots)
    // --------------------------------------------------------
    else 
    {
        switch (m_nCurrentSubState) 
        {
            // ------------------------------------------------
            // SLOTS DE JOGADORES (0x47 a 0x51 -> Índices 0 a 10)
            // ------------------------------------------------
            case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B:
            case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
            {
                int slotIdx = m_nCurrentSubState - 0x47; // 0 a 10
                // Calcula índice relativo ao jogador local (inferência complexa original)
                uint uRelIdx = (LOWORD(g_dwCurrentPlayerInfo) < (slotIdx + 2)) + slotIdx + 1; // Lógica original: (idx < state-0x45) + state-0x46
                
                // Prefixo Fixo
                StrAppend(g_szMainTextBuffer, "<C_14>_s<C_0>"); // s_<C_14>_s<C_0>_00444338

                // --- Bloco 1: Seleção / Hover / Foco ---
                if (m_dwSelectedSlot == slotIdx) 
                {
                    pStr = (g_pStringTable->count < 0x1C3) ? GetStringRes(0x1C2) : *(char**)(*g_pStringTable->ppStringData + 0xE10);
                    AppendTempAndConcatMain(pStr); // Helper para o memcpy inline
                }
                else if (m_dwHoverSlot == slotIdx || m_dwFocusSlot == slotIdx) 
                {
                    if (HIWORD(g_dwCurrentPlayerInfo) == (ushort)uRelIdx) 
                        pStr = (g_pStringTable->count < 0x1C4) ? GetStringRes(0x1C3) : *(char**)(*g_pStringTable->ppStringData + 0xE18);
                    else 
                        pStr = (g_pStringTable->count < 0x1C5) ? GetStringRes(0x1C4) : *(char**)(*g_pStringTable->ppStringData + 0xE20);
                    AppendTempAndConcatMain(pStr);
                }
                else if (m_dwSlotFlags1[slotIdx] == 0) 
                {
                    int strIdx = GetStringIndexForSlot((ushort)uRelIdx) + 0x1C5;
                    pStr = (strIdx < g_pStringTable->count) ? *(char**)(*g_pStringTable->ppStringData + strIdx * 8) : GetStringRes(strIdx);
                    AppendTempAndConcatMain(pStr);
                }

                // --- Bloco 2: Flags Ativas / Status Extra ---
                if (m_dwSlotFlags2[slotIdx] != 0 || m_dwActiveSlot == slotIdx) 
                {
                    int status = GetPlayerStatusFlag(uRelIdx);
                    int baseIdx = GetStringIndexForSlot((ushort)uRelIdx) + 0x1C7;
                    
                    if ((short)status == LOWORD(g_dwCurrentPlayerInfo)) 
                        pStr = (baseIdx < g_pStringTable->count) ? *(char**)(*g_pStringTable->ppStringData + baseIdx * 8) : GetStringRes(baseIdx);
                    else 
                        pStr = (baseIdx < g_pStringTable->count) ? *(char**)(*g_pStringTable->ppStringData + baseIdx * 8) : GetStringRes(baseIdx); // Mesmo ID? Original usa baseIdx nos dois
                    
                    AppendTempAndConcatMain(pStr);
                }

                // --- Bloco 3: Flag Global Slot (0x4491CC) ---
                if (g_abPlayerSlotFlags[uRelIdx] != 0) 
                {
                    pStr = (g_pStringTable->count < 0x1CA) ? GetStringRes(0x1C9) : *(char**)(*g_pStringTable->ppStringData + 0xE48);
                    AppendTempAndConcatMain(pStr);
                }

                // --- Bloco 4: Flag Final Slot (0x304) ---
                if (m_dwSlotFlags3[slotIdx] != 0) 
                {
                    pStr = (g_pStringTable->count < 0x1CB) ? GetStringRes(0x1CA) : *(char**)(*g_pStringTable->ppStringData + 0xE50);
                    AppendTempAndConcatMain(pStr);
                }
                break;
            }

            // ------------------------------------------------
            // CASE 0x52: BOTÃO CONFIRMAR / AÇÃO GLOBAL
            // ------------------------------------------------
            case 0x52:
                StrAppend(g_szMainTextBuffer, "<C_14>_s<C_0>");
                if (m_dwFlag_2C0 != 0) { // +0x2BC (700)
                    pStr = (g_pStringTable->count < 0x1C3) ? GetStringRes(0x1C2) : *(char**)(*g_pStringTable->ppStringData + 0xE10);
                    AppendTempAndConcatMain(pStr);
                }
                else if (m_dwFlag_2C0 != 0) { // +0x2C0
                     // Lógica similar ao bloco hover/foco acima usando HIWORD
                     // ...
                     AppendTempAndConcatMain(pStr);
                }
                if (m_dwFlag_2C4 != 0) { // +0x2C4
                    GetPlayerStatusFlag( MAKELONG(HIWORD(m_dwFlag_2C4), LOWORD(g_dwCurrentPlayerInfo)) );
                    int idx = GetStringIndexForSlot(LOWORD(g_dwCurrentPlayerInfo)) + 0x1C7;
                    pStr = (idx < g_pStringTable->count) ? *(char**)(*g_pStringTable->ppStringData + idx * 8) : GetStringRes(idx);
                    AppendTempAndConcatMain(pStr);
                }
                break;

            // ------------------------------------------------
            // CASES 0x53-0x57: ELEMENTOS ESTÁTICOS (TÍTULOS, RÓTULOS)
            // ------------------------------------------------
            case 0x53: case 0x54: case 0x55: case 0x56: case 0x57:
                {
                    int tblIdx = m_nCurrentSubState + 0x178;
                    pStr = (tblIdx < g_pStringTable->count) ? *(char**)(*g_pStringTable->ppStringData + tblIdx * 8) : GetStringRes(tblIdx);
                    StrAppend(g_szMainTextBuffer, pStr); // Direto no main
                }
                break;

            // ------------------------------------------------
            // CASE 0x58: CABEÇALHO / TÍTULO PRINCIPAL
            // ------------------------------------------------
            case 0x58:
                pStr = (g_pStringTable->count < 0x1D1) ? GetStringRes(0x1D0) : *(char**)(*g_pStringTable->ppStringData + 0xE80);
                StrAppend(g_szMainTextBuffer, pStr);
                break;
        }
    }

    // ============================================================
    // RENDERIZAÇÃO FINAL (Comum)
    // ============================================================
    RECT drawnRect;
    
    // 1. Desenha Texto Principal na Superfície de Texto (m_pTextSurf)
    if (RenderText(m_pTextSurf, pRenderPos->x, pRenderPos->y - m_nRenderOffsetX, g_szMainTextBuffer, &drawnRect)) 
    {
        // Ajusta retângulo pelo offset X
        drawnRect.left   += m_nRenderOffsetX;
        drawnRect.right  += m_nRenderOffsetX;
        drawnRect.top    += m_nRenderOffsetX; // Original usa 0x39c para top/bottom tbm? Código: local_4/local_c += 0x39c. Assumindo Y.
        drawnRect.bottom += m_nRenderOffsetX;

        // 2. Blit da Superfície de Caixa/Texto Secundário (m_pBoxSurf) para Texto Principal
        // VTable offset 0x30 = Blt
        m_pTextSurf->Blt(&drawnRect, m_pBoxSurf, NULL, DDBLT_WAIT, NULL); 
    }

    // 3. Desenha Caixa de Fundo (Viewport) na Superfície Secundária
    int vpX1 = g_pViewport->xBase + g_pViewport->xMul * -0x30;
    int vpY1 = g_pViewport->yBase + g_pViewport->yMul * -0x18;
    int vpX2 = vpX1 + 0x27F;
    int vpY2 = vpY1 - *g_pScreenLineHeight + 0x1DF; // Ajuste de altura
    
    DrawBox(m_pBoxSurf, vpX1, vpY1, vpX2, vpY2);

    // 4. Desenha Texto Secundário (Prefix Buffer 0x4484B4) na Superfície Secundária
    RenderText(m_pBoxSurf, 
               vpX1 + pRenderPos->x, 
               vpY1 + pRenderPos->y, 
               g_szPrefixBuffer, 
               &drawnRect); // Rect ignorado?
}

// Helper para replicar o memcpy/strcat inline otimizado do Ghidra
void AppendTempAndConcatMain(char* src) {
    StrAppend(g_szTempStringBuffer, src);
    // O código original faz: strlen(temp) -> memcpy(temp, main, len) -> main += len
    // Equivale a: strcat(g_szMainTextBuffer, g_szTempStringBuffer); g_szTempStringBuffer[0]='\0';
    strcat(g_szMainTextBuffer, g_szTempStringBuffer);
    g_szTempStringBuffer[0] = '\0';
}
```

---

### Observações Finais
*   **Otimização de String**: O código original evita `strcat` repetido calculando comprimentos (`strlen` via loop `0xFFFFFFFF`) e copiando blocos de 4 bytes (`movsd`/`rep movsd` inferido pelo `uVar8 >> 2` e `uVar8 & 3`). O pseudocódigo usa `strcat` por legibilidade.
*   **IDs de Recurso**: Constantes `0x1C2` a `0x1D7` são índices na tabela de strings (`DAT_004495b4`). O código verifica `count` (`[4]`) para decidir entre ponteiro direto (rápido) ou chamada de loader (fallback/seguro).
*   **Coordenadas**: `param_1` é `POINT*`. `this+0x39C` atua como `ScrollX`/`OffsetX` global do painel.
*   **DirectDraw**: Uso direto de `IDirectDrawSurface::Blt` (offset `0x30` na vtable) para composição de camadas (Texto + Caixa).