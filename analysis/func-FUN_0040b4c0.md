# Relatório de Análise: `FUN_0040b4c0` (BBB 2002 / DirectDraw 2D)

## 1. Identificação e Assinatura
*   **Endereço:** `0x0040B4C0`
*   **Tamanho:** 3481 bytes
*   **Convenção de Chamada:** `__thiscall` (Método de classe C++, `this` em `ECX`)
*   **Nome Provável:** `CGameUI::UpdateFrame` ou `CHudManager::Tick` (inferência)
*   **Parâmetros:**
    *   `this` (`void *`): Ponteiro para a instância do objeto gerenciador de UI/HUD/Jogo (estrutura grande, ~0x378+ bytes).
    *   `param_1` (`int *`): Ponteiro para estrutura de parâmetros de renderização/frame (provavelmente `CRenderContext*` ou similar, passado para `FUN_0040c260` no final).

---

## 2. Globais e Estruturas Principais (Offsets)

| Endereço / Símbolo | Tipo Provável | Descrição / Uso Observado |
| :--- | :--- | :--- |
| `DAT_0044958c` | `CGameApp **` | Ponteiro global para a aplicação principal. Offset `+0x40` aponta para array de jogadores/entidades. |
| `DAT_004491dc` | `uint16` / `uint` | **ID do Jogador Local / Turno Atual** (usado como índice no array acima). |
| `DAT_004495c0` | `CUILayout **` | Ponteiro para layout de UI (coordenadas de retângulos para `IDirectDrawSurface::Blt`/`Update`). |
| `DAT_00448fb4` | `IDirectDrawSurface **` | Superfície DirectDraw alvo (backbuffer ou primary). Offset `+0x30` = `Blt` ou `UpdateOverlay`. |
| `DAT_00449210`, `DAT_00449214` | `uint` | Contadores de tempo (ticks/ms) para controle de FPS/delay. |
| `DAT_004495b4` | `int *` | Array de configurações/limites (ex: `DAT_004495b4[4]` = limite máximo de algo). |
| `DAT_004495d0` | `char *` / `CLog` | Buffer de log/debug (usado em `FUN_00429e30`). |
| `DAT_004485a8` .. `DAT_004485b8` | `int[6]` | **Array temporário de estado de input/direção** (Up, Down, Left, Right, Action1, Action2). |
| `DAT_004491cc` | `byte[13]` | Flags de status por slot de jogador (vivo/morto/conectado). |
| `DAT_004491da` | `uint16` | ID do Vencedor / Jogador Destaque. |
| `DAT_004491e0` | `uint16` | ID do Runner-up / Segundo lugar. |
| `DAT_00449220` | `int` | Flag "Dirty" / Necessidade de Redraw da UI. |

### Estrutura `this` (Offsets Principais)
*Base: `this` (ECX)*

