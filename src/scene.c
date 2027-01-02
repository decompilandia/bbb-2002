/*
 * BBB 2002 Scene Renderer - Season Simulation
 * Participants move on house grid, positions update per FSM tick
 * Renders scene.ppm and scene2.ppm with sprites at positions
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "fsm.h"
#include "game.h"
#include "iso.h"

/* Grid configuration */
#define GRID_WIDTH  800
#define GRID_HEIGHT 600
#define GRID_COLS   12
#define GRID_ROWS   8

/* Sprite colors for participants (12 house members) */
static const uint8_t participant_colors[12][3] = {
    {255, 0,   0  },  /* Red */
    {0,   255, 0  },  /* Green */
    {0,   0,   255},  /* Blue */
    {255, 255, 0  },  /* Yellow */
    {255, 0,   255},  /* Magenta */
    {0,   255, 255},  /* Cyan */
    {255, 128, 0  },  /* Orange */
    {128, 0,   255},  /* Purple */
    {0,   128, 255},  /* Light blue */
    {255, 0,   128},  /* Pink */
    {128, 255, 0  },  /* Lime */
    {0,   255, 128}   /* Teal */
};

/* Forward declarations */
static bool write_ppm(const char *path, uint8_t *pixels, int w, int h);
static void draw_rect(uint8_t *pixels, int img_w, int img_h,
                     int x, int y, int w, int h, const uint8_t color[3]);
static void draw_grid(uint8_t *pixels, int img_w, int img_h);

/*
 * Run season simulation header
 */
void scene_sim_init(void)
{
    /* Seed for reproducible movement */
    srand(2002);
}

/*
 * Simulate FSM ticks and print participant positions
 */
void scene_sim_run(int num_ticks, const char *output_path)
{
    if (num_ticks < 0 || !output_path || !output_path[0]) return;
    printf("\n[SCENE] BBB 2002 Season Simulation\n");
    printf("[SCENE] Ticks: %d\n", num_ticks);
    printf("[SCENE] Participants: 12\n\n");
    
    /* Allocate frame buffer */
    uint8_t *pixels = calloc(GRID_WIDTH * GRID_HEIGHT * 3, 1);
    if (!pixels) {
        fprintf(stderr, "[SCENE] Failed to allocate frame buffer\n");
        return;
    }
    
    /* Initialize game */
    game_start_new();
    
    /* Set initial positions on house grid */
    for (int i = 0; i < 12; i++) {
        /* Initial grid positions (column, row) */
        int col = (i % 4) * 3 + 1;
        int row = (i / 4) * 2 + 1;
        
        /* Get game participant */
        Participant *p = game_get_participant(i);
        if (p) {
            p->x = col * (GRID_WIDTH / GRID_COLS);
            p->y = row * (GRID_HEIGHT / GRID_ROWS);
        }
    }
    
    /* Print header */
    printf("[SCENE] ========================================\n");
    printf("[SCENE] INITIAL POSITIONS (tick 0)\n");
    printf("[SCENE] ========================================\n");
    
    for (int i = 0; i < 12; i++) {
        Participant *p = game_get_participant(i);
        if (p) {
            printf("[SCENE] [%02d] %-15s pos=(%3d,%3d) state=%d\n",
                   i, p->name, p->x, p->y, p->state);
        }
    }
    printf("\n");
    
    /* Run FSM tick simulation */
    float dt = 0.1f;  /* 100ms per tick */
    
    for (int tick = 1; tick <= num_ticks; tick++) {
        /* Update FSM */
        fsm_update(dt);
        
        /* Update game logic */
        game_update(dt);
        
        /* Update participant positions based on FSM tick */
        for (int i = 0; i < 12; i++) {
            Participant *p = game_get_participant(i);
            if (p && p->state == PARTICIPANT_STATE_ALIVE) {
                /* Movement pattern: wander within house grid */
                int dx = (rand() % 21) - 10;  /* -10 to +10 */
                int dy = (rand() % 21) - 10;
                
                p->x += dx;
                p->y += dy;
                
                /* Clamp to grid bounds */
                if (p->x < 20) p->x = 20;
                if (p->x > GRID_WIDTH - 20) p->x = GRID_WIDTH - 20;
                if (p->y < 20) p->y = 20;
                if (p->y > GRID_HEIGHT - 20) p->y = GRID_HEIGHT - 20;
            }
        }
        
        /* Print positions every 10 ticks */
        if (tick % 10 == 0) {
            printf("[SCENE] ========================================\n");
            printf("[SCENE] TICK %d - Phase: %s, Day: %d\n", 
                   tick, game_get_phase_name(game_get_phase()), game_get_day());
            printf("[SCENE] ========================================\n");
            
            for (int i = 0; i < 12; i++) {
                Participant *p = game_get_participant(i);
                if (p) {
                    printf("[SCENE] [%02d] %-15s pos=(%3d,%3d) state=%d\n",
                           i, p->name, p->x, p->y, p->state);
                }
            }
            printf("\n");
        }
    }
    
    /* Render final scene */
    printf("[SCENE] ========================================\n");
    printf("[SCENE] RENDERING SCENE: %s\n", output_path);
    printf("[SCENE] ========================================\n");
    
    /* Clear to light gray background */
    memset(pixels, 240, GRID_WIDTH * GRID_HEIGHT * 3);
    
    /* Draw house grid */
    draw_grid(pixels, GRID_WIDTH, GRID_HEIGHT);
    
    /* Draw participants as colored sprites */
    for (int i = 0; i < 12; i++) {
        Participant *p = game_get_participant(i);
        if (p && p->state == PARTICIPANT_STATE_ALIVE) {
            /* Draw participant as circle (simplified as rectangle) */
            draw_rect(pixels, GRID_WIDTH, GRID_HEIGHT,
                     p->x - 15, p->y - 15, 30, 30,
                     participant_colors[i]);
        }
    }
    
    /* Write PPM file */
    if (write_ppm(output_path, pixels, GRID_WIDTH, GRID_HEIGHT)) {
        printf("[SCENE] Scene rendered: %s (%dx%d)\n", 
               output_path, GRID_WIDTH, GRID_HEIGHT);
    } else {
        fprintf(stderr, "[SCENE] Failed to write: %s\n", output_path);
    }
    
    free(pixels);
}

