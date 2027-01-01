# frente 25 - house-view-validacao (beam)

TAREFA: auditar house_view: camera fora do mapa, zoom invalido, NULL.

---

| Bug | Cenário | Correção mínima |
|---|---|---|
| `map_w/map_h` ficam stale | `init` falha ou `shutdown` deixa dimensões antigas; `prepare` usa lixo com `house==NULL` | resetar `map_w=map_h=0` em `invalid` e `shutdown` |
| câmera fora do mapa | mapa menor que viewport faz `map_w-640/scale < 0`, clamp final vira negativo | `max_x=max(0,map_w-640/scale)` e igual para Y |
| zoom inválido | `scale` não finito/<=0 chega em divisões e `lroundf` | validar `map>0`, recalcular `scale`, fallback `.85f`; guards em `background/project/unproject` |
| id fora dos 12 slots | `participant_count` corrompido permite índice >=12 | exigir `0 < count <= 12` e `id < count`, além de `participants != NULL` |
| overflow de coordenada | `p->x*4` com int extremo | calcular em `float` |
| NULL | `project/unproject/text` recebem ponteiros NULL | retornar sem dereferenciar |
| índice de buffer | `x/y` extremos em `house_view_floor` | usar `x < map_w/4`, `y < map_h/4` |

```c
/* src/house_view.h: adicionar */
bool house_view_selftest(void);

/* src/house_view.c: trechos corrigidos */
void house_view_shutdown(void) {
    free(house); house = NULL;
    map_w = map_h = 0;
    camera_x = camera_y = 0.f;
    scale = .85f;
    overview = false;
}

/* em house_view_init, antes de done: */
invalid:
    free(house); house = NULL;
    map_w = map_h = 0;

void house_view_prepare(void) {
    if (!house || map_w <= 0 || map_h <= 0) return;
    if (!isfinite(scale) || scale <= 0.f) scale = .85f;

    GameState *g = game_get_state();
    if (overview) {
        scale = fminf(640.f / (float)map_w, 330.f / (float)map_h);
        if (!isfinite(scale) || scale <= 0.f) scale = .85f;
        camera_x = ((float)map_w - 640.f / scale) * .5f;
        camera_y = 0.f;
    } else {
        scale = .85f;
        if (g && g->participants &&
            g->participant_count > 0 && g->participant_count <= 12 &&
            g->active_participant_id >= 0 &&
            g->active_participant_id < g->participant_count) {
            Participant *p = &g->participants[g->active_participant_id];
            camera_x = (float)p->x * 4.f - 320.f / scale;
            camera_y = (float)p->y * 4.f - 195.f / scale;
        }
    }

    float max_x = (float)map_w - 640.f / scale;
    if (max_x < 0.f) max_x = 0.f;
    camera_x = fmaxf(0.f, fminf(camera_x, max_x));

    float max_y = (float)map_h - 330.f / scale;
    if (max_y < 0.f) max_y = 0.f;
    camera_y = fmaxf(0.f, fminf(camera_y, max_y));
}

void house_view_background(void) {
    if (!house || !isfinite(scale) || scale <= 0.f) return;
    /* restante inalterado */
}

void house_view_project(int x, int y, int *sx, int *sy) {
    if (!sx || !sy) return;
    if (!isfinite(scale) || scale <= 0.f) { *sx = 0; *sy = HOUSE_SCENE_TOP; return; }
    *sx = (int)lroundf((x * 4 - camera_x) * scale);
    *sy = HOUSE_SCENE_TOP + (int)lroundf((y * 4 - camera_y) * scale);
}

bool house_view_floor(int x, int y) {
    return house && x >= 0 && x < map_w / 4 &&
           y >= 0 && y < map_h / 4 &&
           house[(y * 4) * map_w + x * 4] != 0;
}

bool house_view_unproject(int sx, int sy, int *x, int *y) {
    if (!x || !y) return false;
    if (!isfinite(scale) || scale <= 0.f) return false;
    if (sy < HOUSE_SCENE_TOP || sy >= HOUSE_SCENE_BOTTOM) return false;
    *x = (int)lroundf((camera_x + sx / scale) / 4.f);
    *y = (int)lroundf((camera_y + (sy - HOUSE_SCENE_TOP) / scale) / 4.f);
    return house_view_floor(*x, *y);
}

void house_view_text(const char *text, int x, int y, uint16_t color) {
    if (!text) return;
    font_draw_text(text, x - 1, y, 0x0000, 1);
    font_draw_text(text, x + 1, y, 0x0000, 1);
    font_draw_text(text, x, y - 1, 0x0000, 1);
    font_draw_text(text, x, y + 1, 0x0000, 1);
    font_draw_text(text, x, y, color, 1);
}

float house_view_scale(void) {
    return (isfinite(scale) && scale > 0.f) ? scale : .85f;
}

bool house_view_selftest(void) {
#ifdef BBB_SDL_STUB
    if (!house_view_init()) return false;

    int sx = 0, sy = 0, x = 0, y = 0;
    house_view_project(0, 0, NULL, &sy);
    house_view_project(0, 0, &sx, NULL);
    (void)house_view_unproject(0, HOUSE_SCENE_TOP, NULL, &y);
    (void)house_view_unproject(0, HOUSE_SCENE_TOP, &x, NULL);
    house_view_text(NULL, 0, 0, 0);

    house_view_follow();
    house_view_prepare();
    house_view_toggle();
    house_view_prepare();
    {
        float s = house_view_scale();
        if (!isfinite(s) || s <= 0.f) { house_view_shutdown(); return false; }
        float mx = (float)map_w - 640.f / s;
        float my = (float)map_h - 330.f / s;
        if (mx < 0.f) mx = 0.f;
        if (my < 0.f) my = 0.f;
        if (camera_x < 0.f || camera_x > mx + 1e-3f ||
            camera_y < 0.f || camera_y > my + 1e-3f) {
            house_view_shutdown(); return false;
        }
    }

    house_view_follow();
    house_view_prepare();
    {
        float s = house_view_scale();
        if (!isfinite(s) || s <= 0.f) { house_view_shutdown(); return false; }
        float mx = (float)map_w - 640.f / s;
        float my = (float)map_h - 330.f / s;
        if (mx < 0.f) mx = 0.f;
        if (my < 0.f) my = 0.f;
        if (camera_x < 0.f || camera_x > mx + 1e-3f ||
            camera_y < 0.f || camera_y > my + 1e-3f) {
            house_view_shutdown(); return false;
        }
    }

    GameState *g = game_get_state();
    if (g) {
        int saved_id = g->active_participant_id;
        int saved_count = g->participant_count;
        g->active_participant_id = 1000;
        g->participant_count = 1000;
        house_view_follow();
        house_view_prepare();
        float s = house_view_scale();
        float mx = (float)map_w - 640.f / s;
        float my = (float)map_h - 330.f / s;
        if (mx < 0.f) mx = 0.f;
        if (my < 0.f) my = 0.f;
        int ok = isfinite(s) && s > 0.f &&
                 camera_x >= 0.f && camera_x <= mx + 1e-3f &&
                 camera_y >= 0.f && camera_y <= my + 1e-3f;
        g->active_participant_id = saved_id;
        g->participant_count = saved_count;
        if (!ok) { house_view_shutdown(); return false; }
    }

    house_view_shutdown();
    house_view_prepare();
    if (!house_view_init()) return false;
    return true;
#else
    return true;
#endif
}
```
