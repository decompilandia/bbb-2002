#include "audit.h"
#include "dat.h"
#include "menu.h"
#include "credits.h"
#include "artwork.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *name;
    const int *ids;
    int count;
} AuditScreen;

/* STRINGS.txt / original_strings.h (313 IDs).  Each list is the set a screen
 * renders, evidenced by the strings cited in the render functions. */
static const int menu_ids[] = {
    0, 20, 21, 22, 23, 24, 328, 329, 330, 331, 332, 333, 334, 335, 336
};
static const int select_ids[] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 26
};
static const int profile_ids[] = {
    80, 81, 82, 83, 84, 85, 86, 87, 88, 90, 91, 92, 93, 94, 95, 96, 97, 98,
    99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113,
    114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128,
    129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143,
    144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158,
    159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173,
    174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188,
    189, 190, 191, 192, 193, 194, 195, 196, 197
};
static const int house_ids[] = {
    350, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390, 391, 392,
    394, 399, 400, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 411,
    412, 413, 414, 415, 416
};
static const int hud_ids[] = {
    300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 349,
    350, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 450, 451, 452,
    453, 454, 455, 456, 457, 458, 459, 460, 461, 462, 463, 464, 465, 466,
    467, 468, 469, 470
};
static const int prova_ids[] = {
    30, 31, 32, 33, 34, 70, 199, 102, 103, 104, 105, 106, 107, 108, 109,
    110, 111, 112, 113
};
static const int prova_rule_ids[] = {
    198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211,
    212, 213, 214, 215, 216, 217, 218, 219
};
static const int vote_ids[] = {
    40, 41, 42, 43, 50, 51, 52, 53, 54, 62, 70, 450, 451, 453, 454
};
static const int public_ids[] = { 60, 61, 62, 63, 70, 347, 453, 454 };
static const int final_ids[] = { 20, 62, 64, 70, 220, 221, 222, 223, 453, 454 };
static const int options_ids[] = { 337, 338, 339, 340, 341, 342, 335, 336 };
static const int credits_string_ids[] = { 1, 16, 25 };
static const int help_ids[] = {
    349, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363,
    364, 365, 366, 367, 368, 369, 370, 371, 372, 374
};

static const AuditScreen g_screens[] = {
    { "menu", menu_ids, (int)(sizeof(menu_ids) / sizeof((menu_ids)[0])) },
    { "escolha", select_ids, (int)(sizeof(select_ids) / sizeof((select_ids)[0])) },
    { "perfil", profile_ids, (int)(sizeof(profile_ids) / sizeof((profile_ids)[0])) },
    { "casa", house_ids, (int)(sizeof(house_ids) / sizeof((house_ids)[0])) },
    { "HUD", hud_ids, (int)(sizeof(hud_ids) / sizeof((hud_ids)[0])) },
    { "prova", prova_ids, (int)(sizeof(prova_ids) / sizeof((prova_ids)[0])) },
    { "prova/regras", prova_rule_ids, (int)(sizeof(prova_rule_ids) / sizeof((prova_rule_ids)[0])) },
    { "votos", vote_ids, (int)(sizeof(vote_ids) / sizeof((vote_ids)[0])) },
    { "publico", public_ids, (int)(sizeof(public_ids) / sizeof((public_ids)[0])) },
    { "final", final_ids, (int)(sizeof(final_ids) / sizeof((final_ids)[0])) },
    { "ajuda", help_ids, (int)(sizeof(help_ids) / sizeof((help_ids)[0])) },
    { "creditos", credits_string_ids, (int)(sizeof(credits_string_ids) / sizeof((credits_string_ids)[0])) },
    { "opcoes", options_ids, (int)(sizeof(options_ids) / sizeof((options_ids)[0])) }
};

static const int g_sprite_ids[] = {
    0, 1, 2, 3, 11, 15, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 31, 33
};

/* Packed furniture drawn by house_render (GRAPH 13320..13415) and actor
 * frames used by the animation map (art_order * 909 + frame). */
static const int g_prop_ids[] = {
    13321, 13331, 13333, 13335, 13337, 13338, 13340, 13344, 13348, 13349,
    13356, 13357, 13358, 13359, 13363
};
static const int g_actor_frames[] = { 6, 36, 45, 54, 63, 69 };