/*
 * Render scene2.ppm with sprites at updated positions
 */
void scene_render_frame2(const char *path2, int extra_ticks)
{
    if (extra_ticks < 0 || !path2 || !path2[0]) return;
    printf("\n[SCENE] ========================================\n");
    printf("[SCENE] RENDERING FRAME2: %s ( +%d ticks)\n", path2, extra_ticks);
    printf("[SCENE] ========================================\n");
    
    /* Allocate frame buffer */
    uint8_t *pixels = calloc(GRID_WIDTH * GRID_HEIGHT * 3, 1);
    if (!pixels) {
        fprintf(stderr, "[SCENE] Failed to allocate frame buffer\n");
        return;
    }
    
    /* Additional simulation ticks */
    float dt = 0.1f;
    for (int tick = 0; tick < extra_ticks; tick++) {
        fsm_update(dt);
        game_update(dt);
        
        /* Update positions */
        for (int i = 0; i < 12; i++) {
            Participant *p = game_get_participant(i);
            if (p && p->state == PARTICIPANT_STATE_ALIVE) {
                int dx = (rand() % 21) - 10;
                int dy = (rand() % 21) - 10;
                p->x += dx;
                p->y += dy;
                if (p->x < 20) p->x = 20;
                if (p->x > GRID_WIDTH - 20) p->x = GRID_WIDTH - 20;
                if (p->y < 20) p->y = 20;
                if (p->y > GRID_HEIGHT - 20) p->y = GRID_HEIGHT - 20;
            }
        }
    }
    
    /* Print final positions */
    printf("[SCENE] FINAL POSITIONS (after +%d ticks):\n", extra_ticks);
    for (int i = 0; i < 12; i++) {
        Participant *p = game_get_participant(i);
        if (p) {
            printf("[SCENE] [%02d] %-15s pos=(%3d,%3d)\n",
                   i, p->name, p->x, p->y);
        }
    }
    
    /* Clear to light gray */
    memset(pixels, 240, GRID_WIDTH * GRID_HEIGHT * 3);
    
    /* Draw grid */
    draw_grid(pixels, GRID_WIDTH, GRID_HEIGHT);
    
    /* Draw participants */
    for (int i = 0; i < 12; i++) {
        Participant *p = game_get_participant(i);
        if (p && p->state == PARTICIPANT_STATE_ALIVE) {
            draw_rect(pixels, GRID_WIDTH, GRID_HEIGHT,
                     p->x - 15, p->y - 15, 30, 30,
                     participant_colors[i]);
        }
    }
    
    /* Write PPM */
    if (write_ppm(path2, pixels, GRID_WIDTH, GRID_HEIGHT)) {
        printf("[SCENE] Frame2 rendered: %s (%dx%d)\n",
               path2, GRID_WIDTH, GRID_HEIGHT);
    } else {
        fprintf(stderr, "[SCENE] Failed to write: %s\n", path2);
    }
    
    free(pixels);
}

