# Análise de Implementação Jogável: BBB 2002 (Módulo `src/menu`)

## 1. Mapeamento Função → Módulo (`src/`)

Com base nos nomes e assinaturas, o código pertence a um **módulo de Sistema de Menus/UI** (`src/menu/`).

| Função (Endereço) | Módulo Sugerido (`src/menu/`) | Responsabilidade Principal |
| :--- | :--- | :--- |
| `Unknown_00415da0` (0x00415da0) | `menu_main.c` / `menu_scene.c` | **Orquestrador principal** do frame do menu. Chama renderização de grid e badges. Provavelmente `Menu_MainLoop` ou `Menu_RenderFrame`. |
| `Menu_RenderTileGrid` (0x00416770) | `menu_grid_renderer.c` | Desenha a grade de tiles (background, botões, cursor) usando blitting otimizado. |
| `Menu_DrawApiBadges` (0x004167d0) | `menu_badges.c` | Renderiza indicadores de API/Plataforma (ex: logos PlayStation, Memory Card, Online) ou badges de conquistas. |
| `Menu_BlitTileGrid` | `menu_grid_renderer.c` | Baixo nível: blit individual de tiles na VRAM/Backbuffer. |
| `Menu_TinyHelper` | `menu_utils.c` | Utilitários matemáticos/geométricos (clamp, interpolação, conversão coordenadas). |
| `Menu_InitGridState` | `menu_grid_state.c` | Inicialização de estado da grid (posição cursor, página atual, dados dinâmicos). |
| `Menu_UpdateGrid` | `menu_grid_logic.c` | Lógica de input (navegação, rolagem, seleção) e atualização de estado da grid. |
| `Menu_ScrollText` | `menu_text_scroller.c` | Lógica de rolagem automática/manual de textos longos (descrições, EULA, créditos). |
| `Menu_DrawVisibleText` | `menu_text_renderer.c` | Renderização de strings visíveis (fontes bitmap, clipping, formatação). |
| `Menu_FreeTextBuffers` | `menu_text_memory.c` | Liberação de buffers alocados dinamicamente para texto (malloc/free ou pool custom). |
| `MenuObject_ctor` | `menu_object.c` | Construtor da classe base `MenuObject` (vtable, flags, ponteiros de callback). |
| `Menu_CalcScore` | `menu_scoring.c` | Cálculo de pontuação/ranking para exibição no menu (high scores, stats do jogador). |

---

## 2. O que Falta para Implementação Jogável (Checklist)

### Núcleo do Motor (Engine Core)
- [ ] **Game Loop Principal** (`src/core/main.c`): Inicialização de subsistemas (Video, Audio, Input, Memory Card), loop `while(running) { Update(); Render(); }`, gerenciamento de estados (State Machine: Boot -> Menu -> Gameplay -> Pause).
- [ ] **Gerenciador de Memória** (`src/core/memory.c`): Alocadores (Heap principal, Heap temporário/frame, VRAM manager), detecção de vazamentos.
- [ ] **Sistema de Assets/Loading** (`src/core/loader.c`): Carregamento assíncrono/síncrono de arquivos (CD/DVD/HDD), descompressão (LZ, zlib), upload de texturas para VRAM (swizzling/unswizzling).

### Subsistemas de Hardware (PS2/PC/Dreamcast - inferência por 2002)
- [ ] **Video** (`src/video/`): Setup de modo de vídeo (NTSC/PAL/Progressive), Double/Triple Buffering, DMA Chains (VIF/GIF packets no PS2), Conversão de espaço de cor.
- [ ] **Input** (`src/input/`): Polling de controles (analógico, digital, multitap), mapeamento de ações (Bind: `BTN_UP` -> `MENU_ACTION_UP`), vibração.
- [ ] **Audio** (`src/audio/`): Driver SPU2/DSound, streaming de música (ADPCM/VAG), reprodução de SFX (menus, confirmação, cancelamento), controle de volume/master.
- [ ] **Save System** (`src/save/`): Acesso a Memory Card (PS2) / Arquivo (PC), formatação de save slot, checksum/validação, ícones de save.