static char g_report[2048];

static bool string_ok(int id) {
    const char *s = menu_get_string(id);
    return s != NULL && strcmp(s, "???") != 0 && s[0] != '\0';
}

static int check_screen(const AuditScreen *sc, bool verbose) {
    int bad = 0;
    for (int i = 0; i < sc->count; i++) {
        if (!string_ok(sc->ids[i])) {
            if (verbose) printf("AUDIT FAIL %s: STRING %d ausente\n", sc->name, sc->ids[i]);
            bad++;
        }
    }
    if (verbose && bad == 0) printf("AUDIT PASS %s: %d STRINGs originais\n", sc->name, sc->count);
    return bad;
}

int audit_run(bool verbose) {
    int failures = 0;
    g_report[0] = '\0';

    for (size_t i = 0; i < sizeof(g_screens) / sizeof(g_screens[0]); i++)
        failures += check_screen(&g_screens[i], verbose);

    /* Help screen body: STRINGS 355..372 must all exist and be original. */
    int help_ok = 1;
    for (int id = 355; id <= 372; id++) if (!string_ok(id)) help_ok = 0;
    if (verbose) printf("AUDIT %s ajuda: STRINGs 355-372\n", help_ok ? "PASS" : "FAIL");
    if (!help_ok) failures++;

    /* Credits: original CREDITS_INFO section from BBB.DAT, 72 lines. */
    bool credits_ok = credits_count() == 72 &&
                      credits_line(0) && !strcmp(credits_line(0), "BIG BROTHER BRASIL") &&
                      credits_line(71) && strstr(credits_line(71), "Todos os direitos reservados");
    if (verbose) printf("AUDIT %s creditos: CREDITS_INFO %d linhas\n",
                        credits_ok ? "PASS" : "FAIL", credits_count());
    if (!credits_ok) failures++;

    /* Original artwork ids used by the audited screens must load from DAT. */
    int sprites_ok = 1;
    if (dat_get_path(DAT_TYPE_PRIMARY) && dat_graph_get_count() >= 48) {
        for (size_t i = 0; i < sizeof(g_sprite_ids) / sizeof(g_sprite_ids[0]); i++) {
            uint16_t w = 0, h = 0;
            uint32_t sz = 0;
            void *img = dat_graph_load_image(g_sprite_ids[i], &w, &h, &sz);
            if (!img || !w || !h) sprites_ok = 0;
            free(img);
        }
    } else {
        sprites_ok = 0;
    }
    if (verbose) printf("AUDIT %s sprites: GRAPH 0,1,2,3,11,15,18-27,31,33\n",
                        sprites_ok ? "PASS" : "FAIL");
    if (!sprites_ok) failures++;

    int packed_ok = 1;
    if (dat_get_path(DAT_TYPE_PRIMARY)) {
        for (size_t i = 0; i < sizeof(g_prop_ids) / sizeof(g_prop_ids[0]); i++) {
            uint16_t w = 0, h = 0;
            uint16_t *px = dat_graph_load_packed(g_prop_ids[i], &w, &h);
            if (!px || !w || !h) packed_ok = 0;
            free(px);
        }
        for (int actor = 0; actor < 12 && packed_ok; actor++) {
            for (size_t i = 0; i < sizeof(g_actor_frames) / sizeof(g_actor_frames[0]); i++) {
                uint16_t w = 0, h = 0;
                uint16_t *px = dat_graph_load_packed(actor * 909 + g_actor_frames[i], &w, &h);
                if (!px || !w || !h) packed_ok = 0;
                free(px);
            }
        }
    } else {
        packed_ok = 0;
    }
    if (verbose) printf("AUDIT %s packed: atores 0..11 x frames usados e props 13321..13363\n",
                        packed_ok ? "PASS" : "FAIL");
    if (!packed_ok) failures++;

    snprintf(g_report, sizeof g_report,
             "audit: %d falhas em 13 telas (STRINGS 313 originais, CREDITS_INFO 72 linhas, sprites GRAPH/packed)",
             failures);
    return failures;
}

const char *audit_report(void) { return g_report; }
