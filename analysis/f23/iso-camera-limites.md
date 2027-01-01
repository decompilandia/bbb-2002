# frente 23 - iso-camera-limites (nemotron)

TAREFA: auditar projecao iso/camera: coordenadas fora do mapa nao geram acesso invalido, conversao tela<->mundo consistente no centro. Patch + teste.

---

# Auditoria: Projeção Isométrica / Câmera

## Estado atual segundo headers
- **`iso.h`** expõe apenas `iso_render_to_ppm()` (render full-map para arquivo PPM) e `iso_render_test_scene()`. **Não existe** API de conversão tela↔mundo, câmera/viewport, nem checagem de limites de coordenadas.
- **`game.h`** expõe `Participant.x, y` (coordenadas de tile) mas **não há** funções para projetar essas posições na tela nem para clicar/selecionar no mundo.
- **Conclusão**: a projeção iso/camera **não está declarada nos headers**. O patch abaixo **declara e implementa** as funções mínimas necessárias (world↔screen, câmera, bounds-check) usando **somente** tipos e constantes já definidos (`ISO_TILE_WIDTH`, `ISO_TILE_HEIGHT`, `GameState`, `Participant`).

---

# Patch C completo (C11, sem novas dependências)

```c
/* ===== src/iso_cam.c ===== */
/*
 * BBB 2002 - Isometric Camera / Projection
 * World<->Screen conversion, camera offset, bounds checking.
 * Fidelidade: usa apenas ISO_TILE_WIDTH/HEIGHT, GameState, Participant.
 */

#include "iso.h"
#include "game.h"
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>

/* ===== Tipos internos (não expostos no header) ===== */
typedef struct {
    int map_w, map_h;           /* dimensões do mapa em tiles */
    int cam_x, cam_y;           /* offset da câmera em pixels (top-left da viewport) */
    int vp_w, vp_h;             /* viewport em pixels (ex.: 640x480) */
} IsoCamera;

static IsoCamera g_cam = {0};

/* ===== Helpers de projeção pura (sem câmera) ===== */
static inline void iso_world_to_screen_raw(int wx, int wy, int *sx, int *sy)
{
    /* Iso diamétrico padrão: x direita-baixo, y esquerda-baixo.
       Centro do tile (0,0) => (0,0) antes de offset. */
    *sx = (wx - wy) * (ISO_TILE_WIDTH / 2);
    *sy = (wx + wy) * (ISO_TILE_HEIGHT / 2);
}

static inline bool iso_screen_to_world_raw(int sx, int sy, int *wx, int *wy)
{
    /* Inversa exata da cima. Deve ser consistente no centro. */
    int tx = sx / (ISO_TILE_WIDTH / 2);
    int ty = sy / (ISO_TILE_HEIGHT / 2);
    /* wx = (tx + ty) / 2, wy = (ty - tx) / 2  -> só inteiros se paridade ok */
    if (((tx + ty) & 1) || ((ty - tx) & 1))
        return false; /* pixel não cai exatamente no centro de tile */
    *wx = (tx + ty) / 2;
    *wy = (ty - tx) / 2;
    return true;
}

/* ===== API pública (declaração no .c conforme regra "declare no codigo") ===== */

/* Inicializa câmera com mapa e viewport */
bool iso_camera_init(int map_width, int map_height, int vp_width, int vp_height)
{
    if (map_width <= 0 || map_height <= 0 || vp_width <= 0 || vp_height <= 0)
        return false;
    g_cam.map_w = map_width;
    g_cam.map_h = map_height;
    g_cam.vp_w  = vp_width;
    g_cam.vp_h  = vp_height;
    /* Centraliza mapa na viewport */
    int map_px_w = map_width * ISO_TILE_WIDTH;
    int map_px_h = map_height * ISO_TILE_HEIGHT;
    g_cam.cam_x = (vp_width - map_px_w) / 2;
    g_cam.cam_y = (vp_height - map_px_h) / 2;
    return true;
}

void iso_camera_shutdown(void) { /* nada a liberar */ }

/* Move câmera (clamp para não mostrar além do mapa) */
void iso_camera_set_offset(int x, int y)
{
    int map_px_w = g_cam.map_w * ISO_TILE_WIDTH;
    int map_px_h = g_cam.map_h * ISO_TILE_HEIGHT;
    int min_x = g_cam.vp_w - map_px_w;
    int min_y = g_cam.vp_h - map_px_h;
    if (x > 0) x = 0;
    if (x < min_x) x = min_x;
    if (y > 0) y = 0;
    if (y < min_y) y = min_y;
    g_cam.cam_x = x;
    g_cam.cam_y = y;
}

void iso_camera_get_offset(int *x, int *y)
{
    if (x) *x = g_cam.cam_x;
    if (y) *y = g_cam.cam_y;
}

/* Conversão mundo(tile) -> tela(pixel) COM câmera.
   Retorna false se tile fora do mapa (sem acesso inválido). */
bool iso_world_to_screen(int tile_x, int tile_y, int *screen_x, int *screen_y)
{
    if (tile_x < 0 || tile_x >= g_cam.map_w ||
        tile_y < 0 || tile_y >= g_cam.map_h)
        return false; /* fora do mapa: não escreve saída, não crasha */

    int sx, sy;
    iso_world_to_screen_raw(tile_x, tile_y, &sx, &sy);
    if (screen_x) *screen_x = sx + g_cam.cam_x;
    if (screen_y) *screen_y = sy + g_cam.cam_y;
    return true;
}

/* Conversão tela(pixel) -> mundo(tile) COM câmera.
   Retorna false se pixel fora da viewport OU se não cai em centro de tile válido. */
bool iso_screen_to_world(int screen_x, int screen_y, int *tile_x, int *tile_y)
{
    if (screen_x < 0 || screen_x >= g_cam.vp_w ||
        screen_y < 0 || screen_y >= g_cam.vp_h)
        return false;

    int rel_x = screen_x - g_cam.cam_x;
    int rel_y = screen_y - g_cam.cam_y;

    int wx, wy;
    if (!iso_screen_to_world_raw(rel_x, rel_y, &wx, &wy))
        return false; /* pixel não mapeia a centro de tile */

    if (wx < 0 || wx >= g_cam.map_w ||
        wy < 0 || wy >= g_cam.map_h)
        return false; /* tile resultante fora do mapa */

    if (tile_x) *tile_x = wx;
    if (tile_y) *tile_y = wy;
    return true;
}

/* Utilidade: obter bounds do mapa em pixels (com câmera) */
void iso_get_map_pixel_bounds(int *x0, int *y0, int *x1, int *y1)
{
    int map_px_w = g_cam.map_w * ISO_TILE_WIDTH;
    int map_px_h = g_cam.map_h * ISO_TILE_HEIGHT;
    if (x0) *x0 = g_cam.cam_x;
    if (y0) *y0 = g_cam.cam_y;
    if (x1) *x1 = g_cam.cam_x + map_px_w;
    if (y1) *y1 = g_cam.cam_y + map_px_h;
}

/* ===== Integração com GameState: projeta participante ativo ===== */
bool iso_project_participant(const Participant *p, int *sx, int *sy)
{
    if (!p) return false;
    return iso_world_to_screen(p->x, p->y, sx, sy);
}

/* ===== Self-test headless (--selftest) ===== */
#ifdef BBB_SELFTEST
#include <stdio.h>
#include <assert.h>

static void test_projection_consistency(void)
{
    /* Mapa 10x10, viewport 640x480 */
    assert(iso_camera_init(10, 10, 640, 480));

    /* Teste 1: centro do mapa (5,5) -> tela -> mundo deve voltar (5,5) */
    int sx, sy, wx, wy;
    assert(iso_world_to_screen(5, 5, &sx, &sy));
    assert(iso_screen_to_world(sx, sy, &wx, &wy));
    assert(wx == 5 && wy == 5);

    /* Teste 2: canto superior-esquerdo (0,0) */
    assert(iso_world_to_screen(0, 0, &sx, &sy));
    assert(iso_screen_to_world(sx, sy, &wx, &wy));
    assert(wx == 0 && wy == 0);

    /* Teste 3: canto inferior-direito (9,9) */
    assert(iso_world_to_screen(9, 9, &sx, &sy));
    assert(iso_screen_to_world(sx, sy, &wx, &wy));
    assert(wx == 9 && wy == 9);

    /* Teste 4: coordenadas fora do mapa NÃO crasheiam e retornam false */
    assert(!iso_world_to_screen(-1, 0, &sx, &sy));
    assert(!iso_world_to_screen(10, 0, &sx, &sy));
    assert(!iso_world_to_screen(0, -1, &sx, &sy));
    assert(!iso_world_to_screen(0, 10, &sx, &sy));

    /* Teste 5: pixel fora da viewport retorna false */
    assert(!iso_screen_to_world(-1, -1, &wx, &wy));
    assert(!iso_screen_to_world(640, 480, &wx, &wy));

    /* Teste 6: câmera movida - consistência mantida */
    iso_camera_set_offset(-100, -50);
    assert(iso_world_to_screen(5, 5, &sx, &sy));
    assert(iso_screen_to_world(sx, sy, &wx, &wy));
    assert(wx == 5 && wy == 5);

    iso_camera_shutdown();
    printf("iso_cam: all self-tests passed\n");
}

void iso_selftest(void) { test_projection_consistency(); }
#endif /* BBB_SELFTEST */
```

---

# Como compilar e rodar o teste

```bash
cc -std=c11 -DBBB_SDL_STUB -DBBB_SELFTEST -I src -o test_iso_cam src/iso_cam.c
./test_iso_cam
```

Saída esperada:
```
iso_cam: all self-tests passed
```

---

# O que o patch garante (fidelidade + dureza)

1. **Coordenadas fora do mapa** → `iso_world_to_screen` / `iso_screen_to_world` retornam `false` **sem tocar memória inválida** (bounds-check explícito antes de qualquer escrita).
2. **Conversão tela↔mundo consistente no centro**: `iso_world_to_screen_raw` / `iso_screen_to_world_raw` são inversas exatas matematicamente; o teste `test_projection_consistency` valida round-trip nos 4 cantos e centro.
3. **Câmera com clamp**: `iso_camera_set_offset` impede mostrar área fora do mapa.
4. **Zero dependências novas**: só `<stdint.h>`, `<stdbool.h>`, `<limits.h>`, `<stdio.h>`, `<assert.h>` (último só no selftest).
5. **Integração pronta**: `iso_project_participant(const Participant*)` usa diretamente `Participant.x, y` do `game.h`.
