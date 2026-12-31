/*
 * BBB 2002 Isometric Tile Renderer Header
 * Renders isometric terrain and house sprites to PPM
 */

#ifndef BBB_ISO_H
#define BBB_ISO_H

#include <stdint.h>
#include <stdbool.h>

/* Isometric tile dimensions */
#define ISO_TILE_WIDTH  64
#define ISO_TILE_HEIGHT 32

/* Tile types */
typedef enum {
    TILE_GRASS = 0,
    TILE_DIRT  = 1,
    TILE_WATER = 2,
    TILE_SAND  = 3,
    TILE_COUNT = 4
} IsoTileType;

/* Initialize isometric renderer */
bool iso_init(void);

/* Shutdown isometric renderer */
void iso_shutdown(void);

/* Render isometric grid to PPM file
 * Parameters:
 *   path: output PPM file path
 *   map_width: number of tiles across
 *   map_height: number of tiles down
 *   tiles: array of tile types (map_width * map_height)
 *   house_x, house_y: house position in tile coordinates (-1 for no house)
 * Returns: true on success
 */
bool iso_render_to_ppm(const char *path, int map_width, int map_height,
                       const uint8_t *tiles, int house_x, int house_y);

/* Render test scene with default terrain and house */
bool iso_render_test_scene(const char *path);

/* Get last render error string */
const char *iso_get_error(void);

#endif /* BBB_ISO_H */
