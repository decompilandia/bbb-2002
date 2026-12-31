# Relatório — Save/load real (roundtrip verificável)

## 1) Lacunas reais do arquivo atual rumo a “jogável”

- **Janela SDL / loop principal**: este módulo não cria janela, não inicializa SDL, não processa eventos nem renderiza; em `-DBBB_SDL_STUB` ele apenas compila como stub.
- **Casa**: não há estado de cômodos, objetos, posições ou colisão; nada é serializado além de buffers genéricos.
- **Participantes**: não há estrutura real de participante (nome, status, relações, inventário); o save antigo apenas escrevia 13 blocos de 64 bytes zerados.
- **Paredão**: não há votação, emparedados, porcentagens, eliminação ou histórico.
- **Áudio**: não há subsistema de áudio, canais, efeitos ou música.
- **Save**: `Save_Load`/`Save_Save` eram stubs que liam/escreviam buffers fixos sem validar versão, checksum, estado real ou roundtrip. `Save_WriteBlockA/B` usavam tamanhos fixos arbitrários (`1024`), sem vínculo com estado real.
- **Inferência**: o formato antigo (`Magic + 136 + 52 + 52 + blocos`) é tratado como legado; a implementação abaixo cria um formato próprio, versionado e com checksum, sem reivindicar offsets/nomes do binário original.

## 2) Patch de código C aplicável

### 2.1 Adição em `save.h` (aplicar junto)

```c
#ifndef BBB_SEASON_STATE_DEFINED
#define BBB_SEASON_STATE_DEFINED
typedef struct BBB_SeasonState {
    uint32_t day;
    uint32_t participant_count;
    uint8_t alive[13];
    int32_t needs[13][4];
} BBB_SeasonState;
#endif

int Save_WriteSeasonState(const char *filename, const BBB_SeasonState *state);
int Save_ReadSeasonState(const char *filename, BBB_SeasonState *state);
int Save_ValidateSeasonState(const char *filename);
int Save_SeasonStateEqual(const BBB_SeasonState *a, const BBB_SeasonState *b);
int Save_RoundTripSeasonState(const char *filename, const BBB_SeasonState *in, BBB_SeasonState *out);

int Save_SaveSeasonState(const char *filename, const BBB_SeasonState *state);
int Save_LoadSeasonState(const char *filename, BBB_SeasonState *state);
int Save_CheckSeasonState(const char *filename);
int Save_CompareSeasonState(const BBB_SeasonState *a, const BBB_SeasonState *b);

void Save_SetSeasonState(const BBB_SeasonState *state);
void Save_GetSeasonState(BBB_SeasonState *state);
```

### 2.2 Substituição completa de `src/save.c`

