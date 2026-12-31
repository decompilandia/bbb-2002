# Relatório de Análise: `FUN_00415da0` (BBB 2002 / Continuum Engine)

## 1. Identificação
*   **Endereço:** `0x00415DA0`
*   **Convenção:** `__fastcall` (parâmetro `param_1` em `ECX`)
*   **Nome Provável:** `RenderVotingScreen` / `UI_DrawContestantList` (inferência)
*   **Contexto:** Tela de votação/eliminação do BBB 2002. Desenha fundo, cabeçalho, lista de participantes (fotos, nomes, votos/porcentagem), botões de navegação e cursor do mouse.

---

## 2. Parâmetros
| Reg/Stack | Nome | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `ECX` | `param_1` | `UIState*` | Ponteiro para estrutura de estado da UI (contém contadores, arrays de índices, posições de mouse, retângulos de dirty-rect). |

---

## 3. Globais e Estruturas Principais (Offsets)

### `g_pLayout` (`DAT_004495C0`) → `LayoutCoords*`
Estrutura global com coordenadas fixas da tela (resolução 640x480 presumida). Offsets observados:
| Offset | Campo (Inferido) | Tipo | Uso |
| :--- | :--- | :--- | :--- |
| `0x84` | `pBackgroundSurface` | `Surface*` | Fonte do blit inicial. |
| `0xF0`..`0xF6` | `rcHeader` | `Rect` | Retângulo do título principal ("PAREDE" / "VOTAÇÃO"). |
| `0xF8`..`0x1A2` | `rcSubHeader` | `Rect` | Área de texto secundário (ex: "Quem deve sair?"). |
| `0x100`..`0x106` | `rcBtnConfirm` | `Rect` | Botão "Confirmar" / Opção 1. |
| `0x108`..`0x10E` | `rcBtnPhoto` | `Rect` | Área da foto do participante selecionado (cursor). |
| `0x110`..`0x116` | `rcBtnCancel` | `Rect` | Botão "Cancelar" / Voltar (visível se `g_iSelectedIdx != 0`). |
| `0x12C` (300) | `ptListStartX` | `short` | X inicial da lista de participantes. |
| `0x12E` | `ptListStartY` | `short` | Y inicial da lista. |
| `0x130`..`0x132` | `szListItem` | `Size` | Tamanho do slot da foto na lista. |
| `0x134`..`0x13A` | `rcNameSlot` | `Rect` | Slot do nome (stride `0x148`). |
| `0x13C`..`0x146` | `rcVoteSlot` | `Rect` | Slot de votos/porcentagem (stride `0x148`). |
| `0x148` | `nRowStride` | `int` | Stride vertical entre linhas (em pixels). |
| `0x68` | `pCursorSurface` | `Surface*` | Surface do cursor do mouse. |
| `0x9C`, `0xA0` | `pNameBgNormal`, `pNameBgSel` | `Surface*` | Fundos do nome (normal/selecionado). |
| `0x88` | `pPhotoFrame` | `Surface*` | Moldura da foto grande. |

### `g_pAppInfo` (`DAT_004495B4`) → `AppInfo*`
*   `+0x10`: `buildVersion` (int). Usado para logs de debug condicionais (`< 0x3D`, `0x3E`, `0x3F`, `0x40`, `0x41`).

### `g_pEntityArray` (`DAT_0044958C + 0x44`) → `Entity**`
Array de ponteiros para estruturas de participante (`Contestant*`).
*   `Contestant + 0x53C`: `pPhotoSurface` (foto pequena da lista).
*   `Contestant + 0x544`: `pLargePhotoSurface` (foto grande no destaque).

### `g_pFont` (`DAT_00448FB0`) → `Font*`
Renderer de texto (DirectDraw surface com charset).

### `g_pBackBuffer` (`DAT_0044B9FC`) → `IDirectDrawSurface4*`
Superfície de destino (back buffer).

### `g_iSelectedContestant` (`DAT_004491E2`) → `int`
Índice do participante atualmente selecionado/destaque (0 = nenhum).

### `g_pMouse` (`DAT_00449588`) → `MouseManager*`
Gerenciador de cursor.

