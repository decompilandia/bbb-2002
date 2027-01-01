# Diagnóstico e Patch: Máquina de Estados MENU/JOGANDO/PAUSADO/FIM

## Diagnóstico
**Arquivo:linha** - `src/main.c`: `main_loop()` roda `menu_render()` incondicionalmente sobre a casa, sem FSM de jogo que selecione o que atualizar/renderizar. O menu expõe `menu_get_action()` com `MENU_ACTION_NEW_GAME`, `MENU_ACTION_CONTINUE`, `MENU_ACTION_QUIT`, mas nada consome essas ações para trocar de estado global.

## Solução
1. **Novo enum `GameState`** em `main.c` (estado global do jogo)
2. **Funções `game_state_set/get`** para transições seguras
3. **`main_loop` com `switch(game_state)`** chamando update/render corretos
4. **Consumo de `menu_get_action()`** no estado MENU → transições
5. **Tecla `ESC` (SDLK_ESCAPE)** alterna JOGANDO↔PAUSADO (menu pause)
6. **Fim de jogo** detectado por `game_check_winner()` → estado FIM

---

## Patches Prontos para Colar

### 1. `src/main.c` — Adicionar enum e accessors de GameState (após includes, antes de `log_event`)

```c
/* ==== Game State Machine ==== */
typedef enum {
    GSTATE_MENU,      /* Menu principal / créditos / opções */
    GSTATE_PLAYING,   /* Simulação rodando (fsm_update, house, needs, daycycle) */
    GSTATE_PAUSED,    /* Jogo pausado (menu pause ativo) */
    GSTATE_END        /* Vencedor definido */
} GameState;

static GameState g_game_state = GSTATE_MENU;

static inline GameState game_state_get(void) { return g_game_state; }
static inline void game_state_set(GameState s) { g_game_state = s; }
```

### 2. `src/main.c` — Inicialização: garantir menu ativo no estado MENU (dentro de `init_systems` ou no `main` após `menu_init`)

```c
/* Após menu_init() e antes de retornar true em init_systems: */
menu_set_state(MENU_STATE_MAIN);
menu_clear_action();
game_state_set(GSTATE_MENU);
```

### 3. `src/main.c` — Novo `main_loop` com switch de estados (substitua o `main_loop` atual)

```c
static void main_loop(void)
{
    Uint32 last = SDL_GetTicks();
    const float fixed_dt = 1.0f / 60.0f;  /* 60 Hz lógico */
    float accumulator = 0.0f;

    while (g_running) {
        Uint32 now = SDL_GetTicks();
        float frame_dt = (now - last) / 1000.0f;
        last = now;
        if (frame_dt > 0.25f) frame_dt = 0.25f;  /* clamp spiral of death */

        /* --- Input comum (teclas globais) --- */
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            handle_event(&event);  /* já trata SDL_QUIT, ESC, etc. */
        }

        /* --- Máquina de estados --- */
        switch (game_state_get()) {

        case GSTATE_MENU: {
            menu_update(frame_dt);
            menu_render();

            MenuAction act = menu_get_action();
            if (act != MENU_ACTION_NONE) {
                menu_clear_action();
                switch (act) {
                case MENU_ACTION_NEW_GAME:
                    game_new();                 /* cria GameState, participantes, etc. */
                    modules_init();             /* relations, daycycle, needs, hud... */
                    seed_relations();
                    game_state_set(GSTATE_PLAYING);
                    break;
                case MENU_ACTION_CONTINUE: {
                    GameState *gs = game_get_state();
                    if (gs && gs->participant_count > 0) {
                        modules_init();
                        game_state_set(GSTATE_PLAYING);
                    } else {
                        /* sem save válido → volta ao menu */
                        menu_set_state(MENU_STATE_MAIN);
                    }
                    break; }
                case MENU_ACTION_OPTIONS:
                    menu_set_state(MENU_STATE_OPTIONS);
                    break;
                case MENU_ACTION_HELP:
                    menu_set_state(MENU_STATE_HELP);
                    break;
                case MENU_ACTION_CREDITS:
                    menu_set_state(MENU_STATE_CREDITS);
                    break;
                case MENU_ACTION_QUIT:
                    g_running = false;
                    break;
                default:
                    break;
                }
            }
            break; }

        case GSTATE_PLAYING: {
            /* Acumula dt fixo para simulação determinística */
            accumulator += frame_dt;
            while (accumulator >= fixed_dt) {
                fsm_update(fixed_dt);
                daycycle_update(fixed_dt);
                autonomy_update(fixed_dt);
                needs_update_all(g_needs, fixed_dt);
                walk_update_all(fixed_dt);
                accumulator -= fixed_dt;
                g_tick++;
            }
            house_render(g_renderer);
            hud_render(g_renderer);
            break; }

        case GSTATE_PAUSED: {
            house_render(g_renderer);  /* fundo da casa visível */
            menu_update(frame_dt);
            menu_render();             /* menu "Jogo Pausado" por cima */
            break; }

        case GSTATE_END: {
            house_render(g_renderer);
            menu_update(frame_dt);
            menu_render();             /* tela de vencedor */
            break; }
        }

        /* --- Present / frame cap --- */
#ifndef BBB_SDL_STUB
        SDL_RenderPresent(g_renderer);
        SDL_Delay(1);  /* yield */
#endif
    }
}
```

