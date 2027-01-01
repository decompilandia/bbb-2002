# frente 28 - house-view-validacao2 (beam)

TAREFA: auditar house_view (2a passagem): camera fora dos limites, zoom invalido, NaN, NULL.

---

| Bug | Cenário | Correção mínima (C) |
|---|---|---|
| `house_view_prepare` divide por zero / gera NaN com `house==NULL` | chamada pós-shutdown ou antes de init; `map_w==0` | `if (!house || map_w <= 0 || map_h <= 0) { scale=.85f; camera_x=camera_y=0; return; }` |
| Câmera da visão geral fora dos limites | mapa menor que viewport ou escala limitada pela altura | clamp `camera_x/camera_y` em `[0, map_w-640/scale]` e `[0, map_h-330/scale]` |
| `scale` inválida usada em divisões | `scale <= 0`, NaN ou inf | `static void house_view_fix_scale(void){ if(!isfinite(scale)||scale<=0) scale=.85f; }` |
| `house_view_project/unproject` dereferenciam ponteiros NULL | `sx/sy/x/y == NULL` | `if (!sx || !sy) return;` e `if (!x || !y) return false;` |
| `house_view_unproject` escreve saída antes de validar piso | entrada inválida corrompe estado do chamador | calcular em temporários; escrever só se `house_view_floor(tx,ty)` |
| `house_view_floor` overflow de `x*4`/`y*4` | índice fora do buffer por entrada grande | `if (x < 0 || y < 0 || x >= map_w/4 || y >= map_h/4) return false;` |
| `house_view_background` cast de não-finito para `int` | `camera_x/scale` inválidos | checar `isfinite(wx_f/wy_f)` antes de `floorf`/cast |
| `house_view_text` não trata `text == NULL` | chamada inválida | `if (!text) return;` |
| `init` inválido / `shutdown` não limpam estado | reinit ou uso pós-shutdown | resetar `map_w/map_h`, câmera, `scale`, `overview` |