### Buffers de String (Stack/Data)
*   `DAT_0044BA04` (`szFormatBuf`): Buffer para formatação de texto (256+ bytes).
*   `DAT_0044BA84` (`szNumberBuf`): Buffer para formatação numérica (votos).

---

## 4. Estrutura `UIState` (`param_1` Offsets)
| Offset | Campo (Inferido) | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x188` | `nContestantCount` | `int` | Número de participantes na lista (geralmente 2 a 5). |
| `+0x8C8` | `uiPhase` / `step` | `int` | Fase da UI (ex: `< 0x31` mostra sub-header). |
| `+0x19C` | `aContestantIndices[]` | `int[]` | Array de índices globais (para `g_pEntityArray`) dos participantes ativos. |
| `+0x670` | `aVoteCounts[]` | `int[]` | Array de contagem de votos (paralelo a `aContestantIndices`). |
| `+0xA04` | `rcMouseDirty` | `Rect` | Retângulo do cursor para blit final. |

---

## 5. Chamadas Importantes (APIs Internas)
| Endereço | Nome (Inferido) | Assinatura | Descrição |
| :--- | :--- | :--- | :--- |
| `0x00412350` | `UI_PtInRect` | `bool (UIState*, x, y, w, h)` | Testa se mouse está dentro de retângulo. |
| `0x0042BB30` | `Font_DrawText` | `void (Font*, style, buf, x, y, w, flags, unk)` | Desenha string formatada na tela. |
| `0x0042F020` | `Surface_Blt` | `void (dst, src, x, y, flags)` | Blit simples (flags: `0x20`=transparência?, `0x21`=cursor?). |
| `0x0042D140` | `Font_GetTextWidth` | `int (Font*, style, unk)` | Retorna largura em pixels da string no buffer. |
| `0x004381E5` | `Str_Format` | `void (dst, fmt, ...)` | `sprintf` seguro para buffers globais. |
| `0x00429E30` | `Log_DebugAssert` | `void (ctx, file, line, addr, val)` | Log de debug condicional (versão < X). |
| `0x00416770` / `0x004167D0` | `UI_UpdateSubElements` | `void (UIState*, ...)` | Atualiza/desenha sub-componentes (botões fixos, etc). |
| `0x00436CD0` / `0x00436B50` | `Mouse_GetPos` / `Mouse_Draw` | - | Obtém posição e desenha cursor customizado. |
| `0x0042ECE0` | `Font_DrawNumber` | `void (dst, color, rect*)` | Desenha número (votos) alinhado à direita. |

---

## 6. Passo a Passo (Fluxo Lógico)

1.  **Setup Inicial**
    *   Prepara backbuffer (`FUN_0042D8C0`), carrega gráfico base (`__GRAPH__`).
    *   Chama rotinas de update de sub-elementos (`FUN_00416770`, `FUN_004167D0`).

2.  **Cabeçalho (Título Principal)**
    *   Hit-test em `rcHeader`. Se mouse sobre:
        *   Log de debug se versão antiga.
        *   Formata string `<C_8>%s` (cor/style 8).
        *   Centraliza horizontalmente (`GetTextWidth` / 2).
        *   Desenha (`Font_DrawText` style 5).

3.  **Sub-Cabeçalho (Instrução)**
    *   Condição: `UIState->uiPhase < 0x31`.
    *   Hit-test em `rcSubHeader`. Se mouse sobre:
        *   Log debug.
        *   Formata `<C_2>%s` (style 2).
        *   Centraliza e desenha (style 4).

4.  **Botão Principal / Opção 1 (Confirmar/Votar)**
    *   Hit-test em `rcBtnConfirm`.
    *   Dois caminhos baseados em `nContestantCount == 2` (layout especial para paredão duplo?).
    *   Formata `<C_2>%s` (provavelmente "CONFIRMAR" ou "VOTAR").
    *   Centraliza e desenha (style 4).

5.  **Destaque do Selecionado (Foto Grande + Nome)**
    *   **Se `g_iSelectedContestant == 0` (Nenhum selecionado):**
        *   Hit-test `rcBtnPhoto`. Se hover: Blit moldura (`pPhotoFrame`).
    *   **Se `g_iSelectedContestant > 0`:**
        *   Hit-test `rcBtnPhoto`. Se hover: Blit foto grande do selecionado (`pLargePhotoSurface`).
        *   Hit-test `rcBtnCancel`. Se hover:
            *   Formata `<C_2>%s` ("CANCELAR"/"VOLTAR").
            *   Centraliza e desenha (style 5).

6.  **Loop 1: Fotos Pequenas (Lista Lateral)**
    *   Itera `i = 0 .. nContestantCount-1`.
    *   Pega índice global `idx = aContestantIndices[i]`.
    *   Hit-test no slot calculado (`ptListStartX`, `ptListStartY + i*stride`).
    *   Se hover: Blit `pPhotoSurface` (offset `0x53C`) com flag `0x20`.

7.  **Loop 2: Nomes (Lista Lateral)**
    *   Itera mesmos índices.
    *   Hit-test no slot do nome (`rcNameSlot` + stride).
    *   Se hover:
        *   Blit fundo do nome (`pNameBgNormal` ou `pNameBgSel` baseado em `nContestantCount == 2`).
        *   **Diff Check:** Compara `aVoteCounts[i] + 1 + x` com `slot_x - 1`. Se diferente -> `Font_DrawNumber` (atualização parcial/dirty rect).
        *   *(Inferência: Otimização para não redesenhar nome se votos não mudaram).*

8.  **Loop 3: Votos / Porcentagem (Lista Lateral)**
    *   Itera mesmos índices.
    *   Hit-test no slot de votos (`rcVoteSlot` + stride).
    *   Se hover:
        *   Formata número em `szNumberBuf` (`DAT_0044450C` -> `"%d"`?).
        *   **Algoritmo de Formatação:** Insere pontos (`.`) como separador de milhares (loop reverso inserindo `.` a cada 3 dígitos).
        *   Log debug.
        *   Desenha label formatado `<C_2>%s %s` (ex: "1.234 VOTOS") em style 0.
        *   Desenha porcentagem `<C_2>%d%%` em style 5.

9.  **Cursor do Mouse**
    *   `Mouse_GetPos` -> se dentro da tela: `Mouse_Draw` (cursor customizado).

10. **Final Blit (Dirty Rect do Cursor)**
    *   Hit-test no `rcMouseDirty` (`+0xA04`).
    *   Blit surface do cursor (`pCursorSurface` offset `0x68`) com flag `0x21`.

---

## 7. Pseudocódigo Limpo (C Anotado)

```c
// ============================================================
// Tipos Inferidos
// ============================================================
typedef struct { short left, top, right, bottom; } Rect;
typedef struct { short x, y; } Point;
typedef struct { int w, h; } Size;

