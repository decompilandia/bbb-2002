## 1. O que já funciona de verdade

- `hud_init()` encadeia `font_init()` e `window_init()` e guarda estado em `s_hud_initialized`.
- `hud_shutdown()` desfaz fonte/janela e limpa o flag.
- Primitivas de desenho funcionam sobre framebuffer: retângulo preenchido, borda, texto com sombra.
- `hud_render()` desenha barra superior com dia, nome do dia e fase.
- Quando há participante selecionado válido e vivo, desenha nome e quatro barras de necessidade.
- Há clipping básico nos retângulos e checagem de limites do framebuffer.

## 2. Lacunas concretas rumo a jogável completo

- **HUD do selecionado:** usa `needs_init(&needs)` local, ignorando as necessidades reais do participante; não mostra estado além do filtro “vivo”; não mostra afinidades.
- **Afinidades:** não há no trecho fornecido acesso/renderização de afinidade entre participantes; falta confirmar campo/API real de `Participant` (inferência).
- **Janela SDL real:** o código depende de `window_*`/`font_*`; falta backend SDL completo, criação de janela, eventos, apresentação do framebuffer e loop principal.
- **Casa:** não há mapa, cômodos, posições, colisão, câmera ou renderização do ambiente.
- **Participantes:** falta spawn, nomes, estados, decaimento de necessidades, movimento/IA, seleção por input e atualização por fase.
- **Paredão:** falta votação, indicação, resultado, transição de fase e eliminação refletida no HUD.
- **Áudio:** não há inicialização/reprodução de efeitos ou música.
- **Save:** não há serialização/deserialização do estado do jogo.
- **Robustez:** `draw_text_shadowed` aloca buffer temporário e usa `strlen` no laço; textos longos podem exceder o buffer (inferência).

## 3. Patch exato e pequeno

```c
void hud_render(int selected)
{
    if (!s_hud_initialized)
        return;

    GameState *gs = game_get_state();
    if (!gs)
        return;

    int fw = window_get_width();

    draw_filled_rect(0, 0, fw, HUD_TOP_HEIGHT, HUD_BG_COLOR);
    draw_filled_rect(0, HUD_TOP_HEIGHT, fw, 1, HUD_BAR_BORDER);

    char top_text[128];
    const char *day_name = game_get_day_name();
    const char *phase_name = game_get_phase_name(gs->current_phase);
    snprintf(top_text, sizeof(top_text), "Dia %d - %s - %s", gs->current_day, day_name, phase_name);
    draw_text_shadowed(top_text, 10, 8, HUD_TEXT_COLOR);

    if (selected >= 0 && selected < GAME_MAX_PARTICIPANTS) {
        Participant *p = game_get_participant(selected);
        if (p) {
            char part_text[64];
            snprintf(part_text, sizeof(part_text), "Participante: %s", p->name);
            draw_text_shadowed(part_text, fw - 200, 8, HUD_TEXT_COLOR);

            const char *state_text = (p->state == PARTICIPANT_STATE_ALIVE)
                ? "Vivo"
                : "Nao vivo";
            char state_buf[64];
            snprintf(state_buf, sizeof(state_buf), "Estado: %s", state_text);
            draw_text_shadowed(state_buf, fw - 200, 24, HUD_TEXT_COLOR);

            if (p->state == PARTICIPANT_STATE_ALIVE) {
                draw_need_bar("Fome", 100.0f - p->needs.hunger, HUD_HUNGER_COLOR, 0);
                draw_need_bar("Sono", 100.0f - p->needs.sleep, HUD_SLEEP_COLOR, 1);
                draw_need_bar("Higiene", 100.0f - p->needs.hygiene, HUD_HYGIENE_COLOR, 2);
                draw_need_bar("Social", 100.0f - p->needs.fun, HUD_SOCIAL_COLOR, 3);
            }
        }
    }
}
```

Observação: o uso de `p->needs` é uma inferência a partir da estrutura esperada de `Participant`; afinidades não foram inventadas porque não há API/campo confirmado no trecho fornecido.

## 4. Como testar headless

```sh
gcc -DBBB_SDL_STUB src/*.c -lm -ldl -o bbb_headless
./bbb_headless
```

Se o executável tiver outro nome no projeto, use o nome gerado pelo Makefile. Para evitar travamento em ambiente sem janela, execute com limite de tempo:

```sh
timeout 5s ./bbb_headless; echo "exit=$?"
```

Verifique se o processo inicia sem segfault e se o HUD do participante selecionado passa a usar `p->needs` em vez de necessidades recém-inicializadas. Afinidades e estado detalhado permanecem como lacuna até confirmar o modelo de dados.