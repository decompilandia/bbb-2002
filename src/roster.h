#ifndef BBB_ROSTER_H
#define BBB_ROSTER_H
#include <stdint.h>
typedef enum { ATTR_CHARISMA, ATTR_HUMOR, ATTR_COMMUNICATION, ATTR_CHARACTER,
    ATTR_FITNESS, ATTR_LIBIDO, ATTR_HYGIENE, ATTR_EMOTION, ATTR_COUNT } Attribute;
typedef struct { const char *name, *job; uint8_t age, attributes[8]; } RosterEntry;
const RosterEntry *roster_get(int id);
int roster_attribute(int id, Attribute attribute);
/* Genero inferido dos nomes do [TYPES] (sem campo proprio no DAT):
 * 0..5 masculinos, 6..11 femininos. Destrava STRINGS 453/454 e 455/456. */
int roster_is_female(int id);
int roster_eliminated_string_id(int id); /* 453 ou 454 */
int roster_in_love_string_id(int id);    /* 455 ou 456 */
#endif
