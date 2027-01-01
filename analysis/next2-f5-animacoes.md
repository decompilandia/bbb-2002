# Relatório de Análise: `artwork.c` (Frente 5 - BBB 2002)

---

## 1. Estado Atual do Código Existente

O arquivo `artwork.c` implementa a camada de renderização 2D baseada em DirectDraw (via `window.c`), carregando assets de um arquivo `.DAT` (via `dat.c`). O estado atual é:

| Componente | Status | Detalhes |
| :--- | :--- | :--- |
| **Estrutura de Dados** | **Implementada** | `Picture` (pixels `uint16_t*`, `w`, `h`). Caches estáticos: `raw[48]` (imagens soltas/UI), `actors[12][72]` (sprites participantes), `props[96]` (móveis GRAPH 13320-13415). |
| **Carregamento (`dat_graph_load_image` / `dat_graph_load_packed`)** | **Integrado** | Lazy loading nas funções `load_image`, `artwork_actor_scaled`, `artwork_prop`. `art_order[12]` mapeia índice de roster (0-11) para ordem de arte original (6 homens + 6 mulheres). |
| **Blitting Básico** | **Funcional** | `artwork_region` (cópia com clipping, escala inteira via interpolação *nearest-neighbor* manual, transparência chave `0xF81F` magenta). `artwork_image` wrapper para blit 1:1. |
| **Renderização de Atores** | **Parcial** | `artwork_actor_scaled` / `artwork_actor`: Desenha frame único `[index][frame]` com *anchor* fixo hardcoded **(50, 108)** (centro base 100x120), suporte a *flip* horizontal e escala float. **Não há máquina de estados de animação, nem lookup de ação->frames.** |
| **Renderização de Props (Móveis)** | **Funcional** | `artwork_prop`: Carrega GRAPH ID real (13320+), anchor heurístico `(w/2, h-12)`, escala float. |
| **Retratos (UI)** | **Funcional** | `artwork_portrait`: Extrai 78x78 de `raw[31]` (atlas 3x4 de 80x80) usando `art_order`. |
| **Gerenciamento de Memória** | **Implementado** | `artwork_shutdown` libera todos os caches (`free`) e zera structs. |
| **Integração `analysis/fidelidade-anim-mapa.md`** | **Ausente** | O código **não consome** a tabela de ações/frames/offsets/durações documentada na análise. A chamada atual exige `frame` explícito (0-71). |

---

## 2. Lacunas Concretas rumo a Jogável Fiel

> **Regra:** Nada deve ser inventado. Tudo deve vir do `DAT` (strings, GRAPH IDs, tabelas de animação), manual do jogo ou `analysis/fidelidade-anim-mapa.md`. Itens marcados **(inferência)** indicam dedução lógica necessária por ausência de dado explícito no código atual.

