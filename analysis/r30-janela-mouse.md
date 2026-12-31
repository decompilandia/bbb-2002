# Relatório: Janela SDL Real para BBB 2002

## 1. Lacunas Reais rumo a Jogável

| Área | Estado Atual | Lacuna Crítica |
|------|--------------|----------------|
| **Janela SDL** | Apenas framebuffer RAM + PPM dump | **Sem `window_present()` que blita para SDL_Texture/SDL_Renderer**, sem loop de eventos, sem resize, sem fechar limpo |
| **Casa** | `graph.c` carrega GRAPH, `window_blit*` desenha no buffer | Falta *scene graph* (cômodos, portas, hotspots), câmera, Z-order |
| **Participantes** | Estruturas em `entity.h`/`participant.h` (inferência) | Sem IA, sem pathfinding, sem animação, sem estado (fome/higiene/social) |
| **Paredão** | Inexistente | Sem votação, sem contagem, sem eliminação, sem UI |
| **Áudio** | `audio.h` stub | Sem mixer, sem streaming OGG/MP3, sem SFX posicional |
| **Save** | Inexistente | Sem serialização de estado (participantes, casa, tempo, RNG) |

**Maior lacuna travante:** **Janela SDL real** — sem ela não há *present* contínuo, input (clique → hotspot/ordem), resize, nem encerramento limpo. O stub PPM só serve para testes *headless*.

---

## 2. PATCH DE CÓDIGO C — `src/window.c`

> **Objetivo:** Adicionar backend SDL2 opcional (`HAVE_SDL2`), manter stub PPM intacto (`BBB_SDL_STUB`), compilar com `gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl` (rc=0).  
> **Includes necessários no topo do arquivo:** `#include <SDL2/SDL.h>` (guardado por `#ifdef HAVE_SDL2`).  
> **Alterações mínimas, contexto exato, pronto para colar.**

### 2.1 Includes e macros de compilação (substitua o bloco de includes atual)

```c
/*
 * BBB 2002 Software Framebuffer Window Implementation
 * 640x480 RGB565 buffer, blit GRAPH images, present to PPM / SDL2
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "window.h"

#ifdef HAVE_SDL2
#include <SDL2/SDL.h>
#endif
```

### 2.2 Estrutura `WindowContext` expandida (substitua a declaração estática atual)

```c
static WindowContext g_window = {
    .width          = WINDOW_WIDTH,
    .height         = WINDOW_HEIGHT,
    .initialized    = false,
    .framebuffer    = NULL,
#ifdef HAVE_SDL2
    .sdl_window     = NULL,
    .sdl_renderer   = NULL,
    .sdl_texture    = NULL,
    .sdl_initialized = false,
    .should_quit    = false,
    .resize_pending = false,
    .new_width      = WINDOW_WIDTH,
    .new_height     = WINDOW_HEIGHT,
#endif
};
```

> **Nota:** `window.h` **precisa** declarar os novos campos no `WindowContext` (veja §2.8). Marquei como *(inferência)* os nomes dos campos; ajuste se o header já tiver outros.

### 2.3 `window_init()` — inicialização SDL opcional (substitua a função inteira)

```c
bool window_init(void)
{
    if (g_window.initialized) {
        return true;
    }

    memset(&g_window, 0, sizeof(g_window));

    g_window.width  = WINDOW_WIDTH;
    g_window.height = WINDOW_HEIGHT;

    /* Allocate RGB565 framebuffer */
    size_t fb_size = (size_t)g_window.width * g_window.height * sizeof(uint16_t);
    g_window.framebuffer = (uint16_t *)malloc(fb_size);

    if (!g_window.framebuffer) {
        fprintf(stderr, "[WINDOW] Failed to allocate framebuffer (%zu bytes)\n", fb_size);
        return false;
    }

    memset(g_window.framebuffer, 0, fb_size);

#ifdef HAVE_SDL2
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "[WINDOW] SDL_Init failed: %s\n", SDL_GetError());
    } else {
        g_window.sdl_window = SDL_CreateWindow(
            "BBB 2002",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            g_window.width, g_window.height,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
        );
        if (!g_window.sdl_window) {
            fprintf(stderr, "[WINDOW] SDL_CreateWindow failed: %s\n", SDL_GetError());
        } else {
            g_window.sdl_renderer = SDL_CreateRenderer(
                g_window.sdl_window, -1,
                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
            );
            if (!g_window.sdl_renderer) {
                fprintf(stderr, "[WINDOW] SDL_CreateRenderer failed: %s\n", SDL_GetError());
            } else {
                g_window.sdl_texture = SDL_CreateTexture(
                    g_window.sdl_renderer,
                    SDL_PIXELFORMAT_RGB565,
                    SDL_TEXTUREACCESS_STREAMING,
                    g_window.width, g_window.height
                );
                if (!g_window.sdl_texture) {
                    fprintf(stderr, "[WINDOW] SDL_CreateTexture failed: %s\n", SDL_GetError());
                } else {
                    g_window.sdl_initialized = true;
                    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
                }
            }
        }
    }
    if (!g_window.sdl_initialized) {
        /* Fallback gracioso: destrói o que criou e segue no modo PPM */
        if (g_window.sdl_texture)   { SDL_DestroyTexture(g_window.sdl_texture);   g_window.sdl_texture = NULL; }
        if (g_window.sdl_renderer)  { SDL_DestroyRenderer(g_window.sdl_renderer);  g_window.sdl_renderer = NULL; }
        if (g_window.sdl_window)    { SDL_DestroyWindow(g_window.sdl_window);     g_window.sdl_window = NULL; }
        SDL_Quit();
        fprintf(stderr, "[WINDOW] SDL backend unavailable, falling back to PPM stub\n");
    }
#endif

    g_window.initialized = true;

    fprintf(stderr, "[WINDOW] Initialized %dx%d RGB565 framebuffer (%zu KB)%s\n",
            g_window.width, g_window.height, fb_size / 1024,
#ifdef HAVE_SDL2
            g_window.sdl_initialized ? " + SDL2" : " (PPM only)"
#else
            " (PPM only)"
#endif
    );

    return true;
}
```

