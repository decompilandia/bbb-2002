/* ===== src/house_render.h ===== */
#ifndef BBB_HOUSE_RENDER_H
#define BBB_HOUSE_RENDER_H

#include <stdbool.h>

/* Initialize house rendering (loads resources if needed) */
bool house_render_init(void);

/* Shutdown house rendering */
void house_render_shutdown(void);

/* Render one frame of the house to window framebuffer.
 * Called between graph_render and menu_render in main loop. */
void house_render_frame(void);
void house_render_update(float dt);
bool house_render_actor_hit(int participant, int x, int y);

#endif /* BBB_HOUSE_RENDER_H */
