# Relatório de Análise: `FUN_004073e0` (BBB 2002 / DirectDraw 2D)

## 1. Identificação e Assinatura
*   **Endereço:** `0x004073e0`
*   **Tamanho:** 5114 bytes
*   **Convenção de Chamada:** `__fastcall` (parâmetro `param_1` em `ECX`)
*   **Nome Provável:** `RenderMenuState` ou `DrawUIState` (inferência) — Função principal de renderização de menus/estados de UI (tela inicial, configurações, créditos, gameplay HUD).
*   **Parâmetro:**
    *   `param_1` (`int *`): Ponteiro para estrutura de contexto do estado atual (provavelmente `GameState*` ou `UIContext*`). Contém índices de sprites, fontes, flags e ponteiros para dados de layout.

---

## 2. Globais e Estruturas Acessadas (Offsets Conhecidos)

| Símbolo (Ghidra) | Endereço Base | Uso Principal | Offsets Notáveis Acessados |
| :--- | :--- | :--- | :--- |
| `DAT_00448fb4` | `0x00448fb4` | **Viewport / Camera** (inferência) | `+0x2b8` (X base), `+0x2c0` (Zoom X?), `+0x2c4` (Zoom Y?), `+0x2bc` (700, Y base) |
| `DAT_004495c0` | `0x004495c0` | **Layout / Coordenadas UI** (Ponteiro para struct) | Ver seção "Offsets de Layout" abaixo |
| `DAT_004495b4` | `0x004495b4` | **Progresso / Savegame** (inferência) | `+0x10` (Int: checkpoint/versão/flag de progresso) |
| `DAT_00449590` | `0x00449590` | **Asset Manager / Sprite Sheet** (inferência) | `+0x220c` (Base offset para tabela de sprites) |
| `DAT_0044b9fc` | `0x0044b9fc` | **Superfície DirectDraw / Backbuffer** (inferência) | Alvo de todas as chamadas de blit/texto |
| `DAT_00448fb0` | `0x00448fb0` | **Font Engine / Text Renderer** (inferência) | Usado em `FUN_0042d140` (medir largura) e `FUN_0042bb30` (desenhar) |
| `DAT_004495d0` | `0x004495d0` | **Logger / Debug Output** (inferência) | Buffer para `FUN_00429e30` |
| `DAT_00449214`, `DAT_0044924c`, `DAT_0044920c` | `0x004492xx` | **Variáveis de Jogo** (Votos, Porcentagens, Fase) | Usados em cálculos de posição (barras de progresso) |
| `DAT_004495c4` | `0x004495c4` | **Input / Teclado** (inferência) | `+0x300` (Array de 12 ints: estado de teclas?) |

### Offsets de Layout (`*DAT_004495c0` - Struct `UILayout`)
*Todos offsets relativos ao ponteiro desreferenciado `iVar6 = *DAT_004495c0`.*

| Offset | Tipo | Contexto de Uso (Case) |
| :--- | :--- | :--- |
| `0x344`, `0x346`, `0x34c` | `short, short, int` | **Case 0:** Pos X, Pos Y, SpriteID (Background/Title) |
| `0x348`, `0x350`, `0x352`, `0x354`, `0x356` | `short` | **Case 0:** Largura, X, Y, Largura Item, Altura Item (Lista/Menu) |
| `0x358`, `0x35a`, `0x360` | `short, short, int` | **Case 2/3:** Pos X, Pos Y, SpriteID (Background) |
| `0x364`, `0x366`, `0x368`, `0x36a` | `short` | **Case 2/3:** X, Y, Largura, Altura (Item) |
| `0x36c`, `0x36e`, `0x374` | `short, short, int` | **Case 1:** Pos X, Pos Y, SpriteID (Background) |
| `0x370`, `0x378`, `0x37a`, `0x37c`, `0x37e` | `short` | **Case 1:** Largura, X, Y, Largura Item, Altura Item |
| `0x380` | `int` | **Case 1:** Array de SpriteIDs (Índice baseado em `FUN_0042ab60`) |
| `0x386`, `0x38c`, `0x390`, `0x392`, `0x394`, `0x396`, `0x398`, `0x39a` | `short/int` | **Case 4/5:** Coordenadas e Sprites diversos (HUD/Gameplay) |

