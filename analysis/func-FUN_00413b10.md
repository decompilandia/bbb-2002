# Relatório de Análise: `FUN_00413b10` (BBB 2002 / Continuum Engine)

## 1. Identificação
| Item | Detalhe |
|------|---------|
| **Endereço** | `0x00413b10` |
| **Tamanho** | 3857 bytes |
| **Convenção** | `__fastcall` (param_1 em `ECX`) |
| **Nome Provável** | `RenderCharacterSelectUI` / `DrawContestantSelectionScreen` (inferência) |
| **Contexto** | Tela de seleção de participantes (BBB 2002) — desenha botões, listas de jogadores, caixas de destaque e cursor. |

---

## 2. Parâmetros
| Reg/Stack | Nome | Tipo | Descrição |
|-----------|------|------|-----------|
| `ECX` | `uiContext` | `void *` | Ponteiro para estrutura de estado da UI (campos em `+0x10`, `+0x18`, `+0x1c`, `+0x24`, `+0x28`, `+0x2c`, `+0x30`, `+0x34`, `+0x38…+0xb4`, `+0xa04…+0xa10`). |

---

## 3. Globais e Estruturas Principais (offsets observados)

| Símbolo | Endereço | Tipo / Uso | Offsets Relevantes |
|---------|----------|------------|---------------------|
| `g_renderTarget` | `DAT_0044b9fc` | `IDirectDrawSurface *` (inferência) | — |
| `g_graphDebugTag` | `DAT_004491c0` | `char *` | `"GRAPH"` |
| `g_uiLayout` | `DAT_004495c0` | `UILayout *` (inferência) | Ver **§3.1** |
| `g_frameCounter` | `DAT_004495b4` | `FrameInfo *` | `+0x10` = frame/tick atual |
| `g_font` | `DAT_00448fb0` | `Font *` | — |
| `g_textBuffer` | `DAT_0044baa4` | `char[256]` | buffer de formatação |
| `g_assertContext` | `DAT_004495d0` | `AssertContext *` | — |
| `g_playerData` | `DAT_0044958c` | `PlayerArray *` | `+0x44` = base de array |
| `g_spriteTable` | `DAT_00449590` | `SpriteTable *` | `+0x220c` = início de sprites de retrato |
| `g_mouseCursor` | `DAT_00449588` | `Cursor *` | — |
| `g_slotFlags` | `DAT_004491cc` | `char[13]` | flags de slot vazio/ocupado |

### 3.1 `UILayout` (`g_uiLayout` → `DAT_004495c0`)
Todos os offsets são `short` (coordenadas) salvo indicação.

| Offset | Campo | Significado |
|--------|-------|-------------|
| `0x14c` | `btnBack.x` | Botão "Voltar" |
| `0x14e` | `btnBack.y` | |
| `0x150` | `btnBack.w` | |
| `0x152` | `btnBack.h` | |
| `0x154` | `btnConfirm.x` | Botão "Confirmar" (quando `param_1+0x28==0`) |
| `0x156` | `btnConfirm.y` | |
| `0x158` | `btnConfirm.w` | |
| `0x15a` | `btnConfirm.h` | |
| `0x15c` | `btnConfirmAlt.x` | Botão "Confirmar" (quando `param_1+0x2c==0`) |
| `0x15e` | `btnConfirmAlt.y` | |
| `0x160` | `btnConfirmAlt.w` | |
| `0x162` | `btnConfirmAlt.h` | |
| `0x164` | `btnExtra.x` | Botão extra (quando `param_1+0x1c==0` e ambos confirmados) |
| `0x166` | `btnExtra.y` | |
| `0x168` | `btnExtra.w` | |
| `0x16a` | `btnExtra.h` | |
| `0x174` | `highlightBox1.x` | Caixa de destaque 1 |
| `0x176` | `highlightBox1.y` | |
| `0x178` | `highlightBox1.w` | |
| `0x17a` | `highlightBox1.h` | |
| `0x16c` | `highlightBox2.x` | Caixa de destaque 2 |
| `0x16e` | `highlightBox2.y` | |
| `0x170` | `highlightBox2.w` | |
| `0x172` | `highlightBox2.h` | |
| `0x17c` | `highlightBox3.x` | Caixa de destaque 3 |
| `0x17e` | `highlightBox3.y` | |
| `0x184` | `highlightBox3.w` | |
| `0x186` | `highlightBox3.h` | |
| `0x180` | `highlightBox4.x` | Caixa de destaque 4 |
| `0x182` | `highlightBox4.y` | |
| `0x184` | `highlightBox4.w` | (compartilhado) |
| `0x186` | `highlightBox4.h` | (compartilhado) |
| `0x188` | `slotCol1.x` | Coluna 1 de slots (jogadores 1–6) |
| `0x18a` | `slotCol1.y` | |
| `0x18c` | `slotCol2.x` | Coluna 2 de slots (jogadores 1–6) |
| `0x18e` | `slotCol2.y` | |
| `0x190` | `slotCol1.w` | (em `+0x192`) |
| `0x192` | `slotCol1.h` | |
| `0x194` | `slotCol2.w` | (em `+0x196`) |
| `0x196` | `slotCol2.h` | |
| `0x198` | `slotIcon.w` | Largura do ícone/avatar |
| `0x19a` | `slotIcon.h` | Altura do ícone/avatar |
| `0x19c` | `slotStride` | Passo vertical entre slots |
| `0x0a4` | `defaultPortrait` | Índice do retrato padrão |
| `0x0a8` | `emptyPortrait` | Índice do retrato vazio (-1) |
| `0x0d0` | `hoverPortrait` | Índice do retrato sob mouse |
| `+400` | `slotCol2.x_alt` | `short` (usado no 2º loop) |

