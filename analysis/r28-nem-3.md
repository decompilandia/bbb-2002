# Relatório de Análise: Implementação Jogável - BBB 2002 (Módulo `src/`)

## 1. Visão Geral do Módulo
O código analisado representa o **núcleo do sistema de menus/UI** (provavelmente `menu.cpp` ou `ui_menu.cpp`). As funções expõem a lógica de navegação, renderização de painéis, processamento de entrada e atualização de estado de campos/campos de seleção. A arquitetura sugere um **sistema de menus baseado em objetos** (ponteiro `this` implícito em `ECX`/`EDX`) com despacho de comandos via tabela de funções virtuais.

## 2. Mapeamento de Funções Analisadas

| Endereço | Nome Atribuído | Assinatura Inferida | Responsabilidade Principal |
| :--- | :--- | :--- | :--- |
| `0x00417160` | `Menu_SetField` | `void __thiscall(Menu*, int delta, uint field_idx)` | Incrementa valor de campo numérico no objeto menu. |
| `0x00417190` | `Menu_UpdateField` | `int __cdecl(uint field_idx)` | Calcula valor composto de campo (base + multiplicadores + flags). |
| `0x00417220` | `Menu_MainLoop` | `void* __thiscall(Menu*, ushort, short, short)` | Loop principal / Construtor de estado do menu. |
| `0x004194c0` | `Menu_RenderPanel` | `uint __fastcall(Menu* this)` | Renderização do painel ativo; chama `Menu_ProcessCommand`. |
| `0x00419870` | `Menu_HandleInput` | `void __fastcall(Menu* this)` | Captura e pré-processamento de entrada (teclado/joystick). |
| `0x00419920` | `Menu_GetFlag` | `void __fastcall(int* this)` | Consulta/Reseta flags de estado interno (vtable calls + `FUN_00424cf0`). |
| `0x00419950` | `Menu_UpdateSelection` | `void __fastcall(Menu* this)` | Atualiza índice de seleção/highlight baseado em input/flags. |
| `0x00419cf0` | `Menu_ProcessCommand` | *(Referenciado)* | Despachante de comandos de UI (ex: confirmar, cancelar, navegar). |

---

## 3. Análise Detalhada por Função

### 3.1 `Menu_SetField` (0x00417160)
```c
void __thiscall Menu_SetField(void *this, int param_1, unsigned int param_2) {
  *(int *)((char *)this + (param_2 & 0xffff) * 4 + 0xfc) += param_1;
}
```
*   **Estrutura de Dados:** O objeto `Menu` possui um **array de inteiros (campos) começando no offset `0xFC`**.
*   **Indexação:** `param_2` (índice do campo) é mascarado com `0xFFFF` e escalado por 4 (tamanho de `int`).
*   **Operação:** Acumulativa (`+=`). Usada para contadores, timers ou valores de configuração (volume, dificuldade).
*   **O que falta:** Verificação de limites (clamping), callbacks de mudança (`onChange`), persistência (save config).

### 3.2 `Menu_UpdateField` (0x00417190)
```c
int Menu_UpdateField(unsigned int param_1) {
  int iVar1 = *(int *)(*DAT_004495c0 + 0x4d4); // Global: Multiplicador Base A
  int iVar2 = *(int *)(*DAT_004495c0 + 0x4d8); // Global: Multiplicador Base B
  int iVar3 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4) + 4); // Ponteiro encadeado -> Offset 0x550 (Flag/Modificador)
  unsigned int uVar4 = FUN_004378e0(DAT_004495ac, 0x65); // Chamada externa (RNG? Timer? Input?)
  longlong lVar5 = __ftol(); // Conversão float->int (resultado de FUN_004378e0?)
  return uVar4 * iVar2 + (int)lVar5 + (unsigned int)*(unsigned char *)(iVar3 + 0x550) * iVar1 * 0x14;
}
```
*   **Fórmula:** `Resultado = (RNG_Val * Mult_B) + Float_Val + (Flag_Byte_0x550 * Mult_A * 20)`.
*   **Dependências Críticas (Globals):**
    *   `DAT_004495c0`: Ponteiro para struct de configuração global (offsets `0x4D4`, `0x4D8`).
    *   `DAT_0044958c`: Ponteiro para **Manager de Cenas/Contexto** (offset `0x40` -> Array de ponteiros indexado por `param_1` -> Offset `+4` -> Objeto Entidade -> Offset `0x550`).
    *   `DAT_004495ac`: Contexto passado para `FUN_004378e0`.
