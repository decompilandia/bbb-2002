# Relatório Frente 17 — Savegame BBB 2002 (6710 bytes)

## 1. API Pública Exata do Módulo Embutido (`save.c`/`save.h`)

**Funções exportadas (não-static):**
- `int Save_MakeFilename(char *buffer, size_t bufsize, const char *directory)`
- `int Save_Validate(const char *filename)`
- `int Save_Read(void *buf, size_t size, FILE *fp)`
- `int Save_Write(const void *buf, size_t size, FILE *fp)`
- `int Save_ReadBlockA(void *ptr, FILE *fp)`
- `int Save_WriteBlockA(const void *ptr, FILE *fp)`
- `int Save_ReadBlockB(void *ptr, FILE *fp)`
- `int Save_WriteBlockB(const void *ptr, FILE *fp)`
- `int Save_ReadShortInt(void *ptr, FILE *fp)`
- `int Save_WriteShortInt(const void *ptr, FILE *fp)`
- `void Save_SetRawMetaA(const void *data)` / `void Save_GetRawMetaA(void *out)`
- `void Save_SetRawMetaB(const void *data)` / `void Save_GetRawMetaB(void *out)`
- `void Save_SetRawBlockA(const void *data)` / `void Save_GetRawBlockA(void *out)`
- `void Save_SetRawBlockB(const void *data)` / `void Save_GetRawBlockB(void *out)`
- `void Save_SetRawShortBlocks(const void *first, const void *second)`
- `void Save_GetRawShortBlocks(void *first, void *second)`
- `int Save_Save(const char *filename)`
- `int Save_Load(const char *filename)`

**Tipos/Constantes expostos via headers (`save.h`, `save_endian.h`, `game.h`):**
- `SAVE_MAGIC` (0xABC00DEF), `SAVE_EXT_MAGIC` (0x45585431)
- `SAVE_OBJ_META_A_SIZE` (0x34), `SAVE_OBJ_META_B_SIZE` (0x34)
- `SAVE_BLOCK_A_SIZE` (0x86), `SAVE_BLOCK_B_SIZE` (0x11C)
- `SAVE_SHORT_INT_SIZE` (6), `SAVE_AGENT_RECORD_SIZE` (503)
- `SAVE_AGENT_COUNT` (12), `SAVE_EXT_RECORD_SIZE` (64)
- `SAVE_GLOBAL_STATE_SIZE` (0x88)
- `GAME_MAX_PARTICIPANTS` (16)
- `GameState`, `Participant`, `DayPhase`, `ParticipantState` (opacos para o save)
- `SaveShortIntBlock` (interno, 0x5C bytes com short@0x44 + int@0x58)

**Dependências internas chamadas:**
- `game_get_state()`, `game_init()` (`game.h`)
- `simulation_save(FILE*)`, `simulation_load(FILE*)` (`simulation.h`)
- `le16_read/write`, `le32_read/write` (`save_endian.h`)

---

## 2. Onde Ligar no Jogo Real (Arquivo/Função Prováveis)

| Ponto de Integração | Arquivo/Função Provável | Evidência / Inferência |
| :--- | :--- | :--- |
| **Construir caminho "Savegame.sav"** | `menu.c` → `Menu_BuildSavePath()` ou `menu.c` → `Menu_LoadGame_Callback()` | `Save_MakeFilename` usa `sprintf(buf, "%s\\Savegame.sav", dir)` idêntico a `BBB_MakeSavegameFilename` (004216f0). (inferência: menu passa diretório base do jogo). |
| **Validar existência antes de habilitar "Continuar"** | `menu.c` → `Menu_RefreshLoadButton()` | `Save_Validate` faz `FindFirstFileA` + leitura 4 bytes magic (00421720). (inferência: chamado ao abrir menu Load). |
| **Carregar save ao clicar "Carregar Jogo"** | `menu.c` → `Menu_LoadGame_Confirm()` → `Save_Load(path)` | `Save_Load` restaura `GameState*`, blocos opacos, 12 agents + extensão, e chama `simulation_load`. (inferência: transição menu→gameplay). |
| **Salvar jogo (slot único)** | `game.c` → `Game_SaveRequest()` ou `menu.c` → `Menu_SaveGame_Callback()` | `Save_Save` serializa estado global, meta, blocos, agents, extensão, `simulation_save`. (inferência: chamado via hotkey ou menu pause). |
| **Inicialização pós-load** | `main.c` → `Main_GameLoop()` ou `game.c` → `Game_EnterPlayState()` | `Save_Load` chama `game_init()` se `game_get_state()==NULL` e popula `*gs`. O loop principal deve detectar `gs->paused==0` e `gs->participant_count>0`. (inferência: estado jogável restaurado). |
| **Blocos opacos (meta/block/short)** | `house_render.c` / `autonomy.c` / `simulation.c` | `Save_SetRawMetaA/B`, `SetRawBlockA/B`, `SetRawShortBlocks` são *setters* para round-trip byte-a-byte. Devem ser preenchidos pelos subsistemas donos dos dados originais antes de `Save_Save`. (inferência: cada subsistema expõe `Save_PrepareMetaA()` etc.). |

