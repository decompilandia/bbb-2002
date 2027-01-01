/*
 * BBB 2002 SDL Dynamic Window Implementation
 * Headless default, --window flag enables SDL2
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <dlfcn.h>

#include "sdl_dyn.h"

/* Exact SDL2 SDL_AudioSpec ABI, kept separate from the optional video headers. */
typedef struct {
    int freq;
    uint16_t format;
    uint8_t channels, silence;
    uint16_t samples, padding;
    uint32_t size;
    void (*callback)(void *, uint8_t *, int);
    void *userdata;
} DynAudioSpec;

static struct {
    void *library;
    uint32_t device;
    bool subsystem;
    int (*init)(uint32_t);
    void (*quit)(uint32_t);
    uint32_t (*open)(const char *, int, const DynAudioSpec *, DynAudioSpec *, int);
    void (*close)(uint32_t);
    void (*pause)(uint32_t, int);
    void (*lock)(uint32_t);
    void (*unlock)(uint32_t);
    const char *(*error)(void);
} g_audio;
static char audio_error[256];

const char *sdl_dyn_audio_error(void) { return audio_error; }

void sdl_dyn_audio_close(void)
{
    /* CloseAudioDevice waits for the callback before its banks can be freed. */
    if (g_audio.device) g_audio.close(g_audio.device);
    if (g_audio.subsystem) g_audio.quit(0x10);
    if (g_audio.library) dlclose(g_audio.library);
    memset(&g_audio, 0, sizeof g_audio);
}

bool sdl_dyn_audio_open(void (*callback)(void *, uint8_t *, int), void *userdata)
{
    if (g_audio.device) return true;
    audio_error[0] = '\0';
    if (!callback) {
        snprintf(audio_error, sizeof audio_error, "callback de audio ausente");
        return false;
    }
    g_audio.library = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_LOCAL);
    if (!g_audio.library)
        g_audio.library = dlopen("libSDL2.so", RTLD_NOW | RTLD_LOCAL);
    if (!g_audio.library) {
        snprintf(audio_error, sizeof audio_error, "SDL2 runtime indisponivel");
        return false;
    }
#define AUDIO_SYM(field, name) do { \
    *(void **)(&g_audio.field) = dlsym(g_audio.library, name); \
    if (!g_audio.field) { \
        snprintf(audio_error, sizeof audio_error, "SDL2: simbolo ausente %s", name); \
        goto fail; \
    } \
} while (0)
    AUDIO_SYM(init, "SDL_InitSubSystem");
    AUDIO_SYM(quit, "SDL_QuitSubSystem");
    AUDIO_SYM(open, "SDL_OpenAudioDevice");
    AUDIO_SYM(close, "SDL_CloseAudioDevice");
    AUDIO_SYM(pause, "SDL_PauseAudioDevice");
    AUDIO_SYM(lock, "SDL_LockAudioDevice");
    AUDIO_SYM(unlock, "SDL_UnlockAudioDevice");
    AUDIO_SYM(error, "SDL_GetError");
#undef AUDIO_SYM
    if (g_audio.init(0x10) != 0) goto sdl_fail;
    g_audio.subsystem = true;
    DynAudioSpec spec = {0};
    spec.freq = 22050; spec.format = 0x8010; /* AUDIO_S16LSB */
    spec.channels = 1; spec.samples = 1024;
    spec.callback = callback; spec.userdata = userdata;
    g_audio.device = g_audio.open(NULL, 0, &spec, NULL, 0);
    if (!g_audio.device) goto sdl_fail;
    return true; /* SDL opens paused; caller publishes its banks first. */
sdl_fail:
    snprintf(audio_error, sizeof audio_error, "%s", g_audio.error());
fail:
    sdl_dyn_audio_close();
    return false;
}

void sdl_dyn_audio_lock(void)
{
    if (g_audio.device) g_audio.lock(g_audio.device);
}

void sdl_dyn_audio_unlock(void)
{
    if (g_audio.device) g_audio.unlock(g_audio.device);
}

void sdl_dyn_audio_pause(bool paused)
{
    if (g_audio.device) g_audio.pause(g_audio.device, paused ? 1 : 0);
}