### Offsets da Estrutura `param_1` (`UIContext*`)
| Índice (`param_1[i]`) | Uso Provável |
| :--- | :--- |
| `[0]` | Sprite ID ativo / Flag "Visível" (Case 5) |
| `[1]` | **Estado do Menu / Sub-tela** (Switch Principal: 0..5) |
| `[2]` | Font ID (Case 0 - Título/Lista) |
| `[3]` | Font ID (Case 1 - Título) |
| `[4]` | Font ID (Case 1, 2, 3, 4 - Corpo/Itens) |
| `[7]` | Font ID (Case 0, 1, 5 - Texto dinâmico/Valores) |
| `[8]` | Font ID (Case 1 - Texto central/Valor grande) |
| `[10]` | Sub-estado Case 4 (8, 10, 12, 14) |

---

## 3. Chamadas Importantes (Funções de Engine)

| Endereço | Nome Provável (inferência) | Assinatura Estimada | Descrição |
| :--- | :--- | :--- | :--- |
| `FUN_0042f020` | `BlitSprite` / `DrawImage` | `(Surface*, SpriteID, x, y, flags)` | Desenha sprite/imagem na superfície alvo. `flags=0x20` (transparência/alpha?). |
| `FUN_0042bb30` | `DrawText` / `RenderString` | `(FontEngine, FontID, TextBuffer*, x, y, width, flags, 0)` | Renderiza string formatada no buffer `DAT_00448b7c` etc. `flags=0x84` (centralizado/sombra?), `0x24` (diferente). |
| `FUN_0042d140` | `GetTextWidth` / `MeasureString` | `(FontEngine, FontID, flags) -> int` | Retorna largura em pixels da string no buffer ativo do font engine. |
| `FUN_004381e5` | `FormatString` / `LoadStringToBuffer` | `(TextBuffer*, Byte* fmtString)` | Prepara buffer de texto (processa tags `<C_5>`, `<C_6>`, `<C_7>`, `<C_8>`, `<C_8>_d`, `<C_8>_s`). |
| `FUN_00429e30` | `LogDebug` / `AssertCheck` | `(LogBuffer*, FilePath, Line, Addr, CheckVal)` | Verifica `DAT_004495b4+0x10` contra valor esperado (checkpoint de versão/asset). Loga erro se menor. |
| `FUN_0042ece0` | `DrawLine` / `DrawProgressBar` | `(Surface*, Color/Style, Rect*)` | Desenha linha/retângulo (usado para barras de votação/porcentagem no Case 1). |
| `FUN_0042ab60` | `GetInputMapping` / `CheckKey` | `(InputMgr, KeyArray, OutVal) -> int` | Processa input (`DAT_004495c4+0x300`), retorna código de tecla (ex: `0x43` = 'C'?). |
| `FUN_0042ee50` | `BlitSpriteEx` / `DrawHUDElement` | `(Surface*, SpriteID, Rect*, x, y, flags)` | Variação de blit com source rect (Case 5). |

---

## 4. Análise Passo a Passo (Lógica Geral)

A função é um **State Machine Renderer** gigante. O `switch(param_1[1])` define qual "tela" desenhar.

### **Case 0: Menu Principal / Lista Vertical (Provavelmente "Iniciar", "Opções", "Créditos")**
1.  **Background:** Calcula offset de viewport (`iVar9`, `iVar8`). Desenha sprite base (`offset 0x34c`).
2.  **Checkpoint:** Verifica progresso (`0x149`).
3.  **Título:** Formata string `<C_5>%s` (Cor 5?), desenha centralizado no topo (usando `param_1[2]`).
4.  **Loop Itens (0x149 a 0x181 = 56 itens?):**
    *   Lê dados de sprite/texto de `DAT_00449590+0x220c` (tabela de assets), 64 bytes por entrada (`0x3F` + padding).
    *   **Byte 2 (Tipo):** `0`=Texto Normal, `1`/`2`=Ícone+Texto (Desenha sprite extra via `BlitSprite`).
    *   **Formatação:** `<C_6>%s` (Normal) ou `<C_7>%s` (Selecionado/Desabilitado?) baseado no progresso (`DAT_004495b4+0x10` vs índice).
    *   Desenha item centralizado horizontalmente, espaçado verticalmente (`param_1[7]`).

