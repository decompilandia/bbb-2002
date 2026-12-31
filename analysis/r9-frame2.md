<tool_call>write_file<arg_key>path</arg_key><arg_value>tools/render_graph_load.c</arg_value><arg_key>content</arg_key><arg_value>/*
 * Render GRAPH_LOAD sprite to frame.ppm
 * Used by headless binary for verification
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* PPM header for 640x480 RGB */
static void write_ppm_header(FILE *fp)
{
    fprintf(fp, "P6\n640 480\n255\n");
}

int main(int argc, char *argv[])
{
    FILE *src, *dst;
    char header[64];
    int w, h, maxval;
    
    /* Source PPM */
    src = fopen("extracted/sprites/graph_load-0.ppm", "rb");
    if (!src) {
        fprintf(stderr, "Error: Cannot open extracted/sprites/graph_load-0.ppm\n");
        return 1;
    }
    
    /* Read and validate PPM header */
    if (!fgets(header, sizeof(header), src) || strncmp(header, "P6", 2) != 0) {
        fprintf(stderr, "Error: Invalid PPM format\n");
        fclose(src);
        return 1;
    }
    
    /* Skip comments */
    while (fgets(header, sizeof(header), src)) {
        if (header[0] != '#') break;
    }
    sscanf(header, "%d %d", &w, &h);
    
    if (!fgets(header, sizeof(header), src)) {
        fprintf(stderr, "Error: Incomplete PPM header\n");
        fclose(src);
        return 1;
    }
    sscanf(header, "%d", &maxval);
    
    /* Validate dimensions */
    if (w != 640 || h != 480) {
        fprintf(stderr, "Error: Expected 640x480, got %dx%d\n", w, h);
        fclose(src);
        return 1;
    }
    
    /* Create output directory if needed */
    system("mkdir -p extracted");
    
    /* Write output PPM */
    dst = fopen("extracted/frame.ppm", "wb");
    if (!dst) {
        fprintf(stderr, "Error: Cannot create extracted/frame.ppm\n");
        fclose(src);
        return 1;
    }
    
    write_ppm_header(dst);
    
    /* Copy pixel data */
    size_t pixels = (size_t)w * (size_t)h * 3;
    unsigned char *buf = malloc(pixels);
    if (!buf) {
        fprintf(stderr, "Error: Cannot allocate %zu bytes\n", pixels);
        fclose(src);
        fclose(dst);
        return 1;
    }
    
    size_t read = fread(buf, 1, pixels, src);
    if (read != pixels) {
        fprintf(stderr, "Error: Read %zu/%zu bytes\n", read, pixels);
        free(buf);
        fclose(src);
        fclose(dst);
        return 1;
    }
    
    size_t written = fwrite(buf, 1, pixels, dst);
    if (written != pixels) {
        fprintf(stderr, "Error: Wrote %zu/%zu bytes\n", written, pixels);
        free(buf);
        fclose(src);
        fclose(dst);
        return 1;
    }
    
    free(buf);
    fclose(src);
    fclose(dst);
    
    printf("GRAPH_LOAD: Rendered 640x480 to extracted/frame.ppm\n");
    
    return 0;
}
</arg_value></tool_call>