*   **O que falta:** Definição das structs globais (`GlobalConfig`, `SceneContext`, `Entity`). Implementação de `FUN_004378e0` (provavelmente `GetRandomValue` ou `GetInputDelta`).

### 3.3 `Menu_MainLoop` (0x00417220)
*   **Status:** Corpo omitido ("unchanged constructor/body").
*   **Inferecia:** Ponto de entrada do estado do menu. Recebe parâmetros de inicialização (`ushort`, `short`, `short` -> possivelmente `menu_id`, `x`, `y` ou `player_id`, `slot`, `difficulty`).
*   **O que falta:** Corpo completo da função. Implementação do `switch`/`state machine` principal (Init -> Update -> Render -> Exit).

### 3.4 `Menu_RenderPanel` (0x004194c0)
*   **Chamada Crítica:** `Menu_ProcessCommand` (antigo `FUN_00419cf0`).
*   **Fluxo:** Provavelmente itera lista de itens visíveis -> Chama `Menu_DrawItem` (ausente) -> Processa comando ativo.
*   **O que falta:** Código de renderização (chamadas DirectDraw/D3D/Software blit), lógica de layout (`Menu_LayoutItems` ausente), clipping/scroll.

### 3.5 `Menu_HandleInput` (0x00419870)
*   **Status:** Corpo preservado mas não listado.
*   **O que falta:** Mapeamento de `DIK_*` / `XINPUT` para ações de menu (`UP`, `DOWN`, `CONFIRM`, `CANCEL`). Debounce/Repeat delay. Integração com `Menu_UpdateSelection`.

### 3.6 `Menu_GetFlag` (0x00419920)
```c
void __fastcall Menu_GetFlag(int *param_1) {
  param_1[0x88] = 0; // Reset flag no offset 0x220 (0x88 * 4)
  (**(void (__thiscall **)(int *, int))(param_1))(1); // VTable[1] - Virtual Method
  (**(void (__thiscall **)(int *, int))(param_1))(2); // VTable[2] - Virtual Method
  FUN_00424cf0(param_1, extraout_EDX); // Função externa de verificação/atualização de flags
}
```
*   **Arquitetura:** Confirma **Polimorfismo (VTable)**. `param_1` é `this`.
*   **Offset `0x220`**: Flag de estado "sujo" ou "requer atualização".
*   **VTable[1], VTable[2]**: Provavelmente `OnEnter()` / `OnExit()` ou `UpdateLogic()` / `Render()`.
*   **O que falta:** Definição da `VTable` base (`IMenuState` ou `CMenuBase`). Implementação de `FUN_00424cf0` (provavelmente `Menu_RefreshFlags` ou `Script_CheckConditions`).

### 3.7 `Menu_UpdateSelection` (0x00419950)
*   **Status:** Parcial.
*   **Dependência:** Provavelmente lê estado de `Menu_HandleInput` (variáveis globais ou membro `m_lastInput`) e atualiza `m_selectedIndex`.
*   **O que falta:** Lógica de *wrap-around*, navegação em grade (grid vs lista), sons de navegação (`SND_PlayMenuMove`), validação de item habilitado.

---

## 4. Dependências Externas Não Resolvidas (Imports Necessários)

| Símbolo / Endereço | Nome Provável | Módulo Alvo | Prioridade |
| :--- | :--- | :--- | :--- |
| `DAT_004495c0` | `g_pGameConfig` / `g_GlobalSettings` | `globals.cpp` | **Crítica** |
| `DAT_0044958c` | `g_pSceneManager` / `g_pCurrentContext` | `scene.cpp` | **Crítica** |
| `DAT_004495ac` | `g_pRNGContext` / `g_pInputSystem` | `system.cpp` | **Crítica** |
| `FUN_004378e0` | `Sys_GetRandom` / `Input_GetDelta` | `system.cpp` | **Crítica** |
| `FUN_00424cf0` | `Menu_RefreshFlags` / `Script_EvalCondition` | `menu.cpp` / `script.cpp` | **Alta** |
| `Menu_ProcessCommand` (0x00419cf0) | `Menu_DispatchCommand` | `menu.cpp` | **Alta** |
| `Menu_DrawItem`, `Menu_DrawItemAlt`, `Menu_LayoutItems`, `Menu_ResetCounter` | Funções de Render/Layout | `menu_render.cpp` | **Alta** |
| `SND_PlayMenuMove`, `SND_PlayMenuSelect` | Audio | `audio.cpp` | Média |

---

## 5. Estrutura de Dados Inferida (Structs)