### 4. `src/main.c` — `handle_event`: tecla ESC alterna PAUSE (insira no `switch(event.type)` existente)

```c
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    if (game_state_get() == GSTATE_PLAYING) {
                        menu_set_state(MENU_STATE_PAUSE);
                        game_state_set(GSTATE_PAUSED);
                    } else if (game_state_get() == GSTATE_PAUSED) {
                        menu_clear_action();
                        game_state_set(GSTATE_PLAYING);
                    } else if (game_state_get() == GSTATE_MENU) {
                        /* No menu principal, ESC = sair */
                        g_running = false;
                    }
                    break;
                }
                /* Repassa para menu se estiver em estado de menu */
                if (game_state_get() == GSTATE_MENU ||
                    game_state_get() == GSTATE_PAUSED ||
                    game_state_get() == GSTATE_END) {
                    menu_handle_key(event.key.keysym.sym);
                } else {
                    fsm_handle_key(event.key.keysym.sym);
                }
                break;

            case SDL_MOUSEBUTTONDOWN:
            case SDL_MOUSEBUTTONUP:
                if (game_state_get() == GSTATE_MENU ||
                    game_state_get() == GSTATE_PAUSED ||
                    game_state_get() == GSTATE_END) {
                    menu_handle_mouse(event.button.x, event.button.y,
                                      event.type == SDL_MOUSEBUTTONDOWN);
                } else {
                    fsm_handle_mouse(event.button.x, event.button.y,
                                     event.type == SDL_MOUSEBUTTONDOWN);
                }
                break;

            case SDL_MOUSEMOTION:
                if (game_state_get() == GSTATE_MENU ||
                    game_state_get() == GSTATE_PAUSED ||
                    game_state_get() == GSTATE_END) {
                    menu_handle_mouse(event.motion.x, event.motion.y, false);
                }
                break;
```

### 5. `src/main.c` — Consumir ação do menu PAUSE (voltar/continuar/sair) — adicione **dentro do `case GSTATE_PAUSED:`** do `main_loop` (após `menu_render()`)

```c
            MenuAction act = menu_get_action();
            if (act != MENU_ACTION_NONE) {
                menu_clear_action();
                switch (act) {
                case MENU_ACTION_CONTINUE:  /* "Continuar" no menu pause */
                    game_state_set(GSTATE_PLAYING);
                    break;
                case MENU_ACTION_QUIT:      /* "Sair para menu" */
                    modules_shutdown();
                    game_shutdown();
                    menu_set_state(MENU_STATE_MAIN);
                    game_state_set(GSTATE_MENU);
                    break;
                default:
                    break;
                }
            }
```