### **Case 1: Tela de Votação / Resultado / Configuração Complexa (Mais complexo)**
1.  **Background:** Sprite `0x374` + Título (`param_1[3]`).
2.  **Bloco Superior (Título/Info):** String `<C_8>%s` (Cor 8?), desenha centralizado.
3.  **Bloco Central (Valor Grande/Percentual):**
    *   Carrega dados de `DAT_00449590+0x220c+0xF81` (Struct 64 bytes na stack `stack0xffffff80`).
    *   Desenha texto grande (`param_1[8]`) centralizado na tela (`iStack_51`, `iStack_4d` = centro calculado).
    *   Desenha label `<C_8>_d%s` (Provavelmente "%" ou "Votos") abaixo.
4.  **Loop Barras/Itens (0xF03 a 0xF43 = 16 itens? Step 0x3F):**
    *   Lê entries da tabela de assets.
    *   Se tipo `1` ou `2`: Desenha ícone (`BlitSprite`) na posição do item.
5.  **Bloco Inferior (Barra de Progresso Calculada):**
    *   Calcula `local_38` (posição final da barra) baseado em `DAT_00449214` (Votos?) e largura tela (`0x834` = 2100?).
    *   Desenha linha/barra (`FUN_0042ece0`, cor `0x651d`).
6.  **Segundo Bloco Central (Outro Valor/Time?):**
    *   Carrega entry `0x103E`. Desenha valor grande (`param_1[8]`) e label `<C_8>_d___` (Tempo?).
    *   Loop itens `0xFC0` a `0x1000` (16 itens): Desenha ícones se tipo `1`/`2`.
    *   Calcula 2ª barra (`local_38`) usando `DAT_0044924c` (Porcentagem 0-100?).
    *   Desenha 2ª linha (`FUN_0042ece0`).
7.  **Input/Interação (Entry `0x107D`):**
    *   Copia estado teclas (`DAT_004495c4+0x300`, 12 ints).
    *   `FUN_0042ab60` processa input.
    *   Se tecla `2` (Seta Baixo/Enter?) e resultado `!= 0x43`: Seleciona próximo sprite (`0x380+1` ou `+2`).
    *   Desenha sprite de feedback (`BlitSprite`).
8.  **Rodapé/Status:** Desenha texto final (`<C_6>` ou `<C_7>`) com fonte `param_1[7]` alinhado à direita/baixo.

### **Case 2 & 3: Telas Secundárias (Créditos, Ajuda, High Scores?)**
*   Quase idênticos. Diferenciam índice base na tabela de assets (`0x3A00` vs `0x3C00`) e contador (`0x39` vs `0x3B`).
*   Desenham Background (`0x360`), Título (`<C_5>%s`, `param_1[4]`).
*   Loop itens: Desenha textos `<C_6>` ou `<C_7>` com fonte `param_1[7]`. Sem barras de progresso complexas.

### **Case 4: Placeholder / Vazio**
*   Apenas desenha Background (`0x38c`). `switch(param_1[10])` verifica sub-estado (8, 10, 12, 14) para checkpoints (`0x158`..`0x15B`), mas **não desenha texto/itens** no `default` (apenas cai no código comum final).
*   **Código Comum Final (Case 4 Fallthrough):** Desenha Título (`<C_5>%s`, `param_1[4]`) e **um único item dinâmico** (`<C_6>`/`<C_7>`, `param_1[7]`) lido de `DAT_00449590+0x220c+0x10FB`.

### **Case 5: HUD Gameplay / Overlay (Condicional `*param_1 != 0`)**
*   Desenha sprite HUD (`*param_1` = SpriteID) na pos `0x398/0x39A`.
*   Lê entry `0x113A`. Se tipo `1`/`2`: Desenha ícone.
*   Desenha texto dinâmico (`<C_6>`/`<C_7>`, `param_1[7]`) no canto (provavelmente Timer/Score).

---

## 5. Pseudocódigo Limpo (Reconstrução Lógica)

