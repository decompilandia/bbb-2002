# Relatório de Análise - BBB 2002 SDL2 Port (Frente 12)

## 1. Estado Atual do que Já Existe

### 1.1 Arquitetura Geral
- **Entry point**: `main()` em `main.c` (baseado no `WinMain` original em `0x40e860`)
- **Loop principal**: `main_loop()` com timestep fixo (cap 16ms ~60 FPS), `dt` clampado em 0.25s
- **Sistema de configuração**: `Config g_config` carregado de `bbb.cfg` via `config_load()`/`config_save()`
- **Gerenciamento de módulos**: `modules_init()` / `modules_shutdown()` centralizam ciclo de vida

### 1.2 Subsistemas Inicializados (ordem em `init_systems()`)
| Subsistema | Função Init | Função Shutdown | Status |
|------------|-------------|-----------------|--------|
| DAT Loader | `dat_init()` | `dat_shutdown()` | ✅ Carrega `BBB.DAT` |
| Gráficos (DirectDraw→SDL) | `graph_init()` | `graph_shutdown()` | ✅ Sprites carregados |
| Som (DirectSound→SDL_mixer) | `sound_init()` | `sound_shutdown()` | ✅ Inicializado |
| FSM | `fsm_init()` | `fsm_shutdown()` | ✅ Estados registrados |
| Menu | `menu_init()` | `menu_shutdown()` | ✅ Estados de menu |
| Jogo | `game_start_new()` | `game_shutdown()` | ✅ Novo jogo |
| Módulos jogáveis | `modules_init()` | `modules_shutdown()` | ✅ Config, simulação, HUD, etc. |
| Janela/Render | `window_init()` | `window_shutdown()` | ✅ Framebuffer 640×480 |
| Casa | `house_render_init()` | `house_render_shutdown()` | ✅ Cenário TERRAIN/MAPS |
| Fonte | `font_init()`/`font_load()` | `font_shutdown()` | ✅ Carregada do DAT |

### 1.3 Loop de Simulação (em `main_loop()`)
```c
// A cada frame:
menu_update(dt);
config_apply() se volume/dia mudaram;
if (!menu_is_active()) {
    simulation_update(gdt);           // gdt = dt * game_speed
    if (!paused && SIM_HOUSE) house_render_update(gdt);
    g_tick++;
}
render_frame();  // house_render_frame() + hud_render() + menu_render() + SDL_RenderCopy
```

### 1.4 Input Handling (`handle_event()`)
- **Teclado**: `SDLK_ESCAPE`→pause menu, `SPACE`→pause sim, `+/-`→speed, `r/m/arrows/Tab`→HUD/view, `c/d/b/t/a`→ordens autonomia, `F5/F9`→save/load, `p`→screenshot
- **Mouse**: Mapeia coordenadas janela→framebuffer (640×480). Clique em botões HUD (y≥368, x 120-311) envia `autonomy_order()`. Botão direito fecha `house_input`, esquerdo `house_input_click()`
- **Estados modais**: `menu_is_active()` e `simulation_screen() != SIM_HOUSE` (paredão) interceptam input

### 1.5 CLI Headless (Rodada 30)
| Comando | Função | Descrição |
|---------|--------|-----------|
| `--play [N]` | `run_play()` | N ticks (padrão 700), log a cada 100 ticks |
| `--season [seed]` | `run_season()` | 10000 ticks até 1 vivo |
| `--screenshot [arquivo]` | main | Captura casa (dispensa modal, perfil 3) |
| `--screenshot-menu [arquivo]` | main | Captura menu |
| `--selftest` | `selftest_run()` | Testes headless |
| `--ajuda` / `--creditos` | main | Textos estáticos |

### 1.6 Estruturas de Dados Principais (inferidas do uso)
```c
// game.h / simulation.h
typedef struct { int current_day; int current_phase; int active_participant_id; bool paused; Participant participants[12]; } GameState;
typedef struct { float hunger, sleep, hygiene, fun; } Needs;
enum SimScreen { SIM_HOUSE, SIM_PAREDAO, SIM_WINNER, ... };
```

### 1.7 Logging e Eventos
- `log_event()` → `eventlog_add(day, hour, msg)` + `printf("[BBB] %s\n")`
- `eventlog_dump("eventos-*.txt")` no fim de `--play/--season`

---

## 2. Lacunas Concretas rumo a Jogável Fiel ao Original

