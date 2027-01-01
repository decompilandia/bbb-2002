/* BBB 2002 profile minigames (STRINGS 80-113, GRAPH 18-26).
 * Screens/items are original; game/secret selection is a marked inference. */
#ifndef BBB_PROFILE_H
#define BBB_PROFILE_H

#define PROFILE_GAME_COUNT 8

/* Deterministic minigame/secret pick (inference; no original formula known). */
int profile_game_for(unsigned seed, int player);
int profile_secret_for(unsigned seed, int player);

/* Original STRINGS ids: prompts 81-88, item names 102..197. */
int profile_prompt_id(int game);
int profile_item_id(int game, int index);

/* Shared 4x3 grid hit test used by rendering and mouse input. */
int profile_cell_at(int x, int y);

/* Draw prompt, 12 real sprites and (stage 1) the chosen item/trait. */
void profile_render(int game, int stage, int chosen, int secret);

#endif /* BBB_PROFILE_H */
