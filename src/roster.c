#include "roster.h"
#include <stddef.h>
#include "roster_data.h"
const RosterEntry *roster_get(int id) { return id >= 0 && id < 12 ? &roster[id] : NULL; }
int roster_attribute(int id, Attribute a) {
    const RosterEntry *r = roster_get(id);
    return r && a >= 0 && a < ATTR_COUNT ? r->attributes[a] : 3;
}
