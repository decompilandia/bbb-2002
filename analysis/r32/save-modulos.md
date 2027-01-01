# rodada 32 - save-modulos (beam)

TAREFA: save/load incluindo estado dos modulos ligados (afinidades relations, dia/fase, lider, config) junto do GameState, com compatibilidade: save antigo sem o bloco novo ainda carrega. Entregue trecho de serializacao adicional.

---

```c
#include "save.h"
#include "game.h"
#include "relations.h"
#include "config.h"

#define SAVE_MODULE_MAGIC   0x4D4F4455u
#define SAVE_MODULE_VERSION 1u

static Config g_module_config;
static bool g_module_config_ready = false;

static int save_write_u32(FILE *fp, uint32_t value)
{
    return fwrite(&value, 1, sizeof(value), fp) == sizeof(value);
}

static int save_write_i32(FILE *fp, int32_t value)
{
    return fwrite(&value, 1, sizeof(value), fp) == sizeof(value);
}

static int save_read_u32(FILE *fp, uint32_t *value)
{
    return fread(value, 1, sizeof(*value), fp) == sizeof(*value);
}

static int save_read_i32(FILE *fp, int32_t *value)
{
    return fread(value, 1, sizeof(*value), fp) == sizeof(*value);
}

void SaveModule_SetConfig(const Config *config)
{
    if (config != NULL) {
        g_module_config = *config;
    } else {
        config_defaults(&g_module_config);
    }
    g_module_config_ready = true;
}

const Config *SaveModule_GetConfig(void)
{
    if (!g_module_config_ready) {
        config_defaults(&g_module_config);
        g_module_config_ready = true;
    }
    return &g_module_config;
}

/* Escreve o bloco adicional de modulos ao final do savegame. */
int Save_WriteModuleState(FILE *fp)
{
    GameState *game_state;
    Relations *relations_state;
    Config config;
    uint32_t magic = SAVE_MODULE_MAGIC;
    uint32_t version = SAVE_MODULE_VERSION;
    int32_t day = 0;
    int32_t phase = 0;
    int32_t leader = -1;
    size_t i;
    size_t j;

    if (fp == NULL) {
        return -1;
    }

    game_state = game_get_state();
    relations_state = relations_get_state();
    config = *SaveModule_GetConfig();

    if (game_state != NULL) {
        day = (int32_t)game_state->current_day;
        phase = (int32_t)game_state->current_phase;
        leader = (int32_t)game_state->active_participant_id;
    }

    if (!save_write_u32(fp, magic)) return -1;
    if (!save_write_u32(fp, version)) return -1;
    if (!save_write_i32(fp, day)) return -1;
    if (!save_write_i32(fp, phase)) return -1;
    if (!save_write_i32(fp, leader)) return -1;

    if (!save_write_i32(fp, (int32_t)config.volume)) return -1;
    if (!save_write_i32(fp, (int32_t)config.game_speed)) return -1;
    if (fputc(config.fullscreen ? 1 : 0, fp) == EOF) return -1;
    if (!save_write_i32(fp, (int32_t)config.difficulty)) return -1;

    for (i = 0; i < RELATIONS_MAX_PARTICIPANTS; i++) {
        for (j = 0; j < RELATIONS_MAX_PARTICIPANTS; j++) {
            int8_t affinity = 0;
            unsigned char allied = 0;

            if (relations_state != NULL) {
                affinity = relations_state->affinity[i][j];
                allied = relations_state->allied[i][j] ? 1u : 0u;
            }
            if (fwrite(&affinity, 1, 1, fp) != 1) return -1;
            if (fwrite(&allied, 1, 1, fp) != 1) return -1;
        }
    }

    return 0;
}

/* Le o bloco adicional. Save antigo sem o bloco continua carregando. */
int Save_ReadModuleState(FILE *fp)
{
    GameState *game_state;
    Relations *relations_state;
    Config config;
    long block_start;
    uint32_t magic;
    uint32_t version;
    int32_t day;
    int32_t phase;
    int32_t leader;
    unsigned char fullscreen;
    size_t i;
    size_t j;

    if (fp == NULL) {
        return -1;
    }

    block_start = ftell(fp);
    if (fread(&magic, 1, sizeof(magic), fp) != sizeof(magic)) {
        if (feof(fp)) {
            return 0;
        }
        (void)fseek(fp, block_start, SEEK_SET);
        return -1;
    }

    if (magic != SAVE_MODULE_MAGIC) {
        (void)fseek(fp, block_start, SEEK_SET);
        return 0;
    }

    if (!save_read_u32(fp, &version)) return -1;
    if (version != SAVE_MODULE_VERSION) return -1;

    if (!save_read_i32(fp, &day)) return -1;
    if (!save_read_i32(fp, &phase)) return -1;
    if (!save_read_i32(fp, &leader)) return -1;

    config_defaults(&config);
    if (!save_read_i32(fp, (int32_t *)&config.volume)) return -1;
    if (!save_read_i32(fp, (int32_t *)&config.game_speed)) return -1;
    if (fread(&fullscreen, 1, 1, fp) != 1) return -1;
    config.fullscreen = (fullscreen != 0);
    if (!save_read_i32(fp, (int32_t *)&config.difficulty)) return -1;

    relations_state = relations_get_state();
    for (i = 0; i < RELATIONS_MAX_PARTICIPANTS; i++) {
        for (j = 0; j < RELATIONS_MAX_PARTICIPANTS; j++) {
            int8_t affinity;
            unsigned char allied;

            if (fread(&affinity, 1, 1, fp) != 1) return -1;
            if (fread(&allied, 1, 1, fp) != 1) return -1;

            if (relations_state != NULL) {
                relations_state->affinity[i][j] = affinity;
                relations_state->allied[i][j] = (allied != 0);
            }
        }
    }

    game_state = game_get_state();
    if (game_state != NULL) {
        game_state->current_day = (int)day;
        if (phase >= 0 && phase < DAY_PHASE_COUNT) {
            game_state->current_phase = (DayPhase)phase;
        }
        game_state->active_participant_id = (int)leader;
    }

    SaveModule_SetConfig(&config);
    return 0;
}
```

Onde colar:
- `save.c`: cole o bloco acima no final do arquivo; em `Save_Save`, depois de gravar os blocos dinamicos, chame `Save_WriteModuleState(fp);`; em `Save_Load`, depois de ler os blocos dinamicos, chame `Save_ReadModuleState(fp);`.
- `main.c` init: apos `game_init()`, `relations_init()` e `config_defaults(&config)`, chame `SaveModule_SetConfig(&config);`.
- `main.c` update/render/evento/shutdown: nenhuma alteracao adicional obrigatoria.
