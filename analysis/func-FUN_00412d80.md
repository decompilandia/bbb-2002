# Relatório de Análise: `FUN_00412d80` (BBB 2002 / DirectDraw)

## 1. Identificação
*   **Endereço:** `0x00412D80`
*   **Tamanho:** 3074 bytes
*   **Convenção:** `__fastcall` (parâmetro `param_1` em `ECX`/`EDX`)
*   **Nome Provável:** `RenderUI_MainStateMachine` / `DrawGameScreen`
*   **Contexto:** Motor "Continuum" (DirectDraw 2D). Função principal de renderização da UI, controlada por máquina de estados (`param_1->currentState`).

---

## 2. Parâmetros
| Reg/Stack | Nome Sugerido | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `ECX` (param_1) | `pGameContext` / `pUIManager` | `struct GameContext *` | Ponteiro para o contexto global do jogo/UI. Contém estado atual, coordenadas do cursor, índices de jogadores, etc. |

---

## 3. Estruturas e Globais Principais (Offsets Inferidos)

### `struct GameContext` (`param_1`)
| Offset | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x9FC` | `int` | `currentState` | Estado principal da tela (0=Menu, 1=Jogo/Votação, 2=Delegado, 3=Resultado). |
| `+0xA04` | `int` | `cursorX` | X do cursor/elemento ativo. |
| `+0xA08` | `int` | `cursorY` | Y do cursor/elemento ativo. |
| `+0xA0C` | `int` | `cursorW` | Largura do cursor/elemento ativo. |
| `+0xA10` | `int` | `cursorH` | Altura do cursor/elemento ativo. |
| `+0x188` | `int` | `subState` / `phase` | Sub-estado (ex: 2, 3 na tela de resultado). |
| `+0x18C` | `int` | `selectedSlot` | Índice do slot selecionado (usado em `playerIDs`). |
| `+0x19C` | `uint[4]` | `playerIDs` | Array de IDs dos jogadores/participantes. |

### `struct UILayout` (`*DAT_004495c0` - Array de `short` / `int16_t`)
*Base de coordenadas da UI (resolução fixa).*
| Offset | Campo | Descrição |
| :--- | :--- | :--- |
| `0x18` | `rcMainBtn1` (x,y,w,h) | Botão 1 Menu Principal. |
| `0x70` | `rcMainBtn2` (x,y,w,h) | Botão 2 Menu Principal. |
| `0x28` | `rcGameTitle` (x,y,w,h) | Título tela de Jogo. |
| `0x30` | `rcGameSubTitle` (x,y) | Sub-título (w/h em `0x1A0`, `0x1A2`). |
| `0x34` | `rcGameInfo` (w,x,h,y) | Área de info (ordem confusa: w@34, x@30, h@36, y@32). |
| `0x40` | `rcGameList` (x,y,w,h) | Lista principal. |
| `0x48` | `itemBaseX` | X base itens da lista. |
| `0x4A` | `itemBaseY` | Y base itens da lista. |
| `0x44` | `itemWidth` | Largura itens. |
| `0x4C` | `itemSpacingY` | Espaçamento vertical itens. |
| `0x50` | `iconBaseX` | X base ícones. |
| `0x52` | `iconBaseY` | Y base ícones. |
| `0x54` | `iconSpacingY` | Espaçamento ícones. |
| `0x58` | `avatarBaseX` | X base avatares. |
| `0x5A` | `avatarBaseY` | Y base avatares. |
| `0x5C` | `avatarSpacingX` | Espaçamento horizontal avatares. |
| `0x38` | `rcGameBtn` (x,y,w,h) | Botão ação jogo. |
| `0x1B8` | `rcResultTitle` (x,y,w,h) | Título tela resultado. |
| `0x60` | `resultPicX` | X foto resultado. |
| `0x62` | `resultPicY` | Y foto resultado. |
| `0x64` | `resultPicW` (100) | Largura foto. |
| `0x66` | `resultPicH` | Altura foto. |
| `0x10` | `playerDataBaseOff` | Offset base dados jogador. |
| `0x14` | `playerSpriteBase` / `stride` | Base ID sprite / stride. |
| `0x68` | `cursorSpriteID` | ID do sprite do cursor. |

### Globais Chave
| Endereço | Nome Sugerido | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `DAT_00448FB0` | `g_pRenderer` / `g_pBackBuffer` | `void *` | Superfície/Contexto de desenho (DirectDraw). |
| `DAT_0044B9FC` | `g_pDDrawDevice` | `void *` | Dispositivo DirectDraw principal. |
| `DAT_004495B4+0x10` | `g_nGameProgressStep` | `int` | Passo/tutorial atual (para asserts de debug). |
| `DAT_004491DC` | `g_CurrentPlayerIndex` | `uint` | Índice do jogador local (0-3). |
| `DAT_0044958C` | `g_PlayersArray` | `void **` | Array de ponteiros para `PlayerData`. |
| `DAT_00449590+0x220C` | `g_ContestantsData` | `byte *` | Base de dados dos 12 participantes (stride `0x3F`). |
| `DAT_00449588` | `g_pHoverRect` | `void *` | Objeto retângulo de hover do mouse. |
| `DAT_0044BD44` | `g_szFormatBuffer` | `char[256]` | Buffer temporário para formatação de strings. |

---

## 4. Chamadas Importantes (Renomeadas)

| Endereço | Nome Sugerido | Assinatura / Uso |
| :--- | :--- | :--- |
| `FUN_00412350` | `Rect_HitTest` | `bool (ctx, x, y, w, h)` - Testa colisão ponto-retângulo (cursor vs UI). |
| `FUN_0042BB30` | `DrawText_Formatted` | `void (surf, fontID, str, x, y, w, flags, color)` - Desenha texto formatado. |
| `FUN_004381E5` | `FormatString` | `void (buffer, fmt, ...)` - `sprintf` seguro no buffer global. |
| `FUN_0042F020` | `DrawSprite` | `void (dev, spriteID, x, y, flags)` - Blit simples (ex: flags `0x20`, `0x21`). |
| `FUN_0042F260` | `DrawSprite_Stretched` | `void (dev, spriteID, x, y, w, h, srcRect, flags)` - Blit esticado (usado em resultado). |
| `FUN_00429E30` | `Debug_AssertStep` | `void (logCtx, file, line, code, step)` - Log de assert se `g_nGameProgressStep < step`. |
| `FUN_00436CD0` | `GetHoverRect` | `bool (obj, outRect)` - Obtém retângulo do hover do mouse. |
| `FUN_00436B50` | `DrawHighlightRect` | `void (obj, x, y, color)` - Desenha realce (ex: `0x80` alpha). |
| `FUN_00416770` | `Render_BeginScene` | `void (ctx, renderTarget)` - Inicia frame / Define render target. |
| `FUN_004167D0` | `Render_SetupState` | `void (ctx)` - Configura estados de blend/transform. |
| `FUN_004139A0` | `Render_State2_Delegate` | `void (ctx)` - Renderização delegada para Estado 2. |
| `FUN_0042D140` | `Font_GetHeight` | `int (dev, fontID, style)` - Retorna altura da fonte. |
| `FUN_0042D8C0` | `Render_ClearTarget` | `void (dev, target)` - Limpa alvo. |
| `FUN_0042E430` | `Debug_MarkGraph` | `void (dev, marker)` - Marcador de perfilamento ("_GRAPH_"). |

---

## 5. Passo a Passo (Lógica Geral)

1.  **Inicialização do Frame:**
    *   Limpa alvo (`Render_ClearTarget`).
    *   Marca perfilamento (`Debug_MarkGraph` "_GRAPH_").
    *   Inicia cena (`Render_BeginScene`) e configura estados (`Render_SetupState`).

2.  **Máquina de Estados (`pGameContext->currentState`):**

    *   **ESTADO 0: Menu Principal**
        *   Testa hover no **Botão 1** (`rcMainBtn1`). Se hover:
            *   Verifica progresso (`Debug_AssertStep` step 0).
            *   Desenha título centralizado (`<C_8>%s`) com fonte 5.
        *   Testa hover no **Botão 2** (`rcMainBtn2`). Se hover:
            *   Verifica progresso (step 16 / `0x11`).
            *   Desenha subtítulo (`<C_4>%s`) no topo do botão com fonte 0.

    *   **ESTADO 1: Tela de Jogo / Votação (Mais Complexo)**
        *   **Título:** Hover em `rcGameTitle` -> Desenha `<C_8>%s` centralizado (fonte 5). Assert step 2.
        *   **Sub-título:** Hover em `rcGameSubTitle` -> Desenha `<C_2>%s` centralizado (fonte 4). Assert step 3.
        *   **Lista Principal (5 linhas fixas + Loop 8 itens + 8 Avatares):** Hover em `rcGameList`.
            *   Pega dados do jogador atual (`g_PlayersArray[g_CurrentPlayerIndex]`).
            *   Desenha 6 linhas de texto formatado (`<C_3>`, `<C_2>`, `<C_2>%d %s`) em Y incrementais (`itemSpacingY`). Asserts steps 4,5,6,7.
            *   Loop `i=8..15`: Desenha 8 strings `<C_2>%s` na coluna de ícones (`iconBaseX`, `iconSpacingY`). Assert step `i`.
            *   Desenha 8 sprites de avatar (32x32, flag `0x20`) na fileira inferior (`avatarBaseX`, `avatarSpacingX`). IDs vêm de `playerData[0x549..0x550]`.
        *   **Botão Ação Jogo:** Hover em `rcGameBtn` -> Desenha sprite esticado (`DrawSprite_Stretched`) com ID `playerData[0x544]`.
        *   **Lista Participantes (12 itens):** Loop fixo 12 itens (offset `0x17A` stride `0x3F` em `g_ContestantsData`).
            *   Copia struct do participante para stack.
            *   Se `byte0 == 0` E mouse sobre retângulo do participante:
                *   Desenha sprite base (`playerData[0x53C]`, flag `0x20`).
                *   Se `byte0 == 1 ou 2`: Desenha sprite extra (`aiStack_29[byte0]`).

    *   **ESTADO 2: Delegado**
        *   Chama `Render_State2_Delegate(pGameContext)`.

    *   **ESTADO 3: Tela de Resultado / Eliminação**
        *   **Título Central:** Hover em `rcResultTitle`.
            *   Lógica complexa de assert baseada em `subState` (2 ou 3) e `playerIDs` (steps 221, 220, 221, 222).
            *   Desenha `<C_9>%s` centralizado (fonte 5).
        *   **Fotos Lado a Lado:** Calcula índice base `iVar8` baseado em `subState`/`playerIDs`.
            *   Desenha **Sprite 0** em `(resultPicX, resultPicY)` esticado (`resultPicW`, `resultPicH`).
            *   Desenha **Sprite 1** em `(resultPicX + W, resultPicY)` esticado.

3.  **Pós-Estados (Comum a Todos):**
    *   **Hover Global:** Obtém retângulo do mouse (`GetHoverRect`). Se válido e intersecta `pGameContext->cursorRect` (`0xA04`): Desenha realce alpha (`DrawHighlightRect`, cor `0x80`).
    *   **Cursor:** Desenha sprite do cursor (`g_UILayout.cursorSpriteID`) na posição `cursorX, cursorY` com flag `0x21`.

---

## 6. Pseudocódigo Limpo (C Anotado)

```c
// ============================================================
// Tipos Auxiliares (Inferidos)
// ============================================================
typedef struct { short x, y, w, h; } Rect16;
typedef struct { int x, y, w, h; } Rect;