---

## 4. Chamadas Importantes (assinaturas inferidas)

| Função | Endereço | Descrição |
|--------|----------|-----------|
| `Render_BeginFrame` | `FUN_0042d8c0(surf, tag)` | Inicia frame / marca perfil "GRAPH". |
| `UI_SetupContext` | `FUN_00416770(ctx, layoutPtr)` | Prepara contexto de UI. |
| `UI_TeardownContext` | `FUN_004167d0(ctx)` | Libera contexto. |
| `UI_PointInRect` | `FUN_00412350(ctx, x, y, w, h)` → `bool` | Testa se mouse está dentro do retângulo. |
| `Font_GetTextExtent` | `FUN_0042d140(font, style, unk)` → `int` | Retorna largura/altura do texto. |
| `Font_DrawText` | `FUN_0042bb30(font, style, textBuf, x, y, w, color, flags)` | Desenha texto centralizado. |
| `FormatString` | `FUN_004381e5(buf, fmt, ...)` | `sprintf`-like para `g_textBuffer`. |
| `Assert_Check` | `FUN_00429e30(ctx, file, line, code, val)` | Verificação de consistência (debug). |
| `UI_DrawBox` | `FUN_00414a50(x1, y1, x2, y2, color, filled, unk)` | Desenha retângulo (destaque/hover). |
| `Blit_Surface` | `FUN_0042f020(surf, srcId, x, y, mode)` | Blit de sprite/retrato em `(x,y)`. |
| `GetPortraitIndex` | `FUN_00414b60(page, slotVal)` → `int` | Resolve índice do sprite do participante. |
| `Cursor_Update` | `FUN_00436cd0(cursor, outRect)` → `bool` | Atualiza cursor; retorna rect se visível. |
| `Cursor_Hide` | `FUN_00436b50(cursor, x, y, flags)` | Esconde cursor. |

---

## 5. Passo a Passo (Lógica de Alto Nível)

1. **Início do Frame**  
   - `Render_BeginFrame(g_renderTarget, "GRAPH")`  
   - `UI_SetupContext(uiContext, g_uiLayout->somePtr)`  
   - `UI_TeardownContext(uiContext)` (parece par setup/teardown imediato).

2. **Botão "Voltar" (sempre visível)**  
   - Hit-test em `layout->btnBack`.  
   - Se hover: `Assert_Check` (frame < 0x1F), formata `"<C_8> s"`, desenha centralizado.

3. **Botão "Confirmar" — estado A (`uiContext+0x28 == 0`)**  
   - Hit-test em `layout->btnConfirm`.  
   - Se hover: `Assert_Check` (frame ≤ `uiContext+0x34+0x50`), formata `"<C_2> s"`, desenha.

