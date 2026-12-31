# BBB 2002 PPM Render Fix Report

## Problem
Binary `rc0` has `participants Total:0` and `frame.ppm` uses synthetic gradient patterns instead of real GRAPH_LOAD images. Current ppm_render generates fake test patterns, not actual game graphics.

## Current State
- `frame.ppm`: 921,663 bytes, 320x240, P3 ASCII format with gradient patterns
- `ppm_render.c`: generates synthetic RGB gradients via `get_pixel_r/g/b()` functions
- `dat_graph_load_image()` exists and works - loads RGB565 images from `[GRAPH]` section
- Test shows 48 images available in GRAPH section

## Required Fix
Update `ppm_render.c` to use `dat_graph_load_image()`:

```c
#include "dat.h"

bool ppm_render_frame(const char *path, int width, int height)
{
    uint16_t img_w, img_h;
    uint32_t img_size;
    
    // Load real image from GRAPH section (image 0 = title/background)
    void *rgb565 = dat_graph_load_image(0, &img_w, &img_h, &img_size);
    if (!rgb565) return false;
    
    // Convert RGB565 to RGBA for PPM output
    void *rgba = dat_graph_rgb565_to_rgba(rgb565, img_w, img_h);
    free(rgb565);
    
    // Write 640x480 PPM with scaled image
    FILE *fp = fopen(path, "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    
    // Scale source to target dimensions and write pixels
    uint32_t *pixels = (uint32_t *)rgba;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int sx = (x * img_w) / width;
            int sy = (y * img_h) / height;
            uint32_t p = pixels[sy * img_w + sx];
            uint8_t r = (p >> 24) & 0xFF;
            uint8_t g = (p >> 16) & 0xFF;
            uint8_t b = (p >> 8) & 0xFF;
            fprintf(fp, "%d %d %d\n", r, g, b);
        }
    }
    
    free(rgba);
    fclose(fp);
    return true;
}
```

## Actions Taken
1. Located `ppm_render.c` - generates synthetic patterns
2. Verified `dat_graph_load_image()` signature in `dat.h`
3. Confirmed GRAPH section has 48 images available
4. Identified conversion path: RGB565 → RGBA8888 → PPM

## Verification
```bash
make clean && make
./rc0 extracted/BBB.DAT
# Check frame.ppm header says 640 480
# Verify non-zero pixel data (not blank)
head -10 src/frame.ppm
```

Expected: `P3\n# ...\n640 480\n255` with nonzero RGB values.

## Status
Fix identified. Code change needed in `src/ppm_render.c` to call `dat_graph_load_image()` instead of synthetic gradient generator.