#ifdef BBB_SDL_STUB
/* Headless stub mode: no SDL2 available */
#define SDL_DYN_HEADLESS_ONLY 1
#else
/* Try to use SDL2 if available */
#define SDL_DYN_HEADLESS_ONLY 0
#include <SDL2/SDL.h>
#endif

/* Context */
static struct {
    bool initialized;
    bool window_mode;
    uint16_t *framebuffer;  /* RGB565 back buffer (640x480) */
    int width;
    int height;
    
#if !SDL_DYN_HEADLESS_ONLY
    SDL_Window *sdl_window;
    SDL_Renderer *sdl_renderer;
    SDL_Texture *sdl_texture;  /* RGB565 texture for framebuffer */
#endif
} g_dyn = {0};

/* Color conversion: RGB888 to RGB565 */
uint16_t sdl_dyn_rgb_to_rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

/* Color conversion: RGB565 to RGB888 */
void sdl_dyn_rgb565_to_rgb(uint16_t pixel, uint8_t *r, uint8_t *g, uint8_t *b)
{
    if (!r || !g || !b) return;
    *r = (pixel >> 11) & 0x1F;
    *g = (pixel >> 5) & 0x3F;
    *b = pixel & 0x1F;
    
    /* Scale to 8-bit */
    *r = (*r << 3) | (*r >> 2);
    *g = (*g << 2) | (*g >> 4);
    *b = (*b << 3) | (*b >> 2);
}

bool sdl_dyn_init(bool window_mode)
{
    size_t fb_size;
    
    if (g_dyn.initialized) {
        return true;
    }
    
    memset(&g_dyn, 0, sizeof(g_dyn));
    
    g_dyn.width = SDL_DYN_WIDTH;
    g_dyn.height = SDL_DYN_HEIGHT;
    g_dyn.window_mode = window_mode;
    
    /* Allocate RGB565 framebuffer */
    fb_size = (size_t)g_dyn.width * g_dyn.height * sizeof(uint16_t);
    g_dyn.framebuffer = (uint16_t *)malloc(fb_size);
    if (!g_dyn.framebuffer) {
        fprintf(stderr, "[SDL_DYN] Failed to allocate framebuffer (%zu bytes)\n", fb_size);
        return false;
    }
    memset(g_dyn.framebuffer, 0, fb_size);
    
    /* Headless mode: just use software framebuffer */
    if (!window_mode || SDL_DYN_HEADLESS_ONLY) {
        fprintf(stderr, "[SDL_DYN] Initialized headless mode (%dx%d RGB565, %zu KB)\n",
                g_dyn.width, g_dyn.height, fb_size / 1024);
        g_dyn.initialized = true;
        return true;
    }
    
#if !SDL_DYN_HEADLESS_ONLY
    /* Window mode: initialize SDL2 */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "[SDL_DYN] SDL_Init failed: %s\n", SDL_GetError());
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    g_dyn.sdl_window = SDL_CreateWindow("BBB 2002",
                                         SDL_WINDOWPOS_CENTERED,
                                         SDL_WINDOWPOS_CENTERED,
                                         g_dyn.width, g_dyn.height,
                                         SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!g_dyn.sdl_window) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    g_dyn.sdl_renderer = SDL_CreateRenderer(g_dyn.sdl_window, -1,
                                              SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_dyn.sdl_renderer) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_dyn.sdl_window);
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    /* Create RGB565 texture (streaming for software framebuffer) */
    g_dyn.sdl_texture = SDL_CreateTexture(g_dyn.sdl_renderer,
                                            SDL_PIXELFORMAT_RGB565,
                                            SDL_TEXTUREACCESS_STREAMING,
                                            g_dyn.width, g_dyn.height);
    if (!g_dyn.sdl_texture) {
        fprintf(stderr, "[SDL_DYN] SDL_CreateTexture failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(g_dyn.sdl_renderer);
        SDL_DestroyWindow(g_dyn.sdl_window);
        SDL_Quit();
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
        return false;
    }
    
    fprintf(stderr, "[SDL_DYN] Initialized window mode (%dx%d RGB565, %zu KB)\n",
            g_dyn.width, g_dyn.height, fb_size / 1024);
    g_dyn.initialized = true;
    return true;
#else
    return false;
#endif
}

