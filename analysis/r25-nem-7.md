# Relatório de Análise: `RenderInterface` (BBB 2002 - 0x0040B4C0)

## 1. Visão Geral
**Função:** `RenderInterface` (Método `thiscall` de uma classe gerenciadora de UI, provável `CInterface` ou `CGameUI`).
**Tamanho:** ~3481 bytes (função grande, monolítica).
**Propósito:** Loop principal de atualização e renderização da interface do usuário. Sincroniza estado do jogo (tempo, votos, participantes) com elementos visuais (sprites, textos, barras de progresso) via uma API de renderização (`DAT_00448fb4`).

**Padrão Geral:** Polling de tempo (`FUN_0042b660`), comparação de estado anterior vs atual, e emissão de comandos de draw (`offset 0x30` na vtable do renderer) apenas quando há mudanças (dirty flags).

---

## 2. Estrutura de Dados Inferida (`this` / `CInterface`)

| Offset | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x00` | `void**` | `vfptr` | Ponteiro para vtable. |
| `+0x34` | `int` | `baseCounter` | Contador base para validação de limites (ver `0x12d` = 301). |
| `+0x3C` | `int` | `voteTotal` | Total de votos (usado para cálculo de barra de progresso). |
| `+0x40` | `char[64]` | `leaderName` | Nome do líder atual (copiado de `player+0x508`). |
| `+0x60` | `int[6]` | `contestantVoteCounts` | Votos atuais dos 6 participantes (atualizados a cada tick). |
| `+0x78` | `int[6]` | `contestantVoteBars` | Valor calculado da barra de progresso (0-1000) para cada participante. |
| `+0x88` | `int[6]` | `dirtyFlags_main` | Flags de sujeira para 6 elementos principais da UI (ex: avatares, status). |
| `+0x9C` | `int` | `lastGameTime` | Último tempo de jogo processado (segundos, via `__ftol`). |
| `+0xA0` | `int` | `leaderScore` | Pontuação do líder (`player+0x540`). |
| `+0xA4` | `char[64]` | `hoverName` | Nome do participante sob cursor/seleção (loop 1-6). |
| `+0xE4` | `uint[6]` | `hoverScores` | Pontuações dos participantes no loop (offset `+0x538`). |
| `+0xFC` | `byte[6]` | `hoverStatus` | Status ativo/inativo (`DAT_004491cc[index]`). |
| `+0x104` | `int[6]` | `hoverVoteCounts` | Votos atuais / 1000 dos participantes no loop. |
| `+0x11C` | `int[6]` | `hoverVoteBars` | Barras de progresso calculadas para o loop. |
| `+0x25C` | `int` | `selectedIndex` | Índice do participante selecionado (0-5). |
| `+0x26C` | `short` | `rect_main_x` | Coordenadas do retângulo principal da UI (x, y, w, h). |
| `+0x274` | `short` | `rect_blink_x` | Retângulo do elemento piscante (timer). |
| `+0x294` | `short` | `rect_time_x` | Retângulo do contador de tempo. |
| `+0x2B4` | `int` | `voteAnimState` | Estado da animação de voto (-1, 0, 1). |
| `+0x2B8` | `int` | `voteAnimTarget` | Índice alvo da animação de voto. |
| `+0x2D4` | `int` | `highlightedIndex` | Índice destacado atualmente (-1 = nenhum). |
| `+0x330` | `char[64]` | `formattedStringBuffer` | Buffer para formatação de strings (`%s %d...`). |
| `+0x360` | `int` | `blinkPhase` | Fase da piscada (0 a 4, ping-pong). |
| `+0x364` | `int` | `blinkDir` | Direção da piscada (+1 / -1). |
| `+0x368` | `longlong` | `lastBlinkTime` | Timestamp da última atualização de piscada. |
| `+0x370` | `longlong` | `lastMainUpdateTime` | Timestamp da última atualização principal (500ms throttle). |
| `+0x378` | `int` | `toggleState` | Estado toggle 0/1 (alterna a cada 500ms). |

---

## 3. Variáveis Globais Críticas

| Endereço | Nome Sugerido | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `DAT_0044958C` | `g_gameContext` | `void**` | Contexto global do jogo. `+0x40` aponta para array de jogadores. |
| `DAT_004491DC` | `g_currentPlayerIndex` | `short` | Índice do jogador local (0-5). |
| `DAT_004495C0` | `g_renderer` | `CRenderer**` | Instância do renderizador (vtable em `+0x30` = `DrawRect`/`DrawSprite`). |
| `DAT_00448FB4` | `g_renderAPI` | `void**` | Vtable da API de renderização (offset `0x30` = `DrawPrimitive`). |
| `DAT_00449210` / `DAT_00449214` | `g_voteStartTime` / `g_voteEndTime` | `int` | Timestamps de início/fim da votação (ticks). |
| `DAT_00449220` | `g_uiDirtyGlobal` | `int` | Flag global para forçar redraw da UI. |
| `DAT_004491CC` | `g_playerActiveFlags` | `byte[6]` | Flags de jogador ativo/conectado. |
| `DAT_004485A8`..`DAT_004485BC` | `g_tempVoteStates` | `int[6]` | Buffer temporário para estados de voto (-1, 0, 1). |
| `DAT_004495B0` | `g_soundSys` | `void*` | Sistema de som (usado em `FUN_004035b0` para SFX de tick). |
| `DAT_004495B4` | `g_screenRes` | `int*` | Resolução da tela (`[4]` = altura). |
| `DAT_004495D0` | `g_logBuffer` | `void*` | Buffer de log/debug (`FUN_00429e30`). |

---

## 4. Lógica Detalhada por Blocos

### 4.1. Throttle Principal (500ms) & Toggle de Estado
```c
// 0x0040B4C0 - Início
lVar23 = FUN_0042b660(DAT_0044BA00); // QueryPerformanceCounter (high-res timer)
```
*   Compara `lVar23` com `this+0x370` (`lastMainUpdateTime`).
*   **Condição:** Se passou **> 5.000.000 ticks** (~500ms @ 10MHz QPC) **OU** lógica de overflow de 64-bit.
*   **Ação:**
    1.  Atualiza `lastMainUpdateTime`.
    2.  Inverte `toggleState` (`this+0x378` = `1 - toggleState`).
    3.  Lê estrutura do jogador local (`iVar6 = player[g_currentPlayerIndex]`).
    4.  **Calcula `g_tempVoteStates` (0x4485A8..0x4485BC):**
        *   Lê offsets `player+0x238` a `player+0x248` (6 inteiros: votos recebidos? status?).
        *   Normaliza para **-1, 0, 1** (negativo, zero, positivo).
    5.  **Sync UI Principal (`dirtyFlags_main` @ `this+0x88`):**
        *   Loop 6 iterações.
        *   Se `dirtyFlag != 0` OU `tempVoteState != 0` -> Chama `DrawPrimitive` (offset `0x30`) com coordenadas de `g_renderer+0x21C` (array de 6 retângulos).
        *   Atualiza `dirtyFlag = (toggleState == 0) ? 0 : tempVoteState`. **Efeito:** Pisca o ícone de voto a cada 500ms se houver voto ativo.
    6.  **Lógica de Voto do Jogador Local (`voteAnimState` @ `this+0x2B4`):**
        *   Lê `player+0x234` (voto alvo?) e `player+0x254` (max votos?).
        *   Calcula `voteAnimState` (-1, 0, 1) similar ao acima.
        *   Se mudou (`!= this+0x2B4`):
            *   Atualiza `voteAnimTarget` (`this+0x2B8`) com índice do voto (baseado em `DAT_004491DC`).
            *   Chama `DrawPrimitive` para o sprite de voto (`g_renderer+0x2F8` array).
    7.  **Atualiza Nome do Líder (`this+0x40`):**
        *   Copia `player+0x508` (nome) para buffer local.
        *   Atualiza `leaderScore` (`this+0xA0`) de `player+0x540`.

### 4.2. Timer de Votação & Piscada (Blink) - 1 Segundo
```c
uVar10 = DAT_00449214 - DAT_00449210; // Duração total da votação
iVar11 = ResetInterfaceCounter((int)this); // Verifica se contador zerou?
```
*   **Throttle:** 1.000.000 ticks (~100ms? ou 1s dependendo da frequência QPC). Usa `this+0x368` (`lastBlinkTime`).
*   **Máquina de Estados `blinkPhase` (`this+0x360`) / `blinkDir` (`this+0x364`):**
    *   Estado 0 -> Dir +1.
    *   Estado 4 -> Dir -1.
    *   `blinkPhase += blinkDir` (Ping-pong 0,1,2,3,4,3,2,1...).
    *   Chama `DrawPrimitive` em `g_renderer+0x274` (Retângulo do timer).
*   **Som:** Se `(voteDuration & 3) == 0` (a cada 4 ticks ~400ms?), toca som `FUN_004035b0(g_soundSys, 0x16, 0x32)` (Tick sonoro).
*   **Barra de Progresso do Tempo (`this+0x350`):**
    *   Calcula `progress = (timerWidth * voteElapsed) / voteTotalDuration`.
    *   Se `SetInterfaceFlag` retorna 0 (votação ativa?), usa cálculo proporcional. Senão, mostra cheio.
    *   Atualiza `DrawPrimitive` em `g_renderer+0x274` se mudou.

### 4.3. Relógio do Jogo (Tempo Real)
```c
lVar23 = __ftol(); // Converte float (tempo de jogo?) para int (segundos)
```
*   Compara com `this+0x9C` (`lastGameTime`).
*   Se mudou: Atualiza `DrawPrimitive` em `g_renderer+0x294` (HUD do relógio).

### 4.4. Loop dos 6 Participantes (Avatar/Status/Votos)
```c
piStack_20 = &g_tempVoteStates; // Fonte de verdade dos votos (-1,0,1)
piVar18 = this+0x60;            // Destino: contestantVoteCounts
```
*   **Fonte de Dados:** `player = g_gameContext->players[g_currentPlayerIndex]`.
*   **Campos Lidos do Player (Offsets relativos ao player base):**
    *   `+0x20C` .. `+0x220` (6 ints): Votos brutos (divididos por 1000 -> `contestantVoteCounts`).
    *   `+0x508` (char*): Nome.
    *   `+0x538` (int): Score total.
    *   `+0x540` (int): Score líder? (Já lido antes).
*   **Loop 6x (Índice `uStack_2c` 1..6):**
    1.  **Nome (`this+0xA4`):** Copia `player+0x508` para buffer de hover.
    2.  **Score (`this+0xE4`):** Copia `player+0x538`.
    3.  **Status Ativo (`this+0xFC`):** `g_playerActiveFlags[index]`.
    4.  **Votos (`this+0x104`):** `player_votes[index] / 1000`. Zera se inativo.
        *   Chama `DrawPrimitive` (`g_renderer+0x2C4` array) se mudou e `g_uiDirtyGlobal`.
    5.  **Barra de Progresso (`this+0x11C`):**
        *   `bar = (spriteWidth * votes) / 1000`.
        *   Chama `DrawPrimitive` (`g_renderer+0x2C4`) se mudou.
    6.  **Destaque/Seleção (`this+0x2D4`):**
        *   Se jogador **inativo** OU **votos < 800.000**: Remove destaque anterior (desenha sprite "off" em `g_renderer+0x2C4`).
        *   Se jogador **ativo** E **votos >= 800.000**: Aplica destaque (desenha sprite "on" no índice atual, limpa anterior).

### 4.5. Formatação de String (Debug/HUD)
```c
FUN_004381e5(&DAT_00448EE8, "%s %d...", ...); // sprintf
```
*   Formata string em buffer global `DAT_00448EE8`.
*   Compara com `this+0x330` (`formattedStringBuffer`) via `strcmp` manual.
*   Se diferente: Copia para `this+0x330` e chama `DrawPrimitive` em `g_renderer+0x26C` (Área de texto dinâmico).

### 4.6. Validação de Limites (Asserts/Debug)
```c
iVar11 = this+0x34 + 0x12D; // baseCounter + 301
if (g_screenRes[4] <= iVar11) LogError(..., iVar11); // Altura tela < contador?
if (g_screenRes[4] < 0x12D) LogError(..., 300);      // Altura tela < 300?
```
*   Verifica se a resolução vertical suporta a UI (mínimo 300px, ideal > `counter+301`).

---

## 5. Funções Externas / API de Renderização

| Endereço / Offset | Assinatura Inferida | Descrição |
| :--- | :--- | :--- |
| `FUN_0042B660` | `longlong QueryPerfCounter()` | Timer de alta precisão. |
| `__ftol` | `int ftol(float)` | Conversão float->int (tempo de jogo). |
| `FUN_0040D2F0` (`ResetInterfaceCounter`) | `int ResetCounter(CInterface*)` | Verifica/Reseta contador interno. |
| `FUN_0040D220` (`SetInterfaceFlag`) | `int GetVoteState(CInterface*)` | Retorna 0 se votação ativa, !=0 se finalizada. |
| `FUN_004381E5` | `void sprintf(char*, fmt, ...)` | Formatação de string. |
| `FUN_00429E30` | `void LogError(void*, file, line, code, val)` | Logger de assert/debug. |
| `FUN_004035B0` | `void PlaySound(void*, id, vol)` | Toca efeito sonoro (Tick de votação). |
| `g_renderAPI[0x30]` | `void DrawPrimitive(x, y, w, h)` | **Draw Call Principal.** Desenha sprite/retângulo texturizado nas coordenadas dadas. |

**Estrutura `g_renderer` (DAT_004495C0) - Offsets de Coordenadas (Shorts):**
| Offset | Array/Elemento | Uso |
| :--- | :--- | :--- |
| `+0x21C` | `Rect[6]` | Avatares/Status Principais (Loop 0x88). |
| `+0x26C` | `Rect` | Área de Texto Dinâmico (Buffer 0x330). |
| `+0x274` | `Rect` | Timer / Barra de Progresso (Piscada). |
| `+0x294` | `Rect` | Relógio do Jogo (HUD). |
| `+0x2C4` | `Rect[6]` | Votos / Barras / Destaque (Loop Participantes). |
| `+0x2F8` | `Rect[6]` | Sprites de Animação de Voto (Local). |
| `+0x324` | `Rect` | Sprite compartilhado (Barra de voto alvo?). |

---

## 6. Plano de Reimplementação (`src/`)

### 6.1. Arquitetura Sugerida (C++17/20)

```cpp
// src/core/TimeManager.h
class TimeManager {
    LARGE_INTEGER frequency_;
    LARGE_INTEGER lastMainUpdate_;
    LARGE_INTEGER lastBlinkUpdate_;
    int blinkPhase_ = 0;
    int blinkDir_ = 1;
public:
    void Init();
    bool ShouldMainUpdate(); // 500ms
    bool ShouldBlinkUpdate(); // ~1s / 1M ticks
    void UpdateBlink(); // Ping-pong 0-4
    int GetBlinkPhase() const;
    int GetGameTimeSeconds(); // Wrapper __ftol equivalent
};

