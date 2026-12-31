# Análise de Implementação Jogável — BBB 2002  
**Base:** *handlers* de fase limpos (0x00410xxx)  
**Objetivo:** Mapear funções → módulos `src/`, identificar lacunas e esboçar *pseudocódigo C* compilável.

---

## 1. Mapa Função → Módulo (`src/`)

| Função (renomeada) | Endereço | Tamanho | Módulo Sugerido | Responsabilidade Principal |
|---|---|---|---|---|
| `Phase8Handler` | 0x00410050 | ~240 B | `src/phase/phase8.c` | Lógica da fase 8 (gameplay / minigame) |
| `PhaseUIHelper` | 0x00410140 | ~560 B | `src/ui/ui_helpers.c` | Helpers de UI comuns a várias fases |
| `Phase10Init` | 0x00410360 | ~110 B | `src/phase/phase10.c` | Inicialização da fase 10 |
| `Phase12Init` | 0x00410410 | ~300 B | `src/phase/phase12.c` | Inicialização da fase 12 |
| `Phase14Handler` | 0x00410530 | ~1.1 KB | `src/phase/phase14.c` | Handler principal da fase 14 |
| `Phase4Handler` | 0x004109a0 | ~160 B | `src/phase/phase4.c` | Handler da fase 4 |
| `Phase9Handler` | 0x00410a40 | ~80 B | `src/phase/phase9.c` | Handler da fase 9 |
| `PhaseHelper` | 0x00410a90 | ~1.3 KB | `src/core/phase_machine.c` | Máquina de estados / transições genéricas |
| `DrawDoubleSpriteAtOffsets` | 0x00410d30 | ~420 B | `src/render/sprite.c` | Desenha dois sprites com offsets |
| `ToggleSpriteAfterTimer` | 0x00410e10 | ~220 B | `src/render/sprite_timer.c` | Alterna sprite após temporizador |
| `ResetAndInitModeA` | 0x00410ea0 | ~60 B | `src/core/mode_manager.c` | Reset + init do “Modo A” |
| `InitGameLevelOrMode` | 0x00410ee0 | ~130 B | `src/core/game_init.c` | Inicialização de nível/modo global |

> **Convenção:** cada `PhaseXHandler/Init` → `src/phase/phaseX.c/.h`; utilitários compartilhados em `src/ui/`, `src/render/`, `src/core/`.

---

## 2. O Que Falta Para Build Jogável

| Categoria | Itens Ausentes / Incompletos |
|---|---|
| **Core Loop** | `main()`, *game loop* (input → update → render), gerenciador de tempo fixo/varíavel. |
| **State Machine** | Tabela de transições de fase, stack de estados (pause, menu, gameplay), persistência de save. |
| **Input** | Abstração teclado/joystick → ações de jogo (`src/input/`). |
| **Asset Pipeline** | Carregamento de sprites, paletas, maps, áudio (formato original desconhecido). |
| **Render Backend** | Backend real (SDL2, DirectDraw, GDI, etc.) para `DrawDoubleSpriteAtOffsets`. |
| **Audio** | Motor de som/música, hooks em transições de fase. |
| **Phase Implementations** | Corpos completos das 6+ fases (apenas esqueletos conhecidos). |
| **UI System** | Menus, HUD, diálogos, localização (PT-BR). |
| **Collision / Physics** | Nenhuma função de colisão detectada nos handlers. |
| **AI / Logic** | Lógica de oponentes, regras de minigames, pontuação. |
| **Config / INI** | Resolução, controles, dificuldade. |
| **Build System** | CMake / Makefile, *link* de assets, *post-build* copy. |
| **Tests** | Unit tests para `PhaseHelper`, *integration* para transições. |

---

## 3. Pseudocódigo C — Esqueleto Compilável