/*
 * Draw filled rectangle
 */
static void draw_rect(uint8_t *pixels, int img_w, int img_h,
                     int x, int y, int w, int h, const uint8_t color[3])
{
    if (!pixels || !color || img_w <= 0 || img_h <= 0 || w <= 0 || h <= 0)
        return;
    for (int dy = 0; dy < h; dy++) {
        int py = y + dy;
        if (py < 0 || py >= img_h) continue;
        
        for (int dx = 0; dx < w; dx++) {
            int px = x + dx;
            if (px < 0 || px >= img_w) continue;
            
            int idx = (py * img_w + px) * 3;
            pixels[idx + 0] = color[0];
            pixels[idx + 1] = color[1];
            pixels[idx + 2] = color[2];
        }
    }
}

/*
 * Draw house grid lines
 */
static void draw_grid(uint8_t *pixels, int img_w, int img_h)
{
    uint8_t grid_color[3] = {180, 180, 180};
    
    /* Draw vertical lines */
    for (int col = 0; col <= GRID_COLS; col++) {
        int x = col * (img_w / GRID_COLS);
        draw_rect(pixels, img_w, img_h, x, 0, 1, img_h, grid_color);
    }
    
    /* Draw horizontal lines */
    for (int row = 0; row <= GRID_ROWS; row++) {
        int y = row * (img_h / GRID_ROWS);
        draw_rect(pixels, img_w, img_h, 0, y, img_w, 1, grid_color);
    }
}

/*
 * Write PPM file (P3 ASCII format)
 */
static bool write_ppm(const char *path, uint8_t *pixels, int w, int h)
{
    if (!path || !path[0] || !pixels || w <= 0 || h <= 0) return false;
    FILE *fp = fopen(path, "w");
    if (!fp) {
        fprintf(stderr, "[SCENE] Failed to open: %s\n", path);
        return false;
    }
    
    /* Write PPM header */
    fprintf(fp, "P3\n");
    fprintf(fp, "# BBB 2002 Season Scene\n");
    fprintf(fp, "# Generated: %u\n", (unsigned)time(NULL));
    fprintf(fp, "%d %d\n", w, h);
    fprintf(fp, "255\n");
    
    /* Write pixel data */
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int idx = (y * w + x) * 3;
            fprintf(fp, "%3d %3d %3d\n", 
                   pixels[idx + 0], pixels[idx + 1], pixels[idx + 2]);
        }
    }
    
    fclose(fp);
    return true;
}

/*
 * Test function - run full season sim
 */
int scene_test_main(int argc, char *argv[])
{
    const char *scene1_path = "scene.ppm";
    const char *scene2_path = "scene2.ppm";
    int num_ticks = 50;
    int extra_ticks = 20;
    
    if (argc > 1) num_ticks = atoi(argv[1]);
    if (argc > 2) scene1_path = argv[2];
    if (argc > 3) scene2_path = argv[3];
    
    /* Initialize subsystems */
    scene_sim_init();
    fsm_init();
    game_init();
    
    /* Run season simulation */
    scene_sim_run(num_ticks, scene1_path);
    
    /* Render second frame */
    scene_render_frame2(scene2_path, extra_ticks);
    
    printf("\n[SCENE] ========================================\n");
    printf("[SCENE] SEASON SIMULATION COMPLETE\n");
    printf("[SCENE] ========================================\n");
    printf("[SCENE] Scene1: %s\n", scene1_path);
    printf("[SCENE] Scene2: %s\n", scene2_path);
    printf("[SCENE] Total ticks: %d\n", num_ticks + extra_ticks);
    
    return 0;
}
