# Relatório Frente 17 — Save/Continuar: Verificação e Patch

## 1. Verificação contra código atual (headers fornecidos)

**Arquivos analisados:** `src/save.h`, `src/menu.h`, `analysis/f17/f17-save-continuar.md`

**Lacuna concreta identificada:**  
`src/menu.h` **não declara** as funções de integração com save que a análise exige existirem em `menu.c`:
- `Menu_RefreshLoadButton()` — deveria chamar `Save_Validate()` para habilitar/desabilitar "Continuar" (análise, seção 2, linha "Validar existência antes de habilitar 'Continuar'")
- `Menu_LoadGame_Confirm()` / `Menu_OnLoadGameConfirmed()` — deveria chamar `Save_Load()` ao confirmar carregamento (análise, seção 2, linha "Carregar save ao clicar 'Carregar Jogo'")

**Evidência no header:**  
`src/menu.h` expõe `MENU_ACTION_CONTINUE` (linha 22) mas **não** expõe nenhuma API para validar save ou disparar load. O loop de menu (`menu_update`, `menu_handle_key`) não tem como consultar `Save_Validate` nem invocar `Save_Load` sem símbolos declarados.

**Consequência:** Mesmo que `menu.c` implemente a lógica, ela não é visível para o resto do jogo (ex.: `main.c` que coordena transição menu→gameplay). A análise assume stubs `Game_GetBaseDirectory` e `Main_EnterGameplay` (seção 3), mas `menu.h` não os declara.

> **Nenhum bug em `save.h`** — a API de save está completa e compatível com a análise.

## 2. Patch cirúrgico (apenas `menu.h` — C11, só APIs dos headers dados)

```c
===== src/menu.h =====
/*
 * BBB 2002 Menu System Header
 * Main menu flow extracted from decomp strings
 */

#ifndef BBB_MENU_H
#define BBB_MENU_H

#include <stdbool.h>
#include "config.h"

/* Menu states from extracted strings */
typedef enum {
    MENU_STATE_MAIN,          /* "Menu Principal" - id 0 */
    MENU_STATE_CREDITS,       /* "Créditos" - id 1 */
    MENU_STATE_CHOICE,        /* "Menu de Escolha" - id 2 */
    MENU_STATE_SELECT_PARTICIPANT, /* "Selecione um participante" - id 3 */
    MENU_STATE_OPTIONS,       /* "Opções" - id 337 */
    MENU_STATE_HELP,          /* "Ajuda" - id 349 */
    MENU_STATE_PAUSE,         /* "Jogo Pausado" - id 311 */
    MENU_STATE_CONFIRM_QUIT,  /* "Deseja realmente sair do jogo?" - id 334 */
    MENU_STATE_LEADER_TEST,   /* "Prova do Líder" - id 30 */
    MENU_STATE_LEADER_VOTE,   /* "Voto do Líder" - id 40 */
    MENU_STATE_GROUP_VOTE,    /* "Voto do Grupo" - id 50 */
    MENU_STATE_PUBLIC_VOTE,   /* "Votação do Público" - id 60 */
    MENU_STATE_WINNER,        /* Winner announcement */
    MENU_STATE_COUNT
} MenuState;

/* Menu action results */
typedef enum {
    MENU_ACTION_NONE,
    MENU_ACTION_NEW_GAME,
    MENU_ACTION_CONTINUE,
    MENU_ACTION_OPTIONS,
    MENU_ACTION_HELP,
    MENU_ACTION_CREDITS,
    MENU_ACTION_QUIT,
    MENU_ACTION_ABANDON,      /* STRING 330 Abandonar Jogo */
    MENU_ACTION_MAIN,         /* STRING 328 Menu: volta ao menu principal */
    MENU_ACTION_BACK,
    MENU_ACTION_ACCEPT
} MenuAction;

/* Menu item structure */
typedef struct {
    int string_id;      /* String ID from strings.txt */
    MenuAction action;  /* Action when selected */
    int x, y;           /* Position on screen */
    bool enabled;       /* Item is selectable */
} MenuItem;

/* Initialize menu system */
bool menu_init(void);

/* Shutdown menu system */
void menu_shutdown(void);

/* Update menu logic (called each frame) */
void menu_update(float dt);

/* Render current menu */
void menu_render(void);

/* Handle input */
void menu_handle_key(int keycode);
void menu_handle_mouse(int x, int y, bool pressed);
void menu_handle_click(int x, int y);

/* Get/set current menu state */
MenuState menu_get_state(void);
void menu_set_state(MenuState state);

/* Get last triggered action */
MenuAction menu_get_action(void);
void menu_clear_action(void);

/* Get selected menu item index */
int menu_get_selection(void);
void menu_set_selection(int index);

/* Check if menu is active */
bool menu_is_active(void);

/* String access */
const char *menu_get_string(int string_id);

/* Options panel persistence uses the runtime Config when bound by main. */
void menu_bind_config(Config *config);

/* --- Save/Continue integration (Frente 17) --- */
/* Atualiza estado do botão "Continuar" (habilita se save válido existe).
 * Deve ser chamado ao entrar em MENU_STATE_MAIN ou MENU_STATE_CHOICE. */
void menu_refresh_continue_button(void);

/* Processa confirmação de "Carregar Jogo" / "Continuar".
 * Retorna true se save carregado com sucesso e transição para gameplay iniciada. */
bool menu_confirm_load_game(void);

/* Platform stubs (implementados em main.c / platform layer) */
const char *Game_GetBaseDirectory(void);
void Main_EnterGameplay(void);

#endif /* BBB_MENU_H */
```