```c
// Tipos Inferidos
typedef struct { short x, y; int sprite_id; } UISpriteDef;
typedef struct { short x, y, w, h, item_h; } UIListLayout;
typedef struct { char type; char subtype; short x, y; int data[14]; } AssetEntry; // 64 bytes (0x40)

typedef struct {
    int viewport_x_base;      // +0x2B8
    int viewport_zoom_x;      // +0x2C0
    int viewport_y_base;      // +0x2BC (700)
    int viewport_zoom_y;      // +0x2C4
} Viewport;

typedef struct {
    int progress_checkpoint;  // +0x10
} GameProgress;

typedef struct {
    int sprite_table_base;    // +0x220C
} AssetManager;

// Globals (Endereços fixos do EXE)
Viewport*       g_Viewport       = (Viewport*)0x00448FB4;
UILayout*       g_UILayout       = *(UILayout**)0x004495C0;
GameProgress*   g_Progress       = (GameProgress*)0x004495B4;
AssetManager*   g_Assets         = (AssetManager*)0x00449590;
Surface*        g_BackBuffer     = (Surface*)0x0044B9FC;
FontEngine*     g_FontEngine     = (FontEngine*)0x00448FB0;
TextBuffer      g_TextBuf_Main   = {0}; // 0x00448B7C / 0x00448E1C / 0x004489BC / 0x004489FC
int*            g_InputState     = (int*)0x004495C4; // +0x300 = 12 ints
int             g_VoteCount      = *(int*)0x00449214; // Case 1 Barra 1
int             g_PercentValue   = *(int*)0x0044924C; // Case 1 Barra 2
char            g_PhaseFlag      = *(char*)0x0044920C;  // Case 4 Sub-estado

// Constantes de Formatação (Tags de Cor/Estilo)
#define FMT_TITLE     "<C_5>%s"
#define FMT_NORMAL    "<C_6>%s"
#define FMT_HILITE    "<C_7>%s"
#define FMT_BIG       "<C_8>%s"
#define FMT_BIG_LABEL "<C_8>_d%s"
#define FMT_BIG_LABEL2 "<C_8>_d___"
#define FMT_HUD       "<C_5>%s" // Case 5 usa C_5 no blit inicial, mas C_6/C_7 no texto

void __fastcall RenderUIState(UIContext* ctx)
{
    if (ctx->field_C == 0) return; // Flag de ativação

    // Cálculo comum de Viewport Offset
    int vp_x_off = g_Viewport->viewport_x_base + g_Viewport->viewport_zoom_x * -48; // -0x30
    int vp_y_off = g_Viewport->viewport_y_base + g_Viewport->viewport_zoom_y * -24; // -0x18

    switch (ctx->state_id) // param_1[1]
    {
    // ---------------------------------------------------------
    case 0: // MENU PRINCIPAL (Lista Vertical)
    {
        DrawSprite(g_BackBuffer, g_UILayout->main_bg_sprite, 
                   g_UILayout->main_bg_x + vp_x_off, g_UILayout->main_bg_y + vp_y_off, 0x20);
        CheckProgress(0x149); // Loga se progresso < 0x149

        FormatString(&g_TextBuf_Main, FMT_TITLE, ctx->title_str); // Inferido
        DrawTextCentered(g_FontEngine, ctx->font_title, &g_TextBuf_Main,
                         g_UILayout->list_x + vp_x_off + g_UILayout->list_w/2,
                         g_UILayout->list_y + 1 + vp_y_off + (g_UILayout->item_h - GetTextWidth(g_FontEngine, ctx->font_title, 3))/2,
                         g_UILayout->list_w, 0x84);

        // Loop 56 itens (0x149 a 0x181)
        AssetEntry* entry = (AssetEntry*)(g_Assets->sprite_table_base + 0xD0B); // Offset inicial estranho 0xD0B
        for (int i = 0x149; i <= 0x181; i++, entry = NextEntry(entry)) // Step 0x3F (63 bytes? Ghidra mostra 64)
        {
            if (entry->type == 0) continue; // Tipo 0 = vazio/separador?

            bool is_special = (entry->subtype == 1 || entry->subtype == 2);
            if (is_special) {
                DrawSprite(g_BackBuffer, g_SpecialSprites[entry->subtype], // Tabela em reg00000010-0x29
                           entry->x + vp_x_off, entry->y + vp_y_off, 0);
            }

            const char* fmt = (entry->subtype == 0) ? FMT_NORMAL : FMT_HILITE;
            // Lógica de progresso: se progresso < i -> NORMAL, else HILITE (ou inverso?)
            // Ghidra: if (cVar7 == 0) { if (i < progress) NORMAL else { Log(i); NORMAL } } else { if (progress <= i) Log(i); HILITE }
            // Parece: Item desbloqueado (progress >= i) -> HILITE (C_7), Bloqueado -> NORMAL (C_6)
            if (entry->subtype == 0) {
                if (g_Progress->progress_checkpoint < i) fmt = FMT_NORMAL;
                else { CheckProgress(i); fmt = FMT_HILITE; } // Loga checkpoint atingido?
            } else {
                if (g_Progress->progress_checkpoint <= i) { CheckProgress(i); }
                fmt = FMT_HILITE;
            }

            FormatString(&g_TextBuf_Main, fmt, entry->text_ptr); // Inferido
            DrawTextCentered(g_FontEngine, ctx->font_item, &g_TextBuf_Main,
                             entry->x + vp_x_off + (entry->subtype==2?1:0) + g_UILayout->list_w/2,
                             entry->y + vp_y_off + (entry->subtype==2?1:0) + (g_UILayout->item_h - GetTextWidth(...))/2,
                             entry->w, 0x84);
        }
        break;
    }

    // ---------------------------------------------------------
    case 1: // TELA DE VOTAÇÃO / RESULTADO (Complexo, 2 Barras)
    {
        DrawSprite(g_BackBuffer, g_UILayout->vote_bg_sprite, ...);
        CheckProgress(0x152);
        DrawTitle(ctx->font_title2, FMT_TITLE, g_UILayout->vote_title_pos...);

        // --- Bloco 1: Valor Grande Central (Topo) ---
        AssetEntry* e1 = GetAssetEntry(0xF81);
        DrawBigValue(ctx->font_big, e1, vp_x_off, vp_y_off, true); // Centralizado na tela (iStack_51/4d)
        DrawLabel(ctx->font_big, FMT_BIG_LABEL, e1, BELOW); // "<C_8>_d%s"

        // --- Loop Ícones Linha 1 (16 itens: 0xF03 a 0xF43) ---
        for (int addr = 0xF03; addr < 0xF43; addr += 0x3F) {
            AssetEntry* e = GetAssetEntry(addr);
            if (e->type == 0 && (e->subtype == 1 || e->subtype == 2))
                DrawSprite(g_BackBuffer, g_SpecialSprites[e->subtype], e->x+vp_x_off, e->y+vp_y_off, 0);
        }

        // --- Barra de Progresso 1 (Votos Absolutos?) ---
        // local_38 = ((g_VoteCount - 900) * (ScreenWidth - 2)) / 2100 + StartX
        // 2100 (0x834) = Largura referência? 900 = Offset base?
        Rect bar1 = { StartX, StartY, CalcBarEnd(g_VoteCount, 900, 2100), EndY };
        if (bar1.right > bar1.left) DrawLine(g_BackBuffer, 0x651D, &bar1); // Cor 0x651D (Verde/Amarelo?)
        CheckProgress(0x155);

        // --- Bloco 2: Segundo Valor Grande (Meio/Baixo) ---
        AssetEntry* e2 = GetAssetEntry(0x103E);
        DrawBigValue(ctx->font_big, e2, vp_x_off, vp_y_off, true);
        DrawLabel(ctx->font_big, FMT_BIG_LABEL2, e2, BELOW); // "<C_8>_d___"

        // --- Loop Ícones Linha 2 (16 itens: 0xFC0 a 0x1000) ---
        for (int addr = 0xFC0; addr < 0x1000; addr += 0x3F) { ... same as above ... }

        // --- Barra de Progresso 2 (Porcentagem 0-100?) ---
        // local_38 = ((ScreenWidth - 2) * g_PercentValue) / 100 + StartX
        Rect bar2 = { StartX, StartY2, CalcBarEndPct(g_PercentValue), EndY2 };
        if (bar2.right > bar2.left) DrawLine(g_BackBuffer, 0x651D, &bar2);

        // --- Input / Seleção (Entry 0x107D) ---
        AssetEntry* e_sel = GetAssetEntry(0x107D);
        CopyInputState(g_InputState + 0x300, local_keystate); // 12 ints
        int key_res = ProcessInput(g_Assets, local_keystate, &out_val);
        
        int sprite_idx = -1;
        if (e_sel->subtype == 2) { // Seta Baixo / Enter?
            sprite_idx = (key_res != 0x43) ? g_UILayout->sprite_arr[1] : g_UILayout->sprite_arr[2];
        } else if (e_sel->subtype == 1) { // Seta Cima?
             sprite_idx = (key_res != 0x43) ? g_UILayout->sprite_arr[1] : g_UILayout->sprite_arr[2]; // Ghidra logic same?
        } else { // Neutro
            if (key_res == 0x43) sprite_idx = g_UILayout->sprite_arr[0];
        }
        if (sprite_idx != -1) DrawSprite(g_BackBuffer, sprite_idx, e_sel->x+vp_x_off, e_sel->y+vp_y_off, 0);

        // --- Rodapé Status ---
        DrawSprite(g_BackBuffer, GetAssetEntry(0x10BC)->sprite, ...); // Decoração?
        if (e_sel->type == 0 && (e_sel->subtype == 1 || e_sel->subtype == 2))
            DrawSprite(g_BackBuffer, g_SpecialSprites[e_sel->subtype], e_sel->x+vp_x_off, e_sel->y+vp_y_off, 0);

        CheckProgress(0x156);
        fmt = (e_sel->subtype == 0) ? FMT_NORMAL : FMT_HILITE;
        if (e_sel->subtype == 0 && g_Progress->progress_checkpoint < 0x157) CheckProgress(0x156);
        else if (e_sel->subtype != 0 && g_Progress->progress_checkpoint < 0x157) CheckProgress(0x156);

        FormatString(&g_TextBuf_Vote, fmt, e_sel->text_ptr);
        DrawTextRightAligned(g_FontEngine, ctx->font_item, &g_TextBuf_Vote,
                             e_sel->x + vp_x_off + (e_sel->subtype==2?1:0) + g_UILayout->footer_w/2, // Lógica x complexa
                             e_sel->y + vp_y_off + (e_sel->subtype==2?1:0) + (h - GetTextWidth(...))/2,
                             e_sel->w, 0x84);
        break;
    }

    // ---------------------------------------------------------
    case 2: // CRÉDITOS / AJUDA (Lista Simples)
    case 3: // OUTRA LISTA (High Scores?)
    {
        DrawSprite(g_BackBuffer, g_UILayout->credits_bg_sprite, ...);
        if (ctx->state_id == 2) CheckProgress(0x14D); else CheckProgress(0x14E);
        DrawTitle(ctx->font_body, FMT_TITLE, ...);

        int start_addr = (ctx->state_id == 2) ? 0x3A00 : 0x3C00;
        int count      = (ctx->state_id == 2) ? 0x39 : 0x3B; // 57 ou 59 linhas

        for (int i = 0; i <= count; i++) {
            AssetEntry* e = GetAssetEntry(start_addr + i * 0x3F);
            if (e->type == 0) {
                if (e->subtype == 1 || e->subtype == 2)
                    DrawSprite(g_BackBuffer, g_SpecialSprites[e->subtype], e->x+vp_x_off, e->y+vp_y_off, 0x20); // Flag 0x20 aqui
                
                fmt = (e->subtype == 0) ? FMT_NORMAL : FMT_HILITE;
                // Lógica progresso similar Case 0: (start_addr + i) vs progress
                int check_val = start_addr + i - (ctx->state_id==2?0x39:0x3B) + 0x14F; // Ajuste índice global
                if (e->subtype == 0) {
                    if (g_Progress->progress_checkpoint < check_val) fmt = FMT_NORMAL;
                    else { CheckProgress(check_val); fmt = FMT_HILITE; }
                } else {
                    if (g_Progress->progress_checkpoint <= check_val) CheckProgress(check_val);
                    fmt = FMT_HILITE;
                }
                FormatString(&g_TextBuf_Main, fmt, e->text_ptr);
                DrawTextCentered(g_FontEngine, ctx->font_item, &g_TextBuf_Main, ...);
            }
        }
        break;
    }

    // ---------------------------------------------------------
    case 4: // TELA DE CARREGAMENTO / TRANSIÇÃO / SUB-MENU VAZIO
    {
        DrawSprite(g_BackBuffer, g_UILayout->case4_bg_sprite, ...);
        
        // Sub-estados (param_1[10]): 8, 10, 12, 14
        // Apenas checkpoints de progresso, sem UI extra no switch.
        switch(ctx->sub_state) {
            case 8: CheckProgress(0x158); break;
            case 10: CheckProgress(0x159); break;
            case 12: CheckProgress(0x15A); break;
            case 14: 
                if (g_PhaseFlag == 'A') CheckProgress(0x15C); // 0x41 = 'A'
                else CheckProgress(0x15B); 
                break;
        }

        // Código Comum (Executado sempre no Case 4 após switch)
        DrawTitle(ctx->font_body, FMT_TITLE, ...);
        
        // Um único item dinâmico (Entry 0x10FB)
        AssetEntry* e = GetAssetEntry(0x10FB);
        if (e->type == 0) {
            bool is_sel = (e->subtype == 2);
            if (e->subtype == 1 || e->subtype == 2)
                DrawSprite(g_BackBuffer, g_SpecialSprites[e->subtype], e->x+vp_x_off, e->y+vp_y_off, 0x20);
            
            fmt = (e->subtype == 0) ? FMT_NORMAL : FMT_HILITE;
            if (e->subtype == 0) {
                if (g_Progress->progress_checkpoint < 0x15D) { CheckProgress(0x15C); fmt = FMT_NORMAL; }
                else fmt = FMT_NORMAL; // Ghidra: else pcVar18 = FMT_NORMAL (sem log)
            } else {
                if (g_Progress->progress_checkpoint < 0x15D) CheckProgress(0x15C);
                fmt = FMT_HILITE;
            }
            FormatString(&g_TextBuf_Case4, fmt, e->text_ptr);
            DrawTextCentered(g_FontEngine, ctx->font_item, &g_TextBuf_Case4, ...);
        }
        break;
    }

    // ---------------------------------------------------------
    case 5: // HUD IN-GAME (Timer/Score/Overlay)
    {
        if (ctx->active_sprite_id != 0) { // param_1[0]
            DrawSpriteEx(g_BackBuffer, ctx->active_sprite_id, NULL, 
                         g_UILayout->hud_x + vp_x_off, g_UILayout->hud_y + vp_y_off, 0x20);
            
            AssetEntry* e = GetAssetEntry(0x113A);
            if (e->type == 0) {
                bool is_sel = (e->subtype == 2);
                if (e->subtype == 1 || e->subtype == 2)
                    DrawSprite(g_BackBuffer, g_SpecialSprites[e->subtype], e->x+vp_x_off, e->y+vp_y_off, 0x20);
                
                fmt = (e->subtype == 0) ? FMT_NORMAL : FMT_HILITE;
                if (e->subtype == 0) {
                    if (g_Progress->progress_checkpoint < 0x177) { CheckProgress(0x176); fmt = FMT_NORMAL; }
                    else fmt = FMT_NORMAL;
                } else {
                    if (g_Progress->progress_checkpoint < 0x177) CheckProgress(0x176);
                    fmt = FMT_HILITE;
                }
                FormatString(&g_TextBuf_HUD, fmt, e->text_ptr);
                DrawTextCentered(g_FontEngine, ctx->font_item, &g_TextBuf_HUD, ...);
            }
        }
        break;
    }
    }
}

// Helpers Inferidos
void CheckProgress(int checkpoint) {
    if (g_Progress->progress_checkpoint < checkpoint)
        LogDebug(&g_LogBuffer, "E:\\WORK\\VSS\\APP\\BBB\\...\\API_Ba_...", 0x4A, 0xA412, checkpoint);
}

AssetEntry* GetAssetEntry(int offset) {
    return (AssetEntry*)(g_Assets->sprite_table_base + offset);
}

AssetEntry* NextEntry(AssetEntry* e) { return (AssetEntry*)((char*)e + 0x3F); } // Ghidra mostra 0x3F step
```