### Lógica de Jogo Específica (Gameplay - "BBB")
- [ ] **Simulação da Casa** (`src/game/simulation.c`): IA dos brothers (necessidades, relacionamentos, rotinas), sistema de eventos (provas, paredões, festas).
- [ ] **Sistema de Votação/Paredão** (`src/game/voting.c`): Lógica de votação interna (confessionário), votação popular (simulada ou rede), contagem e exibição.
- [ ] **Provas/Minigames** (`src/game/minigames/`): Implementação das provas do líder, anjo, resistência, habilidade.
- [ ] **Persistência de Campanha** (`src/game/campaign.c`): Estado da semana, dia, hora, líderes anteriores, eliminados, prêmio acumulado.

### Integração Menu ↔ Gameplay
- [ ] **Transições de Cena** (`src/scene/`): Fade in/out, loading screens, passagem de contexto (savegame pointer) entre Menu e Gameplay.
- [ ] **HUD In-Game** (`src/game/hud.c`): Relógio, necessidades do jogador controlado, indicadores de prova, radar/minimapa.

### Dados & Scripting
- [ ] **Database de Textos** (`src/data/text_db.c`): Tabelas de strings multi-idioma (PT/BR, EN, ES), formatação rica (cores, velocidade).
- [ ] **Scripts de Eventos** (`src/data/scripts/`): Bytecode/VM para diálogos, cutscenes, lógica de eventos especiais (ex: "Big Fone", "Paredão Falso").

---

## 3. Pseudocódigo C (Estilo 2002 - Single Header Style)