typedef struct LayoutCoords {
    Surface* pBackgroundSurface;        // +0x84
    Rect     rcHeader;                  // +0xF0
    Rect     rcSubHeader;               // +0xF8
    Rect     rcBtnConfirm;              // +0x100
    Rect     rcBtnPhoto;                // +0x108
    Rect     rcBtnCancel;               // +0x110
    short    listStartX;                // +0x12C (300)
    short    listStartY;                // +0x12E
    Size     szListItem;                // +0x130
    Rect     rcNameSlot;                // +0x134
    Rect     rcVoteSlot;                // +0x13C
    int      rowStride;                 // +0x148 (328)
    Surface* pCursorSurface;            // +0x68
    Surface* pNameBgNormal;             // +0x9C
    Surface* pNameBgSelected;           // +0xA0
    Surface* pPhotoFrame;               // +0x88
} LayoutCoords;

typedef struct Contestant {
    Surface* pLargePhoto;   // +0x544
    Surface* pSmallPhoto;   // +0x53C
    // ... outros dados
} Contestant;

typedef struct UIState {
    int      nContestantCount;        // +0x188
    int      uiPhase;                 // +0x8C8
    int      aContestantIndices[10];  // +0x19C (max 10)
    int      aVoteCounts[10];         // +0x670
    Rect     rcMouseDirty;            // +0xA04
} UIState;