4. **Botão "Confirmar" — estado B (`uiContext+0x2c == 0`)**  
   - Hit-test em `layout->btnConfirmAlt`.  
   - Se hover: `Assert_Check` (frame < 0x23), formata `"<C_2> s"`, desenha.

5. **Botão Extra (quando ambos confirmados e `uiContext+0x1c == 0`)**  
   - Hit-test em `layout->btnExtra`.  
   - Se hover: `Assert_Check` (frame < 0x21), formata `"<C_2> s"`, desenha.

6. **Botão Confirmar Principal (quando ambos confirmados)**  
   - Hit-test em `layout->btnConfirmAlt` (reuso).  
   - Se hover: `Assert_Check` (frame < 0x22), formata `"<C_2> s"`, desenha.

7. **Caixa de Destaque 1 (sempre testada)**  
   - Hit-test em `layout->highlightBox1`.  
   - Se hover: `UI_DrawBox` com cor `0x9DDC`.

8. **Switch em `uiContext+0x34` (página/estado 0–8)**  
   - Cada `case` verifica `g_frameCounter+0x10` contra limiares (`+0x5A`, `+0x66`, `+0x72`, `+0xC9`, `+0xD6`…).  
   - `Assert_Check` se frame excede limite.  
   - Formata strings `"<C_6> s  s s"`, `"<C_6> s  s"`, `"<C_6> s"` conforme caso.  
   - Desenha texto centralizado em `highlightBox1`.

9. **Caixas de Destaque 2–4**  
   - Hit-tests em `highlightBox2`, `highlightBox3`, `highlightBox4`.  
   - Se hover: `UI_DrawBox` cor `0xF81F` (rosa/magenta).

10. **Loop 1 — Slots Coluna 1 (jogadores 1–6)**  
    - Itera `i = 1..6`.  
    - Calcula `y = slotCol1.y + (i-1)*slotStride`.  
    - Hit-test no retângulo do slot.  
    - Se hover: blita `playerData[i].portrait` + `defaultPortrait` + (se flag vazio) `hoverPortrait`.  
    - Hit-test no retângulo do ícone (coluna 2).  
    - Se hover: blita retrato do slot (`GetPortraitIndex`) ou `emptyPortrait` + `defaultPortrait`.

11. **Loop 2 — Slots Coluna 2 (jogadores 7–12)**  
    - Idêntico ao loop 1, usando `slotCol2.x/y` e índices 7–12.

12. **Loop 3 — Itens Extras (13 itens, step 0x3F)**  
    - Copia 0x40 bytes de `g_spriteTable+0x220c + i*0x3F` para buffer local.  
    - Hit-test no rect do buffer.  
    - Se hover: blita retrato do slot ou `emptyPortrait` + `defaultPortrait`.

13. **Cursor do Mouse**  
    - `Cursor_Update`: se visível e hover em `uiContext+0xA04…+0xA10`, blita `g_uiLayout->cursorSprite` (offset `+0x68`).  
    - `Cursor_Hide` para limpar.

---

## 6. Pseudocódigo Limpo (C Anotado)

