# Análise de Implementação Jogável - BBB 2002: Módulo UI/Interface (`src/ui`)

> **Escopo:** Funções de `clean-05.c` (Popups, Listas, Objetos de Interface, Estruturas Temporizadas).
> **Convenção:** Endereços originais mantidos como comentários; tipos Ghidra preservados onde óbvios. Inferências marcadas com `(inferência)`.

---

## 1. Mapeamento Função → Módulo `src/`

| Endereço | Função (Renomeada) | Módulo Sugerido `src/` | Responsabilidade Principal |
| :--- | :--- | :--- | :--- |
| `00409ac0` | `AdjustPopupPosition` | `src/ui/popup.c` | Layout dinâmico de popups (centralização, clamping tela). |
| `00409cf0` | `IsPointInRect` | `src/ui/geometry.c` | Teste ponto-retângulo (hit-test genérico). |
| `00409d40` | `DrawPopupContents` | `src/ui/popup.c` | Renderização de conteúdo do popup (texto, botões, sprites). |
| `00409fc0` | `CreateTimedStruct` | `src/core/timed_obj.c` | Factory/Allocator wrapper para `TimedStruct`. |
| `00409fd0` | `InitTimedStruct` | `src/core/timed_obj.c` | Inicialização de campos (timer, callback, flags). |
| `0040a010` | `SetPairSlotState` | `src/ui/list_widget.c` | Atualiza estado de par (índice/valor) em slot de lista. |
| `0040a060` | `DrawListEntries` | `src/ui/list_widget.c` | Desenha itens visíveis da lista (clipping, seleção). |
| `0040a190` | `UpdateListScroll` | `src/ui/list_widget.c` | Lógica de scroll (barra, offset, input repeat). |
| `0040a2d0` | `CreateInterfaceObj` | `src/ui/interface_mgr.c` | Factory/Allocator wrapper para `InterfaceObj` raiz. |
| `0040a2f0` | `InitInterfaceObj` | `src/ui/interface_mgr.c` | Inicialização completa do gerenciador de UI (fontes, sprites, estado global). |
| `0040a440` | `InitInterfaceSystem` | `src/ui/interface_mgr.c` | Bootstrap do subsistema UI (registra callbacks globais, carrega assets). |
| `0040aa30` | `HandleInterfaceInput` | `src/ui/input_handler.c` | Dispatch de input (teclado/joystick) para widgets ativos (popups, listas, menus). |

---

## 2. Estruturas de Dados Inferidas (Cabeçalhos Necessários)

> **Arquivos:** `src/ui/ui_types.h`, `src/core/timed_obj.h`

```c
// src/core/timed_obj.h
typedef struct TimedStruct {
    uint32_t    timer_ms;       // 0x00: Tempo restante ou decorrido
    void      (*callback)(struct TimedStruct*); // 0x04: Função ao expirar
    uint32_t    flags;          // 0x08: LOOP, PAUSED, AUTO_FREE (inferência)
    void*       user_data;      // 0x0C: Contexto customizado
} TimedStruct;

// src/ui/ui_types.h
typedef struct Rect {
    int16_t left, top, right, bottom;
} Rect;

typedef struct ListWidget {
    void**      items;          // Array de ponteiros para strings/estruturas
    uint16_t    count;          // Total de itens
    uint16_t    visible_count;  // Itens visíveis por página
    uint16_t    scroll_offset;  // Índice do primeiro item visível
    uint16_t    selected_idx;   // Índice selecionado
    Rect        bounds;         // Área de desenho da lista
    uint32_t    style_flags;    // BORDER, SCROLLBAR, MULTI_SELECT (inferência)
    // Callbacks
    void      (*draw_item)(void* item, Rect* r, bool selected);
    bool      (*on_select)(uint16_t idx);
} ListWidget;

typedef struct PopupWidget {
    Rect        bounds;         // Posição final calculada
    char*       title;
    char*       body_text;
    ListWidget* button_list;    // Lista de botões (OK, Cancelar, etc.)
    uint32_t    flags;          // MODAL, AUTO_CLOSE, HAS_TIMER (inferência)
    TimedStruct* auto_close_timer; // Ponteiro para timer opcional
} PopupWidget;

typedef struct InterfaceObj {
    // Gerenciamento Global
    ListWidget*   active_list;      // Lista com foco atual
    PopupWidget*  active_popup;     // Popup modal ativo (stack simples?)
    void*         font_handle;      // Handle de fonte carregada
    void*         sprite_sheet;     // Sprites de UI (borders, scrollbars)
    Rect          screen_rect;      // Resolução virtual (ex: 640x480)
    uint32_t      global_flags;     // INPUT_BLOCKED, REDRAW_ALL
    // Pools / Arrays fixos (inferência baseada em alocação estática típica 2002)
    TimedStruct   timed_pool[32];
    PopupWidget   popup_pool[8];
    ListWidget    list_pool[16];
} InterfaceObj;
```