| Offset | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x00` | `void **` | `vftable` | Tabela virtual. |
| `+0x04` | `void *` | `pRenderTarget` | Passado para `FUN_004066e0`/`FUN_00406870`. |
| `+0x0C` | `CDevice *` | `pDevice` | Ponteiro para dispositivo (verifica `+0x30` para estado). |
| `+0x34` | `int` | `baseIdx` | Índice base para verificação de bounds em `DAT_004495b4`. |
| `+0x3C` | `int` | `scaleDenom` | Denominador para cálculo de escala de barra de progresso. |
| `+0x40` | `char[64]` | `playerNameBuf` | Buffer para nome do jogador local (copiado de entidade). |
| `+0x88` | `int[6]` | `inputStateCurr` | Estado atual dos 6 inputs (paralelo a `DAT_004485a8`). |
| `+0xA0` | `uint` | `entityFlags` | Flags copiadas da entidade do jogador (`+0x540` da entidade). |
| `+0xA4` | `char[13][32]` | `playerNames` | Nomes dos até 13 jogadores (slot 0-12). |
| `+0x25C` | `uint[13]` | `playerScores` | Pontuações brutas (ms ou pontos). |
| `+0x28C` | `byte[13]` | `playerActiveFlags` | Cópia local de `DAT_004491cc`. |
| `+0x29C` | `uint[13]` | `playerScaledScores` | Scores normalizados (0-1000). |
| `+0x2D4` | `int` | `highlightedSlot` | Slot atualmente destacado (-1 = nenhum). |
| `+0x2C4` | `int` | `highlightDirty` | Flag para redraw do highlight. |
| `+0x2C8` | `int` | `winnerSlotIdx` | Índice do vencedor relativo ao turno. |
| `+0x2CC` | `int` | `runnerUpSlotIdx` | Índice do 2º lugar relativo. |
| `+0x2D0` | `int` | `localPlayerSlotIdx` | Índice do jogador local relativo. |
| `+0x2B4` | `int` | `specialMode` | Modo especial ativo (0=none, +/-1=dir). |
| `+0x2B8` | `int` | `specialSlot` | Slot alvo do modo especial. |
| `+0x330` | `char[64]` | `statusStringBuf` | Buffer para string formatada de status. |
| `+0x350` | `int` | `progressBarWidth` | Largura calculada da barra de progresso. |
| `+0x360` | `int` | `animPhase` | Fase de animação (0, 1..4, -1..-4). |
| `+0x364` | `int` | `animDir` | Direção da animação (+1 ou -1). |
| `+0x368` | `longlong` | `lastAnimTime` | Timestamp (QPC) da última atualização de animação. |
| `+0x370` | `longlong` | `lastInputTime` | Timestamp (QPC) da última atualização de input. |
| `+0x378` | `int` | `inputToggle` | Toggle 0/1 para double-buffer de input. |

---

## 3. Passo a Passo (Lógica da Função)

### Fase 1: Atualização de Input e Timing (Bloco Inicial)
1.  Obtém ponteiro para entidade do jogador local via `DAT_0044958c` + `DAT_004491dc`.
2.  Chama `FUN_0042b660` (provavelmente `QueryPerformanceCounter`) para tempo atual (`lVar23`).
3.  **Throttle de Input (500ms):** Compara tempo atual com `this+0x370`. Se < 500ms, pula atualização de input.
4.  Se passou 500ms:
    *   Atualiza `lastInputTime` e inverte `inputToggle` (`this+0x378`).
    *   Lê 6 eixos/botões da entidade do jogador (`ent+0x238` a `ent+0x248`): normaliza para -1, 0, 1 -> `DAT_004485a8`..`DAT_004485b8`.
    *   **Loop 6 inputs:** Se mudou estado (atual vs novo) -> Chama `Surface->Blt` (offset `+0x30`) para atualizar sprites de setas/botões na UI (coordenadas em `DAT_004495c0` + offsets `0x21C`, `0x21E`, `0x2B8`, `0x2BA`).
    *   Atualiza `this+0x88` (estado atual) com novo estado (aplica toggle: se `inputToggle==0` zera, senão mantém valor).
    *   **Modo Especial:** Verifica `ent+0x234` e `ent+0x254`. Se ativo, calcula slot alvo (`specialSlot`) e atualiza `specialMode` (`this+0x2B4`). Desenha sprite do modo especial.

### Fase 2: Controle de Animação / "Piscar" (Bloco `this+0x360`)
1.  Calcula `uVar10 = DAT_00449214 - DAT_00449210` (delta tempo frame).
2.  Chama `FUN_0040d2f0(this)` (verifica condição de pausa/menu?).
3.  Se pausado ou `delta > 50` (ms): Reseta animação (`animPhase=0`, `animDir=1`, `lastAnimTime=agora`).
4.  Senão: Verifica se passou **1.000.000 unidades** (1 segundo em QPC? ou 1ms em ticks?) desde `lastAnimTime`.
    *   Se sim: Avança `animPhase` (+1 ou -1). Inverte direção nos limites 0 e 4 (`ping-pong`).
    *   Chama `Surface->Blt` para área de animação (offsets `0x274`..`0x27A`).
5.  **Som:** Se `uVar10 % 4 == 0` (aprox), toca som `FUN_004035b0(0x16, 0x32)`.

### Fase 3: Barra de Progresso / Tempo Restante
1.  Chama `FUN_0040d220(this)` (retorna bool: modo especial ativo?).
2.  Calcula largura da barra: `iVar12 = ( (height - 2) * scaleDenom ) / DAT_00449214` (se modo especial) ou `height - 2`.
3.  Se largura mudou (`this+0x350`): Atualiza e chama `Surface->Blt` (offsets `0x274`..`0x27A`).

### Fase 4: Contador / Timer Numérico
1.  Converte `DAT_004491dc` (tempo global?) para `long` via `__ftol`.
2.  Se mudou (`this+0x9C`): Atualiza e desenha dígitos (offsets `0x294`..`0x29A`).

### Fase 5: Sincronização de Estado dos 6 Jogadores Principais (Loop `this+0x60`)
*Itera 6 slots (índices 0-5? ou time A).*
1.  Copia `entity+0x540` (flags) para `this+0xA0`.
2.  Copia nome da entidade (`ent+0x508`) para `this+0x40`.
3.  Calcula scores convertidos para segundos (`/1000`) -> `DAT_004485a8`..`DAT_004485b8`.
4.  **Loop 6 itens:**
    *   Compara `this+0x60[i]` com score calculado. Se diferente: Atualiza e desenha (offsets relativos `0x244`, `0x2A6`, `0x2B8`, `0x2BA`).
    *   Calcula largura da barra do player: `((barW - 2) * score) / 1000`.
    *   Se barra mudou (`this+0x74[i]`): Atualiza e desenha mesmo retângulo.

### Fase 6: Loop Principal dos 13 Slots (Jogadores/Espectadores)
*Itera `uStack_2c` de 1 a 12 (13 slots total). Pula o slot do jogador local (`DAT_004491dc`).*
1.  **Carrega Dados do Slot:**
    *   Pega entidade do slot `i`.
    *   Copia Nome (`ent+0x508`) -> `this+0xA4[i*32]`.
    *   Copia Score Bruto (`ent+0x538`) -> `this+0x25C[i]`.
    *   Copia Flag Ativo (`DAT_004491cc[i]`) -> `this+0x28C[i]`.
2.  **Atualiza Score Visível:**
    *   Se jogador inativo (`flag==0`): Score visível = 0.
    *   Senão: Score visível = Score Bruto / 1000.
    *   Se mudou (`this+0x25C[i]`): Desenha nome/score (offsets relativos `+0x9C`, `+0x6A`, `+0x2F0`, `+0x2F2`).
3.  **Atualiza Barra de Progresso do Slot:**
    *   `scaled = ((barMaxW - 2) * scoreVis) / 1000`.
    *   Se mudou (`this+0x29C[i]`): Desenha barra (offsets `+0x9C`, `+0x9E`, `+0x324`, `+0x326`).
4.  **Lógica de Destaque / Seleção (`highlightedSlot` = `this+0x2D4`):**
    *   Se slot **inativo** E era o destacado: Remove destaque (desenha normal), seta `highlightedSlot = -1`.
    *   Se slot **ativo** E não era o destacado: Aplica destaque (desenha highlight), seta `highlightedSlot = i`, redesenha slot.
5.  **Indicador "Morto/Eliminado" (`this+0x25C+0x1F` = flag `isDeadShown`):**
    *   Se inativo E `isDeadShown`: Esconde indicador (desenha normal), zera flag.
    *   Se ativo E `FUN_0040d340(slot) == 0` (morreu?) E !`isDeadShown`: Mostra indicador (desenha highlight), seta flag.
6.  **Indicador "Aviso/Tempo Baixo" (`this+0x25C+0x2A` = flag `isWarningShown`):**
    *   Se inativo OU Score Bruto < 200.000 (200s?): Se flag ativa, remove (desenha normal), zera flag.
    *   Se ativo E Score >= 200.000 E !flag: Mostra aviso (desenha highlight), seta flag.

### Fase 7: UI Global de Destaque (Highlight Geral)
*Verifica `this+0x2D4` (slot destacado) vs `this+0x2C4` (flag highlight ativo).*
*   Se `-1` (ninguém) e flag ativa: Desliga flag, redraw UI highlight (offsets `0x27C`..`0x282`).
*   Se `!= -1` e flag inativa: Liga flag, redraw UI highlight.

### Fase 8: Cálculo de Posições Finais (Ranking)
*Usa `DAT_004491da` (Vencedor), `DAT_004491dc._2_2_` (2º Lugar), `DAT_004491e0` (3º?), `DAT_004491dc` (Local).*
1.  **Vencedor (`this+0x2C8`):** Se `winner == local`: `0xFFFFFFFF` (não mostra?). Senão: índice relativo `(winner - local - 1) mod 13`.
2.  **Runner-up (`this+0x2CC`, `this+0x2D0`):** Lógica similar complexa de índice circular relativo ao jogador local.
3.  **Flag `this+0x2C0`:** `1` se há runner-up válido, `0` caso contrário.

### Fase 9: Renderização Final e Callbacks
1.  `FUN_0040a060(*this)`: Provavelmente `BeginScene` ou `Present` prep.
2.  `FUN_0040c260(this, param_1)`: Renderização principal da cena/UI.
3.  `FUN_0040cc00(this)`: Pós-processamento / `EndScene`.
4.  **Debug/Log Check:** Se `DAT_00449218` e `DAT_00449210` ativos e device ok (`this+0xC+0x30==0`):
    *   Formata string de debug (caminho `E:\WORK\VSS\APP\BBB...`).
    *   `FUN_004066e0`: Desenha texto de debug na tela.
5.  `FUN_00406870(this+0x4)`: Flush / Present final.

---

## 4. Chamadas Importantes (Imports / Engine)

| Endereço | Nome Provável | Descrição |
| :--- | :--- | :--- |
| `FUN_0042b660` | `QueryPerformanceCounter` | Obtém timestamp de alta resolução (64-bit). |
| `FUN_0040d2f0` | `IsPaused` / `CheckMenu` | Verifica estado de jogo (retorna 0 se rodando). |
| `FUN_0040d220` | `IsSpecialMode` | Verifica flag de modo especial (bonus round?). |
| `FUN_0040d340` | `CheckPlayerDead` | Verifica condição de eliminação por slot. |
| `FUN_00429e30` | `LogError` / `Assert` | Formata string de debug em `DAT_004495d0` (path `E:\WORK\VSS\APP\BBB...`). |
| `FUN_004381e5` | `sprintf` / `FormatString` | Formata `_%s_%d____%s` no buffer `DAT_00448ee8`. |
| `FUN_004035b0` | `PlaySound` | Toca efeito sonoro (ID 0x16, volume 0x32). |
| `FUN_0040a060` | `BeginRender` | Prepara frame. |
| `FUN_0040c260` | `RenderUI` | Desenha toda a UI (chamada principal de draw). |
| `FUN_0040cc00` | `EndRender` | Finaliza frame. |
| `FUN_004066e0` | `DrawText` | Desenha string na superfície (`this+0x4`). |
| `FUN_00406870` | `Present` / `Flip` | Apresenta backbuffer. |
| `*(code **)(*DAT_00448fb4 + 0x30)` | `IDirectDrawSurface7::Blt` | **Chamada crítica:** Copia retângulos (sprites, barras, textos) para a superfície. Usado ~20x por frame. |

---

## 5. Pseudocódigo Limpo (C++ Estilizado)

```cpp
// Inferência de tipos baseada no uso
struct PlayerEntity {
    int field_1FC; // Score 1
    int field_200; // Score 2
    int field_204; // Score 3
    int field_208; // Score 4 (Down?)
    int field_20C; // Score 5 (Up?)
    int field_234; // Special Mode Flag
    short field_238; // Input Left/Right?
    short field_23C; // Input Up/Down?
    short field_240; // Input Action 1
    short field_244; // Input Action 2
    short field_248; // Input Action 3
    short field_254; // Special Target Slot (+1)
    char  name[64];  // Offset 0x508
    int   flags;     // Offset 0x540
    int   rawScore;  // Offset 0x538
};