```c
// Tamanho estimado > 0x224 bytes
struct CMenu {
    // ... vtable ptr (offset 0)
    // ... outros membros (0x4 - 0xFB)
    
    int m_fields[COUNT];      // Offset 0xFC - Array de campos editáveis (Menu_SetField)
    // ... gap ...
    
    int m_flagDirty;          // Offset 0x220 (index 0x88) - Menu_GetFlag
    
    // Provavelmente presentes (inferência):
    int m_selectedIndex;      
    short m_posX, m_posY;     
    unsigned short m_menuID;  
    // ... ponteiros para itens/fonte/texturas ...
};

// Global Config (DAT_004495c0)
struct GlobalConfig {
    // ...
    int fieldMult_A;  // Offset 0x4D4
    int fieldMult_B;  // Offset 0x4D8
    // ...
};

// Entity/Item Context (Deref chain em Menu_UpdateField)
struct MenuItemContext {
    // ...
    unsigned char modifierFlag; // Offset 0x550
    // ...
};
```

---

## 6. Pseudocódigo C Unificado (Playable Stub)

Arquivo alvo: `src/menu/menu_core.c` (ou `.cpp`)

```c
#include "menu.h"       // Definições de CMenu, CMenuItem, Enums
#include "globals.h"    // g_pGameConfig, g_pSceneManager, g_pInput
#include "renderer.h"   // Rdr_DrawSprite, Rdr_DrawText
#include "audio.h"      // Snd_Play
#include "script.h"     // Scr_EvalCondition

// -----------------------------------------------------------------------------
// Globals (Externs resolvidos do .bss/.data)
// -----------------------------------------------------------------------------
extern GlobalConfig*    g_pGameConfig;      // 0x004495c0
extern SceneManager*    g_pSceneManager;    // 0x0044958c
extern SystemContext*   g_pSystemContext;   // 0x004495ac

// -----------------------------------------------------------------------------
// Implementação Core
// -----------------------------------------------------------------------------

// 0x00417160
void Menu_SetField(CMenu* this, int delta, uint fieldIndex) {
    if (fieldIndex < MAX_MENU_FIELDS) {
        this->m_fields[fieldIndex] += delta;
        // TODO: Clamping (Min/Max por campo), Callback OnChange
    }
}

// 0x00417190
int Menu_UpdateField(uint fieldIndex) {
    // Acesso seguro aos globals
    int multA = g_pGameConfig->fieldMult_A;  // 0x4D4
    int multB = g_pGameConfig->fieldMult_B;  // 0x4D8
    
    // Cadeia de ponteiros: SceneManager -> Array[fieldIndex] -> Entity -> Flag
    // Inferência: g_pSceneManager->activeEntities[fieldIndex]->modifier
    MenuItemContext* pItemCtx = g_pSceneManager->GetItemContext(fieldIndex); 
    byte modifier = (pItemCtx) ? pItemCtx->modifierFlag : 0; // Offset 0x550
    
    // FUN_004378e0 -> Sys_GetRandomFloat() ou Input_GetAnalogValue()
    float fVal = Sys_GetRandomFloat(g_pSystemContext, 0x65); // 0x65 = 'e' ? Seed/Type?
    int iVal = (int)fVal; // __ftol
    
    unsigned int rngVal = (unsigned int)fVal; // uVar4 usage suggests integer part used too
    
    // Fórmula original: uVar4 * iVar2 + iVal + modifier * iVar1 * 20
    return (rngVal * multB) + iVal + (modifier * multA * 20);
}

// 0x00417220
CMenu* Menu_MainLoop(CMenu* this, ushort menuId, short param2, short param3) {
    // Construtor / Inicialização de Estado
    this->vtable = &g_MenuVTable; // Setup polimorfismo
    this->m_menuID = menuId;
    this->m_posX = param2;
    this->m_posY = param3;
    this->m_selectedIndex = 0;
    memset(this->m_fields, 0, sizeof(this->m_fields));
    
    // Load Layout (Menu_LayoutItems ausente)
    Menu_LayoutItems(this, menuId); 
    
    // Loop Principal (Simplificado para stub jogável)
    bool running = true;
    while (running) {
        Menu_HandleInput(this);
        Menu_UpdateSelection(this);
        
        // Update Logic (Polimórfico via VTable[1]?)
        if (this->vtable->Update) this->vtable->Update(this);
        
        Menu_RenderPanel(this);
        
        // Check Exit Condition (VTable[2] ou flag)
        if (this->m_flagDirty & FLAG_EXIT) running = false;
        
        Sys_Yield(); // Frame cap
    }
    
    return this;
}

// 0x004194c0
uint Menu_RenderPanel(CMenu* this) {
    // Background
    Rdr_DrawPanelBackground(this->m_posX, this->m_posY, this->m_width, this->m_height);
    
    // Items
    for (int i = 0; i < this->m_itemCount; i++) {
        CMenuItem* item = &this->m_items[i];
        bool isSelected = (i == this->m_selectedIndex);
        
        // Menu_DrawItem / Menu_DrawItemAlt ausentes -> Stub
        if (isSelected) Menu_DrawItemHighlighted(item, this->m_posX, this->m_posY);
        else            Menu_DrawItemNormal(item, this->m_posX, this->m_posY);
    }
    
    // Processa comando pendente (ex: confirmação de item)
    return Menu_ProcessCommand(this); // 0x00419cf0
}

// 0x00419870
void Menu_HandleInput(CMenu* this) {
    InputState* input = Inp_GetState(0); // Player 1
    
    // Repeat/Debounce logic (Inferência)
    static int s_repeatTimer = 0;
    static int s_lastDir = 0;
    
    int dir = 0;
    if (input->pressed & BTN_UP)    dir = -1;
    if (input->pressed & BTN_DOWN)  dir = 1;
    
    if (dir != 0) {
        if (dir != s_lastDir) s_repeatTimer = REPEAT_INITIAL_DELAY;
        else if (s_repeatTimer > 0) s_repeatTimer--;
        else s_repeatTimer = REPEAT_RATE;
        
        if (s_repeatTimer == REPEAT_INITIAL_DELAY || s_repeatTimer == REPEAT_RATE) {
            this->m_pendingDir = dir; // Usado por UpdateSelection
            Snd_Play(SFX_MENU_MOVE);
        }
        s_lastDir = dir;
    } else {
        s_lastDir = 0;
        s_repeatTimer = 0;
    }
    
    if (input->pressed & BTN_CONFIRM) this->m_pendingCmd = CMD_CONFIRM;
    if (input->pressed & BTN_CANCEL)  this->m_pendingCmd = CMD_CANCEL;
}

// 0x00419920
void Menu_GetFlag(CMenu* this) {
    this->m_flagDirty = 0; // Offset 0x220
    
    // Chamadas Virtuais (VTable[1], VTable[2])
    // Inferência: OnEnter / OnUpdate / PreRender
    if (this->vtable->OnEnter)    this->vtable->OnEnter(this, 1);  // param 1
    if (this->vtable->OnUpdate)   this->vtable->OnUpdate(this, 2); // param 2
    
    // Externo: Verifica flags de script/condições de visibilidade
    Scr_EvalMenuConditions(this); // FUN_00424cf0
}

// 0x00419950
void Menu_UpdateSelection(CMenu* this) {
    if (this->m_pendingDir != 0) {
        int newIdx = this->m_selectedIndex + this->m_pendingDir;
        
        // Wrap / Clamp (Inferência)
        if (newIdx < 0) newIdx = this->m_itemCount - 1;
        if (newIdx >= this->m_itemCount) newIdx = 0;
        
        // Skip disabled items (Inferência)
        while (this->m_items[newIdx].flags & ITEM_DISABLED) {
            newIdx += this->m_pendingDir;
            if (newIdx < 0) newIdx = this->m_itemCount - 1;
            if (newIdx >= this->m_itemCount) newIdx = 0;
            if (newIdx == this->m_selectedIndex) break; // All disabled
        }
        
        this->m_selectedIndex = newIdx;
        this->m_pendingDir = 0;
    }
    
    // Processa Comando (Confirm/Cancel)
    if (this->m_pendingCmd) {
        Menu_ProcessCommand(this, this->m_pendingCmd, this->m_selectedIndex);
        this->m_pendingCmd = 0;
    }
}

// -----------------------------------------------------------------------------
// Stubs para Funções Ausentes (Implementação Mínima Jogável)
// -----------------------------------------------------------------------------

// 0x00419cf0
uint Menu_ProcessCommand(CMenu* this, int cmd, int itemIndex) {
    CMenuItem* item = &this->m_items[itemIndex];
    
    switch (cmd) {
        case CMD_CONFIRM:
            if (item->callback) item->callback(this, item);
            if (item->subMenuId) Menu_MainLoop(new CMenu(), item->subMenuId, 0, 0); // Push submenu
            break;
        case CMD_CANCEL:
            this->m_flagDirty |= FLAG_EXIT; // Pop menu
            break;
        case CMD_CHANGE_VALUE:
            Menu_SetField(this, item->step, item->fieldIndex);
            break;
    }
    return 0;
}

void Menu_DrawItemNormal(CMenuItem* item, int x, int y) {
    Rdr_DrawText(item->text, x + item->offsetX, y + item->offsetY, COLOR_WHITE);
    if (item->type == ITEM_SLIDER) Rdr_DrawSlider(x, y, item->currentValue);
}

void Menu_DrawItemHighlighted(CMenuItem* item, int x, int y) {
    Rdr_DrawRect(x, y, ITEM_WIDTH, ITEM_HEIGHT, COLOR_BLUE_SEMI);
    Rdr_DrawText(item->text, x + item->offsetX, y + item->offsetY, COLOR_YELLOW);
    if (item->type == ITEM_SLIDER) Rdr_DrawSlider(x, y, item->currentValue);
}

void Menu_LayoutItems(CMenu* this, ushort menuId) {
    // Hardcoded ou Data-driven (arquivo .MNU/.TXT)
    // Exemplo Hardcoded BBB 2002:
    if (menuId == MENU_MAIN) {
        this->m_itemCount = 3;
        this->m_items[0] = { "NOVO JOGO", ITEM_ACTION, .callback=CB_NewGame, .subMenuId=MENU_DIFF };
        this->m_items[1] = { "OPCOES",    ITEM_ACTION, .callback=CB_Options, .subMenuId=MENU_OPTS };
        this->m_items[2] = { "SAIR",      ITEM_ACTION, .callback=CB_Quit };
    }
    // Calcular posições Y baseadas em índice
    for(int i=0; i<this->m_itemCount; i++) this->m_items[i].offsetY = i * 24;
}

void Menu_ResetCounter(CMenu* this, int counterIndex) {
    if (counterIndex < MAX_MENU_FIELDS) this->m_fields[counterIndex] = 0;
}
```