struct PlayerData {       // Tamanho estimado > 0x550
    int  field_14;        // +0x14: Base sprite ID / Stride
    byte avatarIDs[8];    // +0x549 a 0x550: IDs avatares (1-based)
    int  sprite_53C;      // +0x53C: Sprite base hover
    int  sprite_544;      // +0x544: Sprite botão ação
    // ...
};

struct ContestantData {   // Stride 0x3F (63 bytes)
    byte  flags;          // +0x00: 0=ativo, 1/2=extra
    Rect  hitRect;        // +0x01? (x,y,w,h ints) - Inferido do hit test
    char  name[32];       // +0x11? - Inferido do FormatString %s
    int   playerIndex;    // +0x31? - Inferido do g_PlayersArray index
    // ... padding to 0x3F
};

struct GameContext {
    // ...
    int   currentState;   // +0x9FC
    Rect  cursorRect;     // +0xA04 (x,y,w,h)
    int   subState;       // +0x188
    int   selectedSlot;   // +0x18C
    uint  playerIDs[4];   // +0x19C
    // ...
};

// Globals (Renomeados)
extern void *g_pDDrawDevice;          // DAT_0044B9FC
extern void *g_pBackBuffer;           // DAT_00448FB0
extern short *g_pUILayout;            // DAT_004495C0 (Array de short)
extern int   g_nGameProgressStep;     // DAT_004495B4+0x10
extern uint  g_CurrentPlayerIndex;    // DAT_004491DC
extern struct PlayerData **g_PlayersArray; // DAT_0044958C
extern byte  *g_ContestantsData;      // DAT_00449590+0x220C
extern void  *g_pHoverRectObj;        // DAT_00449588
extern char  g_szFormatBuffer[256];   // DAT_0044BD44

