# Relatório de Análise: `FUN_0040aa30` (BBB 2002)

## 1. Identificação e Assinatura
| Item | Detalhe |
|------|---------|
| **Endereço** | `0x0040AA30` |
| **Tamanho** | 2547 bytes (`0x9F3`) |
| **Convenção** | `__thiscall` (MSVC `this` em `ECX`) |
| **Nome Provável** | `GameManager::ProcessInputAndUpdateState` (inferência) |
| **Retorno** | `uint` (código de estado/ação resultante em `this+0x3A0`) |

**Protótipo Reconstruído:**
```cpp
uint __thiscall GameManager::ProcessInputAndUpdateState(
    GameManager* this,
    const POINT* pMousePos,      // param_1: [x, y, ...]
    const InputEvent* pInput     // param_2: [vk_code, flags, ... + rects]
);
```

---

## 2. Parâmetros
| Reg/Stack | Nome | Tipo | Descrição |
|-----------|------|------|-----------|
| `ECX` | `this` | `GameManager*` | Contexto principal do jogo (estado, ponteiros para subsistemas). |
| `param_1` | `pMousePos` | `int* [8+]` | Posição do mouse (índice 0=x, 1=y). Índices 5, 7 usados para tipo de clique/estado. |
| `param_2` | `pInput` | `InputEvent*` | Evento de entrada bruto. `[0]=vk_code`, `[1]=flags (bitmask)`, `+0x3F..+0x4B`=rect de clipe opcional. |

---

## 3. Globais e Estruturas (Offsets)

### `GameManager` (`this`)
| Offset | Tipo | Nome Provável | Uso |
|--------|------|---------------|-----|
| `+0x008` | `void*` | `pGameCore` / `pScene` | Núcleo do jogo (estado 0x230, 0x234, array de botões em `-0x620`). |
| `+0x00C` | `void*` | `pUIManager` / `pMenuSys` | Sistema de menus/UI (estado 0x30, handlers 0x28/0x2C). |
| `+0x004` | `void*` | `pChatLog` / `pTextBox` | Usado em `FUN_004066e0` (case 0x27). |
| `+0x24` | `RECT` | `rcDefaultClip` | Área de clipe padrão do cursor. |
| `+0x3A0` | `uint[9]` | `stateBuffer` | **Zerado no início**. `[0]` = `resultState` (retorno). `[1]` = `cursorMode`? `[4]` = `actionType`. `[5]` = `tileX`? `[6]` = `tileY`? `[7]` = `selectedItemID`? `[8]` = `itemType`? |
| `+0x3A8` | `int` | `mouseX` | Cópia de `pMousePos[0]`. |
| `+0x3AC` | `int` | `mouseY` | Cópia de `pMousePos[1]`. |
| `+0x3B0` | `int` | `tileX` / `gridX` | Coordenada de tile/grid calculada. |
| `+0x3B4` | `int` | `tileY` / `gridY` | Coordenada de tile/grid calculada. |
| `+0x3B8` | `ushort` | `objID` / `itemID` | ID do objeto/item clicado (0x3BA = type/data). |
| `+0x3BC` | `int` | `lastVK` / `triggerID` | VK code ou ID de trigger processado. |
| `+0x3C0` | `ushort` | `btnIndex` / `slotIndex` | Índice do botão/slot na UI. |

