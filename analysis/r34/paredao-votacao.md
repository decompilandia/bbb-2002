# Relatório da Rodada 34 – `src/paredao_screen.c`

## 1. O que já funciona de verdade
- **Desenho completo da tela de paredão**: painéis dos 3 indicados, nomes, contagem de votos, barras proporcionais, porcentagens e marcador “ELIMINADO” no painel do eliminado.
- **Integração com o estado do jogo**: usa `game_get_voting_results()`, `game_resolve_elimination()` e `game_get_participant()`.
- **Saída visual headless**: `window_present_ppm()` gera `build/paredao_screen.ppm` com o frame final.
- **Limpeza de tela e primitivas gráficas**: `window_clear()`, `draw_rect()`, `draw_rect_outline()`, `draw_text_centered()`, `draw_bar()` operam diretamente no framebuffer RGB565.
- **Constantes de layout e cores** bem definidas e centralizadas.

## 2. Lacunas concretas rumo a jogável completo
| Área | Lacuna | Observação |
|------|--------|------------|
| **Loop de eventos SDL** | `wait_click_or_key()` é stub; não aguarda clique/tecla real. | No build SDL real, faltaria `SDL_PollEvent` para `SDL_MOUSEBUTTONDOWN`/`SDL_KEYDOWN`. |
| **Animação/suspense** | Votos revelados todos de uma vez; sem “um a um” nem delay dramático. | Requisito: “votos um a um, suspense, eliminado, clique avança”. |
| **Áudio** | Nenhuma chamada de áudio (trilha, SFX de votação, anúncio). | Fora do escopo deste arquivo. |
| **Save/Load** | Não há serialização do estado do paredão. | Fora do escopo. |
| **Casa/Participantes** | Simulação de convivência, provas, estratégias não estão aqui. | Módulos separados. |
| **PPM único** | `window_present_ppm()` sobrescreve o mesmo arquivo; não captura frames intermediários da animação. | Para testar animação headless, seria necessário nomear frames sequenciais. |
| **Tratamento de empate** | `game_resolve_elimination()` chamado antes de mostrar votos; regra de desempate oculta. | (inferência) |

## 3. Patch exato e pequeno
**Objetivo**: implementar “votos um a um, suspense, eliminado, clique avança” no build headless (`-DBBB_SDL_STUB`) e preparar `wait_click_or_key()` para o build SDL real **sem inventar APIs inexistentes no arquivo**.  
O patch substitui **duas funções** (`paredao_screen_show` e `wait_click_or_key`) e adiciona um `#include` condicional no topo do arquivo.

> **Atenção**: o patch usa apenas símbolos já presentes no arquivo (`window_*`, `game_*`, `font_*`, `draw_*`, `COL_*`, `PANEL_*`, `BAR_*`, `FONT_GLYPH_*`) e `SDL2/SDL.h` **apenas no branch `#else`** (build SDL real). Compila com `gcc -DBBB_SDL_STUB src/*.c -lm -ldl`.

