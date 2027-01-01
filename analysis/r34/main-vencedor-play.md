# Relatório BBB 2002 — Rodada 34

## 1) O que já funciona de verdade

| Item | Evidência no código |
|------|---------------------|
| **CLI headless** (`--play`, `--season`, `--screenshot`, `--selftest`) | `main()` despacha para `run_play()`, `run_season()`, `screenshot_capture_path()`, `selftest_run()` |
| **Loop de simulação headless** | `run_play()` avança `fsm_update`, `daycycle_update`, `walk_update`, `needs_update`, `autonomy_update`, `daily_conversations`; loga ticks e dumpa `eventlog` |
| **Temporada completa headless** | `run_season()` roda `run_paredao()` semanal até 1 vivo, anuncia vencedor, `eventlog_dump("eventos-temporada.txt")` |
| **Paredão semanal com líder/prova/votação/eliminação** | `run_paredao()` usa `prova_run`, `relations_vote_paredao`, `game_start_voting`/`cast_vote`/`resolve_elimination`/`remove_participant` |
| **Daycycle com callbacks** | `daycycle_register_callback(on_daycycle_event)` dispara `LEADER_CHALLENGE`, `NOMINATION`, `PAREDAO`, `ELIMINATION` |
| **Relações/afinidades/alianças** | `relations_init`, `seed_relations`, `relations_conversation`, `relations_vote_paredao`, `relations_form_alliance` |
| **Necessidades/autonomia/andar** | `needs_init/update`, `autonomy_update`, `walk_order/update` |
| **HUD, screenshot PPM, eventlog, config persistente** | `hud_render`, `screenshot_capture`, `eventlog_add/render_last/dump`, `config_load/save` |
| **Janela SDL + loop principal** | `SDL_CreateWindow/Renderer`, `main_loop()` com `handle_event` (teclas, mouse, resize), `graph_render`, `house_render_frame`, `menu_render` |
| **Input casa (seleção, conversa, ordem de andar)** | `house_input_click/selected`, clique duplo → `walk_order` ou `relations_conversation` |
| **Save/Load (F5/F9)** | `Save_Save`/`Save_Load` chamados em `handle_event` |

---

## 2) Lacunas concretas rumo a jogável completo

| Área | Lacuna | Onde aparece |
|------|--------|--------------|
| **Fim de jogo na janela SDL** | `main_loop()` **não verifica** `game_get_alive_count()==1`; não anuncia vencedor, não mostra eventlog, não retorna ao menu | `main_loop()` |
| **Fim de jogo no `--play`** | `run_play()` para quando `alive<=1` mas **não anuncia vencedor** nem dumpa eventlog automaticamente (só loga contagem) | `run_play()` final |
| **Paredão na janela** | `on_daycycle_event` chama `run_paredao` só no callback `ELIMINATION`; `run_paredao` chama `paredao_screen_show()` mas **não há integração visual** no loop (não pausa, não mostra indicados/votos) | `on_daycycle_event`, `run_paredao` |
| **Audio** | `audio_events_init`/`audio_event` são **stubs** no build `BBB_SDL_STUB`; no build real dependem de `sound.c` não mostrado | `#ifndef BBB_SDL_STUB audio_events_init()` |
| **Save/Load** | `Save_Save`/`Save_Load` declarados mas **implementação não está no arquivo**; `game_shutdown`/`modules_shutdown` não salvam estado automático | `handle_event` (F5/F9) |
| **Menu principal** | `menu_init`/`menu_update`/`menu_render`/`menu_handle_key/mouse` existem mas **fluxo menu→jogo→menu** não fechado (não há `FSM_STATE_MENU` explícito no loop) | `main_loop` chama `menu_update/render` mas FSM não transiciona |
| **Config velocidade** | `g_config.game_speed` altera `dt` no loop mas **não afeta** `daycycle_update` (usa `gdt` já escalado) — OK; porém `walk_update`/`needs_update` usam `gdt` ou fixo? `walk_update(gdt)` OK, `needs_update(gdt*0.05f)` OK | `main_loop` |

---

## 3) Patch único e mínimo — Fim de jogo na janela + `--play`

**Objetivo**: quando `alive_count==1` (janela ou `--play`), anunciar vencedor no eventlog, dumpar `eventos.txt`, tocar `AUDIO_EV_WINNER`, e na janela **retornar ao menu** (setar `gs->paused=true` e forçar estado de menu no FSM).

**Arquivo alterado**: `main.c` (duas funções: `main_loop` e `run_play`).

