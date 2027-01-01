#include "rooms.h"

/* Screen-space rooms used by rendering, click orders and actor destinations. */
static const RoomInfo s_rooms[ROOM_COUNT] = {
    { ROOM_QUARTO, "Quarto", 6, 44, 151, 133, 4 },
    { ROOM_SALA, "Sala", 165, 44, 151, 133, 6 },
    { ROOM_COZINHA, "Cozinha", 324, 44, 151, 133, 4 },
    { ROOM_JARDIM, "Jardim", 6, 185, 151, 175, 8 },
    { ROOM_PISCINA, "Piscina", 483, 185, 151, 175, 6 },
    { ROOM_ACADEMIA, "Academia", 165, 185, 151, 175, 4 },
    { ROOM_BANHO, "Banheiro", 483, 44, 151, 133, 2 },
    { ROOM_CONFESSIONARIO, "Confessionario", 324, 185, 151, 175, 1 }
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
        if (x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h) {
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
    return (x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h);
}
