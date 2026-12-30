| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 004264a0 | Move_TraceLowestCostPath | game-BBB/engine-base | Traces a lowest-cost path from source to destination, recording waypoints | DAT_0044958c, DAT_00444bc0, FUN_00426970, FUN_00426a80, fields 0x202c0/0x2c0 |
| 004265f0 | Move_FindNearestWalkableTile | game-BBB/engine-base | Searches expanding diamond around a blocked target for a passable tile | DAT_0044958c, DAT_00449598, collision-test methods |
| 00426870 | WaypointQueue_GetFrontCoords | game-BBB/engine-base | Returns coordinates of front queued waypoint, or fallback map coords | fields 0x302c8/0x302c4, DAT_0044958c |
| 004268f0 | WaypointQueue_PopFront | game-BBB/engine-base | Pops front waypoint and returns its coordinates | fields 0x302c8/0x302c4/0x306dc, FUN_00426870 |
| 00426970 | WaypointQueue_Push | game-BBB/engine-base | Pushes a waypoint into the move queue | fields 0x302c8/0x302c4/0x306dc |
| 00426a10 | WaypointQueue_Clear | game-BBB/engine-base | Drains/clears all queued waypoints for a map index | fields 0x302c8/0x306dc |
| 00426a80 | ApplyDirection8Delta | engine-base | Adds an 8-way direction delta to x/y coordinates | DAT_00444be0, DAT_00444c00 |
| 00426ab0 | Get8WayDirectionFromDelta | engine-base | Quantizes dx/dy into one of 8 directions | DAT_00444c20/21/22 |
| 00426b50 | IsTilePassableAfterMove | engine-base | Tests whether a tile is passable after applying a move | DAT_0044958c, DAT_00449598 |
| 00426be0 | BucketQueue_Push | engine-base | Enqueues an item into a bucketed priority queue | fields 0x302cc/0x302d0/0x304d0/0x306de |
| 00426c80 | BucketQueue_Pop | engine-base | Dequeues next item from bucketed priority queue | fields 0x302cc/0x302d0/0x304d0/0x306de |
| 00426d50 | UpdateCollisionCostMap | engine-base | Rebuilds collision/cost bits across map dimensions | DAT_00449598, fields 0x306d4 |
| 00426e00 | MoveHelper_00426e00 | engine-base | Uninspected move-component helper in this batch | move component context |
| 00426e90 | MoveHelper_00426e90 | engine-base | Uninspected move-component helper in this batch | move component context |
| 00426f40 | MoveHelper_00426f40 | engine-base | Uninspected move-component helper in this batch | move component context |
| 00426ff0 | MoveHelper_00426ff0 | engine-base | Uninspected move-component helper in this batch | move component context |
| 00427140 | MarkAdjacentTileFlags | engine-base | Sets bit flags on tiles around a position | DAT_00444c38, field 0x302c0 |
| 004271b0 | ClearAdjacentTileFlagsIfPassable | engine-base | Clears bit flags on adjacent tiles when passable | DAT_00444c40, DAT_00449598, field 0x302c0 |
| 00427230 | ResetMoveSubcounter | engine-base | Zeroes move subcounter field | field 0x306f0 |
| 00427240 | MoveComponent_Destroy | engine-base | Frees move-component allocations and zeroes state | E:\WORK\VSS\Game\Components\move..., FUN_00429a40 |
| 00427370 | MoveComponent_Tiny_00427370 | engine-base | Small uninspected move-component routine | move component context |
| 00427390 | MoveComponent_InitOrLoad | engine-base | Large initialization/load routine for move component | move component context |
| 00427670 | Video_BlitRowsA | engine-DirectX/engine-base | Blits a block of video rows via FUN_00429340 | FUN_00429340 |
| 004276c0 | Video_BlitRowsB | engine-DirectX/engine-base | Blits a block of video rows via FUN_004293a0 | FUN_004293a0 |
| 00427710 | Video_FreeBuffers | engine-base | Frees video buffers and clears pointers | E:\WORK\VSS\Game\Components\video..., FUN_00429a40 |
| 00427780 | VideoPlayer_ctor | engine-base | Constructor: sets vtable PTR_LAB_00442610 and zeroes fields | PTR_LAB_00442610 |
| 00427810 | VideoPlayer_UpdateFrame | engine-base/DirectX | Advances/renders a video frame; returns success | vtable +0x34, DAT_00448fb4, DAT_0044b9fc |
| 004282d0 | Video_ClearBuffer | engine-base | Zeroes video frame buffer memory | field +0x104c |
| 00428380 | Video_PresentOrUpdate | engine-base/DirectX | Presents/updates video rectangle if backend call succeeds | DAT_00448fb4, FUN_0042ee50 |
| 004283e0 | VideoPlayer_Destroy | engine-base | Frees video resources and clears all state | E:\WORK\VSS\Game\Components\video..., FUN_00429a40, FUN_0042d860 |