// src/game/GameState.h
struct ContestantData {
    int id;
    std::string name;
    int score;
    int votesRaw;      // player+0x20C
    int voteStatus;    // player+0x238 (-1,0,1 normalized)
    bool isActive;     // DAT_004491CC
    // Calculados:
    int votesDisplay;  // votesRaw / 1000
    int voteBarProgress; // (width * votesDisplay) / 1000
};

class GameState {
    std::array<ContestantData, 6> contestants_;
    int localPlayerIndex_;
    int voteStartTime_, voteEndTime_;
    int leaderIndex_;
    int leaderScore_;
public:
    void UpdateFromMemory(void* gameContext); // Ponteiro para DAT_0044958C
    const ContestantData& GetLocalPlayer() const;
    const std::array<ContestantData, 6>& GetAll() const;
    // ... getters para tempo de votação, líder, etc.
};

// src/ui/InterfaceRenderer.h
class IRenderAPI {
public:
    virtual void DrawPrimitive(int x, int y, int w, int h) = 0;
    virtual ~IRenderAPI() = default;
};

struct UIRect { short x, y, w, h; };

class InterfaceRenderer {
    IRenderAPI* api_;
    // Layout fixo (carregado de DAT_004495C0 ou config)
    std::array<UIRect, 6> mainAvatars_;
    UIRect textArea_;
    UIRect timerBar_;
    UIRect gameClock_;
    std::array<UIRect, 6> contestantPanels_;
    std::array<UIRect, 6> voteAnimSprites_;
    UIRect sharedVoteSprite_;