| # | Lacuna | Origem Esperada | Impacto |
| :--- | :--- | :--- | :--- |
| **L1** | **Máquina de Estados de Animação por Participante** | `analysis/fidelidade-anim-mapa.md` + `DAT` (tabelas de ação) | Hoje o caller passa `frame` bruto. Precisa de `actor_anim_update(actor, dt)` e `actor_anim_render(actor, x, y, flip, scale)` que resolvam *Action -> Frame Index* + *Offsets* + *Duração* + *Loop/NextAction*. |
| **L2** | **Offsets de Anchor por Frame/Ação** | `DAT` (dados de sprite "packed" costumam ter hotspot) ou `analysis/fidelidade-anim-mapa.md` | O anchor fixo `(50,108)` assume canvas 100x120 alinhado. Sprites "packed" (carregados via `dat_graph_load_packed`) **provavelmente têm hotspot variável** (ex: braço erguido, agachado). Usar anchor fixo causa "flutuação" ou "afundamento" nos pés. **(inferência: `dat_graph_load_packed` deve retornar `hotspot_x, hotspot_y` ou eles estão em tabela à parte no DAT).** |
| **L3** | **Tabela de Ações Disponíveis por Participante** | `DAT` (strings de ação / script) / `analysis/fidelidade-anim-mapa.md` | Não existe enum `ActorAction { IDLE, WALK, TALK, USE_OBJECT, SLEEP... }` nem mapeamento `action -> {start_frame, end_frame, duration[], next_action, offsets[]}`. |
| **L4** | **Direcionamento (Flip) Automático por Caminho** | Lógica de jogo (`game.c`/`ai.c`) | `artwork_actor` recebe `flip` bool. O *gameplay* deve definir `flip` baseado em `target_x > current_x` (ou facing angle), não o renderer. |
| **L5** | **Sincronismo de Animação com Áudio/Fala** | `DAT` (arquivos de som/fala ligados a ações) | Ações como `TALK` ou `LAUGH` precisam travar frame final ou loop até callback de áudio terminar. **(inferência: existe callback `on_anim_end` ou flag `wait_for_sound` na tabela de ações).** |
| **L6** | **Props Interativos (Móveis com Estado)** | `DAT` (GRAPH 13320-13415 + scripts de uso) | `artwork_prop` desenha estático. Móveis originais têm estados (ex: porta aberta/fechada, TV ligada/desligada, cama bagunçada). Precisa `prop_state[96]` e lookup de GRAPH ID por estado. **(inferência: IDs 13320+ são base; variações são IDs sequenciais ou frames no mesmo packed).** |
| **L7** | **Efeitos Visuais (Partículas, Bolhas de Fala, Ícones de Necessidade)** | `DAT` (GRAPH IDs específicos) / `raw[48]` | Não há API para desenhar *speech bubbles*, *thought icons* (fome, higiene), *partículas* (cheiro, faíscas). Provavelmente em `raw[]` ou GRAPHs dedicados. |
| **L8** | **Paleta / Formato de Cor (16-bit 565 vs 5551)** | `dat_graph_load_*` / `window.c` | Transparência usa `0xF81F` (magenta 565). Confirmar se `dat_graph_load` já converte para formato do framebuffer (`window_get_framebuffer`). Se framebuffer for 5551, magenta é `0xF81F` também, mas bits de verde/azul diferem. **(inferência: código assume 565 nativo).** |

---

## 3. Plano de Implementação (Itens Independentes, 1 Dono/Arquivo)

| Item | Arquivo(s) Exatos | Dono (Responsabilidade) | Descrição Técnica Específica |
| :--- | :--- | :--- | :--- |
| **I1** | **`actor_anim.h`** (novo)<br>`actor_anim.c` (novo) | **Engine/Animation** | Definir `typedef struct ActorAnimState { int action; int frame_idx; uint32_t frame_accum_ms; bool flip; float scale; int override_anchor_x, override_anchor_y; } ActorAnimState;`.<br>Implementar `void actor_anim_set_action(ActorAnimState*, ActorAction)` (lookup na tabela `g_action_table[action]`).<br>Implementar `void actor_anim_tick(ActorAnimState*, uint32_t dt_ms)` (avança frame baseado em `duration[]`, trata loop/next_action).<br>Implementar `void actor_anim_render(const ActorAnimState*, int roster_idx, int screen_x, int screen_y)` (chama `artwork_actor_scaled` com anchor **por frame** vindo da tabela). |
| **I2** | **`anim_table.h`** (novo, gerado/parseado)<br>`anim_table.c` (novo) | **Data/Reverse** | **Fonte única da verdade** baseada em `analysis/fidelidade-anim-mapa.md` e parsing do `DAT`.<br>Estrutura: `ActionDef { uint16_t start_frame; uint16_t end_frame; const uint16_t* durations_ms; int16_t* offset_x; int16_t* offset_y; ActorAction next_action; bool loop; bool wait_sound; }`.<br>Array `g_action_table[MAX_ACTIONS]`.<br>Função `bool anim_table_load_from_dat(void)` (parseia blob do DAT). |
| **I3** | **`artwork.c`** (modificar)<br>`artwork.h` (modificar) | **Render** | 1. Alterar `dat_graph_load_packed` signature (ou criar wrapper) para **retornar `hotspot_x, hotspot_y`** (output params).<br>2. Remover anchor hardcoded `(50,108)` de `artwork_actor_scaled`. Adicionar params `int anchor_x, int anchor_y`.<br>3. Adicionar `bool artwork_actor_ex(int roster_idx, int frame, int x, int y, bool flip, float scale, int anchor_x, int anchor_y)`.<br>4. Garantir `artwork_prop` suporte `anchor_x, anchor_y` params (remover heurística `w/2, h-12`). |
| **I4** | **`prop_system.h`** (novo)<br>`prop_system.c` (novo) | **Gameplay/World** | `typedef struct { uint16_t graph_id_base; uint8_t state; uint8_t max_state; } PropInstance;`.<br>Tabela `g_prop_defs[96]` mapeia `sprite_index (0-95)` -> `{graph_id_base, num_frames, anchors[]}`.<br>`void prop_render(int sprite_idx, int state, int x, int y, float scale)`.<br>Carrega offsets/anchors do DAT (mesma lógica `anim_table`). |
| **I5** | **`game.c`** / **`ai.c`** (existentes ou novos) | **Gameplay/Logic** | Integrar `ActorAnimState` na struct do participante (`Participant`).<br>No `game_tick`: `actor_anim_tick(&p->anim, dt)`.<br>No `game_render`: `actor_anim_render(&p->anim, p->roster_idx, p->screen_x, p->screen_y)`.<br>Decisão de `flip` baseada em `p->facing_dir` (esq/dir).<br>Triggers de ação (`ACTION_WALK`, `ACTION_USE_PROP`) vindos de script/IA. |
| **I6** | **`dat.c`** / **`dat.h`** (modificar) | **Data/Loader** | Implementar `bool dat_graph_load_packed_ex(int id, uint16_t** out_pixels, int* out_w, int* out_h, int* out_hotspot_x, int* out_hotspot_y)`.<br>Se DAT não tem hotspot, **fallback**: ler tabela `anim_table` (I2) que contém `offset_x/y` por frame (offset relativo ao canto superior esquerdo do canvas original 100x120). `anchor_x = 50 + offset_x`, `anchor_y = 108 + offset_y`. |
| **I7** | **`ui_hud.c`** (novo) | **UI** | Implementar `void ui_render_needs_icons(Participant* p, int x, int y)` usando `artwork_region` sobre `raw[]` (atlas de ícones) ou GRAPHs dedicados. Ler strings/IDs do DAT. |
| **I8** | **`selftest_anim.c`** (novo) | **QA/Tech** | Implementar testes automatizados (ver Seção 4). Compilado apenas em `DEBUG`/`TEST` build. |