struct UILayout { // DAT_004495c0
    short rects[512]; // Coordenadas x1,y1,x2,y2 para Blt
};

class CGameHUD {
    // ... vftable ...
    void*           pRenderSurface;   // +0x04
    CDevice*        pDevice;          // +0x0C
    int             baseIndex;        // +0x34
    int             scaleDenom;       // +0x3C
    char            localName[64];    // +0x40
    int             inputCurr[6];     // +0x88
    int             entityFlags;      // +0xA0
    char            playerNames[13][32]; // +0xA4
    int             playerRawScore[13];  // +0x25C
    byte            playerActive[13];    // +0x28C
    int             playerScaledScore[13]; // +0x29C
    int             highlightedSlot;     // +0x2D4
    int             highlightDirty;      // +0x2C4
    int             winnerRelIdx;        // +0x2C8
    int             runnerUpRelIdx;      // +0x2CC
    int             localRelIdx;         // +0x2D0
    int             specialMode;         // +0x2B4
    int             specialSlot;         // +0x2B8
    char            statusStr[64];       // +0x330
    int             progressBarWidth;    // +0x350
    int             animPhase;           // +0x360 (0..4 ping-pong)
    int             animDir;             // +0x364 (+1/-1)
    LONGLONG        lastAnimTime;        // +0x368
    LONGLONG        lastInputTime;       // +0x370
    int             inputToggle;         // +0x378 (0/1)

public:
    void __thiscall UpdateFrame(int* pRenderParams) {
        // --- Globals (Inferidos) ---
        extern CGameApp*   g_pApp;           // DAT_0044958c
        extern uint16      g_LocalPlayerID;  // DAT_004491dc
        extern UILayout*   g_pUILayout;      // DAT_004495c0
        extern IDirectDrawSurface7* g_pSurface; // DAT_00448fb4
        extern uint        g_TickCurrent;    // DAT_00449214
        extern uint        g_TickLast;       // DAT_00449210
        extern int*        g_ConfigLimits;   // DAT_004495b4
        extern byte        g_PlayerActiveFlags[13]; // DAT_004491cc
        extern uint16      g_WinnerID;       // DAT_004491da
        extern uint16      g_RunnerUpID;     // DAT_004491dc._2_2_
        extern uint16      g_ThirdPlaceID;   // DAT_004491e0
        extern int         g_UIDirtyFlag;    // DAT_00449220
        extern int         g_DebugActive;    // DAT_00449218

        // Temp array for input normalization
        int newInputState[6]; // DAT_004485a8

        // 1. GET TIME & PLAYER ENTITY
        LONGLONG now = QueryPerformanceCounter(); // FUN_0042b660
        PlayerEntity* pLocalEnt = g_pApp->GetEntity(g_LocalPlayerID);

        // 2. INPUT THROTTLE (500ms / 0.5s)
        // now - lastInputTime > 5000000 (QPC ticks? assuming 10MHz freq -> 0.5s)
        if ( (now - this->lastInputTime) > 5000000 ) {
            this->lastInputTime = now;
            this->inputToggle = 1 - this->inputToggle; // Double buffer toggle

            // Normalize 6 inputs from Entity to -1, 0, 1
            newInputState[0] = Sign(pLocalEnt->field_20C); // Up
            newInputState[1] = Sign(pLocalEnt->field_208); // Down
            newInputState[2] = Sign(pLocalEnt->field_1FC); // Left
            newInputState[3] = Sign(pLocalEnt->field_200); // Right
            newInputState[4] = Sign(pLocalEnt->field_238); // Act1
            newInputState[5] = Sign(pLocalEnt->field_23C); // Act2

            // 3. UPDATE INPUT SPRITES (6 buttons)
            for (int i = 0; i < 6; i++) {
                if (this->inputCurr[i] != newInputState[i]) {
                    // Blt Sprite: g_pUILayout->rects[0x21C/2 + i*?], fixed dest 0x2B8, 0x2BA
                    g_pSurface->Blt( GetSrcRect(i, newInputState[i]), GetDestRect(i) );
                }
                // Apply toggle: if toggle==0, input is 'consumed' (set 0), else hold
                this->inputCurr[i] = (this->inputToggle == 0) ? 0 : newInputState[i];
            }

            // 4. SPECIAL MODE LOGIC
            this->specialMode = 0;
            if (pLocalEnt->field_234 != 0 && pLocalEnt->field_254 != 0) {
                int targetSlot = (uint16)pLocalEnt->field_254 - 1 - (g_LocalPlayerID < pLocalEnt->field_254);
                this->specialSlot = targetSlot;
                this->specialMode = (pLocalEnt->field_234 < 0) ? -1 : 1; // Direction?
                // Draw Special Mode Indicator
                g_pSurface->Blt( GetSpecialSrcRect(this->specialSlot), GetSpecialDestRect() );
            }
            this->specialModeActive = this->specialMode; // this+0x2B4
        }

        // 5. ANIMATION TIMER (1s cycle ping-pong 0-4)
        uint frameDelta = g_TickCurrent - g_TickLast;
        if ( IsPaused(this) || frameDelta > 50 ) { // FUN_0040d2f0
            this->animPhase = 0; this->animDir = 1; this->lastAnimTime = now;
        } else if ( (now - this->lastAnimTime) > 1000000 ) { // 1 second
            this->lastAnimTime = now;
            if (this->animPhase == 0) this->animDir = 1;
            else if (this->animPhase == 4) this->animDir = -1;
            this->animPhase += this->animDir;
            // Draw Anim Frame
            g_pSurface->Blt( g_pUILayout->rects[0x274], g_pUILayout->rects[0x278] ); // Fixed rect
        }
        // Sound tick every 4 frames approx
        if ( (frameDelta & 3) == 0 ) PlaySound(0x16, 0x32); // FUN_004035b0

        // 6. PROGRESS BAR (Main Timer)
        int barHeight = g_pUILayout->rects[0x278] - 2;
        int targetWidth = IsSpecialMode(this) ? (barHeight * this->scaleDenom) / g_TickCurrent : barHeight; // FUN_0040d220
        if (this->progressBarWidth != targetWidth) {
            this->progressBarWidth = targetWidth;
            g_pSurface->Blt( ... ); // Update bar rect
        }

        // 7. NUMERIC TIMER (Global Counter)
        int globalCount = (int)__ftol(g_LocalPlayerID); // Weird cast, likely global timer var
        if (this->timerValue != globalCount) {
            this->timerValue = globalCount;
            g_pSurface->Blt( ... ); // Draw digits (rects 0x294)
        }

        // 8. TOP 6 PLAYERS SCORE BARS (Fixed slots 0-5?)
        // Sync names/flags from entities
        for (int i = 0; i < 6; i++) {
            PlayerEntity* pEnt = g_pApp->GetEntity(i); // Assuming index mapping
            this->entityFlags = pEnt->flags;
            strcpy(this->localName, pEnt->name); // Only first? Or loop? Code copies to +0x40 once.
            
            // Scores in seconds
            newInputState[0] = pEnt->field_20C / 1000;
            newInputState[1] = pEnt->field_208 / 1000;
            newInputState[2] = pEnt->field_1FC / 1000;
            newInputState[3] = pEnt->field_200 / 1000;
            newInputState[4] = pEnt->field_204 / 1000;
            newInputState[5] = pEnt->field_238 / 1000; // Check offsets match
        }
        for (int i = 0; i < 6; i++) {
            if (this->playerScoreUI[i] != newInputState[i]) {
                this->playerScoreUI[i] = newInputState[i];
                if (g_UIDirtyFlag) DrawScoreBar(i, newInputState[i]); // Rects relative 0x244, 0x2A6
            }
            // Scaled Bar Width
            int scaledW = ((g_pUILayout->rects[0x2B8] - 2) * this->playerScoreUI[i]) / 1000;
            if (this->playerBarWidth[i] != scaledW) {
                this->playerBarWidth[i] = scaledW;
                if (g_UIDirtyFlag) DrawScoreBar(i, newInputState[i]); // Same rect call updates bar
            }
        }

        // 9. MAIN 13 PLAYER LOOP (Slots 1-12, skip Local)
        int currentHighlight = -1;
        for (int slot = 1; slot < 13; slot++) {
            if (slot == g_LocalPlayerID) continue;

            PlayerEntity* pEnt = g_pApp->GetEntity(slot);
            
            // Copy Name (32 bytes)
            strcpy(&this->playerNames[slot][0], pEnt->name);
            // Copy Raw Score
            this->playerRawScore[slot] = pEnt->rawScore;
            // Copy Active Flag
            this->playerActive[slot] = g_PlayerActiveFlags[slot];

            // 9a. Update Visible Score (Div 1000 if active)
            int visibleScore = this->playerActive[slot] ? (this->playerRawScore[slot] / 1000) : 0;
            if (this->playerRawScore[slot] != visibleScore) { // Check uses raw vs calculated? Code: *puVar16 != *piStack_28 / 1000
                 this->playerRawScore[slot] = visibleScore; // Overwrites raw? No, puVar16 is +0x25C. Code: *puVar16 = ... / 1000.
                 // Actually code writes calculated to +0x25C (overwriting raw? or separate array? Offset +0x25C is playerRawScore).
                 // Inferência: +0x25C armazena o score *visível* (já div 1000) para comparação rápida.
                 DrawPlayerNameScore(slot); // Rects +0x9C, +0x6A, 0x2F0, 0x2F2
            }

            // 9b. Update Scaled Bar (0-1000)
            int barMax = g_pUILayout->rects[0x324] - 2;
            int scaledBar = (barMax * visibleScore) / 1000;
            if (this->playerScaledScore[slot] != scaledBar) {
                this->playerScaledScore[slot] = scaledBar;
                DrawPlayerBar(slot); // Rects +0x9C, +0x9E, 0x324, 0x326
            }

            // 9c. Highlight Logic (Mouseover/Selection?)
            if (!this->playerActive[slot]) {
                if (this->highlightedSlot == slot) {
                    RemoveHighlight(slot); this->highlightedSlot = -1;
                }
            } else {
                if (this->highlightedSlot != slot) {
                    if (this->highlightedSlot != -1) RemoveHighlight(this->highlightedSlot);
                    ApplyHighlight(slot); this->highlightedSlot = slot;
                }
            }

            // 9d. Dead Indicator (Flag at +0x25C[slot] + 0x1F -> puVar16[0x1F])
            bool isDead = (this->playerActive[slot] == 0) || (CheckPlayerDead(slot) == 0); // FUN_0040d340
            bool& deadShown = this->playerDeadFlag[slot]; // puVar16[0x1F]
            if (isDead && !deadShown) { ShowDeadIcon(slot); deadShown = true; }
            else if (!isDead && deadShown) { HideDeadIcon(slot); deadShown = false; }

            // 9e. Warning Indicator (Low Time < 200s -> 200000ms) (Flag at +0x2A -> puVar16[0x2A])
            bool lowTime = (this->playerRawScore[slot] < 200000); // Raw score in ms
            bool& warnShown = this->playerWarnFlag[slot]; // puVar16[0x2A]
            if ((!this->playerActive[slot] || lowTime) && warnShown) { HideWarnIcon(slot); warnShown = false; }
            else if (this->playerActive[slot] && !lowTime && !warnShown) { ShowWarnIcon(slot); warnShown = true; }
        }

        // 10. GLOBAL HIGHLIGHT UI (Top bar indicator?)
        if (this->highlightedSlot == -1) {
            if (this->highlightDirty) { this->highlightDirty = 0; DrawGlobalHighlight(0); }
        } else {
            if (!this->highlightDirty) { this->highlightDirty = 1; DrawGlobalHighlight(1); }
        }

        // 11. RANKING CALCULATION (Relative Indices)
        // Winner
        if (g_WinnerID == g_LocalPlayerID) this->winnerRelIdx = -1;
        else this->winnerRelIdx = (g_WinnerID - g_LocalPlayerID - 1 + 13) % 13; // Circular diff

        // Runner Up / 2nd Place
        if (g_RunnerUpID == g_LocalPlayerID) { this->runnerUpRelIdx = -1; this->localRelIdx = 0; this->hasRunnerUp = 0; }
        else if (g_ThirdPlaceID == g_LocalPlayerID) { // DAT_004491e0
            this->runnerUpRelIdx = (g_RunnerUpID - g_LocalPlayerID - 1 + 13) % 13;
            this->localRelIdx = -1; this->hasRunnerUp = 1;
        }
        else {
            this->runnerUpRelIdx = (g_RunnerUpID - g_LocalPlayerID - 1 + 13) % 13;
            this->localRelIdx = (g_ThirdPlaceID - g_LocalPlayerID - 1 + 13) % 13;
            this->hasRunnerUp = 1;
        }

        // 12. FINAL RENDER PIPELINE
        BeginRender(this); // FUN_0040a060
        RenderUI(this, pRenderParams); // FUN_0040c260
        EndRender(this); // FUN_0040cc00

        // 13. DEBUG OVERLAY
        if (g_DebugActive && g_TickLast != 0 && this->pDevice->field_30 == 0) {
            char* debugStr = (g_ConfigLimits[4] < 0x138) 
                ? LogError("E:\\WORK\\VSS\\APP\\BBB...", 0x4A, 0xA412, 0x137) // FUN_00429e30
                : g_ConfigLimits[0x9B8/4]; // Pointer from struct
            DrawText(this->pRenderSurface, debugStr, -1, 1); // FUN_004066e0
        }
        Present(this->pRenderSurface); // FUN_00406870
    }

private:
    // Helpers inferidos
    int Sign(int val) { return (val < 0) ? -1 : (val > 0) ? 1 : 0; }
    void DrawPlayerNameScore(int slot) { /* Blt call with calculated rects */ }
    void DrawPlayerBar(int slot) { /* Blt call */ }
    void ApplyHighlight(int slot) { /* Blt Highlight Sprite */ }
    void RemoveHighlight(int slot) { /* Blt Normal Sprite */ }
    void ShowDeadIcon(int slot) { /* Blt Skull/Cross */ }
    void HideDeadIcon(int slot) { /* Blt Normal */ }
    void ShowWarnIcon(int slot) { /* Blt Warning */ }
    void HideWarnIcon(int slot) { /* Blt Normal */ }
    void DrawGlobalHighlight(int on) { /* Blt Rects 0x27C */ }
};
```

---

## 6. Observações Finais e Inferências Críticas

1.  **Arquitetura de Double Buffer de Input:** O uso de `inputToggle` (`this+0x378`) alternando a cada 500ms sugere um sistema onde o input é "consumido" a cada meio segundo para evitar repetição rápida (auto-repeat) ou para sincronizar com a taxa de atualização do servidor/rede (turn-based?).
2.  **DirectDraw `Blt` Direto:** A função **não** usa `IDirectDrawSurface::Lock`/memcpy. Ela chama `Blt` (offset `+0x30` do vtable da surface) **dezenas de vezes por frame** para compor a UI (sprites de setas, barras, números, nomes). Isso é típico de engines 2D antigas (Continuum/Subspace style) onde a UI é uma composição de "tiles" na VRAM.
3.  **Timers:** Existem **três** sistemas de tempo distintos:
    *   `QueryPerformanceCounter` (QPC) para throttles internos (500ms input, 1s animação).
    *   `DAT_00449210/14` (Ticks `GetTickCount` ou `timeGetTime`) para delta de frame e barra de progresso principal.
    *   Scores das entidades em **milissegundos** (divididos por 1000 para exibição em segundos).
4.  **Estrutura de Dados "Array of Structures" vs "Structure of Arrays":** O objeto `this` mistura ambos. Arrays paralelos para jogadores (`playerNames`, `playerRawScore`, `playerScaledScore`, `playerActive`, `playerDeadFlag`, `playerWarnFlag`) são indexados pelo `slot` (0-12).
5.  **Strings de Debug Hardcoded:** O caminho `E:\WORK\VSS\APP\BBB_______API_Ba...` confirma o ambiente de build (Visual SourceSafe, projeto "BBB", build "API_Ba"). A verificação `DAT_004495b4[4] < 0x138` (312) parece ser um "Assert" ou log condicional a um contador de frames/entidades.
6.  **Coordenadas Hardcoded no Layout:** Todos os `Blt` usam offsets fixos no `DAT_004495c0` (ex: `0x21C`, `0x274`, `0x2F0`, `0x324`). Isso indica um arquivo de layout (`.ini`, `.dat`, ou recurso compilado) carregado no início que define a posição de cada elemento da HUD.