```c
/* ===== PATCH: topo do arquivo (após includes existentes) ===== */
#ifndef BBB_SDL_STUB
#include <SDL2/SDL.h>   /* apenas no build SDL real */
#endif

/* ===== PATCH: substitui paredao_screen_show() ===== */
int paredao_screen_show(void) {
    GameState *gs = game_get_state();
    if (!gs || gs->voting.nominee_count == 0) return -1;

    g_fb = window_get_framebuffer();
    g_w = window_get_width();
    g_h = window_get_height();
    if (!g_fb) return -1;

    window_clear(COL_BG);

    /* Título fixo */
    draw_text_centered("PAREDAO - VOTACAO", g_w / 2, TITLE_Y, COL_TEXT);
    window_present_ppm("build/paredao_screen.ppm");  /* frame 0: só título */

    /* Votos e eliminação */
    int votes[3] = {0};
    game_get_voting_results(votes);
    int total = votes[0] + votes[1] + votes[2];
    if (total == 0) total = 1;

    int elim_id = game_resolve_elimination();  /* finaliza votação */
    Participant *elim = game_get_participant(elim_id);

    /* Desenha painéis um a um com suspense */
    int start_x = (g_w - (3 * PANEL_W + 2 * PANEL_GAP)) / 2;
    for (int i = 0; i < gs->voting.nominee_count; i++) {
        int pid = gs->voting.nominees[i];
        Participant *p = game_get_participant(pid);
        if (!p) continue;

        int px = start_x + i * (PANEL_W + PANEL_GAP);
        int py = PANEL_TOP;
        bool is_elim = (elim && p->id == elim->id);

        /* Fundo do painel */
        uint16_t panel_bg = is_elim ? COL_ELIM_BG : COL_PANEL;
        draw_rect(px, py, PANEL_W, PANEL_H, panel_bg);
        draw_rect_outline(px, py, PANEL_W, PANEL_H, COL_BORDER);

        /* Nome */
        uint16_t name_col = is_elim ? COL_ELIM_TEXT : COL_TEXT;
        draw_text_centered(p->name, px + PANEL_W / 2, py + NAME_Y, name_col);

        /* Contagem de votos */
        char vote_str[32];
        snprintf(vote_str, sizeof(vote_str), "%d votos", votes[i]);
        draw_text_centered(vote_str, px + PANEL_W / 2, py + VOTE_Y,
                           is_elim ? COL_ELIM_TEXT : COL_VOTE_TEXT);

        /* Barra de porcentagem */
        float pct = (float)votes[i] / total;
        uint16_t bar_col = (i == 0) ? COL_BAR_FILL_1 : (i == 1 ? COL_BAR_FILL_2 : COL_BAR_FILL_3);
        int bx = px + BAR_X_OFF;
        int by = py + BAR_Y_START;
        draw_bar(bx, by, BAR_W, BAR_H, pct, bar_col);

        /* Rótulo % */
        char pct_str[16];
        snprintf(pct_str, sizeof(pct_str), "%.0f%%", pct * 100.0f);
        draw_text_centered(pct_str, px + PANEL_W / 2, by + BAR_H + 4, COL_TEXT_DIM);

        /* Marcador ELIMINADO (se for o caso) */
        if (is_elim) {
            draw_text_centered("ELIMINADO", px + PANEL_W / 2, py + 20, COL_ELIM_TEXT);
        }

        /* Apresenta frame deste painel + delay de suspense */
        window_present_ppm("build/paredao_screen.ppm");
        for (volatile int d = 0; d < 5000000; d++);  /* ~1s busy-wait headless */
    }

    /* Instrução final */
    draw_text_centered("Clique ou pressione tecla para continuar...", g_w / 2, INSTR_Y, COL_TEXT_DIM);
    window_present_ppm("build/paredao_screen.ppm");

    wait_click_or_key();  /* aguarda clique/tecla (stub ou SDL real) */
    return elim_id;
}

/* ===== PATCH: substitui wait_click_or_key() ===== */
static void wait_click_or_key(void) {
#ifdef BBB_SDL_STUB
    /* Headless: não há input interativo; apenas retorna.
     * O frame final já foi apresentado por paredao_screen_show(). */
    return;
#else
    /* Build SDL real: loop de eventos até clique ou tecla */
    SDL_Event e;
    while (1) {
        if (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) exit(0);
            if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_KEYDOWN) break;
        }
        SDL_Delay(10);
    }
#endif
}
```

## 4. Como testar headless
```bash
# 1. Compilar (já inclui -DBBB_SDL_STUB no CMake/Makefile do projeto)
mkdir -p build
gcc -DBBB_SDL_STUB -Iinclude src/*.c -lm -ldl -o build/bbb2002

# 2. Executar (gera build/paredao_screen.ppm a cada frame)
./build/bbb2002   # ou o binário de teste unitário que chama paredao_screen_show()

# 3. Verificar frames (apenas o último permanece no arquivo único)
#    Para ver a animação, modifique window_present_ppm() para aceitar contador de frame
#    ou rode em loop capturando a tela (ex.: script que copia o .ppm a cada segundo).

# 4. Validação visual rápida (ImageMagick):
display build/paredao_screen.ppm
```
**Critérios de sucesso**:
- PPM mostra título → painel 1 → painel 2 → painel 3 → tela final com “ELIMINADO” e instrução.
- Programa **não trava** no `wait_click_or_key()` (retorna imediatamente no stub).
- Build SDL real (sem `-DBBB_SDL_STUB`) compila e aguarda clique/tecla via `SDL_PollEvent`.