---

## 4. Testes de Selftest Sugeridos (Asserts Nomeados)

Arquivo: `selftest_anim.c` (compilado condicionalmente). Usar framework mínimo `assert(msg, cond)`.

```c
/* selftest_anim.c */
#include "artwork.h"
#include "actor_anim.h"
#include "anim_table.h"
#include "dat.h"

void selftest_anim_run(void) {
    /* --- T0: Sanidade Tabela Ações (I2) --- */
    ASSERT("T0.1: anim_table_load_from_dat carrega sem erro", anim_table_load_from_dat() == true);
    ASSERT("T0.2: Ação IDLE existe e tem frames > 0", g_action_table[ACT_IDLE].end_frame >= g_action_table[ACT_IDLE].start_frame);
    ASSERT("T0.3: Ação WALK tem loop=true", g_action_table[ACT_WALK].loop == true);
    ASSERT("T0.4: Ação TALK tem wait_sound=true", g_action_table[ACT_TALK].wait_sound == true);
    ASSERT("T0.5: Offsets (anchor) existem para todos frames de IDLE", 
           g_action_table[ACT_IDLE].offset_x != NULL && g_action_table[ACT_IDLE].offset_y != NULL);

    /* --- T1: Máquina de Estados (I1) --- */
    ActorAnimState st = {0};
    actor_anim_set_action(&st, ACT_IDLE);
    ASSERT("T1.1: Set action IDLE zera frame_idx e accum", st.frame_idx == 0 && st.frame_accum_ms == 0);
    ASSERT("T1.2: Action IDLE aponta para frame inicial correto", st.frame_idx == g_action_table[ACT_IDLE].start_frame);

    /* Simula tick até mudar de frame */
    uint16_t first_dur = g_action_table[ACT_IDLE].durations_ms[0];
    actor_anim_tick(&st, first_dur - 1);
    ASSERT("T1.3: Tick < duração não avança frame", st.frame_idx == g_action_table[ACT_IDLE].start_frame);
    actor_anim_tick(&st, 1);
    ASSERT("T1.4: Tick >= duração avança frame", st.frame_idx == g_action_table[ACT_IDLE].start_frame + 1);

    /* Testa Loop */
    st.frame_idx = g_action_table[ACT_IDLE].end_frame;
    st.frame_accum_ms = 0;
    actor_anim_tick(&st, g_action_table[ACT_IDLE].durations_ms[st.frame_idx - g_action_table[ACT_IDLE].start_frame]);
    ASSERT("T1.5: Loop no final volta ao start_frame", st.frame_idx == g_action_table[ACT_IDLE].start_frame);

    /* Testa Transição (Next Action) */
    actor_anim_set_action(&st, ACT_PICKUP); /* Assumindo next_action = ACT_IDLE */
    actor_anim_tick(&st, 999999); /* Força fim instantâneo simulando duração total */
    /* Precisa de helper para "fast forward" ou iterar durações. Inferência: ACT_PICKUP não loopa. */
    ASSERT("T1.6: Ação non-looping transiciona para next_action ao terminar", 
           st.action == ACT_IDLE && st.frame_idx == g_action_table[ACT_IDLE].start_frame);

    /* --- T2: Anchors / Hotspots (I3, I6) --- */
    /* Verifica se dat_graph_load_packed_ex retorna hotspot válido para frame conhecido */
    uint16_t* px; int w, h, hx, hy;
    int test_graph_id = art_order[0] * 909 + g_action_table[ACT_IDLE].start_frame; /* Primeiro frame IDLE homem 0 */
    ASSERT("T2.1: dat_graph_load_packed_ex carrega frame IDLE", 
           dat_graph_load_packed_ex(test_graph_id, &px, &w, &h, &hx, &hy) == true && px != NULL);
    ASSERT("T2.2: Hotspot X dentro do canvas (0-w)", hx >= 0 && hx < w);
    ASSERT("T2.3: Hotspot Y dentro do canvas (0-h)", hy >= 0 && hy < h);
    /* Validação cruzada com tabela de offsets (inferência: offset = hotspot - anchor_base) */
    int expected_hx = 50 + g_action_table[ACT_IDLE].offset_x[0];
    int expected_hy = 108 + g_action_table[ACT_IDLE].offset_y[0];
    ASSERT("T2.4: Hotspot do DAT bate com offset da tabela (inferência)", hx == expected_hx && hy == expected_hy);
    free(px);

    /* --- T3: Renderização Básica (I3) --- */
    /* Apenas verifica se a função roda sem crash com parâmetros válidos */
    artwork_actor_ex(0, g_action_table[ACT_IDLE].start_frame, 100, 100, false, 1.0f, 50, 108);
    ASSERT("T3.1: artwork_actor_ex executa sem crash", true); /* Visual check manual necessário */

    /* --- T4: Props (I4) --- */
    ASSERT("T4.1: prop_system carrega defs do DAT", prop_system_load_defs() == true);
    ASSERT("T4.2: Prop 0 (ex: Cama) tem states > 0", g_prop_defs[0].max_state > 0);
    prop_render(0, 0, 50, 50, 1.0f); /* Estado base */
    ASSERT("T4.3: prop_render executa sem crash", true);

    /* --- T5: Memória / Shutdown --- */
    artwork_shutdown();
    /* Verifica se ponteiros zerados (já feito em artwork_shutdown via memset) */
    ASSERT("T5.1: Caches zerados após shutdown", raw[0].pixels == NULL && actors[0][0].pixels == NULL && props[0].pixels == NULL);
}
```

