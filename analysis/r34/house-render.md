# Relatório — `src/house_render.c`

## 1) O que já funciona de verdade

- `house_render_init()` inicializa a fonte (`font_init`/`font_load`) e marca o módulo como inicializado.
- `house_render_frame()` limpa a área da casa com cor de piso e desenha os 6 cômodos de `g_rooms[]` com preenchimento e contorno.
- A escala dos cômodos é feita a partir da área útil da janela (`HOUSE_MARGIN`, largura/altura).
- Participantes eliminados ou inativos são ignorados.
- Coordenadas de jogo assumidas em `0..1000` são mapeadas para a área da casa e clamped aos limites.
- Cada participante vivo recebe um quadrado colorido de 10x10, com contorno preto, usando paleta `g_participant_colors`.
- `draw_participant_name()` mede o texto, centraliza horizontalmente, renderiza em buffer 8bpp e blita para o framebuffer RGB565.
- O módulo depende de `window_*` e `font_*`, portanto assume que a camada de janela/fonte já foi inicializada (inferência).

## 2) Lacunas concretas rumo a jogável completo

- **Janela SDL / loop principal:** este arquivo não cria janela, não processa eventos, não apresenta framebuffer nem controla saída; apenas desenha. A integração SDL fica fora deste módulo (inferência).
- **Casa:** layout fixo de 6 retângulos; não há tilemap real, portas, colisão, zonas nomeadas utilizáveis, câmera ou scroll.
- **Participantes:** são quadrados sólidos, sem sprites/tiles, animação, direção ou estado visual.
- **Profundidade:** a ordem de desenho segue o índice do array; não há ordenação por Y, então sobreposições podem ficar incorretas e nomes podem ser cobertos por sprites desenhados depois.
- **Nomes:** `temp_buf[128 * FONT_GLYPH_HEIGHT]` pode ser insuficiente para `text_w > 128` em nomes longos, com risco de overflow (inferência). A conversão RGB565→RGB→RGB565 é desnecessária e pode alterar a cor.
- **Paredão:** não há renderização de votação, emparedados, timer ou resultado.
- **Áudio e save:** não há chamadas ou estruturas relacionadas neste arquivo.
- **`draw_rect_filled`:** o `memset` por byte baixo está incorreto para RGB565, embora o loop posterior corrija o preenchimento; é redundante e custoso (inferência).
- **Escala vertical:** base dos cômodos é 560x320, mas a área útil em 640x480 é 560x400, causando distorção vertical (inferência).

## 3) Patch exato e pequeno

Substituir `house_render_frame()` por versão com ordenação de profundidade por Y (back-to-front), mantendo as APIs já existentes no arquivo:

```c
void house_render_frame(void)
{
    if (!s_initialized) return;

    GameState *gs = game_get_state();
    if (!gs) return;

    /* Clear house area with floor color */
    window_clear(window_rgb_to_rgb565(0xC0, 0xC0, 0xA0)); /* light beige floor */

    /* Draw rooms (floors) */
    int hx = HOUSE_MARGIN;
    int hy = HOUSE_MARGIN;
    int hw = window_get_width() - 2 * HOUSE_MARGIN;
    int hh = window_get_height() - 2 * HOUSE_MARGIN;

    for (int i = 0; g_rooms[i].w || g_rooms[i].h; ++i) {
        const RoomRect *r = &g_rooms[i];
        int rx = hx + r->x * hw / 560;
        int ry = hy + r->y * hh / 320;
        int rw = r->w * hw / 560;
        int rh = r->h * hh / 320;
        draw_rect_filled(rx, ry, rw, rh, r->color);
    }

    /* Draw walls (grid lines) */
    uint16_t wall_col = window_rgb_to_rgb565(0x60, 0x50, 0x40);
    for (int i = 0; g_rooms[i].w || g_rooms[i].h; ++i) {
        const RoomRect *r = &g_rooms[i];
        int rx = hx + r->x * hw / 560;
        int ry = hy + r->y * hh / 320;
        int rw = r->w * hw / 560;
        int rh = r->h * hh / 320;
        draw_rect_outline(rx, ry, rw, rh, wall_col);
    }

    /* Draw alive participants, back to front by game Y */
    if (gs->participant_count > 0) {
        int alive_indices[gs->participant_count];
        int alive_count = 0;

        for (int i = 0; i < gs->participant_count; ++i) {
            Participant *p = &gs->participants[i];
            if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;
            if (!game_is_participant_active(p->id)) continue;
            alive_indices[alive_count++] = i;
        }

        for (int i = 1; i < alive_count; ++i) {
            int key = alive_indices[i];
            int j = i - 1;
            while (j >= 0 && gs->participants[alive_indices[j]].y > gs->participants[key].y) {
                alive_indices[j + 1] = alive_indices[j];
                --j;
            }
            alive_indices[j + 1] = key;
        }

        for (int di = 0; di < alive_count; ++di) {
            Participant *p = &gs->participants[alive_indices[di]];

            int px = hx + (p->x * hw) / 1000;
            int py = hy + (p->y * hh) / 1000;

            if (px < hx) px = hx;
            if (px >= hx + hw) px = hx + hw - 1;
            if (py < hy) py = hy;
            if (py >= hy + hh) py = hy + hh - 1;

            uint16_t pcol = g_participant_colors[p->id % 16];
            int sprite_size = 10;
            draw_rect_filled(px - sprite_size / 2, py - sprite_size / 2, sprite_size, sprite_size, pcol);
            draw_rect_outline(px - sprite_size / 2, py - sprite_size / 2, sprite_size, sprite_size,
                              window_rgb_to_rgb565(0x00, 0x00, 0x00));

            draw_participant_name(px, py - sprite_size / 2, p->name, pcol);
        }
    }
}
```

## 4) Como testar headless

- Compilar com o comando informado:

```sh
gcc -DBBB_SDL_STUB src/*.c -lm -ldl
```

- Executar o binário gerado (`./a.out`, salvo se o projeto definir outro nome) e verificar que não há crash durante a inicialização/renderização (inferência).
- Como o stub SDL pode não abrir janela, validar por código de retorno, logs do projeto ou qualquer dump de framebuffer já existente no harness (inferência).
- Se houver testes de render no projeto, rodar o caso que chama `house_render_init()` e `house_render_frame()` com estado de participantes preenchido e confirmar ordenação visual por Y (inferência).