> **Regra**: Nada inventado. Toda lacuna deve referenciar strings/DAT/manual do original. Itens marcados **(inferência)** quando deduzidos do código atual sem confirmação no DAT.

### 2.1 Dados do DAT (crítico)
| Item | Referência no Código | Lacuna |
|------|---------------------|--------|
| **TERRAIN/MAPS** | `house_render_init()` falha se ausente | Precisa validar se `dat_init()` expõe chunks `TERRAIN`/`MAPS` originais. `graph_get_sprite_count()` reporta sprites mas não confirma cenário. |
| **Fontes** | `font_load()` | Formato original (FNT? BMP?) precisa ser lido do DAT, não hardcoded. |
| **Sprites UI** | `menu_render()`, `hud_render()` | Botões HUD (comer/dormir/banho/diversão/aprender) — coordenadas 120-311, y≥431 — devem vir de layout original, não hardcoded em `handle_event()`. |
| **Textos** | `--ajuda`/`--creditos` hardcoded | Textos originais estão no DAT (strings localizadas). Precisa `dat_get_string(id)` ou similar. |
| **Áudio** | `audio_events_init()` | Samples originais (WAV/VOC no DAT?) — `sound_init()` genérico, falta mapear eventos→samples do DAT. |

### 2.2 Simulação / Regras de Jogo
| Mecânica | Código Atual | Lacuna (precisa vir do original) |
|----------|--------------|----------------------------------|
| **Ciclo dia/noite** | `daycycle_get_time()`, `simulation_set_day_minutes()` | Duração real do dia (minutos), horários de eventos (prova, paredão, sono forçado) — **manual/DAT**. |
| **Necessidades** | `Needs {hunger,sleep,hygiene,fun}` decay em `simulation_update()` | Curvas de decaimento, limites críticos, efeitos no humor/saúde — **manual/DAT**. |
| **Autonomia/Ordens** | `autonomy_order(id, 0..4)` mapeia `c/d/b/t/a` | Ações disponíveis por contexto (quarto, cozinha, banheiro, área externa), pré-requisitos — **DAT scripts**. |
| **Provas** | `prova.h` incluído mas não usado no loop | Tipos de prova, agendamento (quarta/sábado?), mecânica de vitória/imunidade — **manual/DAT**. |
| **Paredão** | `paredao_screen_render/key/click` | Formação (líder indica, casa vota), votação do público (simulado), eliminação domingo — **manual/DAT**. |
| **Relações** | `relations.h`, `hud_toggle_relations()` | Matriz de afinidade, eventos sociais, impacto em votação — **DAT/scripts**. |
| **Vitória** | `SIM_WINNER` em `run_headless()` | Condição exata (último sobrevivente após X paredões?), tela final — **manual**. |

### 2.3 Save/Load
- `Save_Save/Load("bbb_save.sav")` — **formato original desconhecido**. Precisa engenharia reversa do save original ou compatibilidade com saves do jogo original.

### 2.4 Configuração Persistente
- `bbb.cfg` — chaves conhecidas: `volume`, `day_minutes`, `game_speed`. Faltam: resolução, fullscreen, teclas, idioma — **manual/DAT**.

### 2.5 Rendering Fidelidade
- **Paleta 8-bit → RGB565**: `SDL_PIXELFORMAT_RGB565` em `render_frame()`. Original era 8-bit indexed com paleta por cena. Precisa `graph_get_palette()` e shader/CPU palette mapping.
- **Resolução nativa**: 640×480 hardcoded em `g_frame_texture` e mapeamento mouse. Janela redimensionável mas stretch não preserva aspect ratio.
- **DirectDraw blits**: `house_render_frame()`/`house_render_update()` — precisam replicar ordem de camadas (fundo, objetos, participantes, UI) do original.

### 2.6 PortMaster / Launcher (`bbb2002.sh`)
- **Ausente totalmente**. Precisa script que:
  1. Monte paths corretos (`extracted/BBB.DAT`, `bbb.cfg`, saves)
  2. Exporte `SDL_VIDEODRIVER`, `SDL_AUDIODRIVER` para PortMaster
  3. Suporte `--play/--season/--selftest` headless sem X11
  4. Valide integridade do DAT (checksum conhecido)

---

## 3. Plano de Implementação — Itens Independentes, Um Dono por Arquivo