### Convenções dos Testes
*   **Nomenclatura:** `T<Módulo>.<Número>: Descrição Clara`.
*   **Dependências:** Testes assumem `art_order`, `ACT_*` enums, `g_action_table` populados.
*   **Execução:** Chamar `selftest_anim_run()` no `main` (modo `--selftest`) ou `WinMain` antes do loop principal.
*   **Falha:** `assert` imprime `msg` e aborta (ou conta falhas e relata no final).

---

## 5. Próximos Passos Imediatos (Prioridade)

1.  **Definir `ActorAction` enum** em `actor_anim.h` baseado **exclusivamente** nas ações listadas em `analysis/fidelidade-anim-mapa.md`.
2.  **Implementar `anim_table.c` (I2)** parseando o blob binário do DAT (offsets, durações, next_action). **Este é o bloco crítico:** sem ele, `actor_anim.c` não compila/funciona.
3.  **Estender `dat.c` (I6)** para expor hotspots. Se o DAT **não** tiver hotspots por sprite packed, a tabela `anim_table` **deve** conter `offset_x/y` por frame (relativo ao canvas 100x120) para calcular anchor dinamicamente.
4.  **Refatorar `artwork.c` (I3)** para aceitar anchor dinâmico.
5.  **Integrar no `game.c` (I5)** substituindo chamadas diretas a `artwork_actor` por `actor_anim_render`.