---

## 3. O Que Falta (Gaps de Implementação Jogável)

| Categoria | Item Faltante | Detalhe / Prioridade |
| :--- | :--- | :--- |
| **Core Loop** | `UpdateTimedStructs(float dt)` | Iterar `timed_pool`, decrementar timers, chamar callbacks, limpar `AUTO_FREE`. Essencial para `auto_close_timer` de popups. |
| **Input** | `HandleInterfaceInput` **Corpo Completo** | Atualmente só assinatura. Precisa: 1. Poll `DIK_*` / `XInput`. 2. Navegação (Cima/Baixo -> `UpdateListScroll`). 3. Confirmação (Enter -> `SetPairSlotState` / Callback lista). 4. Cancel (ESC -> Fechar Popup). |
| **Render** | `DrawPopupContents` **Corpo Completo** | Desenhar: Fundo (9-slice sprite), Título (fonte), Texto (word-wrap), Botões (delegar para `DrawListEntries`). |
| **Render** | `DrawListEntries` **Corpo Completo** | Loop `visible_count`: calcular `Rect` item, clipping, background seleção, chamar `draw_item` callback. Desenhar Scrollbar se `count > visible_count`. |
| **Layout** | `AdjustPopupPosition` **Lógica de Clamping** | Garantir `bounds` dentro de `screen_rect`. Centralizar se flags `CENTER`. Evitar overlap com HUD fixo. |
| **Memória** | `CreateTimedStruct` / `CreateInterfaceObj` **Pool Alloc** | Implementar busca de slot livre (`flags == 0`) no pool estático. Retornar `NULL` se cheio (log erro). |
| **Sistema** | `InitInterfaceSystem` **Carregamento Assets** | Carregar fonte (`.fnt`/`.bmp`), Sprite Sheet UI (`.spr`/`.tex`), configurar `screen_rect` do renderer. |
| **Integração** | `SetPairSlotState` **Semântica** | Atualiza `ListWidget->items[idx]` ou estado interno (ex: `enabled`, `value`). Disparar `on_select` se mudança de seleção. |
| **Build** | `CMakeLists.txt` / `Makefile` | Compilar `src/ui/*.c`, `src/core/*.c`. Linkar `d3d8`/`ddraw`/`dsound` (ou backend SDL2 moderno). |

---

## 4. Pseudocódigo C (Implementação Mínima Jogável)

### 4.1 `src/core/timed_obj.c`
```c
#include "timed_obj.h"
#include <string.h> // memset

// 00409fc0
TimedStruct* CreateTimedStruct(TimedStruct* pool, size_t pool_size) {
    for (size_t i = 0; i < pool_size; ++i) {
        if (pool[i].flags == 0) { // Slot livre (inferência: flags==0 = inativo)
            InitTimedStruct(&pool[i]);
            return &pool[i];
        }
    }
    // Log: "TimedStruct pool exhausted"
    return NULL;
}

// 00409fd0
void InitTimedStruct(TimedStruct* t) {
    memset(t, 0, sizeof(TimedStruct));
    t->flags = 0x1; // FLAG_ACTIVE (inferência)
}

// NOVO: Chamado no Game Loop principal
void UpdateTimedStructs(TimedStruct* pool, size_t pool_size, float dt_ms) {
    for (size_t i = 0; i < pool_size; ++i) {
        TimedStruct* t = &pool[i];
        if (!(t->flags & 0x1)) continue; // INATIVO

        if (t->timer_ms > dt_ms) {
            t->timer_ms -= (uint32_t)dt_ms;
        } else {
            t->timer_ms = 0;
            if (t->callback) t->callback(t);
            
            if (t->flags & 0x2) { // FLAG_LOOP (inferência)
                t->timer_ms = t->initial_ms; // Requer campo initial_ms na struct
            } else if (t->flags & 0x4) { // FLAG_AUTO_FREE (inferência)
                t->flags = 0; // Libera slot
            } else {
                t->flags &= ~0x1; // Apenas para (PAUSED)
            }
        }
    }
}
```