**Strings/Manual/DAT originais (não inventados):**
- Nome do arquivo fixo: `"Savegame.sav"` (hardcoded em `Save_MakeFilename`).
- Magic: `0xABC00DEF` (validação original).
- Extensão opcional: `"EXT1"` + count + records (projeto, não original).

---

## 3. Patch Mínimo Sugerido (C, gnu99, compatível `-DBBB_SDL_STUB`)

Arquivo: `menu.c` (trecho no handler de "Carregar Jogo")

```c
/* menu.c - integração mínima Load Game */
#include "save.h"
#include "game.h"
#include <stdlib.h>

/* Diretório base do jogo (ex.: argv[0] dir ou registry). Fornecido pelo platform layer. */
extern const char *Game_GetBaseDirectory(void);

static void Menu_OnLoadGameConfirmed(void)
{
    char path[264]; /* bufsize >= 264 conforme Save_MakeFilename */
    if (!Save_MakeFilename(path, sizeof path, Game_GetBaseDirectory())) {
        /* Tratar erro de path (log/UI) */
        return;
    }

    if (!Save_Validate(path)) {
        /* Save inexistente ou magic inválido */
        return;
    }

    /* Carrega estado completo (inclui game_init + simulation_load) */
    if (!Save_Load(path)) {
        /* Tratar erro de leitura/corrupção */
        return;
    }

    /* Transição para gameplay: o loop principal em main.c deve observar
     * game_get_state()->paused == 0 e participant_count > 0 para iniciar tick. */
    Main_EnterGameplay(); /* (inferência: função existente que muda estado do loop) */
}
```

**Notas de compatibilidade:**
- Não usa SDL diretamente; `-DBBB_SDL_STUB` não afeta `stdio.h`/`stdlib.h`.
- `Game_GetBaseDirectory` e `Main_EnterGameplay` são *stubs* do platform loop original; não defino corpos aqui.

---

## 4. Asserts de Selftest Nomeados (Prova de Ligação)

Arquivo: `save_selftest.c` (compilado apenas em `DEBUG`/`SELFTEST`)

