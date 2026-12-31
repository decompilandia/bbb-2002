/* ===== src/paredao_screen.h ===== */
#ifndef BBB_PAREDAO_SCREEN_H
#define BBB_PAREDAO_SCREEN_H

#include <stdbool.h>
#include "game.h"

/* Shows the Paredão elimination screen.
 * Blocks until user clicks or presses a key.
 * Returns the eliminated participant ID, or -1 on cancel/error. */
int paredao_screen_show(void);

#endif /* BBB_PAREDAO_SCREEN_H */
