/*
 * BBB 2002 PPM Frame Renderer Header
 * Write simple PPM image files for headless testing
 */

#ifndef BBB_PPM_RENDER_H
#define BBB_PPM_RENDER_H

#include <stdint.h>
#include <stdbool.h>

/* Render a test PPM file with given dimensions
 * Returns: true on success, false on failure
 * Path: output file path
 * width, height: image dimensions
 */
bool ppm_render_frame(const char *path, int width, int height);

/* Get the size of the last rendered frame in bytes */
uint32_t ppm_get_last_size(void);

/* Get the path of the last rendered frame */
const char *ppm_get_last_path(void);

#endif /* BBB_PPM_RENDER_H */
