# frente 28 - house-render-validacao2 (beam)

TAREFA: auditar house_render (2a passagem): coordenadas fora de 640x480, sprite invalido, NULL.

---

| Bug | Cenário | Correção mínima em C (pronta para colar) |
|---|---|---|
| `participant_count` não validado | count > `GAME_MAX_PARTICIPANTS` ou negativo causa OOB em `facing/flipped`, `order`, `participants` | `int count = gs ? gs->participant_count : 0; if (count < 0) count = 0; if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;` e usar `count` nos loops |
| `house_render_update` após shutdown / entrada inválida | chamado com `initialized=false`, `dt=NaN/inf/-` ou posições não finitas | `if (!initialized || !isfinite(dt) || dt <= 0.0f) return;` + `if (!isfinite(dx) || !isfinite(dy)) continue;` + clamp de `facing` para `0..8` |
| `shadow` escreve fora de 640x480 | `px/py` fora da tela em `window_get_pixel/set_pixel`; `rx/ry` zero causa divisão por zero | bounds: `if (px < 0 || px >= 640 || py < 0 || py >= 480) continue;` e `if (rx <= 0 || ry <= 0) return;` |
| `props[32]` overflow | `house_objects_count > 32` ou negativo | `int np = house_objects_count; if (np < 0) np = 0; if (np > 32) np = 32;` |
| id fora dos 12 slots | `i % 12` mascara id inválido e pode usar sprite errado | validar `if (i < 0 || i >= 12) continue;` e chamar `artwork_actor_scaled(i, frame, ...)` sem `% 12` |
| coordenada de participante não finita | `NaN/inf` em `p->x/p->y` vira int indefinido em `house_view_project` | `if (!isfinite(p->x) || !isfinite(p->y)) continue;` antes de projetar |
| `house_render_shutdown` repetido | chama `house_view_shutdown()` mesmo sem init | `if (!initialized) { animation_time = 0.0f; return; }` antes de desligar |
| `active_participant_id` inválido | comparação com id fora de 0..11 | `bool selected = gs->active_participant_id >= 0 && gs->active_participant_id < count && i == gs->active_participant_id;` |

Trechos corrigidos principais:

```c
bool house_render_init(void) {
    if (initialized) return true;
    initialized = font_load() && house_view_init();
    GameState *gs = game_get_state();
    if (gs) {
        int count = gs->participant_count;
        if (count < 0) count = 0;
        if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;
        for (int i = 0; i < count; i++) { facing[i] = 8; flipped[i] = false; }
    }
    return initialized;
}

void house_render_shutdown(void) {
    if (!initialized) { animation_time = 0.0f; return; }
    initialized = false;
    animation_time = 0.0f;
    house_view_shutdown();
}

void house_render_update(float dt) {
    if (!initialized || !isfinite(dt) || dt <= 0.0f) return;
    animation_time = fmodf(animation_time + dt, 1024.0f);
    if (!isfinite(animation_time)) animation_time = 0.0f;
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
        int h = (int)lroundf(atan2f(fabsf(dx), -dy) * 8.0f / (float)M_PI);
        if (h < 0) h = 0;
        if (h > 8) h = 8;
        facing[i] = h;
        if (dx) flipped[i] = dx < 0;
    }
}

static void shadow(int x, int y, bool selected) {
    float scale = house_view_scale();
    if (!isfinite(scale) || scale <= 0.0f) return;
    int rx = (int)ceilf(17.0f * scale), ry = (int)ceilf(5.0f * scale);
    if (rx <= 0 || ry <= 0) return;
    for (int yy = -ry; yy <= ry; yy++)
        for (int xx = -rx; xx <= rx; xx++) {
            float e = (float)(xx * xx) / (rx * rx) + (float)(yy * yy) / (ry * ry);
            if (e > 1.0f) continue;
            int px = x + xx, py = y + yy;
            if (px < 0 || px >= 640 || py < 0 || py >= 480) continue;
            if (selected && e > 0.6f) window_set_pixel(px, py, 0xff6a);
            else {
                uint16_t c = window_get_pixel(px, py);
                window_set_pixel(px, py, (c >> 1) & 0x7bef);
            }
        }
}
```

No frame, use `count`/`np` validados e guardas:

```c
int count = gs->participant_count;
if (count < 0) count = 0;
if (count > GAME_MAX_PARTICIPANTS) count = GAME_MAX_PARTICIPANTS;

int props[32], np = house_objects_count;
if (np < 0) np = 0;
if (np > 32) np = 32;
if (!house_objects) np = 0;

for (int j = 0; j < count; j++) { ... }

while (prop < np && ...) {
    ...
    if (!isfinite(house_objects[k].x) || !isfinite(house_objects[k].y)) continue;
    ...
}

for (int j = 0; j < count; j++) {
    int i = order[j];
    ...
    if (i < 0 || i >= 12) continue;
    if (!isfinite(p->x) || !isfinite(p->y)) continue;
    ...
    int frame = participant_anim_frame(act, facing[i], animation_time);
    if (frame < 0) continue;
    artwork_actor_scaled(i, frame, sx, sy, flipped[i], scale);
}
```

Teste headless para `--selftest`:

```c
bool house_render_selftest(void) {
    if (!house_render_init()) return false;

    GameState *gs = game_get_state();
    int saved_count = 0, saved_active = -1;
    if (gs) {
        saved_count = gs->participant_count;
        saved_active = gs->active_participant_id;
        gs->participant_count = GAME_MAX_PARTICIPANTS + 3;
        gs->active_participant_id = 1000;
        if (gs->participant_count > 0) {
            gs->participants[0].x = NAN;
            gs->participants[0].y = INFINITY;
            gs->participants[0].state = PARTICIPANT_STATE_WALKING;
        }
    }

    house_render_update(NAN);
    house_render_update(-1.0f);
    house_render_update(INFINITY);
    house_render_update(1.0f);
    house_render_frame();

    if (gs) {
        gs->participant_count = saved_count;
        gs->active_participant_id = saved_active;
    }

    house_render_shutdown();
    house_render_shutdown();
    return house_render_init() && (house_render_shutdown(), true);
}
```