```c
// ============================================================
// RenderCharacterSelectUI — Desenha tela de seleção de participantes
// ============================================================
typedef struct UILayout {
    short btnBack_x, btnBack_y, btnBack_w, btnBack_h;           // 0x14c
    short btnConfirm_x, btnConfirm_y, btnConfirm_w, btnConfirm_h; // 0x154
    short btnConfirmAlt_x, btnConfirmAlt_y, btnConfirmAlt_w, btnConfirmAlt_h; // 0x15c
    short btnExtra_x, btnExtra_y, btnExtra_w, btnExtra_h;       // 0x164
    short highlight1_x, highlight1_y, highlight1_w, highlight1_h; // 0x174
    short highlight2_x, highlight2_y, highlight2_w, highlight2_h; // 0x16c
    short highlight3_x, highlight3_y, highlight3_w, highlight3_h; // 0x17c
    short highlight4_x, highlight4_y, highlight4_w, highlight4_h; // 0x180 (w/h compartilhados)
    short slotCol1_x, slotCol1_y;                               // 0x188
    short slotCol1_w, slotCol1_h;                               // 0x190/0x192
    short slotCol2_x, slotCol2_y;                               // 0x18c/0x18e
    short slotCol2_w, slotCol2_h;                               // 0x194/0x196
    short slotIcon_w, slotIcon_h;                               // 0x198/0x19a
    short slotStride;                                           // 0x19c
    int   defaultPortrait;                                      // 0x0a4
    int   emptyPortrait;                                        // 0x0a8
    int   hoverPortrait;                                        // 0x0d0
    short slotCol2_x_alt;                                       // +400
} UILayout;

typedef struct UIContext {
    int   field_10;    // +0x10
    int   field_18;    // +0x18
    int   field_1c;    // +0x1c
    int   field_24;    // +0x24
    int   field_28;    // +0x28  (0 = confirmA ativo)
    int   field_2c;    // +0x2c  (0 = confirmB ativo)
    int   field_30;    // +0x30
    int   pageState;   // +0x34  (0..8)
    int   slots[26];   // +0x38 .. +0x9c (13 + 13)
    // ... até +0xa10
} UIContext;

void __fastcall RenderCharacterSelectUI(UIContext *ctx)
{
    // 1. Frame setup
    Render_BeginFrame(g_renderTarget, "GRAPH");
    UI_SetupContext(ctx, g_uiLayout->somePtr);
    UI_TeardownContext(ctx);

    UILayout *L = g_uiLayout;
    int frame = g_frameCounter->current; // +0x10

    // --------------------------------------------------------
    // Helper: hit-test + draw centered text
    // --------------------------------------------------------
    #define DRAW_BTN_IF_HOVER(rectX, rectY, rectW, rectH, fmtStr, assertLimit, color) \
        do { \
            if (UI_PointInRect(ctx, rectX, rectY, rectW, rectH)) { \
                if (frame < assertLimit) \
                    Assert_Check(&g_assertContext, __FILE__, __LINE__, 0x4A, 0xA412, assertLimit); \
                FormatString(g_textBuffer, fmtStr); \
                int tw = Font_GetTextExtent(g_font, 5, 3); \
                Font_DrawText(g_font, 5, g_textBuffer, \
                              rectX + rectW/2, rectY + (rectH - tw)/2, \
                              rectW, color, 0); \
            } \
        } while(0)

    // 2. Botão Voltar (sempre)
    DRAW_BTN_IF_HOVER(L->btnBack_x, L->btnBack_y, L->btnBack_w, L->btnBack_h,
                      "<C_8> s", 0x1F, 0x84);

    // 3. Botões Confirmar condicionais
    if (ctx->field_28 == 0) {
        DRAW_BTN_IF_HOVER(L->btnConfirm_x, L->btnConfirm_y, L->btnConfirm_w, L->btnConfirm_h,
                          "<C_2> s", ctx->field_34 + 0x50, 0x84);
    }
    else if (ctx->field_2c == 0) {
        DRAW_BTN_IF_HOVER(L->btnConfirmAlt_x, L->btnConfirmAlt_y, L->btnConfirmAlt_w, L->btnConfirmAlt_h,
                          "<C_2> s", 0x23, 0x84);
    }

    if (ctx->field_28 == 0 || ctx->field_2c == 0) {
        if (ctx->field_1c == 0) {
            DRAW_BTN_IF_HOVER(L->btnExtra_x, L->btnExtra_y, L->btnExtra_w, L->btnExtra_h,
                              "<C_2> s", 0x21, 0x84);
        }
    }
    else {
        if (ctx->field_1c == 0) {
            DRAW_BTN_IF_HOVER(L->btnExtra_x, L->btnExtra_y, L->btnExtra_w, L->btnExtra_h,
                              "<C_2> s", 0x21, 0x84);
        }
        DRAW_BTN_IF_HOVER(L->btnConfirmAlt_x, L->btnConfirmAlt_y, L->btnConfirmAlt_w, L->btnConfirmAlt_h,
                          "<C_2> s", 0x22, 0x84);
    }

    // 4. Caixa de destaque 1 (hover -> draw box)
    if (UI_PointInRect(ctx, L->highlight1_x, L->highlight1_y, L->highlight1_w, L->highlight1_h)) {
        UI_DrawBox(L->highlight1_x, L->highlight1_y,
                   L->highlight1_x + L->highlight1_w,
                   L->highlight1_y + L->highlight1_h,
                   0x9DDC, 1, 0x4231);
    }

    // 5. Switch de página (ctx->pageState)
    static const char *pageFmt[] = {
        "<C_6> s  s s", "<C_6> s  s s", "<C_6> s  s s", "<C_6> s  s",
        "<C_6> s", "<C_6> s", "<C_6> s", "<C_6> s", "<C_6> s"
    };
    static const int pageAssert[] = { 199, 200, 201, 0xCA, 0xD6, 0xD8, 0xD9, 0xDA, 0xDB };

    if (ctx->pageState >= 0 && ctx->pageState <= 8) {
        int limit = (ctx->pageState <= 3) ? (ctx->field_18 + 0x5A + ctx->pageState * 0xC)
                                          : (ctx->field_100 + 0xD6 + (ctx->pageState - 4));
        if (frame > limit)
            Assert_Check(&g_assertContext, __FILE__, __LINE__, 0x4A, 0xA412, limit);
        if (ctx->pageState == 3 && frame < 0xCA)
            Assert_Check(&g_assertContext, __FILE__, __LINE__, 0x4A, 0xA412, 0xC9);

        FormatString(g_textBuffer, pageFmt[ctx->pageState]);
        int tw = Font_GetTextExtent(g_font, 4, 3);
        Font_DrawText(g_font, 4, g_textBuffer,
                      L->highlight1_x + L->highlight1_w/2,
                      L->highlight1_y + (L->highlight1_h + tw*3)/2,
                      L->highlight1_w, 0x84, 0);
    }

    // 6. Caixas de destaque 2-4 (hover -> box rosa)
    #define DRAW_HOVER_BOX(rectX, rectY, rectW, rectH) \
        do { \
            if (UI_PointInRect(ctx, rectX, rectY, rectW, rectH)) \
                UI_DrawBox(rectX, rectY, rectX+rectW, rectY+rectH, 0xF81F, 1, 0x4231); \
        } while(0)

    DRAW_HOVER_BOX(L->highlight2_x, L->highlight2_y, L->highlight2_w, L->highlight2_h);
    DRAW_HOVER_BOX(L->highlight3_x, L->highlight3_y, L->highlight3_w, L->highlight3_h);
    DRAW_HOVER_BOX(L->highlight4_x, L->highlight4_y, L->highlight4_w, L->highlight4_h);

    // --------------------------------------------------------
    // 7. Desenha slots de jogadores (duas colunas, 6 cada)
    // --------------------------------------------------------
    auto DrawColumn = [&](short colX, short colY, short colW, short colH,
                          short iconX, short iconY, short iconW, short iconH,
                          int startIdx) {
        int ySlot = colY;
        int yIcon = iconY;
        for (int i = 0; i < 6; ++i, ySlot += L->slotStride, yIcon += L->slotStride) {
            int playerIdx = startIdx + i;
            PlayerData *pd = &g_playerData[playerIdx];

            // Slot principal (retrato grande)
            if (UI_PointInRect(ctx, colX, ySlot, colW, colH)) {
                Blit_Surface(g_renderTarget, pd->portraitId, colX, ySlot, 0x20);
                Blit_Surface(g_renderTarget, L->defaultPortrait, colX, ySlot, 0x20);
                if (g_slotFlags[playerIdx] == 0)
                    Blit_Surface(g_renderTarget, L->hoverPortrait, colX, ySlot, 0x20);
            }

            // Ícone menor (coluna ao lado)
            int portraitIdx;
            if (ctx->slots[playerIdx] == -1)
                portraitIdx = L->emptyPortrait;
            else
                portraitIdx = GetPortraitIndex(ctx->pageState, ctx->slots[playerIdx]);

            if (UI_PointInRect(ctx, iconX, yIcon, iconW, iconH)) {
                Blit_Surface(g_renderTarget, portraitIdx, iconX, yIcon, 0x20);
                Blit_Surface(g_renderTarget, L->defaultPortrait, iconX, yIcon, 0x20);
            }
        }
    };

    DrawColumn(L->slotCol1_x, L->slotCol1_y, L->slotCol1_w, L->slotCol1_h,
               L->slotCol2_x, L->slotCol2_y, L->slotCol2_w, L->slotCol2_h,
               0);  // jogadores 0-5

    DrawColumn(L->slotCol1_x, L->slotCol1_y, L->slotCol1_w, L->slotCol1_h,
               L->slotCol2_x_alt, L->slotCol2_y, L->slotCol2_w, L->slotCol2_h,
               6);  // jogadores 6-11

    // --------------------------------------------------------
    // 8. Itens extras (13 itens, step 0x3F)
    // --------------------------------------------------------
    for (int i = 0, offset = 0x5E8; i < 13; ++i, offset += 0x3F) {
        char spriteBuf[0x40];
        memcpy(spriteBuf, (void*)(g_spriteTable->base + 0x220C + offset), 0x40);

        Rect r = *(Rect*)spriteBuf; // assume layout conhecido
        if (UI_PointInRect(ctx, r.x, r.y, r.w, r.h)) {
            int portraitIdx = (ctx->slots[12 + i] == -1) ? L->emptyPortrait
                                : GetPortraitIndex(ctx->pageState, ctx->slots[12 + i]);
            Blit_Surface(g_renderTarget, portraitIdx, r.x, r.y, 0x20);
            Blit_Surface(g_renderTarget, L->defaultPortrait, r.x, r.y, 0x20);
        }
    }

    // --------------------------------------------------------
    // 9. Cursor do mouse
    // --------------------------------------------------------
    Rect cursorRect;
    if (Cursor_Update(g_mouseCursor, &cursorRect)) {
        if (UI_PointInRect(ctx, ctx->mouseRect_x, ctx->mouseRect_y,
                           ctx->mouseRect_w, ctx->mouseRect_h)) {
            Blit_Surface(g_renderTarget, L->cursorSprite, ctx->mouseRect_x, ctx->mouseRect_y, 0x21);
        }
        Cursor_Hide(g_mouseCursor, 0, 0, 0x80);
    }
}
```

