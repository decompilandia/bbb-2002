#ifndef MOVE_H
#define MOVE_H

#include <stdint.h>
#include <stdbool.h>

/* BBB 2002 Movement/Pathfinding Module
 * Based on MOVE section: 50x85 grid, 2 bytes per cell
 * Section offset: 0x16d0ccf (relative to BBB.DAT)
 */

#define MOVE_GRID_WIDTH  50
#define MOVE_GRID_HEIGHT 85
#define MOVE_CELL_COUNT  (MOVE_GRID_WIDTH * MOVE_GRID_HEIGHT)

#define MOVE_COST_WALKABLE    255    /* Low cost - easy passage */
#define MOVE_COST_ROUGH       999    /* Medium cost - rough terrain */
#define MOVE_COST_DIFFICULT   1999   /* High cost - difficult */
#define MOVE_COST_BLOCKED     4000   /* Very high - impassable */

/* Direction constants for pathfinding */
typedef enum {
    MOVE_DIR_NONE   = -1,
    MOVE_DIR_N      = 0,
    MOVE_DIR_NE     = 1,
    MOVE_DIR_E      = 2,
    MOVE_DIR_SE     = 3,
    MOVE_DIR_S      = 4,
    MOVE_DIR_SW     = 5,
    MOVE_DIR_W      = 6,
    MOVE_DIR_NW     = 7,
    MOVE_DIR_COUNT  = 8
} MoveDirection;

/* Path waypoint structure */
typedef struct {
    int16_t x;
    int16_t y;
} MoveWaypoint;

/* Path structure */
typedef struct {
    MoveWaypoint *waypoints;
    uint16_t count;
    uint16_t capacity;
    uint16_t current;
} MovePath;

/* Movement grid structure */
typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t *costs;       /* Cost grid (width * height) */
} MoveGrid;

/* Function declarations */

/* Grid management */
int  Move_Init(MoveGrid *grid, uint16_t width, uint16_t height);
void Move_Free(MoveGrid *grid);
int  Move_LoadFromData(MoveGrid *grid, const uint16_t *data, size_t data_len);

/* Cost queries */
uint16_t Move_GetCost(const MoveGrid *grid, int x, int y);
int      Move_SetCost(MoveGrid *grid, int x, int y, uint16_t cost);
bool     Move_IsWalkable(const MoveGrid *grid, int x, int y);

/* A* Pathfinding */
int  Move_FindPath(MoveGrid *grid, int sx, int sy, int dx, int dy, MovePath *path);
int  Move_GetNextDirection(MoveGrid *grid, int sx, int sy, int dx, int dy);

/* Path management */
int  MovePath_Init(MovePath *path, uint16_t capacity);
void MovePath_Free(MovePath *path);
void MovePath_Clear(MovePath *path);
int  MovePath_Append(MovePath *path, int16_t x, int16_t y);

/* Test function */
void Move_TestPathfinding(void);

#endif /* MOVE_H */