### 4.2 `src/ui/interface_mgr.c`
```c
#include "ui_types.h"
#include "timed_obj.h"
#include "renderer.h" // Abstração: Renderer_DrawRect, Renderer_DrawText, Renderer_DrawSprite

// 0040a2d0
InterfaceObj* CreateInterfaceObj(InterfaceObj* obj) {
    // Zero init global (já feito no BSS ou aqui)
    memset(obj, 0, sizeof(InterfaceObj));
    InitInterfaceObj(obj);
    return obj;
}

// 0040a2f0
void InitInterfaceObj(InterfaceObj* ui) {
    ui->screen_rect = (Rect){0, 0, 640, 480}; // (inferência) Resolução base
    
    // Inicializar pools internos
    for(int i=0; i<32; ++i) InitTimedStruct(&ui->timed_pool[i]);
    // Pools de Popup/List já zerados pelo memset
    
    // Carregar assets (delegado a InitInterfaceSystem geralmente)
    // ui->font_handle = Font_Load("data/ui/main.fnt");
    // ui->sprite_sheet = Sprite_Load("data/ui/widgets.spr");
}

// 0040a440
void InitInterfaceSystem(InterfaceObj* ui) {
    InitInterfaceObj(ui); // Garante estado limpo
    // Registrar callbacks de sistema (ex: OnResolutionChange)
    // Pré-carregar assets pesados
}

// 00409ac0
void AdjustPopupPosition(PopupWidget* popup, const Rect* screen_bounds) {
    // Lógica: Centralizar se não posicionado explicitamente
    int w = popup->bounds.right - popup->bounds.left;
    int h = popup->bounds.bottom - popup->bounds.top;
    
    int cx = (screen_bounds->left + screen_bounds->right) / 2;
    int cy = (screen_bounds->top + screen_bounds->bottom) / 2;
    
    popup->bounds.left   = cx - w/2;
    popup->bounds.top    = cy - h/2;
    popup->bounds.right  = popup->bounds.left + w;
    popup->bounds.bottom = popup->bounds.top  + h;

    // Clamping (inferência)
    if (popup->bounds.left < screen_bounds->left) {
        int dx = screen_bounds->left - popup->bounds.left;
        popup->bounds.left += dx; popup->bounds.right += dx;
    }
    // ... repetir para right, top, bottom ...
}
```

### 4.3 `src/ui/list_widget.c`
```c
#include "ui_types.h"
#include "renderer.h"

// 0040a010
void SetPairSlotState(ListWidget* list, uint16_t slot_idx, uint16_t state_val, uint32_t param3) {
    if (slot_idx >= list->count) return;
    
    // (inferência) param3 indica o campo: 0=enabled, 1=value, 2=highlight
    // Assumindo estrutura de item genérica:
    // typedef struct { uint16_t state; uint16_t value; } ListItem;
    // ListItem* item = (ListItem*)list->items[slot_idx];
    // item->state = state_val; 
    
    // Se for mudança de seleção visual:
    if (param3 == 0xFFFF) { // Magic number para "selecionar" (inferência)
        list->selected_idx = slot_idx;
        // Ajustar scroll para manter visível
        if (slot_idx < list->scroll_offset) list->scroll_offset = slot_idx;
        else if (slot_idx >= list->scroll_offset + list->visible_count)
            list->scroll_offset = slot_idx - list->visible_count + 1;
    }
}

// 0040a190
void UpdateListScroll(ListWidget* list, int16_t delta) { // delta: -1 (cima), +1 (baixo), 0 (repaint)
    if (list->count == 0) return;
    
    int new_sel = (int)list->selected_idx + delta;
    if (new_sel < 0) new_sel = list->count - 1; // Wrap (inferência)
    if (new_sel >= list->count) new_sel = 0;
    
    list->selected_idx = (uint16_t)new_sel;
    
    // Auto-scroll
    if (list->selected_idx < list->scroll_offset)
        list->scroll_offset = list->selected_idx;
    else if (list->selected_idx >= list->scroll_offset + list->visible_count)
        list->scroll_offset = list->selected_idx - list->visible_count + 1;
}

// 0040a060
void DrawListEntries(ListWidget* list) {
    if (!list->draw_item) return; // Callback obrigatório
    
    Rect item_rect = list->bounds;
    int item_h = (list->bounds.bottom - list->bounds.top) / list->visible_count;
    item_rect.bottom = item_rect.top + item_h;

    for (uint16_t i = 0; i < list->visible_count; ++i) {
        uint16_t idx = list->scroll_offset + i;
        if (idx >= list->count) break;
        
        bool selected = (idx == list->selected_idx);
        
        // Background seleção
        if (selected) Renderer_DrawRect(&item_rect, 0xFF0078D7); // Azul seleção (inferência)
        
        // Desenhar item via callback
        list->draw_item(list->items[idx], &item_rect, selected);
        
        // Avançar Y
        item_rect.top += item_h;
        item_rect.bottom += item_h;
    }
    
    // Scrollbar (inferência)
    if (list->count > list->visible_count) {
        // Desenhar thumb proporcional em list->bounds.right
    }
}
```