---

## 7. Checklist de Implementação para "Jogável" (Mínimo Viável)

1.  [ ] **Definir Structs:** `CMenu`, `CMenuItem`, `GlobalConfig`, `MenuItemContext` em `menu_types.h`.
2.  [ ] **Implementar Globals:** Instanciar `g_pGameConfig`, `g_pSceneManager` com valores padrão válidos (multiplicadores != 0).
3.  [ ] **Hook `Sys_GetRandomFloat` / `FUN_004378e0`:** Retornar valor determinístico (ex: `0.0f` ou `frameCount * 0.01`) para testes.
4.  [ ] **Implementar VTable Base:** `OnEnter`, `OnUpdate`, `OnExit` (podem ser NOPs iniciais).
5.  [ ] **Implementar `Scr_EvalMenuConditions` (`FUN_00424cf0`):** Inicialmente `return;`.
6.  [ ] **Completar `Menu_MainLoop`:** Integrar com `Game_MainLoop` (estado `GAME_STATE_MENU`).
7.  [ ] **Render Backend:** Implementar `Rdr_DrawText`, `Rdr_DrawRect`, `Rdr_DrawSprite` (wrapper DirectDraw/D3D9/SDL).
8.  [ ] **Input Backend:** Implementar `Inp_GetState` (wrapper DirectInput/XInput/SDL).
9.  [ ] **Audio Backend:** Implementar `Snd_Play` para `SFX_MENU_MOVE`, `SFX_MENU_SELECT`.
10. [ ] **Teste de Navegação:** Subir/Descer, Enter (abre submenu/ação), Esc (volta/sai).