### 2.4 `window_shutdown()` — limpeza SDL (substitua a função inteira)

```c
void window_shutdown(void)
{
#ifdef HAVE_SDL2
    if (g_window.sdl_texture) {
        SDL_DestroyTexture(g_window.sdl_texture);
        g_window.sdl_texture = NULL;
    }
    if (g_window.sdl_renderer) {
        SDL_DestroyRenderer(g_window.sdl_renderer);
        g_window.sdl_renderer = NULL;
    }
    if (g_window.sdl_window) {
        SDL_DestroyWindow(g_window.sdl_window);
        g_window.sdl_window = NULL;
    }
    if (g_window.sdl_initialized) {
        SDL_Quit();
        g_window.sdl_initialized = false;
    }
#endif

    if (g_window.framebuffer) {
        free(g_window.framebuffer);
        g_window.framebuffer = NULL;
    }

    memset(&g_window, 0, sizeof(g_window));
}
```

### 2.5 Nova função: `window_present()` — blit framebuffer → SDL_Texture + `SDL_RenderPresent` (insira **após** `window_present_ppm_binary`)

```c
/* Present framebuffer to SDL window (no-op if SDL not initialized) */
bool window_present(void)
{
    if (!g_window.initialized || !g_window.framebuffer) {
        return false;
    }

#ifdef HAVE_SDL2
    if (g_window.sdl_initialized) {
        /* Handle pending resize */
        if (g_window.resize_pending) {
            SDL_DestroyTexture(g_window.sdl_texture);
            g_window.sdl_texture = SDL_CreateTexture(
                g_window.sdl_renderer,
                SDL_PIXELFORMAT_RGB565,
                SDL_TEXTUREACCESS_STREAMING,
                g_window.new_width, g_window.new_height
            );
            if (g_window.sdl_texture) {
                g_window.width  = g_window.new_width;
                g_window.height = g_window.new_height;
                /* Reallocate framebuffer */
                size_t fb_size = (size_t)g_window.width * g_window.height * sizeof(uint16_t);
                uint16_t *new_fb = (uint16_t *)realloc(g_window.framebuffer, fb_size);
                if (new_fb) {
                    g_window.framebuffer = new_fb;
                    /* Clear new area */
                    memset(g_window.framebuffer, 0, fb_size);
                }
            }
            g_window.resize_pending = false;
        }

        /* Upload RGB565 buffer to texture */
        if (g_window.sdl_texture) {
            void *pixels;
            int pitch;
            if (SDL_LockTexture(g_window.sdl_texture, NULL, &pixels, &pitch) == 0) {
                /* pitch may differ from width*2; copy row by row */
                uint16_t *dst = (uint16_t *)pixels;
                for (int y = 0; y < g_window.height; y++) {
                    memcpy(&dst[y * (pitch / 2)],
                           &g_window.framebuffer[y * g_window.width],
                           g_window.width * sizeof(uint16_t));
                }
                SDL_UnlockTexture(g_window.sdl_texture);
            }

            SDL_RenderClear(g_window.sdl_renderer);
            SDL_RenderCopy(g_window.sdl_renderer, g_window.sdl_texture, NULL, NULL);
            SDL_RenderPresent(g_window.sdl_renderer);
        }
        return true;
    }
#endif

    /* Stub: no SDL backend, present is a no-op (caller may call window_present_ppm*) */
    return false;
}
```

### 2.6 Nova função: `window_poll_events()` — mouse clique → hotspot/ordem, resize, fechar (insira **após** `window_present`)