```c
/* ================================================================
 * src/menu/menu_main.h / menu_main.c
 * Orquestração do Frame do Menu (Unknown_00415da0)
 * ================================================================ */

typedef struct MenuContext {
    GridState       grid;           // Estado da grade de tiles/opções
    BadgeData       badges[8];      // Badges de API/Plataforma ativos
    TextScroller    *active_scroller; // Texto em rolagem (descrição item)
    MenuObject      *focused_obj;   // Objeto com foco de input
    uint32_t        frame_flags;    // Dirty flags, transição ativa, etc.
    void            *renderer_data; // Ponteiro opaco para backend de video
} MenuContext;

/* Função principal chamada a cada frame (renomeada de Unknown_00415da0) */
void Menu_MainLoop_Frame(MenuContext *ctx)
{
    // 1. Atualização Lógica (Input -> Estado)
    // Inferência: Menu_UpdateGrid lê input e modifica ctx->grid.cursor_index, scroll_offset
    Menu_UpdateGrid(&ctx->grid, Input_GetState());

    // 2. Atualização Textos Dinâmicos
    if (ctx->active_scroller) {
        Menu_ScrollText(ctx->active_scroller, g_delta_time_ms);
    }

    // 3. Cálculo de Score/Ranking se tela exigir (ex: High Scores)
    if (ctx->grid.current_page == PAGE_HIGHSCORES) {
        Menu_CalcScore(&ctx->grid.score_data);
    }

    // 4. Renderização
    // Limpa frame / Inicia DMA Chain (inferência: renderer_data aponta para packet buffer)
    Video_BeginFrame(ctx->renderer_data);

    // 4a. Background / Grid Estático + Cursor Animado
    // Inferência: param_1 (int) pode ser layer_id ou flag de "force_redraw"
    Menu_RenderTileGrid(ctx, 0); 

    // 4b. Badges de Rodapé / Canto (API, Save, Network)
    Menu_DrawApiBadges(ctx);

    // 4c. Textos Visíveis (Nomes opções, Descrição item selecionado)
    // Inferência: Menu_DrawVisibleText itera lista de strings visíveis no ctx
    Menu_DrawVisibleText(ctx);

    // Finaliza e Envia para GPU (VIF/GIF Kick ou SwapBuffers)
    Video_EndFrame(ctx->renderer_data);
}

/* ================================================================
 * src/menu/menu_grid_renderer.c
 * Menu_RenderTileGrid / Menu_BlitTileGrid
 * ================================================================ */

typedef struct TileDef {
    uint16_t  tex_id;      // ID da textura na VRAM/Atlas
    uint16_t  u, v;        // Coordenadas no atlas
    uint16_t  w, h;        // Dimensões
    uint8_t   flags;       // FLIP_H, FLIP_V, ADDITIVE, PRIORITY
} TileDef;

typedef struct GridState {
    TileDef     *tiles;          // Array de tiles da tela atual
    int         tile_count;
    int         cursor_index;    // Índice do tile selecionado
    int         scroll_offset_y; // Para listas longas
    // ... dados de paginação ...
    ScoreData   score_data;      // Para Menu_CalcScore
} GridState;

/* Renderização de alto nível da Grid (0x00416770) */
void Menu_RenderTileGrid(MenuContext *ctx, int layer_flags)
{
    GridState *gs = &ctx->grid;
    
    // Inferência: Itera tiles visíveis baseada em scroll_offset_y
    for (int i = 0; i < gs->tile_count; i++) {
        TileDef *t = &gs->tiles[i];
        
        // Culling simples Y
        int screen_y = t->base_y - gs->scroll_offset_y;
        if (screen_y + t->h < 0 || screen_y > SCREEN_H) continue;

        // Aplica offset de cursor (animação de pulso/brilho)
        uint8_t alpha = 0xFF;
        float scale = 1.0f;
        if (i == gs->cursor_index) {
            // Inferência: Animação baseada em timer global
            alpha = 0xC0 + (sinf(g_game_time * 0.01f) * 0x3F);
            scale = 1.05f;
        }

        // Chama blitter de baixo nível
        Menu_BlitTileGrid(ctx->renderer_data, t, screen_y, alpha, scale, layer_flags);
    }
}

/* Blitter de baixo nível (inferido) */
void Menu_BlitTileGrid(void *renderer, TileDef *tile, int y_pos, uint8_t alpha, float scale, int flags)
{
    // Monta primitiva GPU (PS2: SPRITE/TRIANGLE_STRIP com UVs)
    // Upload via DMA se textura nova (texture streaming)
    // Aplica matriz de transformação (escala/posição)
    // Enfileira no Packet Buffer (renderer)
    Gfx_DrawSprite(renderer, tile->tex_id, tile->u, tile->v, tile->w, tile->h, 
                   tile->x, y_pos, scale, alpha, tile->flags);
}

/* ================================================================
 * src/menu/menu_badges.c
 * Menu_DrawApiBadges (0x004167d0)
 * ================================================================ */

typedef struct BadgeData {
    int     tex_id;       // Texture ID (ex: "PS2", "MemoryCard", "Online", "Widescreen")
    int     x, y;         // Posição fixa na tela (canto inf. dir/esq)
    uint8_t state;        // 0=Hidden, 1=Visible, 2=Blinking (ex: salvando)
    float   anim_timer;
} BadgeData;

void Menu_DrawApiBadges(MenuContext *ctx)
{
    // Inferência: Desenha badges fixos no rodapé (ex: logos Sony, classificação etária)
    // Lógica de piscar se estado == SALVANDO (Memory Card)
    for (int i = 0; i < MAX_BADGES; i++) {
        BadgeData *b = &ctx->badges[i];
        if (b->state == 0) continue;

        uint8_t alpha = 0xFF;
        if (b->state == 2) { // Blinking
            alpha = (sinf(b->anim_timer * 0.05f) > 0.0f) ? 0xFF : 0x40;
            b->anim_timer += g_delta_time_ms;
        }

        // Badges geralmente não escalam, alinhamento pixel-perfect
        Gfx_DrawSprite(ctx->renderer_data, b->tex_id, 0, 0, 64, 32, 
                       b->x, b->y, 1.0f, alpha, GFX_FLAG_UI_LAYER);
    }
}

/* ================================================================
 * src/menu/menu_grid_logic.c
 * Menu_UpdateGrid / Menu_InitGridState
 * ================================================================ */

void Menu_InitGridState(GridState *gs, int menu_type)
{
    // Limpa estado
    memset(gs, 0, sizeof(GridState));
    gs->cursor_index = 0;
    gs->scroll_offset_y = 0;

    // Carrega layout estático do menu (definido em .data ou script)
    // Inferência: Ponteiro para array estático de TileDef por tipo de menu
    extern const TileDef g_menu_layouts[][MAX_TILES];
    extern const int     g_menu_tile_counts[];
    
    gs->tiles = (TileDef*)g_menu_layouts[menu_type]; // Cast away const se mutável (cursor)
    gs->tile_count = g_menu_tile_counts[menu_type];
}

void Menu_UpdateGrid(GridState *gs, const InputState *input)
{
    // Navegação Vertical (Analógico/D-Pad)
    if (Input_Pressed(input, BTN_DOWN) || Input_Held(input, BTN_DOWN, REPEAT_DELAY)) {
        if (gs->cursor_index < gs->tile_count - 1) {
            gs->cursor_index++;
            Sfx_Play(SFX_CURSOR_MOVE);
            
            // Scroll da view se cursor passar da borda inferior visível
            // Inferência: Cálculo de visibilidade baseado em tile height
            if (gs->tiles[gs->cursor_index].y > gs->scroll_offset_y + SCREEN_H - TILE_H) {
                gs->scroll_offset_y += TILE_H; // Ou suavizado
            }
        }
    }
    if (Input_Pressed(input, BTN_UP) || Input_Held(input, BTN_UP, REPEAT_DELAY)) {
        if (gs->cursor_index > 0) {
            gs->cursor_index--;
            Sfx_Play(SFX_CURSOR_MOVE);
            if (gs->tiles[gs->cursor_index].y < gs->scroll_offset_y) {
                gs->scroll_offset_y -= TILE_H;
            }
        }
    }

    // Confirmação / Cancelamento
    if (Input_Pressed(input, BTN_CROSS)) { // OK
        Menu_ExecuteCallback(gs->cursor_index);
    }
    if (Input_Pressed(input, BTN_CIRCLE)) { // Back
        Menu_PopScene();
    }

    // Atualiza TextScroller da descrição do item selecionado (inferência)
    // Menu_ScrollText(&gs->desc_scroller, ...);
}

/* ================================================================
 * src/menu/menu_text.c
 * Menu_ScrollText / Menu_DrawVisibleText / Menu_FreeTextBuffers
 * ================================================================ */

typedef struct TextScroller {
    const char  *full_text;     // Ponteiro para string completa (ROM/RAM)
    char        *visible_buf;   // Buffer alocado para linha visível (malloc/pool)
    int         buf_size;
    int         scroll_pos;     // Offset em pixels ou caracteres
    int         char_index;     // Índice do caractere inicial visível
    uint16_t    speed_pps;      // Pixels por segundo
    uint8_t     flags;          // AUTO_SCROLL, LOOP, WAIT_END
    uint16_t    wait_timer;     // Tempo parado no início/fim
} TextScroller;

void Menu_ScrollText(TextScroller *ts, int dt_ms)
{
    if (!(ts->flags & AUTO_SCROLL)) return;

    if (ts->wait_timer > 0) {
        ts->wait_timer -= dt_ms;
        return;
    }

    ts->scroll_pos += (ts->speed_pps * dt_ms) / 1000;

    // Lógica de wrap/clamp baseada em largura do texto renderizado vs largura da caixa
    // Inferência: Requer Font_GetTextWidth(ts->full_text + ts->char_index)
    int text_w = Font_GetTextWidth(ts->full_text);
    int box_w  = UI_GetDescBoxWidth();

    if (ts->scroll_pos > text_w - box_w) {
        if (ts->flags & LOOP) {
            ts->scroll_pos = 0;
            ts->wait_timer = 2000; // Pausa antes de reiniciar
        } else {
            ts->scroll_pos = text_w - box_w;
            ts->flags &= ~AUTO_SCROLL; // Para no fim
        }
    }
}

void Menu_DrawVisibleText(MenuContext *ctx)
{
    // 1. Desenha títulos dos itens da grid (nomes das opções)
    // Inferência: Iteração sobre GridState.tiles, desenha label de cada.
    for (int i = 0; i < ctx->grid.tile_count; i++) {
        if (ctx->grid.tiles[i].label) {
            Font_Draw(ctx->renderer_data, ctx->grid.tiles[i].label, 
                      ctx->grid.tiles[i].x, ctx->grid.tiles[i].y - ctx->grid.scroll_offset_y,
                      (i == ctx->grid.cursor_index) ? COLOR_YELLOW : COLOR_WHITE);
        }
    }

    // 2. Desenha Scroller ativo (descrição detalhada)
    if (ctx->active_scroller && ctx->active_scroller->visible_buf) {
        // Clipping manual via scissor rect ou shader
        Gfx_SetScissor(ctx->renderer_data, DESC_BOX_X, DESC_BOX_Y, DESC_BOX_W, DESC_BOX_H);
        Font_DrawClipped(ctx->renderer_data, ctx->active_scroller->full_text,
                         DESC_BOX_X - ctx->active_scroller->scroll_pos, DESC_BOX_Y,
                         DESC_BOX_W, COLOR_GRAY);
        Gfx_SetScissor(ctx->renderer_data, 0, 0, SCREEN_W, SCREEN_H);
    }
}

void Menu_FreeTextBuffers(TextScroller *ts)
{
    // Inferência: Usa allocador de frame ou heap persistente
    if (ts->visible_buf) {
        Mem_Free(ts->visible_buf); // Ou Frame_Free / Pool_Free
        ts->visible_buf = NULL;
    }
}

/* ================================================================
 * src/menu/menu_object.c
 * MenuObject_ctor / Menu_CalcScore
 * ================================================================ */

// Classe base polimórfica para itens de menu complexos (inferência vtable)
typedef struct MenuObjectVTable {
    void (*Update)(struct MenuObject *self, int dt);
    void (*Render)(struct MenuObject *self, void *renderer);
    void (*OnFocusGain)(struct MenuObject *self);
    void (*OnFocusLost)(struct MenuObject *self);
    void (*OnConfirm)(struct MenuObject *self);
    void (*Destroy)(struct MenuObject *self);
} MenuObjectVTable;

typedef struct MenuObject {
    MenuObjectVTable *vtable;
    uint32_t         flags;       // VISIBLE, ENABLED, FOCUSABLE, DIRTY
    void             *user_data;  // Dados específicos do subtipo (ex: SliderValue, ListData)
} MenuObject;

void MenuObject_ctor(MenuObject *obj, MenuObjectVTable *vtable, void *user_data)
{
    obj->vtable = vtable;
    obj->flags = OBJ_FLAG_VISIBLE | OBJ_FLAG_ENABLED | OBJ_FLAG_FOCUSABLE;
    obj->user_data = user_data;
    // Inferência: Registro no gerenciador de objetos da cena atual
    Scene_RegisterObject(g_current_scene, obj);
}

// Exemplo de uso em Menu_CalcScore (0x004167d0 contexto próximo)
typedef struct ScoreData {
    int   player_score;
    int   high_scores[10];
    char  player_name[16];
} ScoreData;

void Menu_CalcScore(ScoreData *sd)
{
    // Inferência: Lê savegame global ou stats da partida atual
    extern SaveGame g_save;
    
    sd->player_score = g_save.current_run_score; // Pontuação da semana/jogo atual
    
    // Ordena/Atualiza High Scores se necessário
    if (sd->player_score > g_save.high_scores[9].score) {
        // Lógica de entrada de nome (TextScroller/Input) -> sd->player_name
        // Inserção ordenada no array g_save.high_scores
        // SaveSystem_RequestWrite(); // Agenda escrita no Memory Card
    }
    
    // Copia para exibição local no menu
    memcpy(sd->high_scores, g_save.high_scores, sizeof(sd->high_scores));
}
```