    // Estado Interno (Dirty Flags)
    std::array<int, 6> mainDirtyFlags_{};
    int toggleState_ = 0;
    int lastVoteAnimState_ = 0;
    int highlightedIndex_ = -1;
    std::string lastFormattedText_;
    int lastGameTime_ = -1;
    int lastVoteProgress_ = -1;

public:
    InterfaceRenderer(IRenderAPI* api, void* rendererData); // Carrega offsets do g_renderer
    void Render(const GameState& state, TimeManager& time);
private:
    void RenderMainAvatars(const GameState& state);
    void RenderVoteAnimation(const GameState& state);
    void RenderTimerBar(const GameState& state, TimeManager& time);
    void RenderGameClock(const GameState& state);
    void RenderContestantPanels(const GameState& state);
    void RenderFormattedText(const GameState& state);
    void DrawIfDirty(int& dirtyFlag, const UIRect& rect, bool condition);
};
```

### 6.2. Separação de Responsabilidades

1.  **`TimeManager`**: Encapsula `QueryPerformanceCounter`, throttles (500ms, 1s), lógica de piscada (ping-pong 0-4). Remove magia de `SBORROW4` e manipulação de `longlong` manual.
2.  **`GameState`**: Camada de **Data Access**. Sabe ler a struct `player` bruta (offsets `0x20C`, `0x238`, `0x508`, etc.) e expor `struct ContestantData` limpa. Isola o "reversing" dos offsets.
3.  **`InterfaceRenderer`**: **Stateless** em relação ao jogo (recebe `GameState` const). Mantém apenas estado de **UI** (dirty flags, último texto renderizado, fase da animação). Implementa o padrão "Draw If Dirty".
4.  **`IRenderAPI`**: Abstração da vtable `DAT_00448FB4`. Permite trocar backend (DirectDraw original -> SDL2/Vulkan/D3D11) sem tocar na lógica de UI.

### 6.3. Mapeamento de Offsets (Configuração Externa)
Não hardcode offsets no C++. Use `struct PlayerOffsets` carregado de JSON/INI ou `constexpr` em header de compatibilidade.
```cpp
// src/compat/BBB2002_Offsets.h
namespace Offsets {
    constexpr int Player_VotesStart = 0x20C;      // 6 ints
    constexpr int Player_VoteStatusStart = 0x238; // 6 ints (-1,0,1)
    constexpr int Player_VoteTarget = 0x234;
    constexpr int Player_VoteMax = 0x254;
    constexpr int Player_Name = 0x508;            // char[64]
    constexpr int Player_TotalScore = 0x538;
    constexpr int Player_LeaderScore = 0x540;
    // Renderer Coords (relative to g_renderer base)
    constexpr int Renderer_MainAvatars = 0x21C;   // Rect[6]
    constexpr int Renderer_TextArea = 0x26C;
    constexpr int Renderer_TimerBar = 0x274;
    constexpr int Renderer_GameClock = 0x294;
    constexpr int Renderer_ContestantPanels = 0x2C4; // Rect[6]
    constexpr int Renderer_VoteAnimSprites = 0x2F8;  // Rect[6]
    constexpr int Renderer_SharedVoteSprite = 0x324;
}
```

### 6.4. Pseudocódigo do Loop Principal (`main.cpp`)

```cpp
int main() {
    // 1. Init Systems
    TimeManager time;
    time.Init();
    
    // Hook/Pointer to original game memory
    void* gameContext = GetGameContextPtr(); // Resolve DAT_0044958C
    void* rendererPtr = GetRendererPtr();    // Resolve DAT_004495C0
    IRenderAPI* renderAPI = new DirectDrawWrapper(rendererPtr); // Or ModernBackend
    
    GameState gameState;
    InterfaceRenderer ui(renderAPI, rendererPtr);

    while (running) {
        // 2. Poll Time
        time.Update();
        
        // 3. Update Game State (Read Memory)
        gameState.UpdateFromMemory(gameContext);
        
        // 4. Render UI (Logic + Draw Calls)
        if (time.ShouldMainUpdate()) {
            ui.Render(gameState, time); // Internamente checa ShouldBlinkUpdate, etc.
        }
        
        // 5. Present
        renderAPI->Present();
    }
}
```

---

## 7. Pontos Críticos & Inferências (⚠️)

1.  **Frequência do Timer (`DAT_0044BA00`):** Assumido `QueryPerformanceFrequency`. 5.000.000 ticks = 500ms implica frequência ~10MHz. Verificar `DAT_0044BA00` no dump original.
2.  **`player+0x238..0x248` (Vote Status):** Lidos como `int`. Normalizados para -1/0/1. **Inferência:** Representam "Voto do público"? "Voto do líder"? "Imunidade"? O código trata como "Estado de Voto Visível".
3.  **`player+0x234` (Vote Target) & `0x254` (Max):** Usados apenas para o jogador local (`voteAnimState`). **Inferência:** Índice de quem o jogador votou e total de votos permitidos.
4.  **`DAT_004491CC` (Active Flags):** Array `byte[6]`. Usado para zerar votos/UI de jogadores eliminados/desconectados.
5.  **`SetInterfaceFlag` (`FUN_0040D220`):** Retorna `int`. Usado para decidir se a barra de tempo é proporcional (0) ou cheia (!=0). **Inferência:** `IsVotingActive()`.
6.  **`ResetInterfaceCounter` (`FUN_0040D2F0`):** Verifica `this+0x34`. **Inferência:** Contador de frames/ticks para timeout de interface.
7.  **Coordenadas `short`:** Todos os retângulos são `short` (x, y, w, h). Cuidado com overflow em resoluções modernas (>32767).
8.  **String Formatting (`FUN_004381E5`):** Formato `"%s %d...` (provavelmente `"%s %d/%d"` ou similar). Buffer `DAT_00448EE8` global -> Copia para `this+0x330`. **Risco:** Buffer overflow se string > 63 chars. Usar `snprintf`.
9.  **Som (`FUN_004035B0`):** Chamado a cada 4 ticks de votação (`uVar10 & 3 == 0`). `0x16` = ID Som, `0x32` = Volume (50).

---

## 8. Checklist de Migração

- [ ] Definir `struct PlayerRaw` com `static_assert(sizeof == expected)`.
- [ ] Implementar `GameState::UpdateFromMemory` com `memcpy` seguro / leitura campo a campo.
- [ ] Implementar `TimeManager` usando `std::chrono::high_resolution_clock` (mapear ticks originais para ns).
- [ ] Implementar `InterfaceRenderer::Render` decompondo os 6 blocos lógicos em métodos privados.
- [ ] Criar `MockRenderAPI` para testes unitários (verificar chamadas `DrawPrimitive` com coords corretas).
- [ ] Migrar globals `DAT_...` para instâncias injetadas (Dependency Injection).
- [ ] Tratar Endianness/Align se portando para 64-bit (ponteiros em offsets `0x508` etc).