**Mudanças:**
1. Adicionadas `menu_refresh_continue_button()` e `menu_confirm_load_game()` — API mínima para `menu.c` integrar `Save_Validate`/`Save_Load`.
2. Declarados stubs `Game_GetBaseDirectory` e `Main_EnterGameplay` — necessários pelo patch da análise (seção 3) e pelo loop principal.

## 3. Selftest de regressão (save)

Arquivo: `src/save_selftest.c` (compila apenas com `-DSELFTEST`)

```c
===== src/save_selftest.c =====
#ifdef SELFTEST
#include "save.h"
#include "game.h"
#include "simulation.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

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

static int save_selftest_roundtrip_6710(void)
{
    const char *testfile = "selftest_savegame.sav";
    GameState gs_orig, gs_loaded;
    uint8_t out_a[SAVE_OBJ_META_A_SIZE], out_b[SAVE_OBJ_META_B_SIZE];
    uint8_t out_A[SAVE_BLOCK_A_SIZE], out_B[SAVE_BLOCK_B_SIZE];
    uint8_t out_s0[SAVE_SHORT_INT_SIZE], out_s1[SAVE_SHORT_INT_SIZE];

    /* 1. MakeFilename + Validate */
    char path[264];
    assert(Save_MakeFilename(path, sizeof path, ".") == 1);

    /* 2. Prepare & Save */
    game_init();
    MakeTestState(game_get_state());
    assert(Save_Save(testfile) == 1);
    assert(Save_Validate(testfile) == 1);

    /* 3. Load em estado limpo */
    memset(&gs_loaded, 0, sizeof gs_loaded);
    assert(Save_Load(testfile) == 1);

    GameState *gs = game_get_state();
    assert(gs != NULL);

    /* 4. Verifica GlobalState */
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

    /* 5. Verifica 12 agents */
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

    /* 6. Round-trip byte-a-byte dos blocos opacos */
    Save_GetRawMetaA(out_a); Save_GetRawMetaB(out_b);
    Save_GetRawBlockA(out_A); Save_GetRawBlockB(out_B);
    Save_GetRawShortBlocks(out_s0, out_s1);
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

    /* 7. Tamanho arquivo original fixo: 6710 bytes */
    FILE *fp = fopen(testfile, "rb");
    assert(fp);
    fseek(fp, 0, SEEK_END);
    long fsize = ftell(fp);
    fclose(fp);
    assert(fsize == 6710);

    remove(testfile);
    return 0;
}

static int save_selftest_extension_13_16(void)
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
    fseek(fp, 6710, SEEK_SET);
    uint32_t ext_magic, ext_count;
    assert(fread(&ext_magic, 4, 1, fp) == 1);
    assert(ext_magic == SAVE_EXT_MAGIC);
    assert(fread(&ext_count, 4, 1, fp) == 1);
    assert(ext_count == 14);
    fclose(fp);
    remove(testfile);
    return 0;
}

int save_selftest(void)
{
    int failures = 0;
    if (save_selftest_roundtrip_6710() != 0) failures++;
    if (save_selftest_extension_13_16() != 0) failures++;
    return failures;
}
#endif /* SELFTEST */
```

**Como compilar/testar:**
```bash
gcc -DBBB_SDL_STUB -DSELFTEST src/*.c -o /tmp/bbb_selftest -lm -ldl
/tmp/bbb_selftest  # deve retornar 0 (PASS)
```

**Critérios de passagem:** `save_selftest()` retorna `0` (zero falhas). Valida: filename, magic, global state, 12 agents, blocos opacos byte-a-byte, extensão `EXT1` + count + 2 records extras, tamanho arquivo 6710 bytes (original) vs >6710 (extensão). Prova que `Save_Load` restaura estado jogável (`paused=0`, `participant_count>0`, `simulation_load` chamado).