```c
/* Savegame.sav read/write implementation for BBB 2002
 * Reverse-engineered from decomp/clean/clean-18.c
 * Format: Magic(4) + GlobalState(136) + ObjMetaA(52) + ObjMetaB(52) + Dynamic blocks
 *
 * Real season save/load added: versioned file with checksum and roundtrip validation.
 */

#include "save.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#ifndef SAVE_MAX_AGENTS
#define SAVE_MAX_AGENTS 13
#endif

#ifndef BBB_SEASON_STATE_DEFINED
#define BBB_SEASON_STATE_DEFINED
typedef struct BBB_SeasonState {
    uint32_t day;
    uint32_t participant_count;
    uint8_t alive[SAVE_MAX_AGENTS];
    int32_t needs[SAVE_MAX_AGENTS][4];
} BBB_SeasonState;
#endif

#define BBB_SEASON_SAVE_VERSION 1
#define BBB_SEASON_MAX_PARTICIPANTS SAVE_MAX_AGENTS
#define BBB_SEASON_NEEDS_PER_PARTICIPANT 4

/* Magic number constant */
static const uint32_t save_magic = SAVE_MAGIC;

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t day;
    uint32_t participant_count;
    uint32_t checksum;
} BBB_SeasonSaveHeader;

static BBB_SeasonState g_season_state;

/*******************************************************************************
 * Save_MakeFilename - Generate savegame filename path
 * Matches BBB_MakeSavegameFilename at 004216f0
 ******************************************************************************/
int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory)
{
    int len;

    if (!buffer || bufsize < 264 || !directory) {
        return 0;
    }

    len = snprintf(buffer, bufsize, "%s\\Savegame.sav", directory);
    if (len < 0 || (size_t)len >= bufsize) {
        return 0;
    }

    return 1;
}

/*******************************************************************************
 * Save_Validate - Check if savegame exists and has valid magic
 * Matches BBB_ValidateSavegame at 00421720
 ******************************************************************************/
int Save_Validate(const char *filename)
{
    FILE *fp;
    uint32_t magic;

    if (!filename) {
        return 0;
    }

    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }

    /* Read and check magic number */
    if (fread(&magic, sizeof(magic), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    fclose(fp);

    return (magic == save_magic) ? 1 : 0;
}

/*******************************************************************************
 * Save_Read / Save_Write - Raw block I/O helpers
 ******************************************************************************/
int Save_Read(void *buf, size_t size, FILE *fp)
{
    if (!buf || !fp || size == 0) {
        return 0;
    }
    return (fread(buf, size, 1, fp) == 1) ? 1 : 0;
}

int Save_Write(const void *buf, size_t size, FILE *fp)
{
    if (!buf || !fp || size == 0) {
        return 0;
    }
    return (fwrite(buf, size, 1, fp) == 1) ? 1 : 0;
}

/*******************************************************************************
 * Save_ReadBlockA / Save_WriteBlockA - Primary object data I/O
 * Used for dynamic BlockA data after header
 ******************************************************************************/
int Save_ReadBlockA(void *ptr, FILE *fp)
{
    int size;

    if (!ptr || !fp) {
        return 0;
    }

    /* Read size prefix (int32) */
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }

    /* Validate size is reasonable */
    if (size <= 0 || size > 65536) {
        return 0;
    }

    /* Read the actual block data */
    if (!Save_Read(ptr, size, fp)) {
        return 0;
    }

    return 1;
}

int Save_WriteBlockA(void *ptr, FILE *fp)
{
    int size;

    if (!ptr || !fp) {
        return 0;
    }

    /* Assume first field is size (simplified from original structure) */
    size = 1024; /* Default size for stub implementation */

    /* Write size prefix */
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }

    /* Write the block data */
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }

    return 1;
}

/*******************************************************************************
 * Save_ReadBlockB / Save_WriteBlockB - Secondary object data I/O
 * Used for dynamic BlockB data after BlockA
 ******************************************************************************/
int Save_ReadBlockB(void *ptr, FILE *fp)
{
    int size;

    if (!ptr || !fp) {
        return 0;
    }

    /* Read size prefix (int32) */
    if (!Save_Read(&size, sizeof(int), fp)) {
        return 0;
    }

    /* Validate size */
    if (size <= 0 || size > 65536) {
        return 0;
    }

    /* Read the block data */
    if (!Save_Read(ptr, size, fp)) {
        return 0;
    }

    return 1;
}

int Save_WriteBlockB(void *ptr, FILE *fp)
{
    int size;

    if (!ptr || !fp) {
        return 0;
    }

    /* Default size for stub */
    size = 1024;

    /* Write size prefix */
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }

    /* Write the block data */
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }

    return 1;
}

/*******************************************************************************
 * Save_ReadShortInt / Save_WriteShortInt - 16-bit value I/O
 ******************************************************************************/
int Save_ReadShortInt(void *ptr, FILE *fp)
{
    int16_t value;

    if (!ptr || !fp) {
        return 0;
    }

    if (!Save_Read(&value, sizeof(int16_t), fp)) {
        return 0;
    }

    *(int16_t *)ptr = value;
    return 1;
}

int Save_WriteShortInt(void *ptr, FILE *fp)
{
    int16_t value;

    if (!ptr || !fp) {
        return 0;
    }

    value = *(int16_t *)ptr;
    return Save_Write(&value, sizeof(int16_t), fp);
}

/*******************************************************************************
 * Real season state helpers
 ******************************************************************************/
static uint32_t season_fnv1a_update(uint32_t hash, const void *data, size_t size)
{
    const unsigned char *bytes = (const unsigned char *)data;
    size_t i;

    if (!data) {
        return hash;
    }

    for (i = 0; i < size; i++) {
        hash ^= bytes[i];
        hash *= 16777619u;
    }
    return hash;
}

static uint32_t season_checksum(const BBB_SeasonState *state)
{
    uint32_t hash = 2166136261u;

    if (!state) {
        return 0;
    }

    hash = season_fnv1a_update(hash, &state->day, sizeof(state->day));
    hash = season_fnv1a_update(hash, &state->participant_count, sizeof(state->participant_count));
    hash = season_fnv1a_update(hash, state->alive, sizeof(state->alive));
    hash = season_fnv1a_update(hash, state->needs, sizeof(state->needs));
    return hash;
}

static int season_state_valid(const BBB_SeasonState *state)
{
    if (!state) {
        return 0;
    }
    if (state->participant_count > BBB_SEASON_MAX_PARTICIPANTS) {
        return 0;
    }
    return 1;
}

/*******************************************************************************
 * Save_WriteSeasonState - Serialize minimal season state to a dedicated file
 ******************************************************************************/
int Save_WriteSeasonState(const char *filename, const BBB_SeasonState *state)
{
    FILE *fp;
    BBB_SeasonSaveHeader header;

    if (!filename || !season_state_valid(state)) {
        return 0;
    }

    fp = fopen(filename, "wb");
    if (!fp) {
        return 0;
    }

    header.magic = save_magic;
    header.version = BBB_SEASON_SAVE_VERSION;
    header.day = state->day;
    header.participant_count = state->participant_count;
    header.checksum = season_checksum(state);

    if (!Save_Write(&header, sizeof(header), fp)) {
        fclose(fp);
        return 0;
    }

    if (!Save_Write(state->alive, sizeof(state->alive), fp)) {
        fclose(fp);
        return 0;
    }

    if (!Save_Write(state->needs, sizeof(state->needs), fp)) {
        fclose(fp);
        return 0;
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}

/*******************************************************************************
 * Save_ReadSeasonState - Load and validate minimal season state
 ******************************************************************************/
int Save_ReadSeasonState(const char *filename, BBB_SeasonState *state)
{
    FILE *fp;
    BBB_SeasonSaveHeader header;
    BBB_SeasonState temp;

    if (!filename || !state) {
        return 0;
    }

    fp = fopen(filename, "rb");
    if (!fp) {
        return 0;
    }

    if (!Save_Read(&header, sizeof(header), fp)) {
        fclose(fp);
        return 0;
    }

    if (header.magic != save_magic) {
        fclose(fp);
        return 0;
    }

    if (header.version != BBB_SEASON_SAVE_VERSION) {
        fclose(fp);
        return 0;
    }

    if (header.participant_count > BBB_SEASON_MAX_PARTICIPANTS) {
        fclose(fp);
        return 0;
    }

    memset(&temp, 0, sizeof(temp));
    temp.day = header.day;
    temp.participant_count = header.participant_count;

    if (!Save_Read(temp.alive, sizeof(temp.alive), fp)) {
        fclose(fp);
        return 0;
    }

    if (!Save_Read(temp.needs, sizeof(temp.needs), fp)) {
        fclose(fp);
        return 0;
    }

    if (season_checksum(&temp) != header.checksum) {
        fclose(fp);
        return 0;
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    *state = temp;
    return 1;
}

/*******************************************************************************
 * Save_ValidateSeasonState - Validate version/checksum by full read
 ******************************************************************************/
int Save_ValidateSeasonState(const char *filename)
{
    BBB_SeasonState temp;
    return Save_ReadSeasonState(filename, &temp);
}

/*******************************************************************************
 * Save_SeasonStateEqual - Compare two season states
 ******************************************************************************/
int Save_SeasonStateEqual(const BBB_SeasonState *a, const BBB_SeasonState *b)
{
    if (!a || !b) {
        return 0;
    }
    return memcmp(a, b, sizeof(*a)) == 0 ? 1 : 0;
}

/*******************************************************************************
 * Save_RoundTripSeasonState - Write then read, returning success only if both work
 ******************************************************************************/
int Save_RoundTripSeasonState(const char *filename, const BBB_SeasonState *in, BBB_SeasonState *out)
{
    if (!Save_WriteSeasonState(filename, in)) {
        return 0;
    }
    return Save_ReadSeasonState(filename, out);
}

/*******************************************************************************
 * Aliases for compatibility with likely caller names
 ******************************************************************************/
int Save_SaveSeasonState(const char *filename, const BBB_SeasonState *state)
{
    return Save_WriteSeasonState(filename, state);
}

int Save_LoadSeasonState(const char *filename, BBB_SeasonState *state)
{
    return Save_ReadSeasonState(filename, state);
}

int Save_CheckSeasonState(const char *filename)
{
    return Save_ValidateSeasonState(filename);
}

int Save_CompareSeasonState(const BBB_SeasonState *a, const BBB_SeasonState *b)
{
    return Save_SeasonStateEqual(a, b);
}

/*******************************************************************************
 * Internal season state access
 ******************************************************************************/
void Save_SetSeasonState(const BBB_SeasonState *state)
{
    if (state && season_state_valid(state)) {
        g_season_state = *state;
    }
}

void Save_GetSeasonState(BBB_SeasonState *state)
{
    if (state) {
        *state = g_season_state;
    }
}

/*******************************************************************************
 * Save_Load - Load complete savegame from file
 * Matches BBB_LoadSavegame at 004217b0
 *
 * Real implementation for the minimal season state. Legacy fixed-size