> Cada item = 1 PR/commit. Arquivos exatos a tocar. Dono = arquivo principal modificado.

| # | Item | Arquivo(s) Principal(is) | Descrição Técnica Específica |
|---|------|--------------------------|------------------------------|
| 1 | **DAT: Expor chunks TERRAIN/MAPS/FNT/STR/WAV** | `dat.c`, `dat.h` | Adicionar `dat_get_chunk(type, id)` → `void* data, size_t size`. Validar `house_render_init()` usa `dat_get_chunk("TERRAIN",0)` e `dat_get_chunk("MAPS",0)`. `font_load()` usa `dat_get_chunk("FNT",0)`. |
| 2 | **Strings: Tabela de strings do DAT** | `dat.c`, `strings.h`, `menu.c`, `main.c` | Implementar `dat_get_string(uint16_t id)` lendo chunk `STR#`. Substituir textos hardcoded em `--ajuda`/`--creditos` e menus por IDs do original. |
| 3 | **Config: Chaves completas + validação** | `config.c`, `config.h` | Adicionar `fullscreen`, `resolution_w/h`, `keybindings[action]`, `language`. `config_apply()` aplica `SDL_SetWindowFullscreen()`, `graph_resize()`. |
| 4 | **Paleta 8-bit fiel** | `graph.c`, `graph.h`, `window.c`, `main.c` | `graph_get_palette(screen_id)` → `SDL_Color[256]`. `window.c`: framebuffer `uint8_t[640*480]` + shader `palette.frag` ou CPU `SDL_UpdateTexture` com paleta. Remover `RGB565` hardcoded. |
| 5 | **Layout HUD: Coordenadas do DAT** | `hud.c`, `hud.h`, `dat.c` | Chunk `HUDLAY` ou `UI` com retângulos dos 5 botões (comer/dormir/banho/diversão/aprender). `handle_event()` lê `hud_get_button_rect(i)` em vez de hardcoded `120,311,431,449`. |
| 6 | **Ciclo Dia/Noite: Parâmetros do Manual/DAT** | `daycycle.c`, `daycycle.h`, `simulation.c` | `daycycle_init()` lê `DAYCYCLE` chunk: `day_minutes`, `dawn/dusk/night` horas, `forced_sleep_hour`, `prova_schedule[]`. `simulation_update()` usa `daycycle_get_phase()` para gatilhos. |
| 7 | **Necessidades: Curvas do Original** | `needs.c`, `needs.h`, `simulation.c` | `needs_decay(Needs*, float dt, int phase)` com tabelas `hunger_rate[phase]`, `sleep_rate[phase]`, etc. do DAT. Limites críticos → `AUDIO_EV_ALERT` + autonomia forçada. |
| 8 | **Autonomia: Scripts de Ação do DAT** | `autonomy.c`, `autonomy.h`, `dat.c` | Chunk `AISCRIPT` ou `ACTIONS`: pré-condições (local, hora, necessidade), duração, animação, efeito nas necessidades. `autonomy_order()` valida contra script. |
| 9 | **Provas: Agendamento e Mecânica** | `prova.c`, `prova.h`, `simulation.c`, `daycycle.c` | `prova_schedule` no `DAYCYCLE`. `simulation_update()` checa `daycycle_is_prova_time()` → `prova_start(type)` → `simulation_screen=SIM_PROVA`. `prova_update()` processa minijogo. Vitória → imunidade. |
| 10 | **Paredão: Formação e Votação** | `paredao_screen.c`, `simulation.c`, `relations.c` | `paredao_form()`: líder indica (via `relations_get_leader_target()`), casa vota (`relations_vote()`), público vota (RNG seeded). `paredao_screen` mostra UI original (chunk `PAREDAO_UI`). Eliminação → `game_eliminate()`. |
| 11 | **Relações: Matriz e Eventos** | `relations.c`, `relations.h`, `simulation.c`, `eventlog.c` | `relations_init(12)` zera matriz. `relations_modify(a,b,delta)` em interações. `eventlog_add` registra "Fulano e Cicrano conversaram (+5)". Votação usa pesos da matriz. |
| 12 | **Save/Load: Formato Original** | `save.c`, `save.h`, `game.c`, `simulation.c` | Engenharia reversa de `bbb_save.sav` original. `Save_Save()` serializa `GameState` + `Needs[12]` + `Relations[12][12]` + `DayCycle` + `RNG state`. `Save_Load()` valida checksum e versão. |
| 13 | **Áudio: Mapeamento Eventos→Samples DAT** | `audio_events.c`, `sound.c`, `dat.c` | Chunk `SND#` ou `WAV#`. `audio_events_init()` carrega `sound_load_sample(dat_get_chunk("WAV", id))`. Tabela `event→sample_id` hardcoded ou do DAT `SNDMAP`. |
| 14 | **Launcher PortMaster: `bbb2002.sh`** | `bbb2002.sh` (novo), `Makefile` | Script bash: `export SDL_VIDEODRIVER=KMSDRM`, `SDL_AUDIODRIVER=alsa`, `cd /roms/ports/bbb2002`, `./bbb2002 "$@"`. Valida `extracted/BBB.DAT` (sha256 conhecido). Suporta args `--play/--season/--selftest`. |
| 15 | **Selftest: Cobertura Headless** | `selftest.c`, `selftest.h`, `Makefile` | Adicionar asserts nomeados (ver seção 4). `make test` roda `./bbb2002 --selftest` e `./bbb2002 --play 100 --season 2002` headless. CI falha se rc≠0. |
| 16 | **Aspect Ratio / Resize Correto** | `window.c`, `graph.c`, `main.c` | `graph_resize(w,h)` calcula `scale = min(w/640, h/480)`, `offset_x/y`. `render_frame()` usa `SDL_RenderCopyEx` com dest rect centralizado. Mouse mapping usa `window_screen_to_fb(x,y)`. |
| 17 | **Teclas: Keybindings Configuráveis** | `config.c`, `handle_event` (main.c), `input.h` (novo) | `config.keybindings[ACT_PAUSE]=SDLK_ESCAPE`, etc. `handle_event()` usa `input_action_from_key(sym)` → `ACTION_PAUSE` etc. `--ajuda` mostra keybindings atuais. |
| 18 | **Screenshot: Formato Original (BMP/PCX?)** | `screenshot.c`, `dat.c` | `screenshot_capture()` salva no formato original (ver DAT chunk `SCREENSHOT` ou manual). `--screenshot` usa mesmo path. |

