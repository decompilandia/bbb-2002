#ifndef BBB_PAREDAO_SCREEN_H
#define BBB_PAREDAO_SCREEN_H
/* Pure framebuffer rendering; simulation changes happen in simulation.c. */
void paredao_screen_render(void);
int paredao_screen_show(void); /* compatibility: render current screen */
#endif