---

## 7. Observações e Inferências
| # | Ponto | Classificação |
|---|-------|---------------|
| 1 | `param_1` é `UIContext *` com 26 slots (`+0x38..+0x9c` e `+0xb4..`). | **Inferência forte** |
| 2 | `g_uiLayout` contém todos os retângulos da UI em `short`. | **Confirmado por offsets** |
| 3 | Cores `0x9DDC` (azul claro) e `0xF81F` (rosa) são RGB565. | **Inferência** |
| 4 | `FUN_00414b60(page, slot)` resolve índice de sprite do participante. | **Inferência** |
| 5 | `g_slotFlags` (`DAT_004491cc`) indica slot vazio (`\0`) vs ocupado. | **Inferência** |
| 6 | `Assert_Check` é macro de debug que loga arquivo/linha (0x4A=74, 0xA412=42002). | **Inferência** |
| 7 | O `switch` em `pageState` controla qual texto aparece na caixa central. | **Confirmado** |
| 8 | Dois loops de 6 slots + loop de 13 itens = 25 participantes + extras (BBB 2002 tinha 12-14). | **Inferência contextual** |
| 9 | `FUN_00416770`/`FUN_004167d0` parecem `Push/Pop` de estado de renderização. | **Inferência** |

---

## 8. Estrutura de Dados Resumida (para reengenharia)

```c
// Tamanho estimado: ~0xA10 bytes
struct UIContext {
    int  unk_10, unk_18, unk_1c, unk_24;
    int  confirmA_active;   // +0x28 == 0 -> ativo
    int  confirmB_active;   // +0x2c == 0 -> ativo
    int  unk_30;
    int  pageState;         // +0x34  0..8
    int  slots[26];         // +0x38 .. +0x9C (13+13)
    // ... gap ...
    int  mouseRect_x;       // +0xA04
    int  mouseRect_y;       // +0xA08
    int  mouseRect_w;       // +0xA0C
    int  mouseRect_h;       // +0xA10
};
```

---

*Fim do relatório.*