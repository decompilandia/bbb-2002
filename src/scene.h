/*
 * BBB 2002 Scene Renderer Header
 * Season simulation with participant positions on house grid
 */

#ifndef BBB_SCENE_H
#define BBB_SCENE_H

/* Initialize simulation */
void scene_sim_init(void);

/* Run season simulation and render scene.ppm */
void scene_sim_run(int num_ticks, const char *output_path);

/* Render scene2.ppm with updated positions */
void scene_render_frame2(const char *path2, int extra_ticks);

/* Test entry point */
int scene_test_main(int argc, char *argv[]);

#endif /* BBB_SCENE_H */