```c
static void house_view_fix_scale(void) {
    if (!isfinite(scale) || scale <= 0.0f) scale = .85f;
}

void house_view_shutdown(void) {
    free(house); house = NULL;
    map_w = map_h = 0;
    camera_x = camera_y = 0.0f;
    scale = .85f;
    overview = false;
}

void house_view_prepare(void) {
    GameState *g = game_get_state();
    if (!house || map_w <= 0 || map_h <= 0) {
        scale = .85f; camera_x = camera_y = 0.0f; return;
    }
    house_view_fix_scale();
    if (overview) {
        scale = fminf(640.f / map_w, 330.f / map_h);
        house_view_fix_scale();
        camera_x = ((float)map_w - 640.f / scale) * 0.5f;
        camera_y = 0.0f;
    } else {
        scale = .85f;
        if (g && g->active_participant_id >= 0 && g->active_participant_id < g->participant_count) {
            Participant *p = &g->participants[g->active_participant_id];
            camera_x = (float)p->x * 4.0f - 320.f / scale;
            camera_y = (float)p->y * 4.0f - 195.f / scale;
        }
    }
    float max_x = (float)map_w - 640.f / scale;
    float max_y = (float)map_h - 330.f / scale;
    if (max_x < 0.0f) max_x = 0.0f;
    if (max_y < 0.0f) max_y = 0.0f;
    if (!isfinite(camera_x)) camera_x = 0.0f;
    if (!isfinite(camera_y)) camera_y = 0.0f;
    camera_x = fmaxf(0.0f, fminf(camera_x, max_x));
    camera_y = fmaxf(0.0f, fminf(camera_y, max_y));
}

void house_view_background(void) {
    if (!house || map_w <= 0 || map_h <= 0) return;
    house_view_fix_scale();
    for (int y = HOUSE_SCENE_TOP; y < HOUSE_SCENE_BOTTOM; y++)
        for (int x = 0; x < 640; x++) {
            float wx_f = camera_x + (float)x / scale;
            float wy_f = camera_y + (float)(y - HOUSE_SCENE_TOP) / scale;
            uint16_t c = 0;
            if (isfinite(wx_f) && isfinite(wy_f)) {
                int wx = (int)floorf(wx_f);
                int wy = (int)floorf(wy_f);
                if (wx >= 0 && wx < map_w && wy >= 0 && wy < map_h)
                    c = house[(size_t)wy * map_w + wx];
            }
            window_set_pixel(x, y, c ? c : 0x0864);
        }
}

void house_view_project(int x, int y, int *sx, int *sy) {
    if (!sx || !sy) return;
    if (!house) { *sx = *sy = 0; return; }
    house_view_fix_scale();
    float px = (float)x * 4.0f - camera_x;
    float py = (float)y * 4.0f - camera_y;
    if (!isfinite(px) || !isfinite(py) || !isfinite(scale)) { *sx = *sy = 0; return; }
    *sx = (int)lroundf(px * scale);
    *sy = HOUSE_SCENE_TOP + (int)lroundf(py * scale);
}

bool house_view_floor(int x, int y) {
    if (!house || map_w <= 0 || map_h <= 0) return false;
    if (x < 0 || y < 0 || x >= map_w / 4 || y >= map_h / 4) return false;
    return house[(size_t)(y * 4) * map_w + (size_t)(x * 4)] != 0;
}

bool house_view_unproject(int sx, int sy, int *x, int *y) {
    if (!x || !y) return false;
    if (!house || map_w <= 0 || map_h <= 0) return false;
    if (sy < HOUSE_SCENE_TOP || sy >= HOUSE_SCENE_BOTTOM) return false;
    house_view_fix_scale();
    float wx = (camera_x + (float)sx / scale) / 4.0f;
    float wy = (camera_y + (float)(sy - HOUSE_SCENE_TOP) / scale) / 4.0f;
    if (!isfinite(wx) || !isfinite(wy)) return false;
    int tx = (int)lroundf(wx);
    int ty = (int)lroundf(wy);
    if (!house_view_floor(tx, ty)) return false;
    *x = tx; *y = ty;
    return true;
}

void house_view_text(const char *text, int x, int y, uint16_t color) {
    if (!text) return;
    font_draw_text(text, x - 1, y, 0x0000, 1);
    font_draw_text(text, x + 1, y, 0x0000, 1);
    font_draw_text(text, x, y - 1, 0x0000, 1);
    font_draw_text(text, x, y + 1, 0x0000, 1);
    font_draw_text(text, x, y, color, 1);
}

/* em house_view_init, caminho invalid: */
invalid:
    free(house); house = NULL;
    map_w = map_h = 0;
    camera_x = camera_y = 0.0f;
    scale = .85f;
    overview = false;
```

```c
#include "house_view.h"
#include <limits.h>
#include <math.h>
#include <stdbool.h>

bool house_view_run_selftest(void) {
    bool ok = true;

    house_view_shutdown();
    house_view_shutdown();
    if (house_view_scale() != .85f || house_view_overview()) ok = false;

    int sx = 123, sy = 456, x = 77, y = 88;
    house_view_project(1, 2, NULL, &sy);
    house_view_project(1, 2, &sx, NULL);
    if (sx != 123 || sy != 456) ok = false;

    if (house_view_unproject(0, HOUSE_SCENE_TOP, NULL, &y)) ok = false;
    if (house_view_unproject(0, HOUSE_SCENE_TOP, &x, NULL)) ok = false;
    if (x != 77 || y != 88) ok = false;
    if (house_view_unproject(0, HOUSE_SCENE_TOP - 1, &x, &y)) ok = false;
    if (house_view_unproject(0, HOUSE_SCENE_BOTTOM, &x, &y)) ok = false;
    if (house_view_floor(INT_MAX, INT_MAX)) ok = false;
    house_view_text(NULL, 0, 0, 0);

    house_view_toggle();
    house_view_prepare();
    house_view_background();
    house_view_follow();
    if (house_view_overview()) ok = false;
    if (!isfinite(house_view_scale()) || house_view_scale() <= 0.0f) ok = false;

    (void)house_view_init();
    (void)house_view_init();
    house_view_shutdown();
    return ok;
}
```
