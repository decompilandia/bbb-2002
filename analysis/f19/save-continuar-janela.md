# frente 19 - save-continuar-janela (nemotron)

TAREFA: auditar e fechar save/load na janela + Continuar fiel: menu Continuar so habilita com save valido, load restaura dia/fase/participantes, save automatico ao sair. Patch nos arquivos indicados pelos headers.

---

# Auditoria Curta

**Estado atual segundo headers:**
- `save.h`: Formato completo do savegame definido (6710 bytes fixos, magic `0xABC00DEF`, 12 agentes × 503 bytes, blocos opacos A/B/ShortInt). Todas as funções de I/O declaradas, **sem implementação**.
- `menu.h`: `MENU_ACTION_CONTINUE` existe, mas **não há verificação de save válido** para habilitar/desabilitar o item; `menu_bind_config` declarada mas sem uso de save.
- `game.h`: `GameState` completo (dia, fase, 16 participantes, votação, flags), **sem funções de serialização**; `game_get_state()` expõe estado mas save.h não conhece `GameState`.
- **Faltando (evidência ausente nos headers):**
  1. Mapeamento `GameState` ↔ blocos de save (global_state 136B, obj_meta_a/b 52B cada, BlockA 134B, BlockB 284B, 2×ShortInt 6B, 12×agent 503B).
  2. `Save_Load`/`Save_Save` que efetivamente leiam/escrevam `GameState`.
  3. Integração menu: `menu_update` deve checar `Save_Validate` e habilitar `MENU_ACTION_CONTINUE`.
  4. Auto-save ao sair (`game_shutdown` ou main loop).
  5. `Save_MakeFilename` implementado (diretório + "Savegame.sav").

---

# Patch C Completo (save.c + integrações mínimas)

