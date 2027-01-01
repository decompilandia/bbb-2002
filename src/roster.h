#ifndef BBB_ROSTER_H
#define BBB_ROSTER_H
#include <stdint.h>
typedef enum { ATTR_CHARISMA, ATTR_HUMOR, ATTR_COMMUNICATION, ATTR_CHARACTER,
    ATTR_FITNESS, ATTR_LIBIDO, ATTR_HYGIENE, ATTR_EMOTION, ATTR_COUNT } Attribute;
typedef struct { const char *name, *job; uint8_t age, attributes[8]; } RosterEntry;
const RosterEntry *roster_get(int id);
int roster_attribute(int id, Attribute attribute);
#endif