### Globais (Endereços Fixos)
| Endereço | Nome Provável | Tipo | Descrição |
|----------|---------------|------|-----------|
| `DAT_00448FB4` | `g_DDState` / `g_RenderCtx` | `uint*` | Contexto DirectDraw. `[0xAE]=offsetX`, `[0xAF]=offsetY`. VTable em `[0]` (método `+0x30` = `SetClipper`/`Update`). |
| `DAT_004495C4` | `g_GameConfig` / `g_Globals` | `int*` | Array grande de config/estado global. Índices `200(0xC8)..203(0xCB)` = `savedClipRect`. |
| `DAT_004495C0` | `g_WindowRect` / `g_Viewport` | `short*` | Struct de retângulo da janela/viewport. `+0x25A`=maxX?, `+0x264`=left, `+0x266`=top, `+0x268`=width, `+0x26A`=height. |
| `DAT_00449590` | `g_MapData` / `g_Level` | `void*` | Passado para `FUN_0042AB60` (hit-test mapa). |
| `DAT_00449598` | `g_MapDims` / `g_GridSize` | `int*` | `+0x20014`=gridW, `+0x20018`=gridH (usados no case 3). |
| `DAT_0044958C` | `g_ResourceMgr` / `g_ObjFactory` | `int*` | `+0x40` = ponteiro para array de ponteiros de objetos (vtables). |
| `DAT_004495B0` | `g_SoundSys` / `g_Audio` | `void*` | Passado para `FUN_004035B0` (PlaySound). |
| `DAT_004495B4` | `g_PlayerData` / `g_Profile` | `int*` | Usado no case 0x27 (chat/log). `[4]` = contador/tamanho. |
| `DAT_00449218` | `g_GameStateFlag` | `int` | Flag global de estado (0 = normal, !=0 = bloqueado/cutscene). |
| `DAT_004491E4` | `g_MenuState` / `g_SubState` | `int` | Estado de sub-menu (setado em 3, 0x10, etc). |
| `DAT_004491E8` | `g_MenuParam` | `int` | Parâmetro extra do menu. |
| `DAT_004491DC` | `g_MaxQuickSlots` | `short` | Limite superior para slots rápidos (cases 0x47-0x51). |
| `DAT_004491CC` | `g_QuickSlotActive` | `char[13+]` | Array de flags de slot ativo (índice 1..12). |
| `DAT_00449224` | `g_ToggleState` | `int` | Toggle on/off (case 0x43). |
| `DAT_00444144` / `DAT_00444154` | `g_ButtonOffsetsX/Y` | `byte[]` | Tabelas de offset para botões (case `"`). |
| `DAT_00444244` | `s_E__WORK_VSS_APP_BBB_______API_Ba_` | `char*` | String de caminho/base (log/debug). |

---

## 4. Chamadas Importantes (Resolvidas)

| Endereço | Nome Provável | Assinatura (inferência) | Descrição |
|----------|---------------|-------------------------|-----------|
| `FUN_00409A60` | `GameCore_ResetSelection` | `void (void* pGameCore)` | Limpa seleção/estado ativo no core. |
| `FUN_004035B0` | `Sound_Play` | `void (void* pSound, int id, int vol)` | Toca efeito sonoro (ID `0x13`=click, `0x14`=select, `0x15`=error). |
| `FUN_0040CCB0` | `GameManager_UpdateCursor` | `void (GameManager* this)` | Atualiza cursor/sprite baseado em `tileX/Y` e `actionType`. |
| `FUN_0040CD10` | `Map_GetObjectAt` | `ushort (int layer, int wx, int wy)` | Hit-test no mapa (retorna ID do objeto). |
| `FUN_0042AB60` | `Map_HitTestRegion` | `int (void* pMap, int x, int y)` | Testa região/área no mapa (retorna regionID ou -1). |
| `FUN_00409CF0` | `GameCore_CheckBounds` | `int (void* pCore, int* pos)` | Verifica se mouse está dentro dos limites do jogo. |
| `FUN_00407260` | `UIManager_CheckBounds` | `int (void* pUI, int* pos)` | Verifica se mouse está sobre UI. |
| `FUN_00409060` | `GameCore_SendAction` | `void (void* pCore, int type, int id, int x, int y)` | Envia ação/comando para o core (type: 0=use, 1=attack, 2=move?). |
| `FUN_00404330` | `UI_CloseTopMenu` | `void ()` | Fecha menu/topmost UI. |
| `FUN_00404340` | `UI_OpenMenu` / `UI_Toggle` | `void ()` | Abre/alterna menu principal. |
| `FUN_00404370` | `UI_DisableInput` | `void ()` | Desabilita input (case 0x43 off). |
| `FUN_004043D0` | `UI_EnableInput` | `void ()` | Habilita input (case 0x43 on). |
| `FUN_00406E90` | `UIManager_SetMode` | `void (void* pUI, int mode)` | Muda modo do UI (0=normal, 5=build?). |
| `FUN_00406EF0` | `UIManager_Refresh` | `void (void* pUI)` | Atualiza/redesenha UI. |
| `FUN_00406F50` | `UIManager_HandleKey` | `void (int* pos, int vk)` | Processa tecla no UI. |
| `FUN_00407040` | `UIManager_HandleKeyEx` | `void (int* pos, int vk)` | Processa tecla estendida (0x40-0x42). |
| `FUN_004070E0` | `UIManager_SetTab` | `void (void* pUI, int tabIdx)` | Muda aba/painel (1,2,3,0). |
| `FUN_004066E0` | `ChatLog_AddLine` | `void (void* pChat, char* text, int len, int type)` | Adiciona linha no chat/log. |
| `FUN_00429E30` | `Resource_GetString` | `char* (void* pRes, char* base, ...)` | Busca string formatada nos recursos. |
| `FUN_0040FE30` | `Game_Save` / `Game_QuitPrompt` | `void ()` | Salva jogo ou prompt de saída (case 0x3B). |

