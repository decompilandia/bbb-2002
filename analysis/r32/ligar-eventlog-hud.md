# rodada 32 - ligar-eventlog-hud (nemotron)

TAREFA: ligue eventlog: init, registrar eventos (dia, prova, paredao, eliminacao, conversa, ordem do jogador) com dia/hora, render das ultimas linhas sobre a casa sem cobrir o HUD, dump em texto no fim do --play/--season. Entregue integracao.

---

### Integração do `eventlog` no `main.c`

Cole **exatamente nos pontos indicados** (procure os comentários `// EVENTLOG:`).  
Não altere outros arquivos; use apenas as APIs dos headers fornecidos.

```c
/* ===== main.c – trechos de integração do eventlog ===== */

/* ---- includes adicionais (coloque no topo com os outros includes) ---- */
#include "eventlog.h"
#include "game.h"
#include "window.h"
#include <stdio.h>
#include <time.h>

/* ---- variáveis globais estáticas (coloque perto de outras globais do main) ---- */
static bool g_eventlog_enabled = true;
static char g_eventlog_dump_path[260] = "eventlog.txt";

/* ============================================================
 * 1) INIT  – logo após window_init() e game_init() darem true
 * ============================================================ */
    if (!eventlog_init()) {
        fprintf(stderr, "eventlog_init falhou\n");
        return 1;
    }
    /* evento de início de temporada */
    eventlog_addf(game_get_state()->current_day, 0, "=== Temporada iniciada ===");

/* ============================================================
 * 2) UPDATE  – dentro do loop principal, após game_update(dt)
 *    (chame uma vez por frame; as funções abaixo são baratas)
 * ============================================================ */
    /* exemplo: detectar mudança de dia/fase e registrar */
    static int last_day = -1;
    static DayPhase last_phase = DAY_PHASE_COUNT;
    GameState *gs = game_get_state();
    if (gs->current_day != last_day) {
        eventlog_addf(gs->current_day, 0, "Dia %d começou", gs->current_day);
        last_day = gs->current_day;
    }
    if (gs->current_phase != last_phase) {
        const char *pname = game_get_phase_name(gs->current_phase);
        eventlog_addf(gs->current_day, gs->day_tick, "Fase: %s", pname);
        last_phase = gs->current_phase;
    }
    /* paredão ativo */
    if (game_is_voting_active() && !gs->voting.elimination_active) {
        gs->voting.elimination_active = true;
        eventlog_addf(gs->current_day, gs->day_tick, "Paredão formado: %d, %d, %d",
                      gs->voting.nominees[0], gs->voting.nominees[1], gs->voting.nominees[2]);
    }
    /* eliminação resolvida */
    if (gs->voting.elimination_active && gs->voting.nominee_count == 0) {
        gs->voting.elimination_active = false;
        eventlog_addf(gs->current_day, gs->day_tick, "Eliminação realizada");
    }

/* ============================================================
 * 3) EVENTO DO JOGADOR  – dentro de handle_event() (tecla/mouse)
 *    registre ações relevantes do participante ativo
 * ============================================================ */
    /* exemplo: tecla 'c' = conversa, 'v' = voto, etc. */
    if (event.type == SDL_KEYDOWN) {
        int pid = gs->active_participant_id;
        if (pid >= 0) {
            switch (event.key.keysym.sym) {
                case SDLK_c:
                    eventlog_addf(gs->current_day, gs->day_tick,
                                  "%s iniciou conversa", game_get_participant(pid)->name);
                    break;
                case SDLK_v:
                    eventlog_addf(gs->current_day, gs->day_tick,
                                  "%s votou", game_get_participant(pid)->name);
                    break;
                default: break;
            }
        }
    }

/* ============================================================
 * 4) RENDER  – após desenhar a casa (blits de fundo/sprites)
 *    e ANTES de hud_render(), para não cobrir o HUD
 * ============================================================ */
    /* últimas 5 linhas, canto inferior-esquerdo, cor branca */
    eventlog_render_last(8, WINDOW_HEIGHT - 8 - 5 * 14, 5, HUD_TEXT_COLOR);

/* ============================================================
 * 5) SHUTDOWN  – antes de game_shutdown()/window_shutdown()
 * ============================================================ */
    eventlog_addf(gs->current_day, gs->day_tick, "=== Fim da execução ===");
    eventlog_dump_text(g_eventlog_dump_path);
    eventlog_shutdown();

/* ============================================================
 * 6) MODO HEADLESS (--play/--season)  – no final da simulação
 *    (já coberto pelo shutdown acima; apenas garanta que
 *     g_eventlog_dump_path seja único se rodar várias vezes)
 * ============================================================ */
    /* opcional: timestamp no nome do arquivo */
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(g_eventlog_dump_path, sizeof(g_eventlog_dump_path),
             "eventlog_%Y%m%d_%H%M%S.txt", tm);
```

---

#### Onde colar (resumo ≤ 10 linhas)

| Ponto | Local no `main.c` |
|-------|-------------------|
| **Init** | Após `window_init() && game_init()` |
| **Update** | Fim do loop principal, depois de `game_update(dt)` |
| **Evento** | Dentro de `handle_event(SDL_Event*)` |
| **Render** | Após blits da casa, **antes** de `hud_render()` |
| **Shutdown** | Antes de `game_shutdown(); window_shutdown();` |

Todas as chamadas usam **apenas** as APIs declaradas nos headers fornecidos.
