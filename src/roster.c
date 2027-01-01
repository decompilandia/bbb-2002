#include "roster.h"
#include <stddef.h>
#include "roster_data.h"
const RosterEntry *roster_get(int id) { return id >= 0 && id < 12 ? &roster[id] : NULL; }
int roster_attribute(int id, Attribute a) {
    const RosterEntry *r = roster_get(id);
    return r && a >= 0 && a < ATTR_COUNT ? r->attributes[a] : 3;
}
/* Nakata, Henrique, Marcao, Paulinho, Vitor, Guga | Sheila, Ana Lucia,
 * Joana, Thayna, Patricia, Natalia (inferencia pelos nomes do [TYPES]). */
int roster_is_female(int id) { return id >= 6 && id < 12; }
int roster_eliminated_string_id(int id) { if (id < 0 || id >= 12) return -1; return roster_is_female(id) ? 454 : 453; }
int roster_in_love_string_id(int id) { if (id < 0 || id >= 12) return -1; return roster_is_female(id) ? 456 : 455; }