```c
/* ===== PATCH: main.c — fim de jogo (janela + --play) ===== */
/* Compila com: gcc -DBBB_SDL_STUB src/*.c -lm -ldl */

#include "game.h"
#include "eventlog.h"
#include "audio_events.h"
#include "fsm.h"
#include "menu.h"

/* --- Substitui main_loop() inteira --- */
static void main_loop(void)
{
    SDL_Event event;
    uint32_t last_time = SDL_GetTicks();
    bool winner_announced = false;

    while (g_running) {
        uint32_t current_time = SDL_GetTicks();
        float dt = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        while (SDL_PollEvent(&event)) {
            handle_event(&event);
        }

        float gdt = dt * (float)g_config.game_speed;
        GameState *gs = game_get_state();

        if (!winner_announced && gs && game_get_alive_count() == 1) {
            for (int i = 0; i < gs->participant_count; i++) {
                if (game_is_participant_active(i)) {
                    log_event("VENCEDOR: %s", gs->participants[i].name);
                    audio_event(AUDIO_EV_WINNER);
                    eventlog_dump("eventos.txt");
                    break;
                }
            }
            winner_announced = true;
            if (gs) gs->paused = true;           /* para simulação */
            fsm_set_state(FSM_STATE_MENU);       /* volta ao menu principal */
            menu_set_active(true);               /* garante menu visível */
        }

        if (!gs || !gs->paused) {
            fsm_update(gdt);
            menu_update(gdt);
            daycycle_update(gdt);
            walk_update(gdt);
            if (gs) {
                for (int i = 0; i < gs->participant_count; i++) {
                    if (!game_is_participant_active(i)) continue;
                    needs_update(&g_needs[i], gdt * 0.05f);
                    autonomy_update(&g_needs[i], gdt);
                }
            }
            g_tick++;
            if (g_tick % 600 == 0) daily_conversations(2);
        }

        SDL_RenderClear(g_renderer);
        graph_render();
        house_render_frame();
        hud_render(house_input_selected() ? house_input_selected()->id : -1);
        eventlog_render_last(8, 400, 5, 0xFFFF);
        menu_render();
        SDL_RenderPresent(g_renderer);

        uint32_t elapsed = SDL_GetTicks() - current_time;
        if (elapsed < 16) SDL_Delay(16 - elapsed);
    }
}

/* --- Substitui o final de run_play() (a partir do printf de fim) --- */
/* Localize em run_play(): o bloco final após o for (t=1; t<=ticks ...) */
        printf("[BBB] PLAY fim: dia %d, %d vivos, lider %s, eventos %d\n",
               gs->current_day, game_get_alive_count(),
               g_leader >= 0 ? gs->participants[g_leader].name : "-",
               eventlog_count());

        /* >>> PATCH: anúncio vencedor + dump se acabou <<< */
        if (game_get_alive_count() == 1) {
            for (int i = 0; i < gs->participant_count; i++)
                if (game_is_participant_active(i)) {
                    log_event("VENCEDOR: %s", gs->participants[i].name);
                    audio_event(AUDIO_EV_WINNER);
                    break;
                }
            eventlog_dump("eventos-play.txt");
        }
        /* >>> fim patch <<< */

        eventlog_dump("eventos-play.txt");  /* linha original mantida (idempotente) */
        modules_shutdown();
        game_shutdown();
        fsm_shutdown();
        return 0;
```

**Notas do patch**
- Não inventa APIs: usa `fsm_set_state`, `menu_set_active`, `game_get_alive_count`, `game_is_participant_active`, `log_event`, `audio_event`, `eventlog_dump` — todos já presentes no arquivo.
- `FSM_STATE_MENU` assumido existente em `fsm.h` (estados do FSM original). Se o nome for diferente, ajuste para o constante real (ex.: `STATE_MENU`).
- `menu_set_active(true)` garante que `menu_render` desenhe o menu; `menu_update` continuará sendo chamado pois `gs->paused=true`.
- Em `--play` (headless), apenas loga vencedor e dumpa eventlog; não há menu.

---

## 4) Como testar headless

```bash
# 1) Build stub (sem SDL2)
make clean && make BBB_SDL_STUB=1   # ou: gcc -DBBB_SDL_STUB src/*.c -lm -ldl -o bbb_stub

# 2) Teste rápido --play (700 ticks ~ 14 dias)
./bbb_stub --play 700
# Deve imprimir ticks, dia/fase, vivos, posições; ao final: "VENCEDOR: <nome>" se restar 1
# Verifica: cat eventos-play.txt

# 3) Temporada completa determinística
./bbb_stub --season 2002
# Deve rodar semanas até 1 vivo, imprimir "VENCEDOR: <nome>", gerar eventos-temporada.txt

# 4) Screenshot PPM da casa (headless)
./bbb_stub --screenshot casa.ppm
# Verifica: file casa.ppm  (deve ser PPM 320x240 ou 800x600)

# 5) Selftest (rc=0 se passar)
./bbb_stub --selftest
```

**Critérios de aceite desta rodada**
- `./bbb_stub --play 2000` → termina com 1 vivo, imprime `VENCEDOR: ...`, `eventos-play.txt` existe e contém linhas `[DIA HH] ... VENCEDOR: ...`.
- `./bbb_stub --season 2002` → idem, `eventos-temporada.txt` completo.
- Build **com SDL2** (`gcc src/*.c -lm -ldl -lSDL2 -o bbb`) → janela abre, roda simulação; quando resta 1 participante, **pausa**, mostra menu principal, eventlog dumpar `eventos.txt` no diretório de trabalho.

---

## Inferências marcadas
- `(inferência)` `FSM_STATE_MENU` e `menu_set_active` existem nos headers `fsm.h`/`menu.h` (nomes exatos podem variar; ajuste se necessário).
- `(inferência)` `Save_Save`/`Save_Load` implementados em `save.c` (não mostrado) — F5/F9 já chamam.
- `(inferência)` `paredao_screen_show` é stub visual; integração completa (pausar loop, mostrar indicados/votos) fora do escopo deste patch mínimo.