// Globals
extern LayoutCoords*   g_pLayout;           // DAT_004495C0
extern AppInfo*        g_pAppInfo;          // DAT_004495B4
extern Contestant**    g_ppContestants;     // DAT_0044958C + 0x44
extern Font*           g_pFont;             // DAT_00448FB0
extern Surface*        g_pBackBuffer;       // DAT_0044B9FC
extern int             g_iSelectedIdx;      // DAT_004491E2
extern MouseManager*   g_pMouse;            // DAT_00449588
extern char            g_szFormatBuf[];     // DAT_0044BA04
extern char            g_szNumberBuf[];     // DAT_0044BA84

// ============================================================
// Função Principal
// ============================================================
void __fastcall RenderVotingScreen(UIState* pState)
{
    // 1. Setup Render Target & Background
    DDUtil_PrepareSurface(g_pBackBuffer, g_pPrimarySurface); // FUN_0042D8C0
    DDUtil_LoadGraphic(g_pBackBuffer, "__GRAPH__");          // FUN_0042E430
    UI_UpdateSubElements(pState, g_pLayout->pBackgroundSurface); // FUN_00416770
    UI_DrawSubElements(pState);                              // FUN_004167D0

    // --- Helpers Locais ---
    #define LAYOUT g_pLayout
    #define FONT   g_pFont
    #define DST    g_pBackBuffer

    // 2. Header Principal (Titulo "PAREDE")
    if (UI_PtInRect(pState, LAYOUT->rcHeader)) {
        if (g_pAppInfo->buildVersion < 0x3D) Log_DebugAssert(...);
        Str_Format(g_szFormatBuf, "<C_8>%s", g_szHeaderText); // Inferido: string estática
        int tw = Font_GetTextWidth(FONT, 5, 3); // Style 5, Flag 3
        Font_DrawText(FONT, 5, g_szFormatBuf,
                      LAYOUT->rcHeader.left + (LAYOUT->rcHeader.right - tw) / 2,
                      LAYOUT->rcHeader.top,
                      LAYOUT->rcHeader.right, 0x84, 0);
    }

    // 3. Sub-Header ("Quem deve sair?")
    if (pState->uiPhase < 0x31) {
        if (UI_PtInRect(pState, LAYOUT->rcSubHeader)) {
            if (g_pAppInfo->buildVersion < 0x3E) Log_DebugAssert(...);
            Str_Format(g_szFormatBuf, "<C_2>%s", g_szSubHeaderText);
            int tw = Font_GetTextWidth(FONT, 4, 3);
            Font_DrawText(FONT, 4, g_szFormatBuf,
                          LAYOUT->rcSubHeader.left + (LAYOUT->rcSubHeader.right - tw) / 2,
                          (LAYOUT->rcSubHeader.bottom - Font_GetTextWidth(FONT,4,3)) / 2 + LAYOUT->rcSubHeader.top, // Aprox Y center
                          LAYOUT->rcSubHeader.right, 0x84, 0);
        }
    }

    // 4. Botão Confirmar / Votar
    bool bIsDuelo = (pState->nContestantCount == 2);
    Rect* pBtnConfirm = &LAYOUT->rcBtnConfirm;
    if (UI_PtInRect(pState, *pBtnConfirm)) {
        int textStyle = bIsDuelo ? 0x40 : 0x3F; // Log IDs diferentes
        if (g_pAppInfo->buildVersion < textStyle) Log_DebugAssert(...);
        
        Str_Format(g_szFormatBuf, "<C_2>%s", g_szConfirmText); // "CONFIRMAR"
        int tw = Font_GetTextWidth(FONT, 4, 3);
        int cx = pBtnConfirm->left + (pBtnConfirm->right - tw) / 2;
        int cy = (pBtnConfirm->bottom - Font_GetTextWidth(FONT,4,3)) / 2 + pBtnConfirm->top;
        
        Font_DrawText(FONT, 4, g_szFormatBuf, cx, cy, pBtnConfirm->right, 0x84, 0);
    }

    // 5. Área do Selecionado (Foto Grande + Botão Cancelar)
    Rect* pBtnPhoto = &LAYOUT->rcBtnPhoto;
    if (g_iSelectedIdx == 0) {
        // Nenhum selecionado: mostra moldura vazia no hover
        if (UI_PtInRect(pState, *pBtnPhoto)) {
            Surface_Blt(DST, LAYOUT->pPhotoFrame, pBtnPhoto->left, pBtnPhoto->top, 0);
        }
    } else {
        // Selecionado: mostra foto grande
        Contestant* pSel = g_ppContestants[g_iSelectedIdx];
        if (UI_PtInRect(pState, *pBtnPhoto)) {
            Surface_Blt(DST, pSel->pLargePhoto, pBtnPhoto->left, pBtnPhoto->top, 0);
        }

        // Botão Cancelar (visível apenas se selecionado)
        Rect* pBtnCancel = &LAYOUT->rcBtnCancel;
        if (UI_PtInRect(pState, *pBtnCancel)) {
            if (g_pAppInfo->buildVersion < 0x41) Log_DebugAssert(...);
            Str_Format(g_szFormatBuf, "<C_2>%s", g_szCancelText);
            int tw = Font_GetTextWidth(FONT, 4, 3);
            int cx = pBtnCancel->left + (pBtnCancel->right - tw) / 2;
            int cy = (pBtnCancel->bottom - Font_GetTextWidth(FONT,4,3)) / 2 + pBtnCancel->top;
            Font_DrawText(FONT, 4, g_szFormatBuf, cx, cy, pBtnCancel->right, 0x84, 0);
        }
    }

    // 6. Loop: Fotos Pequenas (Lista)
    int yPhoto = LAYOUT->listStartY;
    for (int i = 0; i < pState->nContestantCount; i++) {
        int idx = pState->aContestantIndices[i];
        Contestant* pC = g_ppContestants[idx];
        Rect r = { LAYOUT->listStartX, yPhoto, LAYOUT->szListItem.w, LAYOUT->szListItem.h };
        
        if (UI_PtInRect(pState, r)) {
            Surface_Blt(DST, pC->pSmallPhoto, r.left, r.top, 0x20); // Flag 0x20: Alpha/ColorKey
        }
        yPhoto += LAYOUT->rowStride;
    }

    // 7. Loop: Nomes (Lista) + Atualização Parcial de Votos
    int yName = LAYOUT->rcNameSlot.top;
    int yNameBottom = LAYOUT->rcNameSlot.bottom;
    for (int i = 0; i < pState->nContestantCount; i++) {
        Rect rName = { LAYOUT->rcNameSlot.left, yName, LAYOUT->rcNameSlot.right, yNameBottom };
        
        if (UI_PtInRect(pState, rName)) {
            // Escolhe background do nome (selecionado vs normal)
            Surface* pBg = bIsDuelo ? LAYOUT->pNameBgSelected : LAYOUT->pNameBgNormal;
            Surface_Blt(DST, pBg, rName.left, rName.top, 0);

            // Dirty Rect Optimization: Redesenha contador apenas se mudou
            // Lógica original: aVoteCounts[i] + 1 + x != slot_right - 1
            int expectedRight = rName.right - 1;
            int currentVal = pState->aVoteCounts[i] + 1 + rName.left; // Inferido
            if (currentVal != expectedRight) {
                Rect numRect = { currentVal, rName.top + 1, rName.right - 1, rName.bottom - 1 };
                Font_DrawNumber(DST, 0x16B, &numRect); // Cor 0x16B
            }
        }
        yName += LAYOUT->rowStride;
        yNameBottom += LAYOUT->rowStride;
    }

    // 8. Loop: Votos / Porcentagem (Formatação c/ separador de milhar)
    int yVoteTop = LAYOUT->rcVoteSlot.top;
    int yVoteBottom = LAYOUT->rcVoteSlot.bottom;
    short voteSlotW = LAYOUT->rcVoteSlot.right;
    short voteSlotH = LAYOUT->rcVoteSlot.bottom; // Provavelmente height

    for (int i = 0; i < pState->nContestantCount; i++) {
        Rect rVote = { LAYOUT->rcVoteSlot.left, yVoteTop, voteSlotW, voteSlotH };
        
        if (UI_PtInRect(pState, rVote)) {
            // Formata Número (Votos Totais)
            Str_Format(g_szNumberBuf, "%d", pState->aVoteCounts[i]); // DAT_0044450C -> "%d"
            
            // Insere pontos a cada 3 dígitos (da direita p/ esquerda)
            char* p = g_szNumberBuf;
            int len = strlen(p);
            int writeIdx = len - 1;
            int readIdx = len - 1;
            int count = 0;
            char tmp[32];
            
            while (readIdx >= 0) {
                if (count == 3) {
                    tmp[writeIdx--] = '.';
                    count = 0;
                }
                tmp[writeIdx--] = p[readIdx--];
                count++;
            }
            // Copia de volta (simplificado: original faz in-place reverso complexo)
            strcpy(g_szNumberBuf, &tmp[writeIdx+1]); 

            if (g_pAppInfo->buildVersion < 0x3F) Log_DebugAssert(...);

            // Desenha "X.XXX VOTOS" (Style 0)
            Str_Format(g_szFormatBuf, "<C_2>%s %s", g_szNumberBuf, g_szVotosLabel);
            Font_DrawText(FONT, 0, g_szFormatBuf, rVote.left, yVoteTop, voteSlotW, 0x24, 0);

            // Desenha "Y%" (Style 5) - Inferido: porcentagem calculada em outro lugar ou aVoteCounts é %
            // Original usa aVoteCounts[i] novamente? Ou valor diferente?
            Str_Format(g_szFormatBuf, "<C_2>%d%%", pState->aVoteCounts[i]); // DAT_00444510
            Font_DrawText(FONT, 5, g_szFormatBuf, LAYOUT->rcVoteSlot.left, yVoteTop, voteSlotW, 0x44, 0);
        }
        yVoteTop += LAYOUT->rowStride;
        yVoteBottom += LAYOUT->rowStride;
    }

    // 9. Cursor do Mouse (Custom)
    Point mousePos;
    if (Mouse_GetPos(g_pMouse, &mousePos)) { // FUN_00436CD0
        Mouse_Draw(g_pMouse, 0, 0xFFFF, 0x80); // FUN_00436B50
    }

    // 10. Blit Final do Cursor (Dirty Rect)
    if (UI_PtInRect(pState, pState->rcMouseDirty)) {
        Surface_Blt(DST, LAYOUT->pCursorSurface, 
                    pState->rcMouseDirty.left, pState->rcMouseDirty.top, 0x21);
    }
}
```

---

## 8. Observações Finais & Inferências Críticas
1.  **Otimização "Dirty Rect" (Loop 2):** O código compara `aVoteCounts[i] + 1 + x` com `slot_right - 1` para decidir se redesenha o número. Isso sugere que `aVoteCounts` armazena a **largura em pixels do texto renderizado anteriormente** ou um **offset de posição**, não o valor bruto de votos. A variável `local_20` calcula `aVoteCounts[i] + 1 + uVar9` (X base). Se diferente de `local_18` (X final do slot - 1), chama `FUN_0042ECE0` (Desenha Número). **Inferência Forte:** `aVoteCounts` cacheia a posição final do texto dos votos para evitar redraw.
2.  **Formatação de Milhar (Loop 3):** O assembly manipula `DAT_0044BA84` in-place, inserindo `0x2E` (`.`) a cada 3 caracteres a partir do final. É a formatação padrão brasileira (1.000.000).
3.  **Estilos de Fonte (`<C_X>`):** Tags de controle de cor/estilo parseadas pelo `Font_DrawText`.
    *   `<C_8>`: Título Grande (Amarelo/Branco?).
    *   `<C_2>`: Texto Padrão (Branco?).
    *   Styles numéricos (0, 4, 5): Alinhamento/Sombra/Fonte diferente.
4.  **Estrutura `LayoutCoords`:** Offsets `0xF0` a `0x148` formam uma tabela de layout contígua. O stride `0x148` (328 bytes) entre `rcNameSlot` e `rcVoteSlot` confirma que cada "linha" da lista tem 328 bytes de dados de layout (provavelmente inclui ponteiros para surfaces específicas por linha, mas aqui só coordenadas).
5.  **`FUN_00416770` / `FUN_004167D0`:** Provavelmente `UI_PreRender` / `UI_PostRender` ou desenho de elementos estáticos (bordas, logos) que não dependem do `HitTest` do mouse.
6.  **`DAT_0044450C`**: String de formato `"%d"` (usada em `Str_Format` antes do loop de inserção de pontos).