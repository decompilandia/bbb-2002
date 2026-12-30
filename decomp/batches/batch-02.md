| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0x00404d30 | LoadSaveGameBlockA | engine-base | Serializes/deserializes a 0x28-byte game data block through a file handle | FUN_00429480, FUN_00438791, FUN_00423b90 |
| 0x00404e10 | LoadSavePlayerState | engine-base | Serializes/deserializes a 0x55c-byte player/state block | FUN_004049b0, FUN_004049d0, FUN_00404b90, FUN_00438791, FUN_00423b90 |
| 0x00404eb0 | LoadSaveLevelState | engine-base | Serializes/deserializes a 0x52c-byte level/state block | FUN_004049b0, FUN_004049d0, FUN_00404b90, FUN_00438791, FUN_00423b90 |
| 0x00404f40 | InitGameResources | game-BBB | Large game initialization allocating structures and loading multiple asset/resource files | FUN_00429480, FUN_00416e80, FUN_00417220, FUN_00421150, FUN_00423bc0, FUN_004378e0 |
| 0x00406660 | ReleaseGameResources | game-BBB | Wrapper that releases game resource handles | FUN_00406670 |
| 0x00406670 | FreeResourceBlock | engine-base | Frees a resource/allocation block | FUN_0042b660 |
| 0x004066e0 | ResetGameState | game-BBB | Resets game state using helper routines | FUN_004035b0, FUN_00406810 |
| 0x00406810 | ClearArray | engine-base | Small array/state clearing helper | (none notable) |
| 0x00406870 | InitLevelObjects | game-BBB | Initializes level objects and frees/allocates related data | FUN_004035b0, FUN_00406810, FUN_0042b660 |
| 0x00406a00 | UpdatePaletteOrSurface | engine-DirectX | Updates palette/surface-related DirectX resources | FUN_0042bb30, FUN_0042d140 |
| 0x00406b00 | HandleGameInputOrEvent | game-BBB | Processes input/event flow and dispatches to update/render helpers | FUN_00403530, FUN_00404370, FUN_00406b50, FUN_00406ba0, FUN_00408840 |
| 0x00406b50 | ToggleVisibility | game-BBB | Updates visibility/state flags for entities | (none notable) |
| 0x00406ba0 | ProcessEntityState | game-BBB | Processes entity state and animation updates | FUN_00406d30, FUN_00406e40 |
| 0x00406d30 | UpdateEntityAnimation | game-BBB | Advances/updates entity animation state | FUN_00406e40 |
| 0x00406e40 | SetEntityFlags | game-BBB | Small helper setting entity flags | (none notable) |
| 0x00406e90 | UpdateUIPanel | game-BBB | Updates a UI panel and triggers redraw/range updates | FUN_004071a0, FUN_0042adf0 |
| 0x00406ef0 | UpdateUIPanelAlt | game-BBB | Alternate UI panel update path | FUN_00407100, FUN_0042adf0 |
| 0x00406f50 | ResetSelection | game-BBB | Resets current selection/state | FUN_00404430 |
| 0x00407040 | ClearSelection | game-BBB | Clears selection data | FUN_00403530 |
| 0x004070e0 | RefreshUI | game-BBB | Refreshes UI elements after state changes | FUN_00407100, FUN_004071a0 |
| 0x00407100 | SetUIRange | game-BBB | Sets UI element range/state | FUN_0042adf0 |
| 0x004071a0 | SetUIRangeAlt | game-BBB | Alternate UI range/state setter | FUN_0042adf0 |
| 0x00407260 | PointInRect | engine-base | Hit-tests a point against a rectangle | (none notable) |
| 0x00407330 | UpdateCursorMode | game-BBB | Updates cursor mode/state from globals | (none notable) |
| 0x004073e0 | RenderScene | engine-DirectX | Renders the main 3D/DirectX scene | FUN_00429e30, FUN_0042ab60, FUN_0042bb30, FUN_0042d140, FUN_0042ece0, FUN_0042ee50, FUN_0042f020 |
| 0x00408840 | RenderOverlay | engine-DirectX | Renders overlay/UI elements over the scene | FUN_00429e30, FUN_0042bb30, FUN_0042ca40, FUN_0042cf40, FUN_0042d140, FUN_0042d6e0, FUN_0042d8c0, FUN_0042f020 |
| 0x00408ff0 | InitRenderState | engine-DirectX | Small render-state initialization wrapper | FUN_00409000 |
| 0x00409000 | SetRenderFlag | engine-DirectX | Sets a render-related flag | (none notable) |
| 0x00409060 | GameMainLoop | game-BBB | Main game loop updating input, state, and rendering | FUN_00409a60, FUN_0041c4f0, FUN_004202a0, FUN_00429e30, FUN_0042abc0, FUN_0042adf0 |
| 0x00409a60 | UpdateInputDevices | engine-DirectX | Updates input device state | FUN_0042adf0 |