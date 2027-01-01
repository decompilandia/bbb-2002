# frente 25 - house-render-validacao (beam)

TAREFA: auditar house_render: sprite/indice invalido, participante fora dos slots, NULL.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| `house_render_init`/`update`/`frame`: loop `i < gs->participant_count` sem limite | `participant_count = 13` escreve fora de `facing/flipped/order/labels` | limitar a `GAME_MAX_PARTICIPANTS` |
| `dx,dy` não checados | `walk_direction` retorna NaN/inf; `(!dx && !dy)` não pega NaN | `if (!isfinite(dx) || !isfinite(dy)) continue;` |
| `artwork_actor_scaled(i % 12, ...)` mascara id inválido | participante fora de 0..11 reaproveita sprite de outro slot | guard `if (i < 0 \|\| i >= GAME_MAX_PARTICIPANTS) continue;` e chamar `artwork_actor_scaled(i, frame, ...)` |
| `p->name` NULL | `font_measure_text(NULL)` / `house_view_text(NULL)` | `const char *name = p->name; if (!name) continue;` |
| `house_objects_count` sem limite | `count = 40`, overflow de `props[32]` | `if (np < 0) np = 0; if (np > 32) np = 32; if (!house_objects) np = 0;` |
| sprite inválido | `house_objects[k].sprite = -1` | `if (house_objects[k].sprite < 0) continue;` |
| `shadow`: divisão por zero e pixel fora do framebuffer | `scale = 0`/NaN ou `px,py` fora de 0..639/0..479 | guard de scale, `rx,ry >= 1`, bounds check |
| `animation_time` corrompida | valor NaN persiste após fmod | `if (!isfinite(animation_time)) animation_time = 0.f;` |

Trechos prontos para colar:

```c
/* init */
for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++) {
    facing[i] = 8;
    flipped[i] = false;
}

/* update */
void house_render_update(float dt) {
    if (!isfinite(dt) || dt <= 0) return;
    if (!isfinite(animation_time)) animation_time = 0.f;
    animation_time = fmodf(animation_time + dt, 1024.f);
    GameState *gs = game_get_state();
    if (!gs) return;

    int count = gs->participant_count;
    if (count < 0) count = 0;
    if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;

    for (int i = 0; i < count; i++) {
        float dx, dy;
        walk_direction(i, &dx, &dy);
        if (!isfinite(dx) || !isfinite(dy)) continue;
        if (gs->participants[i].state != PARTICIPANT_STATE_WALKING || (!dx && !dy)) continue;
        facing[i] = (int)lroundf(atan2f(fabsf(dx), -dy) * 8.f / (float)M_PI);
        if (dx) flipped[i] = dx < 0;
    }
}

/* frame: contagem segura */
int count = gs->participant_count;
if (count < 0) count = 0;
if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;

int np = house_objects_count;
if (np < 0) np = 0;
if (np > 32) np = 32;
if (!house_objects) np = 0;

/* dentro do loop de participantes */
if (i < 0 || i >= GAME_MAX_PARTICIPANTS) continue;
...
artwork_actor_scaled(i, frame, sx, sy, flipped[i], scale);

/* props */
while (prop < np && house_objects[props[prop]].y <= p->y) {
    int k = props[prop++];
    if (house_objects[k].sprite < 0) continue;
    int sx, sy;
    house_view_project(house_objects[k].x, house_objects[k].y, &sx, &sy);
    artwork_prop(house_objects[k].sprite, sx, sy, scale);
}

/* labels */
const char *name = p->name;
if (!name) continue;
int w = font_measure_text(name) + 4;
...
house_view_text(name, x + 2, y + 2, selected ? 0xff6a : 0xffff);

/* shadow */
static void shadow(int x, int y, bool selected) {
    float scale = house_view_scale();
    if (!isfinite(scale) || scale <= 0.f) return;
    int rx = (int)ceilf(17.f * scale);
    int ry = (int)ceilf(5.f * scale);
    if (rx < 1) rx = 1;
    if (ry < 1) ry = 1;
    for (int yy = -ry; yy <= ry; yy++)
        for (int xx = -rx; xx <= rx; xx++) {
            float e = (float)(xx * xx) / (rx * rx) + (float)(yy * yy) / (ry * ry);
            if (e > 1) continue;
            int px = x + xx, py = y + yy;
            if (px < 0 || px >= 640 || py < 0 || py >= 480) continue;
            if (selected && e > .6f) window_set_pixel(px, py, 0xff6a);
            else {
                uint16_t c = window_get_pixel(px, py);
                window_set_pixel(px, py, (c >> 1) & 0x7bef);
            }
        }
}
```

Teste headless para `--selftest`:

```c
#include <math.h>

bool house_render_selftest(void) {
    if (!house_render_init()) return false;
    GameState *gs = game_get_state();
    if (!gs) return false;

    int saved_count = gs->participant_count;
    int saved_active = gs->active_participant_id;
    char *saved_name = (GAME_MAX_PARTICIPANTS > 0) ? gs->participants[0].name : NULL;
    int saved_prop_count = house_objects_count;
    int saved_sprite = 0;
    int has_sprite = 0;
    if (house_objects && saved_prop_count > 0) {
        saved_sprite = house_objects[0].sprite;
        has_sprite = 1;
    }

    int ok = 1;
    float t0 = animation_time;
    house_render_update(NAN);
    house_render_update(INFINITY);
    house_render_update(0.0f);
    house_render_update(-1.0f);
    if (!isfinite(animation_time) || animation_time != t0) ok = 0;

    gs->participant_count = GAME_MAX_PARTICIPANTS + 3;
    gs->active_participant_id = -999;
    if (GAME_MAX_PARTICIPANTS > 0) gs->participants[0].name = NULL;
    house_objects_count = 33;
    if (house_objects) house_objects[0].sprite = -1;

    house_render_frame(); /* passa se não houver crash/overflow */

    gs->participant_count = saved_count;
    gs->active_participant_id = saved_active;
    if (GAME_MAX_PARTICIPANTS > 0) gs->participants[0].name = saved_name;
    house_objects_count = saved_prop_count;
    if (house_objects && has_sprite) house_objects[0].sprite = saved_sprite;
    if (!isfinite(animation_time)) animation_time = 0.0f;

    return ok == 1;
}
```
