#ifndef BBB_HOUSE_OBJECTS_H
#define BBB_HOUSE_OBJECTS_H
typedef struct { int sprite,x,y; const char *name; int actions[8]; } HouseObject;
extern const HouseObject house_objects[];
extern const int house_objects_count;
#endif