```c
/* ==== src/core/types.h ==== */
#ifndef TYPES_H
#define TYPES_H
#include <stdint.h>
#include <stdbool.h>

typedef uint32_t u32;
typedef int32_t  i32;
typedef uint16_t u16;
typedef int16_t  i16;
typedef uint8_t  u8;

typedef struct { i16 x, y; } Vec2;
typedef struct { u16 w, h; void *pixels; } Sprite;   /* formato nativo desconhecido */
typedef struct Phase Phase;

typedef enum {
    PHASE_4  = 4,
    PHASE_8  = 8,
    PHASE_9  = 9,
    PHASE_10 = 10,
    PHASE_12 = 12,
    PHASE_14 = 14,
    PHASE_MAX
} PhaseID;

struct Phase {
    PhaseID id;
    void (*init)(Phase *);
    void (*update)(Phase *, float dt);
    void (*render)(Phase *);
    void (*exit)(Phase *);
    void *user_data;          /* estado específico da fase */
};
#endif

/* ==== src/core/phase_machine.c ==== */
#include "types.h"
#include "phase_machine.h"

static Phase *g_current = NULL;
static Phase  g_phases[PHASE_MAX] = {0};

void PhaseMachine_Init(void) {
    /* Registra fases conhecidas */
    Phase_Register(PHASE_4,  Phase4_Init,  Phase4_Update,  Phase4_Render,  Phase4_Exit);
    Phase_Register(PHASE_8,  Phase8_Init,  Phase8_Update,  Phase8_Render,  Phase8_Exit);
    Phase_Register(PHASE_9,  Phase9_Init,  Phase9_Update,  Phase9_Render,  Phase9_Exit);
    Phase_Register(PHASE_10, Phase10_Init, Phase10_Update, Phase10_Render, Phase10_Exit);
    Phase_Register(PHASE_12, Phase12_Init, Phase12_Update, Phase12_Render, Phase12_Exit);
    Phase_Register(PHASE_14, Phase14_Init, Phase14_Update, Phase14_Render, Phase14_Exit);
}

void PhaseMachine_Change(PhaseID id) {
    if (g_current && g_current->exit) g_current->exit(g_current);
    g_current = &g_phases[id];
    if (g_current->init) g_current->init(g_current);
}

void PhaseMachine_Update(float dt) {
    if (g_current && g_current->update) g_current->update(g_current, dt);
}

void PhaseMachine_Render(void) {
    if (g_current && g_current->render) g_current->render(g_current);
}

/* ==== src/phase/phase8.c ==== */
#include "types.h"
#include "sprite.h"          /* DrawDoubleSpriteAtOffsets */
#include "sprite_timer.h"    /* ToggleSpriteAfterTimer */

typedef struct {
    u32 timer;
    bool sprite_toggled;
} Phase8State;

static void Phase8_Init(Phase *ph) {
    Phase8State *st = calloc(1, sizeof(*st));
    ph->user_data = st;
    ResetAndInitModeA();                 /* 0x00410ea0 */
    InitGameLevelOrMode();               /* 0x00410ee0 */
}

static void Phase8_Update(Phase *ph, float dt) {
    Phase8State *st = ph->user_data;
    st->timer += (u32)(dt * 1000.0f);
    ToggleSpriteAfterTimer(&st->sprite_toggled, st->timer); /* 0x00410e10 */
    PhaseUIHelper();                     /* 0x00410140 */
}

static void Phase8_Render(Phase *ph) {
    Phase8State *st = ph->user_data;
    Vec2 off1 = {10, 20}, off2 = {50, 60};
    DrawDoubleSpriteAtOffsets(&off1, &off2, st->sprite_toggled); /* 0x00410d30 */
}

static void Phase8_Exit(Phase *ph) {
    free(ph->user_data);
    ph->user_data = NULL;
}

/* ==== src/render/sprite.c ==== */
#include "sprite.h"
void DrawDoubleSpriteAtOffsets(const Vec2 *off1, const Vec2 *off2, bool toggled) {
    /* TODO: backend real — blit dois sprites com offsets */
    (void)off1; (void)off2; (void)toggled;
}

/* ==== src/render/sprite_timer.c ==== */
#include "sprite_timer.h"
void ToggleSpriteAfterTimer(bool *state, u32 elapsed_ms) {
    static const u32 THRESHOLD = 500;   /* (inferência) */
    if (elapsed_ms > THRESHOLD) *state = !*state;
}

/* ==== src/core/mode_manager.c ==== */
#include "mode_manager.h"
void ResetAndInitModeA(void) {
    /* TODO: zera variáveis globais, carrega assets do Modo A */
}
void InitGameLevelOrMode(void) {
    /* TODO: carrega nível/modo atual a partir de save/config */
}

/* ==== src/ui/ui_helpers.c ==== */
#include "ui_helpers.h"
void PhaseUIHelper(void) {
    /* TODO: desenha HUD comum, mensagens, etc. */
}

/* ==== src/main.c ==== */
#include "types.h"
#include "phase_machine.h"
#include "input.h"
#include "render.h"

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    Platform_Init();          /* janela, timer, input, audio */
    Render_Init();
    PhaseMachine_Init();
    PhaseMachine_Change(PHASE_4);   /* fase inicial (inferência) */

    u64 last = Platform_GetTicks();
    while (!Platform_ShouldQuit()) {
        u64 now = Platform_GetTicks();
        float dt = (now - last) / 1000.0f;
        last = now;

        Input_Poll();
        PhaseMachine_Update(dt);
        Render_BeginFrame();
        PhaseMachine_Render();
        Render_EndFrame();
    }
    Platform_Shutdown();
    return 0;
}
```

---

## 4. Próximos Passos Imediatos

1. **Criar `src/core/`** com `types.h`, `phase_machine.c/h`, `mode_manager.c/h`, `game_init.c/h`.  
2. **Implementar backends** `Platform_*`, `Render_*`, `Input_*` (SDL2 recomendado).  
3. **Preencher stubs** das 6 fases (`phase4.c` … `phase14.c`) usando a assinatura padrão.  
4. **Engenharia reversa de assets** (sprites, maps, áudio) → loader em `src/assets/`.  
5. **Adicionar colisão/física** (`src/physics/`) e IA (`src/ai/`).  
6. **Testar transições** `PhaseMachine_Change` em todas as fases.  

> **Nota:** Endereços e tamanhos vêm do binário original; assinaturas de função são *inferidas* a partir dos nomes e padrões de chamada. Ajuste conforme análise dinâmica (debugger/trace).