### 6. `src/main.c` — Detecção de fim de jogo (winner) — adicione **no final do `case GSTATE_PLAYING:`** (após updates)

```c
            /* Verifica vencedor (1 participante vivo) */
            GameState *gs = game_get_state();
            if (gs) {
                int alive = 0, winner = -1;
                for (int i = 0; i < gs->participant_count; i++) {
                    if (game_is_participant_active(i)) { alive++; winner = i; }
                }
                if (alive <= 1 && winner >= 0) {
                    log_event("Fim de jogo! Vencedor: %s", gs->participants[winner].name);
                    menu_set_state(MENU_STATE_WINNER);
                    game_state_set(GSTATE_END);
                }
            }
```

### 7. `src/main.c` — Estado END: consumir ação "Sair" do menu winner (adicione no `case GSTATE_END:`)

```c
            MenuAction act = menu_get_action();
            if (act != MENU_ACTION_NONE) {
                menu_clear_action();
                if (act == MENU_ACTION_QUIT || act == MENU_ACTION_BACK) {
                    modules_shutdown();
                    game_shutdown();
                    menu_set_state(MENU_STATE_MAIN);
                    game_state_set(GSTATE_MENU);
                }
            }
```

---

## APIs Novas Necessárias (marcadas como **NOVA API**)

| Função | Onde declarar/implementar | Uso no patch |
|--------|---------------------------|--------------|
| `game_new()` | `game.h` / `game.c` | Cria estado limpo para nova partida |
| `game_shutdown()` | `game.h` / `game.c` | Libera `GameState` ao voltar ao menu |
| `game_check_winner()` | `game.h` / `game.c` | *(opcional)* encapsula lógica de vencedor |
| `needs_update_all(Needs*, float)` | `needs.h` / `needs.c` | Atualiza necessidades de todos |
| `walk_update_all(float)` | `walk.h` / `walk.c` | Atualiza movimento de todos |
| `autonomy_update(float)` | `autonomy.h` / `autonomy.c` | IA de autonomia (já existe `autonomy.h`) |

> **Nota**: Se `game_new/shutdown` não existirem, implemente-as em `game.c` como wrappers em `game_init`/`game_cleanup` já existentes. O patch usa apenas o que já existe no `main.c` (`game_get_state`, `game_is_participant_active`, `modules_init/shutdown`).

---

## Como Testar Headless (BBB_SDL_STUB)

```bash
# Compila
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 1. Smoke test: inicia, simula 10 ticks, sai (deve rodar menu→playing→end sem travar)
/tmp/bbb --play 10

# 2. Testa transição MENU→JOGANDO→PAUSADO→JOGANDO via CLI simulado
#    (injete eventos de tecla no stub ou use --play longo e verifique logs)
/tmp/bbb --play 700 2>&1 | grep -E '(MENU|PLAYING|PAUSED|END|Vencedor)'

# 3. Selftest existente (26/26) continua passando
/tmp/bbb --selftest
echo $?   # deve ser 0
```

### Validações Esperadas nos Logs
```
[BBB] GameState: MENU -> PLAYING        (após MENU_ACTION_NEW_GAME)
[BBB] Dia 1: ... prova do lider ...
[BBB] GameState: PLAYING -> PAUSED      (tecla ESC)
[BBB] GameState: PAUSED -> PLAYING      (menu "Continuar")
[BBB] Fim de jogo! Vencedor: ...        (apenas 1 vivo)
[BBB] GameState: PLAYING -> END
[BBB] GameState: END -> MENU            (menu "Sair")
```

---

## Checklist de Aplicação
- [ ] Adicionar enum `GameState` + accessors
- [ ] Substituir `main_loop` pelo switch de estados
- [ ] Tratar `SDLK_ESCAPE` em `handle_event`
- [ ] Consumir `menu_get_action()` em MENU, PAUSED, END
- [ ] Verificar vencedor no final do tick PLAYING
- [ ] Compilar com `-DBBB_SDL_STUB` e rodar `--play 10` e `--selftest`