### 4.4 `src/ui/popup.c`
```c
#include "ui_types.h"
#include "list_widget.h"
#include "timed_obj.h"
#include "renderer.h"

// 00409d40
void DrawPopupContents(PopupWidget* popup) {
    // 1. Fundo 9-slice (inferência: usa sprite_sheet do InterfaceObj global)
    // Renderer_Draw9Slice(popup->bounds, UI_SPRITE_POPUP_BG);
    
    // 2. Título
    if (popup->title) {
        Rect r = popup->bounds; r.bottom = r.top + 24; // Altura fixa header
        Renderer_DrawText(g_ui.font_handle, popup->title, &r, DT_CENTER | DT_VCENTER, 0xFFFFFFFF);
    }
    
    // 3. Corpo Texto (Word wrap simples)
    if (popup->body_text) {
        Rect r = popup->bounds; 
        r.top += 30; r.left += 10; r.right -= 10; r.bottom -= 40; // Margens
        Renderer_DrawTextWrapped(g_ui.font_handle, popup->body_text, &r, 0xFF000000);
    }
    
    // 4. Botões (Lista na parte inferior)
    if (popup->button_list) {
        // Ajustar bounds da lista para rodapé do popup
        Rect old_bounds = popup->button_list->bounds;
        popup->button_list->bounds = popup->bounds;
        popup->button_list->bounds.top = popup->bounds.bottom - 40; // Altura fixa botões
        popup->button_list->bounds.left += 10; popup->button_list->bounds.right -= 10;
        
        DrawListEntries(popup->button_list);
        popup->button_list->bounds = old_bounds;
    }
}
```

### 4.5 `src/ui/input_handler.c`
```c
#include "ui_types.h"
#include "input.h" // Abstração: Input_IsPressed(DIK_...)

// 0040aa30
void HandleInterfaceInput(InterfaceObj* ui) {
    // 1. Popup Modal tem prioridade total
    if (ui->active_popup) {
        PopupWidget* p = ui->active_popup;
        if (p->button_list) {
            // Navegação na lista de botões
            if (Input_IsPressed(DIK_DOWN) || Input_IsPressed(DIK_RIGHT))
                UpdateListScroll(p->button_list, +1);
            if (Input_IsPressed(DIK_UP) || Input_IsPressed(DIK_LEFT))
                UpdateListScroll(p->button_list, -1);
            
            if (Input_IsPressed(DIK_RETURN) || Input_IsPressed(DIK_SPACE)) {
                uint16_t sel = p->button_list->selected_idx;
                // Executar ação do botão (callback no item da lista)
                // ListItem* btn = p->button_list->items[sel];
                // if(btn->callback) btn->callback(btn->user_data);
                
                // Fechar popup padrão se não for "Stay Open"
                if (!(p->flags & 0x2)) { // FLAG_STAY_OPEN (inferência)
                    ui->active_popup = NULL; // Simples: destrói/desativa
                    // Liberar timer se houver
                    if (p->auto_close_timer) p->auto_close_timer->flags = 0;
                }
            }
            if (Input_IsPressed(DIK_ESCAPE)) {
                ui->active_popup = NULL; // Cancelar
            }
        }
        return; // Consome input
    }

    // 2. Lista principal (Menu principal, inventário, etc)
    if (ui->active_list) {
        ListWidget* l = ui->active_list;
        if (Input_IsPressed(DIK_DOWN)) UpdateListScroll(l, +1);
        if (Input_IsPressed(DIK_UP))   UpdateListScroll(l, -1);
        if (Input_IsPressed(DIK_PGDN)) UpdateListScroll(l, +(int)l->visible_count);
        if (Input_IsPressed(DIK_PGUP)) UpdateListScroll(l, -(int)l->visible_count);
        
        if (Input_IsPressed(DIK_RETURN)) {
            if (l->on_select) l->on_select(l->selected_idx);
        }
        if (Input_IsPressed(DIK_ESCAPE)) {
            ui->active_list = NULL; // Voltar/Fechar menu
        }
    }
}
```

---

## 5. Próximos Passos Imediatos (Checklist)

1.  [ ] Criar `src/ui/ui_types.h` com structs completas (adicionar `initial_ms` em `TimedStruct`, `ListItem` genérico).
2.  [ ] Implementar `Renderer` abstraction layer (SDL2/D3D8) para `DrawRect`, `DrawText`, `DrawSprite`.
3.  [ ] Implementar `Input` abstraction layer (DirectInput/XInput/SDL).
4.  [ ] Escrever `main.c` loop: `InitInterfaceSystem` -> `while(running) { HandleInput; UpdateTimedStructs(dt); RenderFrame; }`.
5.  [ ] Testar fluxo: **Menu Principal (ListWidget)** -> **Enter** -> **Popup Confirmação (PopupWidget + ListWidget botoes)** -> **Enter/ESC** -> **Volta Menu**.