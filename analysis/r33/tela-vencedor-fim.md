## Diagnóstico (arquivo:linha, trechos fornecidos)

- `src/menu.h` ~linha 28: `MENU_STATE_WINNER` já existe, mas não há fluxo de entrada/saída nem dados do vencedor associados.
- `src/main.c` ~linha 45-55: existe `g_week`, `g_tick`, `g_leader`, mas não existe `g_winner`, `g_season_over` nem detecção de fim de temporada.
- `src/main.c` ~callback `on_daycycle_event`: registra eventos, mas não marca fim quando resta 1 participante.
- `src/eventlog.h` final: `eventlog_render` e `eventlog_render_last` já existem, então o histórico pode ser desenhado sem API nova de render.
- `src/main.c` loop de janela: não trata `MENU_STATE_WINNER` para “voltar ao menu / nova temporada”.

## Patch proposto

### 1. `src/main.c` — estado global mínimo (perto de `g_tick`)

```c
/* NOVO: estado de fim de temporada (janela) */
static int g_winner = -1;
static bool g_season_over = false;
static const char *g_dat_path = NULL;
```

### 2. `src/main.c` — helpers (adicionar antes de `modules_init` ou após `daily_conversations`)

```c
/* NOVO: contagem de participantes ativos */
static int season_active_count(void)
{
    GameState *gs = game_get_state();
    int n = 0;
    if (!gs) return 0;
    for (int i = 0; i < gs->participant_count; i++)
        if (game_is_participant_active(i)) n++;
    return n;
}

/* NOVO: nome seguro */
static const char *season_participant_name(int id)
{
    GameState *gs = game_get_state();
    if (!gs || id < 0 || id >= gs->participant_count) return "?";
    return gs->participants[id].name;
}

/* NOVO: detecta fim de temporada uma unica vez */
static void season_check_end(void)
{
    GameState *gs;
    int w;

    if (g_season_over) return;
    if (season_active_count() > 1) return;

    g_season_over = true;
    w = -1;
    gs = game_get_state();
    if (gs) {
        for (int i = 0; i < gs->participant_count; i++)
            if (game_is_participant_active(i)) { w = i; break; }
    }
    g_winner = w;

    if (gs) {
        eventlog_addf(gs->current_day,
                      (int)(daycycle_get_time() * 24.0f) % 24,
                      "Temporada encerrada: %s venceu",
                      season_participant_name(w));
    }

    /* so entra no menu quando estiver em janela real */
    if (g_window_mode) {
        menu_set_state(MENU_STATE_WINNER);
        /* NOVA API (se menu.c ainda nao tiver): menu_set_winner(w); */
    }
}

/* NOVO: reinicia temporada sem derrubar SDL/config */
static void season_start(void)
{
    g_season_over = false;
    g_winner = -1;
    g_leader = -1;
    g_week = 1;
    g_tick = 0;

    eventlog_clear();

    /* NOVA API a criar em game.c/game.h:
       bool game_reset_season(const char *dat_path);
       Se ainda nao existir, implemente recriando participantes a partir do DAT. */
    game_reset_season(g_dat_path);   /* MARCAR COMO NOVA */

    seed_relations();
}
```

### 3. `src/main.c` — hook de eliminação

No ponto onde o eliminado do paredão sai (onde já existe `game_eliminate_participant(...)` ou equivalente), adicionar imediatamente depois:

```c
season_check_end();

/* headless: encerra a temporada; janela: fica na tela de fim */
if (g_season_over && !g_window_mode) {
    /* se estiver dentro de run_week/run_season, use break/return conforme o loop real */
}
```

Se o log de eliminação ainda não incluir nome/semana, altere a chamada existente de `log_event` para algo como:

```c
log_event("Semana %d: %s eliminado", g_week, season_participant_name(eliminated_id));
```

### 4. `src/main.c` — guardar caminho do DAT

Onde `dat_path` entra em `init_systems`/`main`, guardar:

```c
g_dat_path = dat_path;
```

### 5. `src/main.c` — `handle_event`: voltar ao menu / nova temporada

Adicionar antes do tratamento padrão de teclas:

```c
if (menu_get_state() == MENU_STATE_WINNER) {
    if (keycode == SDLK_RETURN || keycode == SDLK_SPACE) {
        season_start();
        menu_set_state(MENU_STATE_MAIN);
        menu_clear_action();
        return;
    }
    if (keycode == SDLK_ESCAPE) {
        menu_set_state(MENU_STATE_MAIN);
        menu_clear_action();
        return;
    }
}
```

### 6. `src/main.c` — render da janela

No loop principal, após `menu_render();` (ou no bloco de render da janela), adicionar:

```c
if (menu_get_state() == MENU_STATE_WINNER) {
    /* historico de eliminados/eventos por semana */
    eventlog_render_last(40, 170, 12, 0xFFFF);
}
```

`eventlog_render_last` já existe em `eventlog.h`.

### 7. `src/menu.h` / `src/menu.c` — exibir vencedor (API nova)

Se `menu.c` não renderizar `MENU_STATE_WINNER`, adicionar:

```c
/* NOVA API em menu.h */
void menu_set_winner(int participant_id);
int menu_get_winner(void);
```

E no `menu.c`, estado `MENU_STATE_WINNER`:
- título “Fim de Temporada”
- linha “Vencedor: <nome>”
- itens “Voltar ao Menu” (`MENU_ACTION_BACK`) e “Nova Temporada” (`MENU_ACTION_NEW_GAME` ou ação nova `MENU_ACTION_NEW_SEASON`).

Se não quiser mexer em `menu.c`, o nome do vencedor já fica registrado no último evento do `eventlog`, e a janela pode mostrar apenas o histórico. Mas para cumprir “vencedor” explicitamente, use `menu_set_winner`.

### 8. `src/game.h` / `src/game.c` — API nova necessária

```c
/* NOVA: reinicia participantes/estado de jogo para uma nova temporada */
bool game_reset_season(const char *dat_path);
```

Marcar claramente como nova; se o repo já tiver equivalente (`game_init` reentrante), use-o em vez de criar.

## Teste headless

Compilar como hoje:

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

1. Selftest:

```bash
/tmp/bbb --selftest
```

Esperado: `26/26` (ou contagem atual) sem regressão.

2. Temporada completa headless:

```bash
/tmp/bbb --season 2002
```

Esperado: executa até restar 1 participante, imprime fim de temporada e vencedor, sem abrir menu SDL. Se adicionar no fim de `run_season`:

```c
printf("=== FIM DE TEMPORADA ===\n");
printf("Vencedor: %s\n", season_participant_name(g_winner));
for (int i = 0; i < eventlog_count(); i++)
    printf("  %s\n", eventlog_get_text(i));
```

isso valida o histórico de eliminados por semana via `eventlog_get_text`, APIs já existentes.

3. Janela real (sem stub): entrar em fim de temporada e testar:
- `Enter`/`Space`: inicia nova temporada e volta ao menu principal;
- `Esc`: volta ao menu sem resetar;
- histórico aparece via `eventlog_render_last`.