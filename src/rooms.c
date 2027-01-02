#include "rooms.h"

/* Invisible activity bounds on the original MAPS house, at 1/4 map size.
 * These bounds are never painted over the scenery. */
static const RoomInfo s_rooms[ROOM_COUNT] = {
    { ROOM_QUARTO, "Quarto", 110, 95, 120, 42, 4 },
    { ROOM_SALA, "Sala", 235, 128, 95, 48, 6 },
    { ROOM_COZINHA, "Cozinha", 330, 106, 64, 42, 4 },
    { ROOM_JARDIM, "Jardim", 160, 315, 160, 65, 8 },
    { ROOM_PISCINA, "Piscina", 375, 205, 115, 85, 6 },
    { ROOM_ACADEMIA, "Academia", 125, 180, 75, 42, 4 },
    { ROOM_BANHO, "Banheiro", 214, 58, 56, 37, 2 },
    { ROOM_CONFESSIONARIO, "Confessionario", 34, 337, 60, 34, 1 }
};

int rooms_count(void) {
    return ROOM_COUNT;
}

const RoomInfo *rooms_get(RoomId id) {
    if (id < 0 || id >= ROOM_COUNT) {
        return NULL;
    }
    return &s_rooms[id];
}

const char *rooms_name(RoomId id) {
    const RoomInfo *info = rooms_get(id);
    return info ? info->name : NULL;
}

RoomId rooms_at_point(int x, int y) {
    for (int i = 0; i < ROOM_COUNT; ++i) {
        const RoomInfo *r = &s_rooms[i];
        if (x >= r->x && (long long)x - r->x < r->w &&
            y >= r->y && (long long)y - r->y < r->h) {
            return r->id;
        }
    }
    return ROOM_NONE;
}

bool rooms_contains(RoomId id, int x, int y) {
    const RoomInfo *r = rooms_get(id);
    if (!r) {
        return false;
    }
    return (x >= r->x && (long long)x - r->x < r->w &&
            y >= r->y && (long long)y - r->y < r->h);
}