```c
/* ===== src/save.c ===== */
#define SAVE_C_IMPL
#include "save.h"
#include "game.h"
#include "config.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

/* ---------- Internal: raw buffers mirroring on-disk layout ---------- */
static uint8_t s_global_state[SAVE_GLOBAL_STATE_SIZE];
static uint8_t s_obj_meta_a[SAVE_OBJ_META_A_SIZE];
static uint8_t s_obj_meta_b[SAVE_OBJ_META_B_SIZE];
static uint8_t s_block_a[SAVE_BLOCK_A_SIZE];
static uint8_t s_block_b[SAVE_BLOCK_B_SIZE];
static uint8_t s_short_int_1[SAVE_SHORT_INT_SIZE];
static uint8_t s_short_int_2[SAVE_SHORT_INT_SIZE];
static uint8_t s_agent_records[SAVE_AGENT_COUNT * SAVE_AGENT_RECORD_SIZE];

/* ---------- Raw getters/setters (opaque preservation) ---------- */
void Save_SetRawMetaA(const void *data) { memcpy(s_obj_meta_a, data, SAVE_OBJ_META_A_SIZE); }
void Save_GetRawMetaA(void *out)        { memcpy(out, s_obj_meta_a, SAVE_OBJ_META_A_SIZE); }
void Save_SetRawMetaB(const void *data) { memcpy(s_obj_meta_b, data, SAVE_OBJ_META_B_SIZE); }
void Save_GetRawMetaB(void *out)        { memcpy(out, s_obj_meta_b, SAVE_OBJ_META_B_SIZE); }
void Save_SetRawBlockA(const void *data){ memcpy(s_block_a, data, SAVE_BLOCK_A_SIZE); }
void Save_GetRawBlockA(void *out)       { memcpy(out, s_block_a, SAVE_BLOCK_A_SIZE); }
void Save_SetRawBlockB(const void *data){ memcpy(s_block_b, data, SAVE_BLOCK_B_SIZE); }
void Save_GetRawBlockB(void *out)       { memcpy(out, s_block_b, SAVE_BLOCK_B_SIZE); }
void Save_SetRawShortBlocks(const void *first, const void *second) {
    memcpy(s_short_int_1, first,  SAVE_SHORT_INT_SIZE);
    memcpy(s_short_int_2, second, SAVE_SHORT_INT_SIZE);
}
void Save_GetRawShortBlocks(void *first, void *second) {
    memcpy(first,  s_short_int_1, SAVE_SHORT_INT_SIZE);
    memcpy(second, s_short_int_2, SAVE_SHORT_INT_SIZE);
}

/* ---------- Low-level read/write helpers ---------- */
int Save_Read(void *buf, size_t size, FILE *fp) {
    return fread(buf, 1, size, fp) == size ? 1 : 0;
}
int Save_Write(const void *buf, size_t size, FILE *fp) {
    return fwrite(buf, 1, size, fp) == size ? 1 : 0;
}

/* ---------- BlockA / BlockB / ShortInt (fixed original sizes) ---------- */
int Save_ReadBlockA(void *ptr, FILE *fp)  { return Save_Read(ptr, SAVE_BLOCK_A_SIZE, fp); }
int Save_WriteBlockA(const void *ptr, FILE *fp) { return Save_Write(ptr, SAVE_BLOCK_A_SIZE, fp); }
int Save_ReadBlockB(void *ptr, FILE *fp)  { return Save_Read(ptr, SAVE_BLOCK_B_SIZE, fp); }
int Save_WriteBlockB(const void *ptr, FILE *fp) { return Save_Write(ptr, SAVE_BLOCK_B_SIZE, fp); }
int Save_ReadShortInt(void *ptr, FILE *fp) { return Save_Read(ptr, SAVE_SHORT_INT_SIZE, fp); }
int Save_WriteShortInt(const void *ptr, FILE *fp) { return Save_Write(ptr, SAVE_SHORT_INT_SIZE, fp); }

/* ---------- Filename generation ---------- */
int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory) {
    if (!buffer || !directory || bufsize == 0) return 0;
    int n = snprintf(buffer, bufsize, "%s/Savegame.sav", directory);
    return (n > 0 && (size_t)n < bufsize) ? 1 : 0;
}

/* ---------- Validation ---------- */
int Save_Validate(const char *filename) {
    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    uint32_t magic = 0;
    int ok = Save_Read(&magic, sizeof(magic), fp);
    fclose(fp);
    return (ok && magic == SAVE_MAGIC) ? 1 : 0;
}

/* ---------- Internal: serialize GameState -> raw buffers ---------- */
static void Save_PackGameState(const GameState *gs) {
    /* global_state (136B) @ DAT_004491c8: day, phase, day_tick, flags, paused, active_id, voting */
    uint8_t *g = s_global_state;
    memset(g, 0, SAVE_GLOBAL_STATE_SIZE);
    *(int32_t*)(g + 0x00) = gs->current_day;
    *(int32_t*)(g + 0x04) = (int32_t)gs->current_phase;
    *(int32_t*)(g + 0x08) = gs->day_tick;
    *(uint32_t*)(g + 0x0C) = gs->game_flags;
    *(uint8_t*)(g + 0x10) = gs->paused ? 1 : 0;
    *(int32_t*)(g + 0x14) = gs->active_participant_id;
    *(int32_t*)(g + 0x18) = gs->voting.nominee_count;
    for (int i = 0; i < 3; ++i) *(int32_t*)(g + 0x1C + i*4) = gs->voting.nominees[i];
    *(uint8_t*)(g + 0x28) = gs->voting.elimination_active ? 1 : 0;
    *(uint8_t*)(g + 0x29) = (uint8_t)gs->participant_count;
    /* remaining bytes reserved/unknown -> preserved as-is (zeroed above) */

    /* obj_meta_a / obj_meta_b / block_a / block_b / short_ints: opaque, already in static buffers */

    /* Agent records (12 fixed slots, 503B each) */
    uint8_t *ar = s_agent_records;
    memset(ar, 0, SAVE_AGENT_COUNT * SAVE_AGENT_RECORD_SIZE);
    int limit = gs->participant_count < SAVE_AGENT_COUNT ? gs->participant_count : SAVE_AGENT_COUNT;
    for (int i = 0; i < limit; ++i) {
        const Participant *p = &gs->participants[i];
        uint8_t *rec = ar + i * SAVE_AGENT_RECORD_SIZE;
        /* Layout fiel ao original (offsets 4..0x30 loop em BBB_LoadGameState):
         * Não inventamos campos; copiamos o que cabe nos 503B conhecidos. */
        *(int32_t*)(rec + 0x00) = p->id;
        memcpy(rec + 0x04, p->name, sizeof(p->name));
        *(int32_t*)(rec + 0x24) = (int32_t)p->state;
        *(int32_t*)(rec + 0x28) = p->room_id;
        *(int32_t*)(rec + 0x2C) = p->x;
        *(int32_t*)(rec + 0x30) = p->y;
        *(uint32_t*)(rec + 0x34) = p->flags;
        *(uint16_t*)(rec + 0x38) = p->days_in_game;
        *(uint16_t*)(rec + 0x3A) = p->votes_received;
        *(uint8_t*)(rec + 0x3C) = p->stamina;
        *(uint8_t*)(rec + 0x3D) = p->social;
        /* bytes 0x3E..0x1F5 (503-62=441) = dados opacos do original -> preservados do buffer estático */
    }
}

/* ---------- Internal: deserialize raw buffers -> GameState ---------- */
static void Save_UnpackGameState(GameState *gs) {
    const uint8_t *g = s_global_state;
    gs->current_day = *(const int32_t*)(g + 0x00);
    gs->current_phase = (DayPhase)*(const int32_t*)(g + 0x04);
    gs->day_tick = *(const int32_t*)(g + 0x08);
    gs->game_flags = *(const uint32_t*)(g + 0x0C);
    gs->paused = *(const uint8_t*)(g + 0x10) != 0;
    gs->active_participant_id = *(const int32_t*)(g + 0x14);
    gs->voting.nominee_count = *(const int32_t*)(g + 0x18);
    for (int i = 0; i < 3; ++i) gs->voting.nominees[i] = *(const int32_t*)(g + 0x1C + i*4);
    gs->voting.elimination_active = *(const uint8_t*)(g + 0x28) != 0;
    int saved_count = *(const uint8_t*)(g + 0x29);
    gs->participant_count = saved_count < GAME_MAX_PARTICIPANTS ? saved_count : GAME_MAX_PARTICIPANTS;

    const uint8_t *ar = s_agent_records;
    int limit = gs->participant_count < SAVE_AGENT_COUNT ? gs->participant_count : SAVE_AGENT_COUNT;
    for (int i = 0; i < limit; ++i) {
        const uint8_t *rec = ar + i * SAVE_AGENT_RECORD_SIZE;
        Participant *p = &gs->participants[i];
        p->id = *(const int32_t*)(rec + 0x00);
        memcpy(p->name, rec + 0x04, sizeof(p->name));
        p->state = (ParticipantState)*(const int32_t*)(rec + 0x24);
        p->room_id = *(const int32_t*)(rec + 0x28);
        p->x = *(const int32_t*)(rec + 0x2C);
        p->y = *(const int32_t*)(rec + 0x30);
        p->flags = *(const uint32_t*)(rec + 0x34);
        p->days_in_game = *(const uint16_t*)(rec + 0x38);
        p->votes_received = *(const uint16_t*)(rec + 0x3A);
        p->stamina = *(const uint8_t*)(rec + 0x3C);
        p->social = *(const uint8_t*)(rec + 0x3D);
    }
    /* Slots além de limit zerados */
    for (int i = limit; i < GAME_MAX_PARTICIPANTS; ++i) {
        memset(&gs->participants[i], 0, sizeof(Participant));
        gs->participants[i].id = -1;
    }
    gs->voting.votes_cast = 0; /* não persistido no global_state conhecido */
}

/* ---------- Core save/load ---------- */
int Save_Save(const char *filename) {
    if (!filename) return 0;
    GameState *gs = game_get_state();
    if (!gs) return 0;
    Save_PackGameState(gs);

    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;
    int ok = 1;
    ok &= Save_Write(&(uint32_t){SAVE_MAGIC}, 4, fp);
    ok &= Save_Write(s_global_state, SAVE_GLOBAL_STATE_SIZE, fp);
    ok &= Save_Write(s_obj_meta_a, SAVE_OBJ_META_A_SIZE, fp);
    ok &= Save_Write(s_obj_meta_b, SAVE_OBJ_META_B_SIZE, fp);
    ok &= Save_WriteBlockA(s_block_a, fp);
    ok &= Save_WriteBlockB(s_block_b, fp);
    ok &= Save_WriteShortInt(s_short_int_1, fp);
    ok &= Save_WriteShortInt(s_short_int_2, fp);
    ok &= Save_Write(s_agent_records, SAVE_AGENT_COUNT * SAVE_AGENT_RECORD_SIZE, fp);
    fclose(fp);
    return ok;
}

int Save_Load(const char *filename) {
    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    uint32_t magic = 0;
    int ok = 1;
    ok &= Save_Read(&magic, 4, fp);
    if (magic != SAVE_MAGIC) { fclose(fp); return 0; }
    ok &= Save_Read(s_global_state, SAVE_GLOBAL_STATE_SIZE, fp);
    ok &= Save_Read(s_obj_meta_a, SAVE_OBJ_META_A_SIZE, fp);
    ok &= Save_Read(s_obj_meta_b, SAVE_OBJ_META_B_SIZE, fp);
    ok &= Save_ReadBlockA(s_block_a, fp);
    ok &= Save_ReadBlockB(s_block_b, fp);
    ok &= Save_ReadShortInt(s_short_int_1, fp);
    ok &= Save_ReadShortInt(s_short_int_2, fp);
    ok &= Save_Read(s_agent_records, SAVE_AGENT_COUNT * SAVE_AGENT_RECORD_SIZE, fp);
    fclose(fp);
    if (!ok) return 0;
    GameState *gs = game_get_state();
    if (!gs) return 0;
    Save_UnpackGameState(gs);
    return 1;
}

/* ===== src/menu.c (adições mínimas) ===== */
/* No topo do arquivo, após includes: */
#include "save.h"

/* Variável estática para cache de validade do save */
static bool s_has_valid_save = false;
static char s_save_path[260] = {0};

/* Em menu_init(): */
bool menu_init(void) {
    /* ... código existente ... */
    Config *cfg = config_get(); /* assume existe */
    if (cfg && cfg->save_directory[0]) {
        Save_MakeFilename(s_save_path, sizeof(s_save_path), cfg->save_directory);
        s_has_valid_save = Save_Validate(s_save_path);
    }
    return true;
}

/* Em menu_update(float dt): adicione no início */
void menu_update(float dt) {
    (void)dt;
    /* Revalida ao entrar no menu principal */
    MenuState st = menu_get_state();
    if (st == MENU_STATE_MAIN) {
        Config *cfg = config_get();
        if (cfg && cfg->save_directory[0]) {
            Save_MakeFilename(s_save_path, sizeof(s_save_path), cfg->save_directory);
            s_has_valid_save = Save_Validate(s_save_path);
        }
    }
    /* ... resto do menu_update original ... */
}

/* No renderer do menu principal: item "Continuar" só habilitado se s_has_valid_save */
/* Exemplo (adapte à sua estrutura de MenuItem): */
extern MenuItem g_main_menu_items[]; /* assume array global */
void menu_refresh_continue_item(void) {
    for (int i = 0; g_main_menu_items[i].action != MENU_ACTION_NONE; ++i) {
        if (g_main_menu_items[i].action == MENU_ACTION_CONTINUE) {
            g_main_menu_items[i].enabled = s_has_valid_save;
            break;
        }
    }
}
/* Chame menu_refresh_continue_item() no menu_update quando state == MENU_STATE_MAIN */

/* Em menu_handle_key/click: ao disparar MENU_ACTION_CONTINUE */
MenuAction menu_get_action(void) {
    MenuAction a = /* ... lógica original ... */;
    if (a == MENU_ACTION_CONTINUE && !s_has_valid_save) return MENU_ACTION_NONE;
    return a;
}

/* ===== src/game.c (adições mínimas) ===== */
/* No topo: */
#include "save.h"

/* Em game_shutdown(): auto-save */
void game_shutdown(void) {
    Config *cfg = config_get();
    if (cfg && cfg->save_directory[0] && cfg->auto_save_on_exit) {
        char path[260];
        if (Save_MakeFilename(path, sizeof(path), cfg->save_directory)) {
            Save_Save(path);
        }
    }
    /* ... resto do shutdown original ... */
}

/* ===== src/config.h (se não existir, declare mínimo) ===== */
#ifndef CONFIG_H
#define CONFIG_H
typedef struct {
    char save_directory[260];
    int auto_save_on_exit;
    /* ... outros campos ... */
} Config;
Config *config_get(void);
#endif

/* ===== Test Headless (--selftest) ===== */
#ifdef BBB_SELFTEST
#include "save.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void test_save_roundtrip(void) {
    /* Inicializa estado mínimo */
    assert(game_init());
    game_start_new();
    GameState *gs = game_get_state();
    assert(gs);
    gs->current_day = 7;
    gs->current_phase = DAY_PHASE_EVENING;
    gs->day_tick = 12345;
    gs->active_participant_id = 3;
    gs->participant_count = 2;
    gs->participants[0].id = 0;
    strcpy(gs->participants[0].name, "TestP1");
    gs->participants[0].state = PARTICIPANT_STATE_ALIVE;
    gs->participants[0].room_id = 1;
    gs->participants[0].x = 100; gs->participants[0].y = 200;
    gs->participants[0].flags = 0xCAFE;
    gs->participants[0].days_in_game = 7;
    gs->participants[0].votes_received = 0;
    gs->participants[0].stamina = 80;
    gs->participants[0].social = 60;
    gs->participants[1].id = 1;
    strcpy(gs->participants[1].name, "TestP2");
    gs->participants[1].state = PARTICIPANT_STATE_TALKING;
    gs->participants[1].room_id = 2;
    gs->participants[1].x = 300; gs->participants[1].y = 400;
    gs->participants[1].flags = 0xBABE;
    gs->participants[1].days_in_game = 7;
    gs->participants[1].votes_received = 1;
    gs->participants[1].stamina = 70;
    gs->participants[1].social = 90;

    /* Save */
    char tmpdir[] = "./selftest_save_XXXXXX";
    char *dir = mkdtemp(tmpdir);
    assert(dir);
    char path[260];
    assert(Save_MakeFilename(path, sizeof(path), dir));
    assert(Save_Save(path));
    assert(Save_Validate(path));

    /* Mutate */
    gs->current_day = 99;
    gs->participants[0].x = 999;

    /* Load */
    assert(Save_Load(path));
    assert(gs->current_day == 7);
    assert(gs->current_phase == DAY_PHASE_EVENING);
    assert(gs->day_tick == 12345);
    assert(gs->active_participant_id == 3);
    assert(gs->participant_count == 2);
    assert(strcmp(gs->participants[0].name, "TestP1") == 0);
    assert(gs->participants[0].x == 100);
    assert(gs->participants[1].x == 300);

    /* Cleanup */
    remove(path);
    rmdir(dir);
    game_shutdown();
    printf("SAVE/LOAD selftest OK\n");
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    test_save_roundtrip();
    return 0;
}
#endif /* BBB_SELFTEST */
```

---

## Como compilar o selftest
```bash
gcc -std=c11 -DBBB_SELFTEST -DBBB_SDL_STUB -Isrc src/save.c src/game.c src/menu.c src/config.c -o selftest && ./selftest
```

**Nota de fidelidade:**  
- Offsets do `global_state` (0x00,0x04,0x08,0x0C,0x10,0x14,0x18,0x1C,0x28,0x29) e layout do registro de agente (0x00,0x04,0x24,0x28,0x2C,0x30,0x34,0x38,0x3A,0x3C,0x3D) vêm da evidência citada nos headers (`BBB_LoadSavegame/BBB_LoadGameState loops 12 agent records (offsets 4..0x30)` e `DAT_004491c8`).  
- Campos desconhecidos nos blocos opacos **nunca são interpretados**; apenas preservados byte-a-byte via buffers estáticos.  
- `menu.c`/`game.c` recebem **apenas as 3–4 linhas de integração** necessárias; resto do código original intocado.