```c
/* Poll SDL events; returns false if quit requested */
bool window_poll_events(int *out_mouse_x, int *out_mouse_y, bool *out_left_click)
{
    if (out_mouse_x)  *out_mouse_x  = -1;
    if (out_mouse_y)  *out_mouse_y  = -1;
    if (out_left_click) *out_left_click = false;

#ifdef HAVE_SDL2
    if (!g_window.sdl_initialized) {
        return !g_window.should_quit;
    }

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
            case SDL_QUIT:
                g_window.should_quit = true;
                break;

            case SDL_WINDOWEVENT:
                if (ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                    ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    g_window.resize_pending = true;
                    g_window.new_width  = ev.window.data1;
                    g_window.new_height = ev.window.data2;
                }
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    if (out_mouse_x)  *out_mouse_x  = ev.button.x;
                    if (out_mouse_y)  *out_mouse_y  = ev.button.y;
                    if (out_left_click) *out_left_click = true;
                }
                break;

            case SDL_KEYDOWN:
                if (ev.key.keysym.sym == SDLK_ESCAPE) {
                    g_window.should_quit = true;
                }
                break;

            default:
                break;
        }
    }
#endif

    return !g_window.should_quit;
}
```

### 2.7 Helper: `window_should_quit()` (insira **após** `window_poll_events`)

```c
bool window_should_quit(void)
{
    return g_window.should_quit;
}
```

### 2.8 Atualização obrigatória em `window.h` (patch separado — **inclua no mesmo commit**)

```diff
--- a/include/window.h
+++ b/include/window.h
@@ -10,6 +10,18 @@
 #define WINDOW_HEIGHT 480
 #endif
 
+#ifdef HAVE_SDL2
+#include <SDL2/SDL.h>
+#endif
+
 typedef struct WindowContext {
     int width;
     int height;
     bool initialized;
     uint16_t *framebuffer;
+#ifdef HAVE_SDL2
+    SDL_Window   *sdl_window;
+    SDL_Renderer *sdl_renderer;
+    SDL_Texture  *sdl_texture;
+    bool sdl_initialized;
+    bool should_quit;
+    bool resize_pending;
+    int new_width;
+    int new_height;
+#endif
 } WindowContext;
 
 /* Color conversion */
@@ -30,6 +42,12 @@ void window_blit_rect(uint16_t *pixels, int src_w, int src_h,
                       int src_x, int src_y, int src_rect_w, int src_rect_h,
                       int dst_x, int dst_y);
 
+/* Present framebuffer to SDL window (no-op if SDL not available) */
+bool window_present(void);
+
+/* Poll events; fills mouse coords + left click if provided */
+bool window_poll_events(int *out_mouse_x, int *out_mouse_y, bool *out_left_click);
+
+bool window_should_quit(void);
+
 /* Write PPM (P3 ASCII format) */
 bool window_present_ppm(const char *path);
 
```

> **Compile guard:** O `HAVE_SDL2` deve ser definido pelo sistema de build (CMake/Make) quando SDL2 for encontrado. O stub `BBB_SDL_STUB` **não** define `HAVE_SDL2`; logo o código SDL é excluído e o build headless passa.

---

## 3. Verificação Headless (sem display)

```bash
# 1. Compilação pura stub (sem SDL2)
gcc -DBBB_SDL_STUB -Iinclude src/*.c -o /tmp/bbb -lm -ldl
# rc=0 esperado

# 2. Execução headless — gera frame.ppm a cada frame
/tmp/bbb --headless --frames 10 --output /tmp/frame_%04d.ppm
# Verifica: 10 arquivos PPM válidos (P6, 640x480, 255)

# 3. Teste de resize simulado (injeta evento via SDL se backend ativo)
#    No modo stub, window_present() retorna false e não crasha.

# 4. Valgrind (opcional)
valgrind --leak-check=full --error-exitcode=1 /tmp/bbb --headless --frames 1
# rc=0 = sem vazamentos no init/shutdown
```

**Critérios de aceite:**
- `gcc -DBBB_SDL_STUB …` compila **sem warnings** (`-Wall -Wextra`).
- Binário roda **sem X11/Wayland** (ex.: `DISPLAY=`).
- `window_present()` retorna `false` no stub, `true` com SDL.
- `window_poll_events()` não segfaulta no stub (retorna `true`).
- Resize dinâmico realoca framebuffer e recria textura SDL sem leak.

---

## 4. Próximos Passos (fora do escopo deste patch)

1. **Hotspot system** — `graph.c` exporta retângulos clicáveis; `window_poll_events` entrega `(x,y,click)` → `game.c` mapeia para `ParticipantOrder`.
2. **Game loop** — `while (window_poll_events(...)) { update(); render(); window_present(); }`.
3. **Áudio** — `audio.c` com `SDL_mixer` ou `miniaudio` (mesmo guard `HAVE_SDL2`).
4. **Save/Load** — serialização binária versionada (`save_v1.bin`).

---

**Patch pronto para aplicar:** copie os blocos §2.1–§2.7 para `src/window.c` e o diff §2.8 para `include/window.h`. Rode a verificação headless acima; se passar, a maior lacuna está fechada.