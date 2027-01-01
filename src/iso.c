/*
 * BBB 2002 Isometric Tile Renderer Implementation
 * Renders isometric terrain and house sprites to PPM
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "iso.h"

/* Default palette for terrain tiles (RGB) */
static const uint8_t terrain_colors[TILE_COUNT][3] = {
    [TILE_GRASS] = { 34, 139, 34 },   /* Forest green */
    [TILE_DIRT]  = {139,  90,  43 },  /* Saddle brown */
    [TILE_WATER] = { 30, 144, 255 }, /* Dodger blue */
    [TILE_SAND]  = {244, 214, 164 }   /* Khaki */
};

/* House sprite placeholder (will be composited from graph sprites) */
typedef struct {
    uint8_t *pixels;
    int width;
    int height;
} IsoSprite;

static struct {
    bool initialized;
    IsoSprite house_sprite;
    char error_msg[256];
} iso_state = {0};

/* Forward declarations */
static bool load_house_sprite(void);
static void free_house_sprite(void);
void screen_to_iso(int sx, int sy, int *ix, int *iy); /* clique->tile (uso futuro) */
static void iso_to_screen(int ix, int iy, int *sx, int *sy);
static void draw_tile(uint8_t *pixels, int img_w, int img_h,
                      int tile_x, int tile_y, IsoTileType type);
static void draw_sprite(uint8_t *pixels, int img_w, int img_h,
                        int screen_x, int screen_y, const IsoSprite *sprite);
static bool write_ppm(const char *path, uint8_t *pixels, int w, int h);

bool iso_init(void)
{
    if (iso_state.initialized) {
        return true;
    }
    
    memset(&iso_state, 0, sizeof(iso_state));
    
    if (!load_house_sprite()) {
        return false;
    }
    
    iso_state.initialized = true;
    return true;
}

void iso_shutdown(void)
{
    if (!iso_state.initialized) {
        return;
    }
    
    free_house_sprite();
    memset(&iso_state, 0, sizeof(iso_state));
}

bool load_house_sprite(void)
{
    /* Create simple house sprite procedurally
     * In full implementation would load from extracted/sprites/ */
    int w = 64;
    int h = 48;
    
    iso_state.house_sprite.pixels = calloc(w * h * 3, 1);
    if (!iso_state.house_sprite.pixels) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Failed to allocate house sprite");
        return false;
    }
    
    iso_state.house_sprite.width = w;
    iso_state.house_sprite.height = h;
    
    /* Draw simple house shape */
    uint8_t *p = iso_state.house_sprite.pixels;
    
    /* House body (brown) */
    for (int y = 24; y < h; y++) {
        for (int x = 8; x < w - 8; x++) {
            int idx = (y * w + x) * 3;
            p[idx + 0] = 139;  /* R */
            p[idx + 1] = 69;   /* G */
            p[idx + 2] = 19;   /* B */
        }
    }
    
    /* Roof (red) - triangular */
    for (int y = 0; y < 24; y++) {
        int x_start = 32 - y;
        int x_end = 32 + y;
        if (x_start < 0) x_start = 0;
        if (x_end > w) x_end = w;
        for (int x = x_start; x < x_end; x++) {
            int idx = (y * w + x) * 3;
            p[idx + 0] = 178;  /* R */
            p[idx + 1] = 34;   /* G */
            p[idx + 2] = 34;   /* B */
        }
    }
    
    /* Door (dark brown) */
    for (int y = 32; y < h; y++) {
        for (int x = 26; x < 38; x++) {
            int idx = (y * w + x) * 3;
            p[idx + 0] = 80;
            p[idx + 1] = 40;
            p[idx + 2] = 20;
        }
    }
    
    return true;
}

void free_house_sprite(void)
{
    free(iso_state.house_sprite.pixels);
    iso_state.house_sprite.pixels = NULL;
}

void iso_to_screen(int ix, int iy, int *sx, int *sy)
{
    if (!sx || !sy) return;
    /* Convert isometric tile coordinates to screen coordinates */
    *sx = (ix - iy) * (ISO_TILE_WIDTH / 2);
    *sy = (ix + iy) * (ISO_TILE_HEIGHT / 2);
}

void screen_to_iso(int sx, int sy, int *ix, int *iy)
{
    /* Convert screen coordinates to isometric tile coordinates */
    if (!ix || !iy) return;
    float half_w = ISO_TILE_WIDTH / 2.0f;
    float half_h = ISO_TILE_HEIGHT / 2.0f;
    
    *ix = (int)floor((sx / half_w + sy / half_h) / 2.0f);
    *iy = (int)floor((sy / half_h - sx / half_w) / 2.0f);
}

void draw_tile(uint8_t *pixels, int img_w, int img_h,
               int tile_x, int tile_y, IsoTileType type)
{
    /* Draw diamond-shaped isometric tile */
    int base_x, base_y;
    iso_to_screen(tile_x, tile_y, &base_x, &base_y);
    
    /* Offset to center of image */
    int offset_x = img_w / 2;
    int offset_y = img_h / 4;
    base_x += offset_x;
    base_y += offset_y;
    
    const uint8_t *color = terrain_colors[type];
    
    /* Draw diamond shape */
    int half_w = ISO_TILE_WIDTH / 2;
    int half_h = ISO_TILE_HEIGHT / 2;
    
    for (int dy = -half_h; dy <= half_h; dy++) {
        int abs_dy = abs(dy);
        int x_span = half_w - (abs_dy * half_w / half_h);
        
        for (int dx = -x_span; dx <= x_span; dx++) {
            int px = base_x + dx;
            int py = base_y + dy;
            
            if (px >= 0 && px < img_w && py >= 0 && py < img_h) {
                int idx = (py * img_w + px) * 3;
                pixels[idx + 0] = color[0];
                pixels[idx + 1] = color[1];
                pixels[idx + 2] = color[2];
            }
        }
    }
}

