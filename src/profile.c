/* BBB 2002 profile minigames.
 * Eight original prompts (STRINGS 81..88) with twelve choices each
 * (STRINGS 102..197); sprites are original GRAPH images 18..26.
 * Which minigame/secret slot is used follows the port seed/player
 * (inference marked in analysis/fidelidade-perfil-opcoes.md). */
#include "profile.h"
#include "artwork.h"
#include "font.h"
#include "menu.h"
#include "window.h"
#include <stdio.h>

enum { KIND_VISIBLE, KIND_CARD, KIND_DICE, KIND_HIDDEN3,
       KIND_CHEST, KIND_SHELL };

typedef struct {
    int prompt;      /* STRINGS id (81..88) */
    int item_base;   /* STRINGS id (102,114,126,138,150,162,174,186) */
    int image;       /* raw GRAPH id (19,20,21,22,25,26,23,24) */
    int cols;        /* tile columns in the GRAPH image (36x33 tiles) */
    int kind;
    int found_tile, miss_tile;
} ProfileGame;

/* Original GRAPH tiles, verified by extraction (analysis/fidelidade-perfil-opcoes.md):
 * 19 balls 4x3, 20 characters 4x3, 21 card back + 12 cards (4x4),
 * 22 hidden dice + 12 trios (5x3), 25 balloon/crown/X (3x1),
 * 26 hidden piece/King/other (3x1), 23 chest 7 frames (4x2),
 * 24 shell 10 frames (5x2). */
static const ProfileGame games[PROFILE_GAME_COUNT] = {
    {81, 102, 19, 4, KIND_VISIBLE, 0, 0},
    {82, 114, 20, 4, KIND_VISIBLE, 0, 0},
    {83, 126, 21, 4, KIND_CARD, 0, 0},
    {84, 138, 22, 5, KIND_DICE, 0, 0},
    {85, 150, 25, 3, KIND_HIDDEN3, 1, 2},
    {86, 162, 26, 3, KIND_HIDDEN3, 1, 2},
    {87, 174, 23, 4, KIND_CHEST, 6, 2},
    {88, 186, 24, 5, KIND_SHELL, 9, 5}
};

int profile_game_for(unsigned seed, int player) {
    if (player < 0) player = 0;
    return (int)((seed + (unsigned)player) % PROFILE_GAME_COUNT);
}
int profile_secret_for(unsigned seed, int player) {
    if (player < 0) player = 0;
    return (int)(((seed >> 3) + (unsigned)player * 5u) % 12u);
}
int profile_prompt_id(int game) {
    return game >= 0 && game < PROFILE_GAME_COUNT ? games[game].prompt : 80;
}
int profile_item_id(int game, int index) {
    if (game < 0 || game >= PROFILE_GAME_COUNT || index < 0 || index >= 12) return 0;
    return games[game].item_base + index;
}

int profile_cell_at(int x, int y) {
    if (x < 45 || x >= 605 || y < 110 || y >= 404) return -1;
    int dx = x - 45, dy = y - 110;
    if (dx % 140 >= 130 || dy % 98 >= 90) return -1;
    int index = (dy / 98) * 4 + (dx / 140);
    return index < 12 ? index : -1;
}

static int tile_for(int g, int stage, int index, int chosen, int secret) {
    const ProfileGame *d = &games[g];
    switch (d->kind) {
    case KIND_VISIBLE:
        return index;
    case KIND_CARD:
    case KIND_DICE:
        return (stage && index == chosen) ? index + 1 : 0; /* 0 = back/hidden */
    default:
        if (!(stage && index == chosen)) return 0;          /* closed/hidden */
        return chosen == secret ? d->found_tile : d->miss_tile;
    }
}

static void draw_tile(int image, int tile, int cols, int x, int y) {
    int sx = (tile % cols) * 36, sy = (tile / cols) * 33;
    artwork_region(image, sx, sy, 36, 33, x, y, 72, 66);
}

static void center(const char *text, int y, uint16_t color, int scale) {
    if (!text || scale <= 0) return;
    font_draw_text(text, 320 - font_measure_text(text) * scale / 2, y, color, scale);
}

void profile_render(int game, int stage, int chosen, int secret) {
    if (game < 0 || game >= PROFILE_GAME_COUNT) game = 0;
    if (chosen < 0 || chosen >= 12) chosen = 0;
    if (secret < 0 || secret >= 12) secret = 0;
    center(stage ? menu_get_string(90 + chosen) : menu_get_string(games[game].prompt),
           78, 0xffff, 1);
    for (int i = 0; i < 12; i++) {
        int x = 45 + (i % 4) * 140, y = 110 + (i / 4) * 98;
        bool picked = stage && i == chosen;
        window_draw_rect(x, y, 130, 90, picked ? 0x5bd6 : 0x19ad);
        draw_tile(games[game].image, tile_for(game, stage, i, chosen, secret),
                  games[game].cols, x + 29, y + 5);
        char n[16];
        snprintf(n, sizeof n, "%d", i + 1);
        font_draw_text(n, x + 8, y + 9, 0xffff, 1);
    }
    if (stage) {
        int face = 36 * (chosen % 4), frow = 33 * (chosen / 4);
        artwork_region(18, face, frow, 36, 33, 170, 394, 54, 49);
        center(menu_get_string(profile_item_id(game, chosen)), 409, 0xff6a, 1);
    }
}
