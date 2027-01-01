Diagnóstico (objetivo)

- `src/config.h`: `Config` já possui `volume`, mas não tem mute separado. Para esta tarefa basta persistir `volume` (mute pode ser estado de runtime).
- `src/main.c`: `modules_init()` carrega `g_config` e aplica volume inicial via `audio_events_set_volume(g_config.volume * 128 / 100)`; `modules_shutdown()` já chama `config_save(&g_config, "bbb.cfg")`.
- O ponto de entrada de teclas é `handle_event()` em `src/main.c`, no `switch (event->key.keysym.sym)` dentro de `SDL_KEYDOWN`. Hoje existem ESC, SPACE, +/-, F5, F9 e P, mas não M, `[`, `]`, H.
- Falta aplicar volume em runtime após mudar `g_config.volume`; falta salvar `bbb.cfg` ao alterar volume; falta feedback/overlay de ajuda.

Patch proposto (copiar/colar)

1) `src/main.c` — defines do stub para as novas teclas (junto aos defines existentes):

```c
#ifndef SDLK_m
#define SDLK_m 109
#define SDLK_LEFTBRACKET 91
#define SDLK_RIGHTBRACKET 93
#define SDLK_h 104
#endif
```

2) `src/main.c` — estado global (ao lado de `g_tick`):

```c
static bool g_muted = false;
static bool g_help_visible = false;
```

3) `src/main.c` — helpers (antes de `handle_event`):

```c
static void audio_apply_volume(void)
{
    int v = g_muted ? 0 : g_config.volume;
    audio_events_set_volume(v * 128 / 100);
}

static void config_persist_volume(void)
{
    config_save(&g_config, "bbb.cfg");
}

static void print_help_keys(void)
{
    printf("[BBB] Ajuda - teclas:\n");
    printf("  ESC   sair\n");
    printf("  SPACE pausar/retomar\n");
    printf("  +/=   aumentar velocidade\n");
    printf("  -     diminuir velocidade\n");
    printf("  F5    salvar jogo\n");
    printf("  F9    carregar jogo\n");
    printf("  P     screenshot\n");
    printf("  M     mute/unmute\n");
    printf("  [     diminuir volume\n");
    printf("  ]     aumentar volume\n");
    printf("  H     ajuda\n");
}

static void volume_change(int delta)
{
    g_config.volume += delta;
    if (g_config.volume < 0) g_config.volume = 0;
    if (g_config.volume > 100) g_config.volume = 100;

    /* ao ajustar volume manualmente, sai do mute para o valor escolhido */
    g_muted = false;
    audio_apply_volume();
    config_persist_volume();

    printf("[BBB] volume=%d%s\n", g_config.volume, g_muted ? " (mudo)" : "");
}
```

4) `src/main.c` — novos casos em `handle_event()`, dentro de `case SDL_KEYDOWN:`:

```c
case SDLK_m:
    g_muted = !g_muted;
    audio_apply_volume();
    /* mute e estado de runtime; volume persistido em bbb.cfg permanece */
    printf("[BBB] %s\n", g_muted ? "mudo ativado" : "mudo desativado");
    break;

case SDLK_LEFTBRACKET:
    volume_change(-5);
    break;

case SDLK_RIGHTBRACKET:
    volume_change(+5);
    break;

case SDLK_h:
    g_help_visible = !g_help_visible;
    print_help_keys();
#ifndef BBB_SDL_STUB
    /* overlay nao-modal opcional: se houver renderer, desenhar painel no loop */
    if (g_help_visible && g_window) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,
                                "BBB 2002 - Ajuda",
                                "ESC sair | SPACE pausa | +/- velocidade | F5 salvar | F9 carregar | P screenshot | M mute | [ ] volume | H ajuda",
                                g_window);
        g_help_visible = false;
    }
#endif
    break;
```

5) `src/main.c` — inicialização (em `modules_init()`, logo após `config_load`):

```c
g_muted = false;
g_help_visible = false;
audio_events_set_volume(g_config.volume * 128 / 100);
```

Observação: se quiser overlay desenhado continuamente em vez de MessageBox, mantenha `g_help_visible` e chame, no loop de render real, um novo helper `help_overlay_render(g_renderer)` (nova API a criar em `hud.c` ou `main.c` usando apenas SDL2 draw calls). Não inventei função existente; marquei como nova.

Como testar headless

```sh
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
/tmp/bbb --selftest
/tmp/bbb --play 300
cat bbb.cfg
```

Esperado:
- selftest continua passando (26/26, ou mais se você adicionar testes).
- `bbb.cfg` contém `volume=` com o valor inicial/default.
- Sem crash no build stub.

Para exercitar as teclas no stub, como `SDL_PollEvent` normalmente não gera eventos headless, adicione um teste mínimo em `selftest.c` (nova API local de teste, não do jogo) chamando `config_save`/`config_load` e verificando clamp de volume, ou crie um caminho CLI de debug. O comportamento real das teclas deve ser validado manualmente na janela SDL.