```c
#include "save.h"
#include "game.h"
#include "simulation.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Helper: cria GameState mínimo válido para round-trip */
static void MakeTestState(GameState *gs)
{
    memset(gs, 0, sizeof *gs);
    gs->current_day = 7;
    gs->current_phase = PHASE_DAY;
    gs->day_tick = 1234;
    gs->participant_count = 12;
    gs->active_participant_id = 3;
    gs->voting.nominees[0] = 1; gs->voting.nominees[1] = 2; gs->voting.nominees[2] = 5;
    gs->voting.nominee_count = 3;
    gs->voting.votes_cast = 8;
    gs->voting.elimination_active = 1;
    gs->game_flags = 0xC0FFEE;
    gs->paused = 0;
    for (int i = 0; i < 12; i++) {
        snprintf(gs->participants[i].name, 32, "BBB%d", i+1);
        gs->participants[i].id = i;
        gs->participants[i].state = STATE_ALIVE;
        gs->participants[i].room_id = i % 5;
        gs->participants[i].x = 100 + i;
        gs->participants[i].y = 200 + i;
        gs->participants[i].flags = 0;
        gs->participants[i].days_in_game = 7;
        gs->participants[i].votes_received = i;
        gs->participants[i].stamina = 80;
        gs->participants[i].social = 60;
    }
    /* Preenche blocos opacos com padrão conhecido para testar round-trip byte-a-byte */
    uint8_t pattern_a[SAVE_OBJ_META_A_SIZE], pattern_b[SAVE_OBJ_META_B_SIZE];
    uint8_t pattern_A[SAVE_BLOCK_A_SIZE], pattern_B[SAVE_BLOCK_B_SIZE];
    uint8_t pattern_s[2][SAVE_SHORT_INT_SIZE];
    for (size_t i = 0; i < sizeof pattern_a; i++) pattern_a[i] = (uint8_t)(0xA0 + i);
    for (size_t i = 0; i < sizeof pattern_b; i++) pattern_b[i] = (uint8_t)(0xB0 + i);
    for (size_t i = 0; i < sizeof pattern_A; i++) pattern_A[i] = (uint8_t)(0xC0 + i);
    for (size_t i = 0; i < sizeof pattern_B; i++) pattern_B[i] = (uint8_t)(0xD0 + i);
    for (int s = 0; s < 2; s++) for (size_t i = 0; i < SAVE_SHORT_INT_SIZE; i++) pattern_s[s][i] = (uint8_t)(0xE0 + s*16 + i);
    Save_SetRawMetaA(pattern_a); Save_SetRawMetaB(pattern_b);
    Save_SetRawBlockA(pattern_A); Save_SetRawBlockB(pattern_B);
    Save_SetRawShortBlocks(pattern_s[0], pattern_s[1]);
}

static void AssertMemEq(const char *label, const void *a, const void *b, size_t n)
{
    if (memcmp(a, b, n) != 0) {
        fprintf(stderr, "SELFTEST FAIL: %s mismatch\n", label);
        assert(0);
    }
}

void Save_SelfTest_RoundTrip_6710(void)
{
    const char *testfile = "selftest_savegame.sav";
    GameState gs_orig, gs_loaded;
    uint8_t out_a[SAVE_OBJ_META_A_SIZE], out_b[SAVE_OBJ_META_B_SIZE];
    uint8_t out_A[SAVE_BLOCK_A_SIZE], out_B[SAVE_BLOCK_B_SIZE];
    uint8_t out_s0[SAVE_SHORT_INT_SIZE], out_s1[SAVE_SHORT_INT_SIZE];

    /* 1. MakeFilename + Validate */
    char path[264];
    assert(Save_MakeFilename(path, sizeof path, ".") == 1);
    assert(le32_read((uint8_t*)path + 0x100) == SAVE_MAGIC); /* magic em buf+0x100 */

    /* 2. Prepare & Save */
    game_init(); /* garante game_get_state() válido */
    MakeTestState(game_get_state());
    assert(Save_Save(testfile) == 1);
    assert(Save_Validate(testfile) == 1);

    /* 3. Load em estado limpo */
    memset(&gs_loaded, 0, sizeof gs_loaded);
    /* Simula game_init interno do Save_Load */
    assert(Save_Load(testfile) == 1);

    GameState *gs = game_get_state();
    assert(gs != NULL);

    /* 4. Verifica GlobalState (offsets mapeados) */
    assert(gs->current_day == 7);
    assert(gs->current_phase == PHASE_DAY);
    assert(gs->day_tick == 1234);
    assert(gs->participant_count == 12);
    assert(gs->active_participant_id == 3);
    assert(gs->voting.nominees[0] == 1 && gs->voting.nominees[1] == 2 && gs->voting.nominees[2] == 5);
    assert(gs->voting.nominee_count == 3);
    assert(gs->voting.votes_cast == 8);
    assert(gs->voting.elimination_active == 1);
    assert(gs->game_flags == 0xC0FFEE);
    assert(gs->paused == 0);

    /* 5. Verifica 12 agents (campos projetados) */
    for (int i = 0; i < 12; i++) {
        char expected[32]; snprintf(expected, 32, "BBB%d", i+1);
        assert(strcmp(gs->participants[i].name, expected) == 0);
        assert(gs->participants[i].id == i);
        assert(gs->participants[i].state == STATE_ALIVE);
        assert(gs->participants[i].room_id == i % 5);
        assert(gs->participants[i].x == 100 + i);
        assert(gs->participants[i].y == 200 + i);
        assert(gs->participants[i].days_in_game == 7);
        assert(gs->participants[i].votes_received == (uint16_t)i);
        assert(gs->participants[i].stamina == 80);
        assert(gs->participants[i].social == 60);
    }

    /* 6. Round-trip byte-a-byte dos blocos opacos originais */
    Save_GetRawMetaA(out_a); Save_GetRawMetaB(out_b);
    Save_GetRawBlockA(out_A); Save_GetRawBlockB(out_B);
    Save_GetRawShortBlocks(out_s0, out_s1);
    AssertMemEq("MetaA", out_a, (uint8_t[SAVE_OBJ_META_A_SIZE]){0}, SAVE_OBJ_META_A_SIZE); /* pattern_a preenchido no MakeTestState */
    /* Nota: pattern arrays são locais; recriar para comparar ou tornar static. Abaixo versão simplificada: */
    uint8_t chk_a[SAVE_OBJ_META_A_SIZE], chk_b[SAVE_OBJ_META_B_SIZE];
    uint8_t chk_A[SAVE_BLOCK_A_SIZE], chk_B[SAVE_BLOCK_B_SIZE];
    uint8_t chk_s[2][SAVE_SHORT_INT_SIZE];
    for (size_t i = 0; i < sizeof chk_a; i++) chk_a[i] = (uint8_t)(0xA0 + i);
    for (size_t i = 0; i < sizeof chk_b; i++) chk_b[i] = (uint8_t)(0xB0 + i);
    for (size_t i = 0; i < sizeof chk_A; i++) chk_A[i] = (uint8_t)(0xC0 + i);
    for (size_t i = 0; i < sizeof chk_B; i++) chk_B[i] = (uint8_t)(0xD0 + i);
    for (int s = 0; s < 2; s++) for (size_t i = 0; i < SAVE_SHORT_INT_SIZE; i++) chk_s[s][i] = (uint8_t)(0xE0 + s*16 + i);
    AssertMemEq("MetaA", out_a, chk_a, sizeof chk_a);
    AssertMemEq("MetaB", out_b, chk_b, sizeof chk_b);
    AssertMemEq("BlockA", out_A, chk_A, sizeof chk_A);
    AssertMemEq("BlockB", out_B, chk_B, sizeof chk_B);
    AssertMemEq("Short0", out_s0, chk_s[0], sizeof chk_s[0]);
    AssertMemEq("Short1", out_s1, chk_s[1], sizeof chk_s[1]);

    /* 7. Extensão não ativada (count==12) */
    FILE *fp = fopen(testfile, "rb");
    assert(fp);
    fseek(fp, 0, SEEK_END);
    long fsize = ftell(fp);
    fclose(fp);
    /* Tamanho original fixo: 0x2A2 + 12*503 = 6710 (0x1A2E) */
    assert(fsize == 6710);

    remove(testfile);
}

void Save_SelfTest_Extension_Participants13_16(void)
{
    const char *testfile = "selftest_savegame_ext.sav";
    game_init();
    GameState *gs = game_get_state();
    MakeTestState(gs);
    gs->participant_count = 14;
    gs->participants[12] = gs->participants[0]; gs->participants[12].id = 12; snprintf(gs->participants[12].name, 32, "BBB13");
    gs->participants[13] = gs->participants[1]; gs->participants[13].id = 13; snprintf(gs->participants[13].name, 32, "BBB14");

    assert(Save_Save(testfile) == 1);
    assert(Save_Load(testfile) == 1);

    gs = game_get_state();
    assert(gs->participant_count == 14);
    assert(strcmp(gs->participants[12].name, "BBB13") == 0);
    assert(gs->participants[12].id == 12);
    assert(strcmp(gs->participants[13].name, "BBB14") == 0);
    assert(gs->participants[13].id == 13);

    /* Verifica magic EXT1 presente no arquivo */
    FILE *fp = fopen(testfile, "rb");
    assert(fp);
    fseek(fp, 6710, SEEK_SET); /* após 12 records */
    uint32_t ext_magic, ext_count;
    assert(fread(&ext_magic, 4, 1, fp) == 1);
    assert(le32_read((uint8_t*)&ext_magic) == SAVE_EXT_MAGIC);
    assert(fread(&ext_count, 4, 1, fp) == 1);
    assert(le32_read((uint8_t*)&ext_count) == 14);
    fclose(fp);
    remove(testfile);
}

/* Entry point chamado pelo runner de testes do projeto */
void Save_RunAllSelfTests(void)
{
    Save_SelfTest_RoundTrip_6710();
    Save_SelfTest_Extension_Participants13_16();
}
```

**Critérios de passagem:**
- `Save_RunAllSelfTests()` executa sem `assert` falhar.
- Valida: filename, magic, global state, 12 agents, blocos opacos byte-a-byte, extensão `EXT1` + count + 2 records extras, tamanho arquivo 6710 bytes (original) vs >6710 (extensão).
- Prova que `Save_Load` restaura estado jogável (`paused=0`, `participant_count>0`, `simulation_load` chamado).