void draw_sprite(uint8_t *pixels, int img_w, int img_h,
                 int screen_x, int screen_y, const IsoSprite *sprite)
{
    if (!sprite || !sprite->pixels) return;
    
    /* Draw sprite at screen position (bottom-center aligned) */
    int start_x = screen_x - sprite->width / 2;
    int start_y = screen_y - sprite->height;
    
    for (int y = 0; y < sprite->height; y++) {
        for (int x = 0; x < sprite->width; x++) {
            int px = start_x + x;
            int py = start_y + y;
            
            if (px >= 0 && px < img_w && py >= 0 && py < img_h) {
                int src_idx = (y * sprite->width + x) * 3;
                int dst_idx = (py * img_w + px) * 3;
                
                /* Skip magenta (transparent) */
                if (sprite->pixels[src_idx] == 255 &&
                    sprite->pixels[src_idx + 1] == 0 &&
                    sprite->pixels[src_idx + 2] == 255) {
                    continue;
                }
                
                pixels[dst_idx + 0] = sprite->pixels[src_idx + 0];
                pixels[dst_idx + 1] = sprite->pixels[src_idx + 1];
                pixels[dst_idx + 2] = sprite->pixels[src_idx + 2];
            }
        }
    }
}

bool write_ppm(const char *path, uint8_t *pixels, int w, int h)
{
    FILE *f = fopen(path, "wb");
    if (!f) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Failed to open %s for writing", path);
        return false;
    }
    
    /* Write PPM header (P6 binary format) */
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    
    /* Write pixel data */
    size_t written = fwrite(pixels, 3, w * h, f);
    fclose(f);
    
    if (written != (size_t)(w * h)) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Failed to write pixel data to %s", path);
        return false;
    }
    
    return true;
}

bool iso_render_to_ppm(const char *path, int map_width, int map_height,
                       const uint8_t *tiles, int house_x, int house_y)
{
    if (!iso_state.initialized) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Iso renderer not initialized");
        return false;
    }
    
    if (!path || !tiles || map_width <= 0 || map_height <= 0) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Invalid parameters");
        return false;
    }
    
    /* Calculate output image size */
    int img_w = (map_width + map_height) * (ISO_TILE_WIDTH / 2) + ISO_TILE_WIDTH;
    int img_h = (map_width + map_height) * (ISO_TILE_HEIGHT / 2) + 
               (house_x >= 0 ? ISO_TILE_HEIGHT : 0);
    
    /* Allocate pixel buffer (RGB) */
    uint8_t *pixels = calloc(img_w * img_h * 3, 1);
    if (!pixels) {
        snprintf(iso_state.error_msg, sizeof(iso_state.error_msg),
                 "Failed to allocate image buffer");
        return false;
    }
    
    /* Fill with background color (light blue sky) */
    for (int i = 0; i < img_w * img_h; i++) {
        pixels[i * 3 + 0] = 135; /* R */
        pixels[i * 3 + 1] = 206; /* G */
        pixels[i * 3 + 2] = 235; /* B */
    }
    
    /* Draw tiles back-to-front for proper overlap */
    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            int tile_idx = y * map_width + x;
            IsoTileType type = tiles[tile_idx] < TILE_COUNT ? 
                              (IsoTileType)tiles[tile_idx] : TILE_GRASS;
            draw_tile(pixels, img_w, img_h, tile_idx % map_width, 
                     tile_idx / map_width, type);
        }
    }
    
    /* Draw house sprite if specified */
    if (house_x >= 0 && house_y >= 0 && 
        house_x < map_width && house_y < map_height) {
        int screen_x, screen_y;
        iso_to_screen(house_x, house_y, &screen_x, &screen_y);
        screen_x += img_w / 2;
        screen_y += img_h / 4 + ISO_TILE_HEIGHT / 2;
        
        draw_sprite(pixels, img_w, img_h, screen_x, screen_y, 
                   &iso_state.house_sprite);
    }
    
    /* Write to file */
    bool result = write_ppm(path, pixels, img_w, img_h);
    free(pixels);
    
    return result;
}

bool iso_render_test_scene(const char *path)
{
    /* Create 8x8 test map with grass and a house */
    int map_w = 8;
    int map_h = 8;
    uint8_t tiles[64];
    
    /* Fill with grass */
    for (int i = 0; i < 64; i++) {
        tiles[i] = TILE_GRASS;
    }
    
    /* Add some variety */
    tiles[2 * map_w + 2] = TILE_DIRT;
    tiles[2 * map_w + 3] = TILE_DIRT;
    tiles[3 * map_w + 2] = TILE_DIRT;
    tiles[5 * map_w + 5] = TILE_WATER;
    tiles[5 * map_w + 6] = TILE_WATER;
    tiles[6 * map_w + 5] = TILE_WATER;
    
    /* Render with house at position (4, 3) */
    return iso_render_to_ppm(path, map_w, map_h, tiles, 4, 3);
}

const char *iso_get_error(void)
{
    return iso_state.error_msg;
}
