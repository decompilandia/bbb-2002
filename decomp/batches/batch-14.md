| Address | Guessed name | Category | One-line purpose | Key strings/calls |
|---|---|---|---|---|
| 0042af80 | GameBBB_SlotMarkState2AndResolveRun | game-BBB | Marks a slot state 2 and collapses/resolves adjacent same-valued slots | calls FUN_0042aa50 |
| 0042b060 | GameBBB_FindSlotByValueState2 | game-BBB | Scans slot array for state-2 slot whose +3 byte equals param | none |
| 0042b0a0 | ZeroFiveDwords | engine-base | Zeroes a 5-dword structure | none |
| 0042b0c0 | StrCtrl_LoadFromFile | engine-base | Loads string-control file and allocates index/data arrays | `E:\WORK\VSS\API\base\strctrl.cpp`; calls FUN_0042a170, FUN_00438791, FUN_00429480, FUN_00429e30 |
| 0042b210 | StrCtrl_Free | engine-base | Frees string-control arrays and resets fields | calls FUN_00429a40 |
| 0042b260 | StrTokenizer_InitBuffers | engine-base | Zeroes tokenizer input/delimiter buffers and counters | none |
| 0042b2a0 | StrTokenizer_SetInput | engine-base | Copies source string into tokenizer input buffer and computes length | calls `_strncpy` |
| 0042b2e0 | StrTokenizer_GetNextToken | engine-base | Skips delimiters, copies next token into output buffer | none |
| 0042b3c0 | StrTokenizer_SetDelimiters | engine-base | Copies delimiter string into tokenizer delimiter buffer | calls `_strncpy` |
| 0042b400 | StrTokenizer_ParseToUIntArray | engine-base | Parses tokenized input into a uint array | internal tokenizer helpers |
| 0042b5e0 | StrTokenizer_ResetLargeBuffer | engine-base | Zeroes large tokenizer/state buffer and counters | none |
| 0042b660 | StrTokenizer_Helper660 | engine-base | Small tokenizer helper | none |
| 0042b6b0 | StrTokenizer_Helper6b0 | engine-base | Small tokenizer helper | none |
| 0042b6d0 | StrTokenizer_Helper6d0 | engine-base | Small tokenizer helper | none |
| 0042b6f0 | StrTokenizer_Helper6f0 | engine-base | Small tokenizer helper | none |
| 0042b730 | StrTokenizer_Helper730 | engine-base | Tokenizer state handling helper | none |
| 0042b870 | StrTokenizer_Helper870 | engine-base | Tokenizer state handling helper | none |
| 0042b8c0 | TexturePalette_Build16BitLookup | engine-DirectX | Builds 16-bit color lookup table from source/dest params | `DAT_0044b9fc` globals |
| 0042bad0 | Font_MeasureTextWidth | engine-base | Measures byte-string text width using font metrics | none |
| 0042bb30 | Font_DrawText | engine-base | Large text rendering routine with layout/color handling | calls FUN_0042f260, FUN_0042d200, FUN_0042ce80 |
| 0042ca40 | Font_RenderGlyphRun | engine-base | Renders a prepared glyph run / text batch | calls FUN_0042ead0 |
| 0042ce80 | TextRenderer_AdvanceLine | engine-base | Advances text renderer to next line/run | none |
| 0042cf40 | TextRenderer_ParseControl | engine-base | Parses text control/state data | none |
| 0042d140 | TextRenderer_LayoutHelper | engine-base | Text layout helper | none |
| 0042d200 | TextRenderer_GetNextTokenRun | engine-base | Returns next token run for rendering | none |
| 0042d260 | TextRenderer_ResetState | engine-base | Resets text renderer state | none |
| 0042d2b0 | TextRenderer_SetParam | engine-base | Sets text renderer parameter | none |
| 0042d340 | TextRenderer_SimpleSetter | engine-base | Simple text renderer setter | none |
| 0042d370 | TextRenderer_Init | engine-DirectX | Initializes text renderer and DirectX resources | calls FUN_0042d860 |
| 0042d670 | TextRenderer_Shutdown | engine-DirectX | Releases renderer resources and zeroes state | calls FUN_0042d860 |