// Helpers de Layout (Macros para offsets do array g_pUILayout)
#define LAYOUT_GET_RECT16(base, off)  (*(Rect16*)((byte*)base + off))
#define LAYOUT_GET_SHORT(base, off)   (*(short*)((byte*)base + off))

// ============================================================
// Função Principal
// ============================================================
void __fastcall RenderUI_MainStateMachine(struct GameContext *pCtx)
{
    Rect hoverRect;
    struct PlayerData *pLocalPlayer;
    byte *pContestantRaw;
    ContestantData contestant;
    int i, spriteID, yPos, xPos;
    short *pLayout = g_pUILayout;

    // --- 1. Setup Frame ---
    Render_ClearTarget(g_pDDrawDevice, g_pBackBuffer);          // FUN_0042d8c0
    Debug_MarkGraph(g_pDDrawDevice, "_GRAPH_");                 // FUN_0042e430
    Render_BeginScene(pCtx, g_pBackBuffer);                     // FUN_00416770
    Render_SetupState(pCtx);                                    // FUN_004167d0

    // --- 2. Machine de Estados ---
    switch (pCtx->currentState)
    {
    // --------------------------------------------------------
    // ESTADO 0: MENU PRINCIPAL
    // --------------------------------------------------------
    case 0:
        // Botão 1 (Provavelmente "Iniciar" / "Entrar")
        if (Rect_HitTest(pCtx, LAYOUT_GET_RECT16(pLayout, 0x18))) // 0x18,1A,1C,1E
        {
            if (g_nGameProgressStep < 1)
                Debug_AssertStep("E:\\WORK\\VSS\\APP\\BBB\\...", 0x4A, 0xA412, 0); // FUN_00429e30

            FormatString(g_szFormatBuffer, "<C_8>%s");          // FUN_004381e5
            int fontH = Font_GetHeight(g_pDDrawDevice, 5, 3);   // FUN_0042d140
            Rect16 r = LAYOUT_GET_RECT16(pLayout, 0x18);
            DrawText_Formatted(g_pBackBuffer, 5, g_szFormatBuffer,
                               r.x + r.w/2, r.y + (r.h - fontH)/2,
                               r.w, 0x84, 0);                   // FUN_0042bb30
        }

        // Botão 2 (Provavelmente "Opções" / "Sair")
        if (Rect_HitTest(pCtx, LAYOUT_GET_RECT16(pLayout, 0x70))) // 0x70,72,74,76
        {
            if (g_nGameProgressStep < 0x11)
                Debug_AssertStep(..., 0x10);

            FormatString(g_szFormatBuffer, "<C_4>%s");
            Rect16 r = LAYOUT_GET_RECT16(pLayout, 0x70);
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer,
                               r.x + r.w/2, r.y, r.w, 0x84, 0);
        }
        break;

    // --------------------------------------------------------
    // ESTADO 1: TELA DE JOGO / VOTAÇÃO
    // --------------------------------------------------------
    case 1:
        pLocalPlayer = g_PlayersArray[g_CurrentPlayerIndex];

        // -- Título Principal --
        if (Rect_HitTest(pCtx, LAYOUT_GET_RECT16(pLayout, 0x28))) // 0x28,2A,2C,2E
        {
            if (g_nGameProgressStep < 3) Debug_AssertStep(..., 2);
            FormatString(g_szFormatBuffer, "<C_8>%s");
            int fontH = Font_GetHeight(g_pDDrawDevice, 5, 3);
            Rect16 r = LAYOUT_GET_RECT16(pLayout, 0x28);
            DrawText_Formatted(g_pBackBuffer, 5, g_szFormatBuffer,
                               r.x + r.w/2, r.y + (r.h - fontH)/2, r.w, 0x84, 0);
        }

        // -- Sub-Título (Coords separadas w/h em 0x1A0/1A2) --
        if (Rect_HitTest(pCtx, 
                         LAYOUT_GET_SHORT(pLayout, 0x30), LAYOUT_GET_SHORT(pLayout, 0x32),
                         LAYOUT_GET_SHORT(pLayout, 0x1A0), LAYOUT_GET_SHORT(pLayout, 0x1A2)))
        {
            if (g_nGameProgressStep < 4) Debug_AssertStep(..., 3);
            FormatString(g_szFormatBuffer, "<C_2>%s");
            int fontH = Font_GetHeight(g_pDDrawDevice, 4, 3);
            // x=0x34, y=0x30, w=0x36, h=0x32 (Ordem estranha no original)
            DrawText_Formatted(g_pBackBuffer, 4, g_szFormatBuffer,
                               LAYOUT_GET_SHORT(pLayout, 0x34)/2 + LAYOUT_GET_SHORT(pLayout, 0x30),
                               (LAYOUT_GET_SHORT(pLayout, 0x36) - fontH)/2 + LAYOUT_GET_SHORT(pLayout, 0x32),
                               LAYOUT_GET_SHORT(pLayout, 0x34), 0x84, 0);
        }

        // -- LISTA PRINCIPAL (5 linhas fixas + 8 itens + 8 avatares) --
        if (Rect_HitTest(pCtx, LAYOUT_GET_RECT16(pLayout, 0x40))) // 0x40,42,44,46
        {
            int baseX = LAYOUT_GET_SHORT(pLayout, 0x48);
            int baseY = LAYOUT_GET_SHORT(pLayout, 0x4A);
            int itemW = LAYOUT_GET_SHORT(pLayout, 0x44);
            int spacingY = LAYOUT_GET_SHORT(pLayout, 0x4C); // *(int*) na verdade, mas short expandido
            int currentY = baseY;

            // Linha 1: <C_3>%s (Flag 0x24)
            if (g_nGameProgressStep < 5) Debug_AssertStep(..., 4);
            FormatString(g_szFormatBuffer, "<C_3>%s");
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);
            currentY += spacingY;

            // Linha 2: <C_2>%s
            FormatString(g_szFormatBuffer, "<C_2>%s");
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);
            currentY += spacingY;

            // Linha 3: <C_3>%s
            if (g_nGameProgressStep < 6) Debug_AssertStep(..., 5);
            FormatString(g_szFormatBuffer, "<C_3>%s");
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);
            currentY += spacingY;

            // Linha 4: <C_2>%d %s (ID + Nome) - USA pLocalPlayer->avatarIDs[0] - 1 + base
            if (g_nGameProgressStep < 7) Debug_AssertStep(..., 6);
            FormatString(g_szFormatBuffer, "<C_2>%d %s", (pLocalPlayer->avatarIDs[0] - 1) + pLocalPlayer->field_14, "Nome?"); // Inferido
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);
            currentY += 2 + spacingY; // +2 gap extra

            // Linha 5: <C_3>%s
            if (g_nGameProgressStep < 8) Debug_AssertStep(..., 7);
            FormatString(g_szFormatBuffer, "<C_3>%s");
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);
            currentY += spacingY;

            // Linha 6: <C_2>%s
            FormatString(g_szFormatBuffer, "<C_2>%s");
            DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, baseX, currentY, itemW, 0x24, 0);

            // -- Loop 8 Itens (Ícones/Opções) --
            int iconX = LAYOUT_GET_SHORT(pLayout, 0x50);
            int iconY = LAYOUT_GET_SHORT(pLayout, 0x52);
            int iconSpacing = LAYOUT_GET_SHORT(pLayout, 0x54);
            for (i = 8; i < 16; i++) // 8 itens
            {
                if (g_nGameProgressStep <= i) Debug_AssertStep(..., i);
                FormatString(g_szFormatBuffer, "<C_2>%s");
                DrawText_Formatted(g_pBackBuffer, 0, g_szFormatBuffer, iconX, iconY, itemW, 0x44, 0);
                iconY += iconSpacing;
            }

            // -- 8 Avatares (Sprites 32x32, Flag 0x20) --
            int avatarX = LAYOUT_GET_SHORT(pLayout, 0x58);
            int avatarY = LAYOUT_GET_SHORT(pLayout, 0x5A);
            int avatarSpacing = LAYOUT_GET_SHORT(pLayout, 0x5C);
            for (i = 0; i < 8; i++)
            {
                spriteID = (pLocalPlayer->avatarIDs[i] - 1) + pLocalPlayer->field_14;
                DrawSprite(g_pDDrawDevice, spriteID, avatarX, avatarY, 0x20); // FUN_0042f020
                avatarX += avatarSpacing;
            }
        }

        // -- Botão Ação (Sprite Esticado) --
        if (Rect_HitTest(pCtx, LAYOUT_GET_RECT16(pLayout, 0x38))) // 0x38,3A,3C,3E
        {
            spriteID = pLocalPlayer->sprite_544; // +0x544
            Rect16 r = LAYOUT_GET_RECT16(pLayout, 0x38);
            DrawSprite_Stretched(g_pDDrawDevice, spriteID, r.x, r.y, 0); // FUN_0042f020 (flag 0)
        }

        // -- LISTA DE 12 PARTICIPANTES (Hover individual) --
        // Base 0x17A, Stride 0x3F, Count 12 (0x17A a 0x46E)
        pContestantRaw = g_ContestantsData + 0x17A; // DAT_00449590 + 0x220C + 0x17A
        int contestantIdx = 4; // local_58 inicia em 4

        for (i = 0; i < 12; i++, pContestantRaw += 0x3F, contestantIdx += 4)
        {
            // Copia 63 bytes para struct local (stack)
            memcpy(&contestant, pContestantRaw, sizeof(ContestantData)); // Otimizado: copy 15 dwords + word + byte

            // Testa flag == 0 E HitTest no rect do participante
            if (contestant.flags == 0 && 
                Rect_HitTest(pCtx, contestant.hitRect.x, contestant.hitRect.y, contestant.hitRect.w, contestant.hitRect.h))
            {
                // Desenha sprite base do jogador correspondente
                struct PlayerData *pTargetPlayer = g_PlayersArray[contestant.playerIndex];
                DrawSprite(g_pDDrawDevice, pTargetPlayer->sprite_53C, 
                           contestant.hitRect.x, contestant.hitRect.y, 0x20);

                // Se flag 1 ou 2 (extra), desenha overlay (aiStack_29 pré-carregado)
                if (contestant.flags == 1 || contestant.flags == 2)
                {
                    // aiStack_29 parece ser array de 4 IDs de sprite carregados na stack
                    // Inferido: aiStack_29[1] e aiStack_29[2] válidos.
                    DrawSprite(g_pDDrawDevice, g_OverlaySprites[contestant.flags], 
                               contestant.hitRect.x, contestant.h