---

## 5. Passo a Passo (Lógica Geral)

1.  **Inicialização**: Zera buffer de estado `this+0x3A0` (9 DWORDs). Copia coordenadas do mouse (`param_1[0], [1]`) para `this+0x3A8/AC`.
2.  **Flags de Entrada**:
    *   `local_4` = true se `param_1[5] == 1` (clique esquerdo?).
    *   `bVar5` = true se `param_1[5] == 1 || 2` (clique esquerdo ou direito).
    *   `bVar4` = true se `param_1[7] == 1 || 2` (modificador shift/ctrl? ou tipo de drag).
3.  **Clip Cursor**: Se `param_2[1] & 2`, chama `DD_Clipper` (vtable `+0x30`). Se `param_2[1] & 4`, salva rect atual em `g_GameConfig[200..203]`. Se `& 8`, usa rect de `param_2+0x3F`.
4.  **Early Exit (Estado 3)**: Se `param_1[7] == 3` (modo especial) E `pGameCore+0x230 != 0` -> Reseta core, toca som `0x14`, retorna estado atual (0).
5.  **Hit-Testing Principal (Determina `actionType` em `this+0x3A4`)**:
    *   **Caso A (Dentro da Janela/Jogo)**: Se mouse dentro de `g_WindowRect+0x25A` E `GameCore_CheckBounds` OK E `UIManager_CheckBounds` OK:
        *   Tenta `Map_GetObjectAt` (coords mundo = `g_DDState[AE/AF] + mouse`).
        *   Se achou objeto (`uVar8 != 0`): `actionType=4` (Interagir Objeto), salva `objID` e `objType` (via factory `g_ResourceMgr`).
        *   Se não achou: `actionType=0` (Andar/Livre).
    *   **Caso B (Fora da Janela / UI)**: Chama `Map_HitTestRegion`.
        *   Se `-1` (vazio): Verifica se mouse dentro de rect `g_WindowRect+0x264..26A`. Se sim -> `actionType=3` (Borda/Scroll?), senão `actionType=1` (Fora/Inválido).
        *   Se `>=0` (região válida): `actionType=2` (Região/Edifício), salva `regionID` em `this+0x3BC`.
6.  **Dispatch por `actionType` (`this+0x3A4`)**:
    *   **0 (Andar) / 3 (Borda) / 4 (Objeto)**: Se `g_GameStateFlag==0` E `pGameCore+0x230==0` (jogo rodando normal):
        *   Calcula `tileX/Y` (div por 0x30/0x18 para tipo 0/4; escala para mapa no tipo 3).
        *   Chama `GameManager_UpdateCursor`.
        *   **Tipo 4 Extra**: Se `local_4` (clique esquerdo), envia ação para core (`GameCore_SendAction` type 0 ou 1), toca som `0x14`.
    *   **1 (Inválido) / Default**: Se flag `param_2[1] & 1` == 0 -> sai.
    *   **2 (Região/Edifício)**: Processa VK Codes (`param_2[0]`) - **Grande Switch**.