void sdl_dyn_shutdown(void)
{
    if (!g_dyn.initialized) {
        return;
    }
    
#if !SDL_DYN_HEADLESS_ONLY
    if (g_dyn.sdl_texture) {
        SDL_DestroyTexture(g_dyn.sdl_texture);
        g_dyn.sdl_texture = NULL;
    }
    if (g_dyn.sdl_renderer) {
        SDL_DestroyRenderer(g_dyn.sdl_renderer);
        g_dyn.sdl_renderer = NULL;
    }
    if (g_dyn.sdl_window) {
        SDL_DestroyWindow(g_dyn.sdl_window);
        g_dyn.sdl_window = NULL;
    }
    if (g_dyn.window_mode) {
        SDL_Quit();
    }
#endif
    
    if (g_dyn.framebuffer) {
        free(g_dyn.framebuffer);
        g_dyn.framebuffer = NULL;
    }
    
    memset(&g_dyn, 0, sizeof(g_dyn));
}

bool sdl_dyn_is_window_mode(void)
{
    return g_dyn.window_mode && !SDL_DYN_HEADLESS_ONLY;
}

bool sdl_dyn_process_events(void)
{
#if !SDL_DYN_HEADLESS_ONLY
    SDL_Event event;
    
    if (!g_dyn.window_mode) {
        /* Headless: no events to process */
        return true;
    }
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            return false;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                return false;
            }
            break;
        }
    }
#else
    (void)0;  /* Headless-stub mode: no events */
#endif
    
    return true;
}

uint16_t *sdl_dyn_get_framebuffer(void)
{
    if (!g_dyn.initialized) return NULL;
    return g_dyn.framebuffer;
}

int sdl_dyn_get_width(void)
{
    return g_dyn.width;
}

int sdl_dyn_get_height(void)
{
    return g_dyn.height;
}

void sdl_dyn_present(void)
{
#if !SDL_DYN_HEADLESS_ONLY
    if (!g_dyn.window_mode || !g_dyn.sdl_renderer || !g_dyn.sdl_texture) {
        /* Headless: no-op */
        return;
    }
    
    /* Upload framebuffer to texture */
    SDL_UpdateTexture(g_dyn.sdl_texture, NULL, 
                       g_dyn.framebuffer, 
                       g_dyn.width * sizeof(uint16_t));
    
    /* Render */
    SDL_RenderClear(g_dyn.sdl_renderer);
    SDL_RenderCopy(g_dyn.sdl_renderer, g_dyn.sdl_texture, NULL, NULL);
    SDL_RenderPresent(g_dyn.sdl_renderer);
#endif
}

bool sdl_dyn_save_ppm(const char *path)
{
    FILE *fp;
    int x, y;
    uint16_t pixel;
    uint8_t r, g, b;
    
    if (!g_dyn.initialized || !g_dyn.framebuffer || !path) {
        return false;
    }
    
    fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "[SDL_DYN] Failed to open %s for writing\n", path);
        return false;
    }
    
    /* Write PPM header (P6 binary) */
    fprintf(fp, "P6\n%d %d\n255\n", g_dyn.width, g_dyn.height);
    
    /* Write pixels (RGB565 to RGB888) */
    for (y = 0; y < g_dyn.height; y++) {
        for (x = 0; x < g_dyn.width; x++) {
            pixel = g_dyn.framebuffer[y * g_dyn.width + x];
            sdl_dyn_rgb565_to_rgb(pixel, &r, &g, &b);
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    
    fclose(fp);
    
    fprintf(stderr, "[SDL_DYN] Wrote %s (%dx%d)\n", path, g_dyn.width, g_dyn.height);
    return true;
}

void sdl_dyn_set_title(const char *title)
{
#if !SDL_DYN_HEADLESS_ONLY
    if (g_dyn.sdl_window && title) {
        SDL_SetWindowTitle(g_dyn.sdl_window, title);
    }
#else
    (void)title;
#endif
}

void sdl_dyn_clear(uint16_t rgb565_color)
{
    int i;
    
    if (!g_dyn.initialized || !g_dyn.framebuffer) {
        return;
    }
    
    for (i = 0; i < g_dyn.width * g_dyn.height; i++) {
        g_dyn.framebuffer[i] = rgb565_color;
    }
}
