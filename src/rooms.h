#ifndef BBB_ROOMS_H
#define BBB_ROOMS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    ROOM_NONE = -1,
    ROOM_QUARTO = 0,
    ROOM_SALA,
    ROOM_COZINHA,
    ROOM_JARDIM,
    ROOM_PISCINA,
    ROOM_ACADEMIA,
    ROOM_BANHO,
    ROOM_CONFESSIONARIO,
    ROOM_COUNT
} RoomId;

typedef struct {
    RoomId id;
    const char *name;
    int x, y, w, h;
    int capacity;
} RoomInfo;

int rooms_count(void);
const RoomInfo *rooms_get(RoomId id);
const char *rooms_name(RoomId id);
RoomId rooms_at_point(int x, int y);
bool rooms_contains(RoomId id, int x, int y);

#endif /* BBB_ROOMS_H */