7.  **Processamento de Teclas (VK Codes) - `actionType == 2`**:
    *   **Navigation (0x25-0x26 Left/Right, 0x28 Down)**: Fecha menus, muda modo UI (Build=5), reseta core, som `0x14`.
    *   **0x27 (Enter/Esc?)**: Toggle chat/log. Se `g_GameStateFlag==0`: fecha menu, reseta core, som `0x15`. Senão: abre menu, pega string de recurso (`Resource_GetString`), adiciona ao chat (`ChatLog_AddLine`), som `0x15`.
    *   **0x29-0x34 (Teclas 1-9 / F1-F10 / Slots)**: Lê array de botões em `pGameCore -0x620 + vk*0x28`.
        *   Se `char == 0x13` (Action Button): Se `pGameCore+0x234==0` -> reseta, envia ação tipo 1 (attack?), seta `actionType=2`, `resultState=0`, `triggerID=vk`. Senão -> `actionType=2`, `resultState=4`, copia dados do botão (index, objID, type).
        *   Se `char == '"' (0x22)` (Skill/Spell?): `actionType=2`, `resultState=4`, pega offsets de `g_ButtonOffsetsX/Y`.
        *   Default: `actionType=2`, `resultState=4`, copia dados genéricos.
        *   Som `0x14`.
    *   **0x35-0x37 (Abas UI 1-3)**: `UIManager_SetTab(1/2/3)`.
    *   **0x38, 0x3A, 0x3C, 0x46 (Menus)**: `UI_OpenMenu`, `UIManager_Refresh`.
    *   **0x39 (Key '9'?)**: `g_MenuState=3`, `UIManager_Refresh`.
    *   **0x3B (Key ';'?)**: `UIManager_Refresh`, `Game_Save`, `g_MenuState=0x10`.
    *   **0x3D, 0x3E, 0x3F ([, ], '?)**: Toca som `0x13`, `UIManager_HandleKey`, **Retorna Imediato**.
    *   **0x40, 0x41, 0x42 (@, A, B?)**: Toca som `0x13`, `UIManager_HandleKeyEx`, **Retorna Imediato**.
    *   **0x43 (C - Toggle)**: Inverte `g_ToggleState`. Chama `UI_DisableInput` ou `UI_EnableInput`.
    *   **0x44 (D)**: `UIManager_SetTab(0)`.
    *   **0x45 (E - Inventário/Itens?)**: `UIManager_Refresh`, Som `0x13`, `g_MenuState = pUI+0x28`, `g_MenuParam = pUI+0x2C`. Loop `i=1..12`: se `g_QuickSlotActive[i]`, pega objeto do factory `g_ResourceMgr[i]`, chama vtable `+4` (SetData?), `+8` (SetCount?), `+0x24` (Update?). **Retorna Imediato**.
    *   **0x47-0x51 (G-K / Slots Rápidos 1-11)**: Se `g_GameStateFlag==0`: Calcula índice `uVar13 = (g_MaxQuickSlots < vk-0x45) + vk-0x46`. Se slot ativo (`g_QuickSlotActive[uVar13]`): `actionType=2`, `resultState=3`, `triggerID=vk`, `objID=uVar13`, `objType` via factory. Reseta core. Som `0x14`.
8.  **Finalização**: Se passou pelo switch de VK e setou `iVar12` (som ID), toca som `FUN_004035B0(g_Sound, iVar12, 100)`.
9.  **Retorno**: `return this+0x3A0[0]` (`resultState`).

---

## 6. Pseudocódigo Limpo (C++ Estilizado)

```cpp
// Inferências de tipos e nomes marcadas com (inferência)

enum ActionType : uint32_t {
    ACT_NONE       = 0, // Andar / Livre
    ACT_INVALID    = 1, // Fora da área / Inválido
    ACT_REGION     = 2, // Região / Edifício / UI Ativa (Processa VK)
    ACT_BORDER     = 3, // Borda da tela / Scroll
    ACT_OBJECT     = 4  // Sobre objeto interativo
};

enum ResultState : uint32_t {
    RES_IDLE       = 0,
    RES_WALK       = 1, // Usado no case 1/fallthrough
    RES_USE_OBJ    = 2, // Case 4 com clique
    RES_UI_ACTION  = 3, // Quick slots / Case 2 result 3
    RES_BUTTON_ACT = 4  // Botão de ação pressionado (Case 2 result 4)
};

enum VK_Codes : int {
    VK_LEFT   = 0x25, VK_RIGHT = 0x26, VK_DOWN  = 0x28, VK_ENTER = 0x27, // Mapeamento inferido
    VK_1      = 0x29, VK_9     = 0x31, // Range 0x29-0x34
    VK_TAB1   = 0x35, VK_TAB2  = 0x36, VK_TAB3  = 0x37,
    VK_MENU1  = 0x38, VK_MENU2 = 0x3A, VK_MENU3 = 0x3C, VK_MENU4 = 0x46,
    VK_SPEC9  = 0x39, VK_SAVE  = 0x3B,
    VK_BRACK1 = 0x3D, VK_BRACK2 = 0x3E, VK_QUOTE = 0x3F,
    VK_AT     = 0x40, VK_A      = 0x41, VK_B     = 0x42,
    VK_C      = 0x43, VK_D      = 0x44, VK_E     = 0x45,
    VK_G      = 0x47, // ... até 0x51 (Quick Slots 1-11)
};

struct GameManager {
    // ... offsets conhecidos ...
    void*       pGameCore;        // +0x08
    void*       pUIManager;       // +0x0C
    void*       pChatLog;         // +0x04
    RECT        rcDefaultClip;    // +0x24
    uint32_t    stateBuffer[9];   // +0x3A0
    int         mouseX;           // +0x3A8
    int         mouseY;           // +0x3AC
    int         tileX;            // +0x3B0
    int         tileY;            // +0x3B4
    uint16_t    objID;            // +0x3B8
    uint16_t    objType;          // +0x3BA
    int         triggerID;        // +0x3BC (VK ou RegionID)
    uint16_t    btnIndex;         // +0x3C0
};

uint32_t __thiscall GameManager::ProcessInputAndUpdateState(const POINT* pMousePos, const InputEvent* pInput)
{
    // 1. Init State Buffer
    memset(stateBuffer, 0, sizeof(stateBuffer)); // +0x3A0
    mouseX = pMousePos->x;
    mouseY = pMousePos->y;

    // 2. Input Flags
    bool bLeftClick   = (pMousePos[5] == 1);           // inferência: índice 5 = button
    bool bLeftOrRight = bLeftClick || (pMousePos[5] == 2);
    bool bModKey      = (pMousePos[7] == 1) || (pMousePos[7] == 2); // inferência: índice 7 = modifier/drag type

    // 3. Cursor Clipping
    if (pInput->flags & 2) {
        g_DDState->vtable->SetClipper( // DAT_00448FB4[0] + 0x30
            pInput->clipRect1, pInput->clipRect2, 
            pInput->clipRect3, pInput->clipRect4
        );
    }
    if (pInput->flags & 4) {
        if (ClipCursor(&rcDefaultClip)) {
            g_GameConfig[200] = rcDefaultClip.left;   // +0xC8
            g_GameConfig[201] = rcDefaultClip.top;    // +0xC9
            g_GameConfig[202] = rcDefaultClip.right;  // +0xCA
            g_GameConfig[203] = rcDefaultClip.bottom; // +0xCB
        }
    } else if (pInput->flags & 8) {
        RECT* pCustomClip = (RECT*)((uintptr_t)pInput + 0x3F);
        if (ClipCursor(pCustomClip)) {
            g_GameConfig[200] = pCustomClip->left;
            g_GameConfig[201] = pCustomClip->top;
            g_GameConfig[202] = pCustomClip->right;
            g_GameConfig[203] = pCustomClip->bottom;
        }
    }

    // 4. Special Mode Exit (param_1[7] == 3)
    if (pMousePos[7] == 3 && pGameCore->activeModalState != 0) { // +0x230
        GameCore_ResetSelection(pGameCore); // FUN_00409A60
        Sound_Play(g_SoundSys, SND_SELECT, 100); // 0x14
        return stateBuffer[0]; // 0
    }

    // 5. Main Hit Testing -> Determina actionType (stateBuffer[1] / +0x3A4)
    ActionType actionType = ACT_INVALID;

    // Verifica se dentro da área de jogo principal (g_WindowRect+0x25A = maxX?)
    if (pMousePos->x < g_WindowRect->maxX && 
        GameCore_CheckBounds(pGameCore, pMousePos) == 0 && 
        UIManager_CheckBounds(pUIManager, pMousePos) == 0) 
    {
        // Coordenadas de mundo (scroll offset + mouse)
        int worldX = g_DDState[0xAE] + pMousePos->x;
        int worldY = g_DDState[0xAF] + pMousePos->y;

        uint16_t objID = Map_GetObjectAt(0, worldX, worldY); // FUN_0040CD10
        if (objID == 0) {
            actionType = ACT_NONE; // 0
        } else {
            actionType = ACT_OBJECT; // 4
            stateBuffer[1] = 4; // +0x3A4
            objID = objID;      // +0x3B8
            // Pega tipo do objeto via Factory (g_ResourceMgr + 0x40 -> array de vtables)
            objType = *(uint16_t*)(*(int*)(*(int*)(g_ResourceMgr + 0x40) + objID * 4) + 8); // +0x3BA
        }
    } else {
        // Fora da área principal ou sobre UI
        int regionID = Map_HitTestRegion(g_MapData, pMousePos->x, pMousePos->y); // FUN_0042AB60
        if (regionID == -1) {
            // Verifica se está na borda da janela (scroll area)
            if (pMousePos->x >= g_WindowRect->left && pMousePos->x < g_WindowRect->left + g_WindowRect->width &&
                pMousePos->y >= g_WindowRect->top  && pMousePos->y < g_WindowRect->top  + g_WindowRect->height) {
                actionType = ACT_BORDER; // 3
            } else {
                actionType = ACT_INVALID; // 1
            }
        } else {
            actionType = ACT_REGION; // 2
            stateBuffer[1] = 2;
            triggerID = regionID; // +0x3BC
        }
    }
    stateBuffer[1] = actionType; // Salva actionType

    // 6. Dispatch por ActionType
    uint32_t uVar10 = actionType;

    // Casos que levam a UI/Key Handling (ACT_REGION) ou Early Returns
    if ( ((uVar10 == ACT_REGION) || ((pInput->flags & 1) == 0)) && (uVar10 > ACT_OBJECT) ) {
        // Fallthrough para switchD_0040acd7_caseD_1 (Return)
        goto RETURN_STATE;
    }

    switch (uVar10) {
        case ACT_NONE: // 0
        case ACT_BORDER: // 3
            if (g_GameStateFlag == 0 && pGameCore->activeModalState == 0) { // +0x230
                ResultState res = (bLeftOrRight || bModKey) ? RES_USE_OBJ : RES_IDLE; // 2 : 0
                stateBuffer[0] = res;
                
                if (uVar10 == ACT_NONE) {
                    tileX = (g_DDState[0xAE] + pMousePos->x) / 0x30; // Tile 48px
                    tileY = (g_DDState[0xAF] + pMousePos->y) / 0x18; // Tile 24px
                } else { // ACT_BORDER (3)
                    // Escala para coordenadas de grid do mapa
                    tileX = ((pMousePos->x - g_WindowRect->left) * (g_MapDims->gridW - 1)) / (g_WindowRect->width - 1);
                    tileY = ((pMousePos->y - g_WindowRect->top)  * (g_MapDims->gridH - 1)) / (g_WindowRect->height - 1);
                }
                GameManager_UpdateCursor(this); // FUN_0040CCB0
                return stateBuffer[0];
            }
            break; // Vai para Key Handling se jogo pausado/modal

        case ACT_INVALID: // 1
            break; // Vai para Key Handling (fallthrough intencional no original)

        case ACT_OBJECT: // 4
            if (g_GameStateFlag != 0) break; // Bloqueado
            if (pGameCore->activeModalState == 0) {
                ResultState res = bModKey ? RES_USE_OBJ : RES_IDLE; // 2 : 0 ( -(uint)bVar4 & 2 )
                stateBuffer[0] = res;
                tileX = (g_DDState[0xAE] + pMousePos->x) / 0x30;
                tileY = (g_DDState[0xAF] + pMousePos->y) / 0x18;
                GameManager_UpdateCursor(this);
            }
            // Se clique esquerdo (local_4), executa ação no objeto
            if (bLeftClick) {
                if (objID == 0 || objID > 12) { // Limite inferido 0xC
                    GameCore_SendAction(pGameCore, 2, objID, pMousePos->x, pMousePos->y); // Type 2?
                } else {
                    GameCore_SendAction(pGameCore, 0, objID, pMousePos->x, pMousePos->y); // Type 0?
                }
                Sound_Play(g_SoundSys, SND_SELECT, 100); // 0x14
            }
            goto RETURN_STATE; // Original pula para fim após som

        case ACT_REGION: // 2
            // Processamento de Teclas (VK) - Grande Switch
            return HandleRegionKeys(pInput->vkCode); // Função auxiliar abaixo
    }

    // 7. Key Handling Comum (para ACT_REGION, ACT_INVALID, ACT_NONE/BORDER se bloqueado)
    // O original faz um switch(pInput->vkCode) aqui se não retornou acima.
    // Para brevidade, a lógica detalhada está em HandleRegionKeys conceitualmente.
    // O fluxo original cai no switch(iVar12) logo após o switch(uVar10) default/break.

    // ... (Código do grande switch de VKs movido para baixo) ...

RETURN_STATE:
    return stateBuffer[0];
}

// --- Auxiliar para o Grande Switch de VKs (actionType == ACT_REGION ou fallback) ---
uint32_t GameManager::HandleRegionKeys(int vkCode) {
    int soundId = -1;

    switch (vkCode) {
        case VK_LEFT:  // 0x25
        case VK_RIGHT: // 0x26
            if (pUIManager->activeModal != 0) break; // +0x30
            UI_CloseTopMenu(); // FUN_00404330
            UIManager_SetMode(pUIManager, 5); // Build Mode? // FUN_00406E90
            // Fallthrough para VK_DOWN
        case VK_DOWN:  // 0x28
            GameCore_ResetSelection(pGameCore);
            soundId = SND_SELECT; // 0x14
            stateBuffer[0] = RES_IDLE;
            break;

        case VK_ENTER: // 0x27
            UI_CloseTopMenu();
            if (g_GameStateFlag == 0) {
                GameCore_ResetSelection(pGameCore);
                soundId = SND_ERROR; // 0x15
            } else {
                UI_OpenMenu(); // FUN_00404340
                char* msg;
                if (g_PlayerData[4] < 0x139) {
                    msg = Resource_GetString(&g_ResourceMgr, g_BasePath, 0x4A, 0xA412, 0x138); // FUN_00429E30
                } else {
                    msg = *(char**)(*g_PlayerData + 0x9C0);
                }
                ChatLog_AddLine(pChatLog, msg, -1, 1); // FUN_004066E0
                soundId = SND_ERROR; // 0x15
            }
            break;

        case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D:
        case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32:
        case 0x33: case 0x34: // Teclas 1-0 / F1-F10 / Action Bar
        {
            // Array de botões em pGameCore -0x620 + vk*0x28 (inferência struct ButtonDef)
            char btnType = *(char*)((uintptr_t)pGameCore - 0x620 + vkCode * 0x28);
            
            stateBuffer[1] = ACT_REGION; // 2
            triggerID = vkCode;          // +0x3BC

            if (btnType == 0x13) { // Botão de Ação Padrão
                if (pGameCore->field_234 == 0) { // +0x234
                    GameCore_ResetSelection(pGameCore);
                    GameCore_SendAction(pGameCore, 1, 0, -1, -1); // Attack/Use?
                    stateBuffer[0] = RES_IDLE; // 0
                    stateBuffer[1] = ACT_REGION; // 2
                } else {
                    stateBuffer[0] = RES_BUTTON_ACT; // 4
                    btnIndex = *(uint16_t*)((uintptr_t)pGameCore - 0x620 + vkCode * 0x28); // +0x3C0
                    objID    = *(uint16_t*)((uintptr_t)pGameCore + 0x22C);               // +0x3B8
                    objType  = *(uint16_t*)((uintptr_t)pGameCore - 0x5FE + vkCode * 0x28); // +0x3BA
                }
                soundId = SND_SELECT; // 0x14
            }
            else if (btnType == '"') { // 0x22 - Skill/Spell?
                stateBuffer[0] = RES_BUTTON_ACT; // 4
                btnIndex = *(uint16_t*)((uintptr_t)pGameCore - 0x620 + vkCode * 0x28);
                objID    = *(uint16_t*)((uintptr_t)pGameCore + 0x22C);
                // Tipo via factory
                objType = *(uint16_t*)(*(int*)(*(int*)(g_ResourceMgr + 0x40) + objID * 4) + 8);
                // Offsets de alvo?
                tileX = g_ButtonOffsetsX[ *(uint16_t*)((uintptr_t)pGameCore - 0x5FE + vkCode * 0x28) ];
                tileY = g_ButtonOffsetsY[ *(uint16_t*)((uintptr_t)pGameCore - 0x5FE + vkCode * 0x28) ];
                soundId = SND_SELECT;
            }
            else { // Genérico
                stateBuffer[0] = RES_BUTTON_ACT; // 4
                btnIndex = *(uint16_t*)((uintptr_t)pGameCore - 0x620 + vkCode * 0x28);
                objID    = *(uint16_t*)((uintptr_t)pGameCore + 0x22C);
                objType  = *(uint16_t*)(*(int*)(*(int*)(g_ResourceMgr + 0x40) + objID * 4) + 8);
                soundId = SND_SELECT;
            }
            GameCore_ResetSelection(pGameCore);
            break;
        }

        case VK_TAB1: UIManager_SetTab(pUIManager, 1); break; // 0x35
        case VK_TAB2: UIManager_SetTab(pUIManager, 2); break; // 0x36
        case VK_TAB3: UIManager_SetTab(pUIManager, 3); break; // 0x37

        case 0x38: case 0x3A: case 0x3C: case 0x46: // Menus diversos
            UI_OpenMenu();
            UIManager_Refresh(pUIManager);
            break;

        case 0x39: // Tecla 9 especial?
            g_MenuState = 3;
            UIManager_Refresh(pUIManager);
            break;

        case 0x3B: // Save/Quit
            UIManager_Refresh(pUIManager);
            Game_Save(); // FUN_0040FE30
            g_MenuState = 0x10;
            break;

        case 0x3D: case 0x3E: // [ ]
            Sound_Play(g_SoundSys, SND_CLICK, 100); // 0x13
        case 0x3F: // '
            UIManager_HandleKey(pMousePos, vkCode); // FUN_00406F50
            return stateBuffer[0]; // Return Imediato

        case 0x40: case 0x41: // @ A
            Sound_Play(g_SoundSys, SND_CLICK, 100); // 0x13
        case 0x42: // B
            UIManager_HandleKeyEx(pMousePos, vkCode); // FUN_00407040
            return stateBuffer[0]; // Return Imediato

        case 0x43: // C - Toggle
            g_ToggleState = 1 - g_ToggleState;
            if (g_ToggleState == 0) UI_DisableInput(); else UI_EnableInput();
            break;

        case 0x44: // D
            UIManager_SetTab(pUIManager, 0);
            break;

        case 0x45: // E - Inventory/Items
            UIManager_Refresh(pUIManager);
            Sound_Play(g_SoundSys, SND_CLICK, 100); // 0x13
            g_MenuState = pUIManager->field_28; // +0x28
            g_MenuParam = pUIManager->field_2C; // +0x2C
            for (int i = 1; i < 13; i++) {
                if (g_QuickSlotActive[i]) {
                    void* pObj = *(void**)(*(int*)(g_ResourceMgr + 0x40) + i * 4);
                    // VTable calls: +4, +8, +0x24
                    (*(void(**)(int*, int))(*(int*)pObj + 4))(&pMousePos, 1); // SetPos?
                    (*(void(**)(uint32_t*, int))(*(int*)pObj + 8))(&stateBuffer[0], 1); // SetCount?
                    (*(void(**)(void))(*(int*)pObj + 0x24))(); // Update/Render?
                }
            }
            return stateBuffer[0]; // Return Imediato

        case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B:
        case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50:
        case 0x51: // G-K (Quick Slots 1-11)
            if (g_GameStateFlag != 0) break;
            // Índice relativo ao limite g_MaxQuickSlots
            uint16_t slotIdx = (vkCode - 0x46) + ( (g_MaxQuickSlots < (vkCode - 0x45)) ? 1 : 0 ); // Lógica inferida do assembly
            if (g_QuickSlotActive[slotIdx]) {
                stateBuffer[1] = ACT_REGION; // 2
                stateBuffer[0] = RES_UI_ACTION; // 3
                triggerID = vkCode;
                objID = slotIdx; // +0x3B8
                objType = *(uint16_t*)(*(int*)(*(int*)(g_ResourceMgr + 0x40) + slotIdx * 4) + 8); // +0x3BA
                GameCore_ResetSelection(pGameCore);
                soundId = SND_SELECT; // 0x14
            }
            break;
    }

    if (soundId != -1) {
        Sound_Play(g_SoundSys, soundId, 100);
    }
    return stateBuffer[0];
}
```