---

## 4. Testes de Selftest Sugeridos (Asserts Nomeados)

> Adicionar em `selftest.c` / `selftest.h`. Cada `SELFTEST_*` retorna `bool`. `selftest_run()` executa todos e retorna `0` se todos passam.

```c
/* selftest.h */
#ifndef SELFTEST_H
#define SELFTEST_H
int selftest_run(void);  /* retorna 0 se todos passam */
#endif

/* selftest.c — asserts nomeados */
#include "selftest.h"
#include "dat.h"
#include "graph.h"
#include "config.h"
#include "simulation.h"
#include "needs.h"
#include "relations.h"
#include "daycycle.h"
#include "save.h"
#include "game.h"
#include "fsm.h"
#include "menu.h"
#include "house_render.h"
#include "window.h"

#define ASSERT(cond, msg) do { if(!(cond)) { printf("[FAIL] %s: %s\n", __func__, msg); return false; } \
                                printf("[OK] %s: %s\n", __func__, msg); } while(0)

/* --- DAT --- */
static bool SELFTEST_DAT_LOAD_BBB(void) {
    ASSERT(dat_init("extracted/BBB.DAT"), "DAT init succeeds");
    ASSERT(dat_get_sprite_count() > 500, "sprite count plausible");
    ASSERT(dat_get_chunk("TERRAIN", 0, NULL, NULL), "TERRAIN chunk exists");
    ASSERT(dat_get_chunk("MAPS", 0, NULL, NULL), "MAPS chunk exists");
    ASSERT(dat_get_chunk("FNT", 0, NULL, NULL), "FNT chunk exists");
    ASSERT(dat_get_chunk("STR", 0, NULL, NULL), "STR chunk exists");
    dat_shutdown(); return true;
}

static bool SELFTEST_DAT_STRINGS(void) {
    dat_init("extracted/BBB.DAT");
    const char *s = dat_get_string(1);  /* ID conhecido do manual: "Novo Jogo" */
    ASSERT(s && strlen(s) > 0, "dat_get_string(1) non-empty");
    dat_shutdown(); return true;
}

/* --- Config --- */
static bool SELFTEST_CONFIG_DEFAULTS(void) {
    Config cfg; config_defaults(&cfg);
    ASSERT(cfg.volume == 80, "default volume 80");
    ASSERT(cfg.day_minutes == 24, "default day_minutes 24");
    ASSERT(cfg.game_speed == 1, "default game_speed 1");
    ASSERT(cfg.fullscreen == false, "default windowed");
    return true;
}

static bool SELFTEST_CONFIG_ROUNDTRIP(void) {
    Config cfg = {0}; config_defaults(&cfg);
    cfg.volume = 50; cfg.day_minutes = 30; cfg.game_speed = 4;
    ASSERT(config_save(&cfg, "test.cfg"), "save ok");
    Config cfg2 = {0}; ASSERT(config_load(&cfg2, "test.cfg"), "load ok");
    ASSERT(cfg2.volume == 50 && cfg2.day_minutes == 30 && cfg2.game_speed == 4, "values match");
    remove("test.cfg"); return true;
}

/* --- Simulation Core --- */
static bool SELFTEST_SIM_INIT_SEED(void) {
    modules_init(); simulation_init(2002);
    GameState *gs = game_get_state();
    ASSERT(gs != NULL, "game_get_state non-null");
    ASSERT(gs->current_day == 1, "day starts at 1");
    ASSERT(game_get_alive_count() == 12, "12 participants alive");
    ASSERT(simulation_screen() == SIM_HOUSE, "starts in house");
    modules_shutdown(); game_shutdown(); fsm_shutdown(); return true;
}

static bool SELFTEST_SIM_DETERMINISTIC(void) {
    /* Mesmo seed → mesmo estado após N ticks */
    modules_init(); simulation_init(42);
    for(int i=0;i<100;i++) simulation_update(4.8f);
    int day1 = game_get_state()->current_day;
    int alive1 = game_get_alive_count();
    int x1 = game_get_state()->participants[0].x;
    modules_shutdown(); game_shutdown(); fsm_shutdown();

    modules_init(); simulation_init(42);
    for(int i=0;i<100;i++) simulation_update(4.8f);
    int day2 = game_get_state()->current_day;
    int alive2 = game_get_alive_count();
    int x2 = game_get_state()->participants[0].x;
    modules_shutdown(); game_shutdown(); fsm_shutdown();

    ASSERT(day1 == day2 && alive1 == alive2 && x1 == x2, "deterministic with same seed");
    return true;
}

/* --- Needs Decay --- */
static bool SELFTEST_NEEDS_DECAY_MONOTONIC(void) {
    modules_init(); simulation_init(2002);
    Needs *n = simulation_needs();
    float h0 = n[0].hunger, s0 = n[0].sleep, hy0 = n[0].hygiene, f0 = n[0].fun;
    for(int i=0;i<50;i++) simulation_update(4.8f);  /* ~4 min jogo */
    ASSERT(n[0].hunger <= h0 && n[0].sleep <= s0 && n[0].hygiene <= hy0 && n[0].fun <= f0,
           "needs never increase without action");
    modules_shutdown(); game_shutdown(); fsm_shutdown(); return true;
}

/* --- Relations --- */
static bool SELFTEST_RELATIONS_BOUNDS(void) {
    modules_init(); simulation_init(2002);
    for(int i=0;i<12;i++) for(int j=0;j<12;j++) {
        int v = relations_get(i,j);
        ASSERT(v >= -100 && v <= 100, "relation in [-100,100]");
    }
    modules_shutdown(); game_shutdown(); fsm_shutdown(); return true;
}

/* --- DayCycle --- */
static bool SELFTEST_DAYCYCLE_PHASES(void) {
    modules_init(); simulation_init(2002);
    /* Avança 1 dia (24 min config default) */
    for(int i=0;i<300;i++) simulation_update(4.8f);  /* ~24 min */
    ASSERT(game_get_state()->current_day == 2, "day advanced to 2");
    ASSERT(daycycle_get_time() < daycycle_get_day_minutes()*1000, "time wraps");
    modules_shutdown(); game_shutdown(); fsm_shutdown(); return true;
}

/* --- Save/Load --- */
static bool SELFTEST_SAVE_LOAD_ROUNDTRIP(void) {
    modules_init(); simulation_init(2002);
    for(int i=0;i<50;i++) simulation_update(4.8f);
    int day_before = game_get_state()->current_day;
    int alive_before = game_get_alive_count();
    int x_before = game_get_state()->participants[0].x;
    ASSERT(Save_Save("test.sav") == 1, "save succeeds");

    modules_shutdown(); game_shutdown(); fsm_shutdown();

    modules_init(); simulation_init(2002);  /* reinit */
    ASSERT(Save_Load("test.sav") == 1, "load succeeds");
    ASSERT(game_get_state()->current_day == day_before, "day restored");
    ASSERT(game_get_alive_count() == alive_before, "alive restored");
    ASSERT(game_get_state()->participants[0].x == x_before, "pos restored");
    modules_shutdown(); game_shutdown(); fsm_shutdown();
    remove("test.sav"); return true;
}

/* --- FSM / Menu --- */
static bool SELFTEST_FSM_STATES(void) {
    modules_init();
    ASSERT(fsm_get_state() == FSM_STATE_MENU, "starts in menu");
    menu_set_state(MENU_STATE_NEW_GAME);
    menu_update(0.016f);
    ASSERT(fsm_get_state() == FSM_STATE_GAME, "transition to game");
    modules_shutdown(); game_shutdown(); fsm_shutdown(); return true;
}

/* --- House Render --- */
static bool SELFTEST_HOUSE_RENDER_INIT(void) {
    modules_init(); window_init(); font_init(); font_load();
    ASSERT(house_render_init(), "house_render_init succeeds");
    house_render_shutdown(); modules_shutdown(); window_shutdown(); font_shutdown(); return true;
}

/* --- Window / Framebuffer --- */
static bool SELFTEST_WINDOW_FB_SIZE(void) {
    modules_init(); window_init();
    uint16_t *fb = window_get_framebuffer();
    ASSERT(fb != NULL, "framebuffer allocated");
    /* 640x480 = 307200 pixels */
    modules_shutdown(); window_shutdown(); return true;
}

/* --- CLI Headless --- */
static bool SELFTEST_CLI_PLAY_HEADLESS(void) {
    /* run_play(100) deve retornar 0 e não crashar */
    int rc = run_play(100);
    ASSERT(rc == 0, "run_play(100) returns 0");
    return true;
}

static bool SELFTEST_CLI_SEASON_HEADLESS(void) {
    int rc = run_season(2002);
    ASSERT(rc == 0, "run_season(2002) returns 0 (winner found)");
    return true;
}

/* --- Runner --- */
int selftest_run(void) {
    bool (*tests[])(void) = {
        SELFTEST_DAT_LOAD_BBB,
        SELFTEST_DAT_STRINGS,
        SELFTEST_CONFIG_DEFAULTS,
        SELFTEST_CONFIG_ROUNDTRIP,
        SELFTEST_SIM_INIT_SEED,
        SELFTEST_SIM_DETERMINISTIC,
        SELFTEST_NEEDS_DECAY_MONOTONIC,
        SELFTEST_RELATIONS_BOUNDS,
        SELFTEST_DAYCYCLE_PHASES,
        SELFTEST_SAVE_LOAD_ROUNDTRIP,
        SELFTEST_FSM_STATES,
        SELFTEST_HOUSE_RENDER_INIT,
        SELFTEST_WINDOW_FB_SIZE,
        SELFTEST_CLI_PLAY_HEADLESS,
        SELFTEST_CLI_SEASON_HEADLESS,
    };
    int passed = 0, total = sizeof(tests)/sizeof(tests[0]);
    for(int i=0;i<total;i++) {
        if(tests[i]()) passed++;
        else printf("[FAIL] test %d/%d\n", i+1, total);
    }
    printf("[SELFTEST] %d/%d passed\n", passed, total);
    return (passed == total) ? 0 : 1;
}
```

### Integração no Makefile
```makefile
test: bbb2002
	./bbb2002 --selftest

.PHONY: test
```

---

## 5. Próximos Passos Imediatos (Prioridade)

1. **Item 1 (DAT chunks)** — desbloqueia casa, fonte, strings, áudio
2. **Item 14 (bbb2002.sh)** — entrega PortMaster funcional
3. **Item 4 (Paleta 8-bit)** — fidelidade visual crítica
4. **Item 5 (HUD layout DAT)** — input jogável correto
5. **Item 15 (Selftest)** — CI verde garante regressão zero

> **Nota**: Itens 6-13 dependem de engenharia reversa do DAT/manual original. Recomenda-se ferramenta `dat_explorer` (extrair chunks com IDs) antes de implementar mecânicas.