---

## 8. Riscos e Inferências Críticas (Inferência)

*   **(Inferência)** `FUN_004378e0` com param `0x65` ('e') sugere uso de **FPU** (`__ftol` presente). O build final **precisa linkar com libs de ponto flutuante** e configurar `controlfp` (precision mode) igual ao original (provavelmente `PC_53` ou `PC_64`), senão `Menu_UpdateField` divergirá.
*   **(Inferência)** `DAT_0044958c + 0x40` aponta para array de ponteiros indexado por `param_1` (fieldIndex). Isso implica que **cada campo de menu tem uma entidade/contexto associado na cena**. O `SceneManager` deve popular isso ao entrar no menu.
*   **(Inferência)** `Menu_GetFlag` zera flag `0x220` *antes* de chamar VTable[1]/[2] e `FUN_00424cf0`. Padrão: **Dirty Flag Pattern**. `FUN_00424cf0` provavelmente *seta* a flag se condições de script mudarem (ex: item fica invisível).
*   **(Inferência)** Ausência de `Menu_DrawItem`/`LayoutItems` no snippet significa que **layout é data-driven ou hardcoded em outra unidade**. Priorizar implementação de `Menu_LayoutItems` baseada em IDs de menu conhecidos (Main, Options, Pause, BBB-specific: "Votacao", "Paredao").