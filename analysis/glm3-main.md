Now I'll write a proper simple main.c that loads and displays the graph-0.png image:<tool_call>write_file<arg_key>path</arg_key><arg_value>src/main.c</arg_value><arg_key>content</arg_key><arg_value>/*
 * BBB 2002 SDL2 Port - Main Entry
 * Loads GRAPH section image and displays in 640x480 window
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include <SDL2/SDL.h>

/* Screen dimensions */
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

/* Global state */
static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture *g_texture = NULL;
static bool g_running = true;

/* GRAPH_RGB565 header format from analysis/sec-graph.md */
typedef struct {
    uint32_t version;       /* 0x00000001 */
    uint32_t width;         /* sprite width */
    uint32_t height;        /* sprite height */
    uint32_t data_size;     /* pixel data size */
    uint32_t total_size;    /* total section size */
    uint32_t block_w;       /* 32 - block width */
    uint32_t block_h;       /* 32 - block height */
    uint32_t depth;         /* color depth */
    uint32_t format;        /* format flag (15 = RGB565) */
    uint32_t flags;         /* additional flags */
} GraphHeader;

/*
 * Load RGB565 raw pixel data and convert to SDL texture
 * GRAPH section format: 16-bit RGB565 pixels
 */
static SDL_Texture *load_graph_rgb565(const char *path, int req_width, int req_height)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "Cannot open: %s\n", path);
        return NULL;
    }
    
    /* Read header */
    GraphHeader hdr;
    if (fread(&hdr, sizeof(hdr), 1, fp) != 1) {
        fprintf(stderr, "Failed to read header\n");
        fclose(fp);
        return NULL;
    }
    
    printf("GRAPH header: v=%u w=%u h=%u data=%u total=%u fmt=%u\n",
           hdr.version, hdr.width, hdr.height, hdr.data_size,
           hdr.total_size, hdr.format);
    
    /* Determine dimensions */
    int width = (hdr.width > 0) ? (int)hdr.width : req_width;
    int height = (hdr.height > 0) ? (int)hdr.height : req_height;
    
    /* Skip to pixel data if needed (after header + potential padding) */
    if (hdr.data_size > 0) {
        fseek(fp, sizeof(hdr) + (hdr.total_size - hdr.data_size), SEEK_SET);
    }
    
    /* Allocate pixel buffers */
    uint16_t *rgb565 = malloc(width * height * sizeof(uint16_t));
    uint32_t *rgba = malloc(width * height * sizeof(uint32_t));
    
    if (!rgb565 || !rgba) {
        fprintf(stderr, "Memory allocation failed\n");
        free(rgb565);
        free(rgba);
        fclose(fp);
        return NULL;
    }
    
    /* Read RGB565 pixels */
    size_t pixels_read = fread(rgb565, sizeof(uint16_t), width * height, fp);
    fclose(fp);
    
    if (pixels_read < (size_t)(width * height)) {
        fprintf(stderr, "Warning: only read %zu/%d pixels\n", pixels_read, width * height);
    }
    
    /* Convert RGB565 to RGBA8888 */
    for (int i = 0; i < width * height; i++) {
        uint16_t pixel = rgb565[i];
        /* Extract RGB565 components */
        uint8_t r = (pixel >> 11) & 0x1F;  /* 5 bits */
        uint8_t g = (pixel >> 5) & 0x3F;   /* 6 bits */
        uint8_t b = pixel & 0x1F;          /* 5 bits */
        /* Scale to 8-bit */
        r = (r << 3) | (r >> 2);
        g = (g << 2) | (g >> 4);
        b = (b << 3) | (b >> 2);
        /* Pack as RGBA */
        rgba[i] = (255 << 24) | (b << 16) | (g << 8) | r;
    }
    
    free(rgb565);
    
    /* Create SDL texture */
    SDL_Surface *surface = SDL_CreateRGBSurfaceFrom(
        rgba, width, height, 32, width * 4,
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
    );
    
    if (!surface) {
        fprintf(stderr, "SDL_CreateRGBSurfaceFrom failed: %s\n", SDL_GetError());
        free(rgba);
        return NULL;
    }
    
    SDL_Texture *texture = SDL_CreateTextureFromSurface(g_renderer, surface);
    SDL_FreeSurface(surface);
    free(rgba);
    
    if (!texture) {
        fprintf(stderr, "SDL_CreateTextureFromSurface failed: %s\n", SDL_GetError());
        return NULL;
    }
    
    printf("Loaded texture: %dx%d\n", width, height);
    return texture;
}

/*
 * Load PNG using SDL_image or raw file fallback
 */
static SDL_Texture *load_image(const char *path)
{
    SDL_Surface *surface = SDL_LoadBMP(path);
    if (!surface) {
        fprintf(stderr, "SDL_LoadBMP failed: %s (trying RGB565)\n", SDL_GetError());
        return load_graph_rgb565(path, SCREEN_WIDTH, SCREEN_HEIGHT);
    }
    
    SDL_Texture *texture = SDL_CreateTextureFromSurface(g_renderer, surface);
    SDL_FreeSurface(surface);
    
    return texture;
}

static bool init_sdl(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    
    g_window = SDL_CreateWindow(
        "BBB 2002 - SDL2 Port",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!g_window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }
    
    g_renderer = SDL_CreateRenderer(
        g_window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (!g_renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s (trying software)\n", SDL_GetError());
        g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_SOFTWARE);
        if (!g_renderer) {
            fprintf(stderr, "Software renderer also failed: %s\n", SDL_GetError());
            SDL_DestroyWindow(g_window);
            SDL_Quit();
            return false;
        }
    }
    
    printf("SDL2 initialized: %dx%d\n", SCREEN_WIDTH, SCREEN_HEIGHT);
    return true;
}

static void shutdown_sdl(void)
{
    if (g_texture) SDL_DestroyTexture(g_texture);
    if (g_renderer) SDL_DestroyRenderer(g_renderer);
    if (g_window) SDL_DestroyWindow(g_window);
    SDL_Quit();
}

static void handle_events(void)
{
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            g_running = false;
            break;
            
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                g_running = false;
            }
            break;
        }
    }
}

static void render(void)
{
    SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255);
    SDL_RenderClear(g_renderer);
    
    if (g_texture) {
        SDL_RenderCopy(g_renderer, g_texture, NULL, NULL);
    }
    
    SDL_RenderPresent(g_renderer);
}

int main(int argc, char *argv[])
{
    printf("BBB 2002 SDL2 Port\n");
    printf("================\n\n");
    
    if (!init_sdl()) {
        return 1;
    }
    
    /* Try loading GRAPH image */
    const char *image_path = "extracted/sprites/graph-0.png";
    if (argc > 1) {
        image_path = argv[1];
    }
    
    printf("Loading image: %s\n", image_path);
    g_texture = load_image(image_path);
    
    if (!g_texture) {
        fprintf(stderr, "Failed to load image, showing black screen\n");
    }
    
    /* Main event loop */
    printf("Running... Press ESC or close window to exit.\n");
    while (g_running) {
        handle_events();
        render();
    }
    
    shutdown_sdl();
    printf("Clean shutdown.\n");
    return 0;
}
</arg_value></tool_call><tool_call>exec<arg_key>cmd</arg_key><arg_value>gcc -fsyntax-only -I/usr/include/SDL2 src/main.c 2>&1 || gcc -fsyntax-only -I/usr/include src/main.c 2>&1</arg_value></tool_call>