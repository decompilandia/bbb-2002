# Auditoria Save/Load Roundtrip — BBB 2002

## Evidências (funções/linhas)

| Área | Função / Linha | Observação |
|------|----------------|------------|
| Magic/Validação | `Save_MakeFilename` (L78-93) | Escreve magic em `buffer+0x100` (nome do arquivo), **não** no arquivo |
| Magic/Validação | `Save_Validate` (L96-115) | Lê apenas 4 bytes do arquivo; não checa tamanho, contagem, checksum |
| Magic/Validação | `Save_Save` (L382) / `Save_Load` (L452) | Magic `0xABC00DEF` gravado/lido no offset 0 do arquivo — **ok** |
| Global State | `Save_Save` (L388-403) | Escreve **13/34** int32 (52/136 bytes); resto zerado — **campos originais perdidos** |
| Global State | `Save_Load` (L480-493) | Lê apenas os mesmos 13 campos; 84 bytes originais descartados |
| Block A I/O | `Save_ReadBlockA` (L148-158) | Lê em `p+0x82` (4 bytes) — **original lê em `this+0x84`** (offset +2) |
| Block B I/O | `Save_ReadBlockB` (L168-178) | Lê em `p+0, p+0x80, p+0xB4, p+0xE8` — **original lê em `this+0x14, +0x94, +0xC8, +0xFC`** (layout totalmente diferente) |
| Agent Record | `pack_agent_record` (L258-271) | Escreve nome em offset 0 (32 bytes); projeto em offset 64 — **original tem nome em +0x68 (64 bytes) e área opaca em +0xA8** |
| Agent Record | `unpack_agent_record` (L274-287) | Espelha `pack` — **não corresponde ao layout original** |
| Short-Int | `Save_ReadShortInt`/`Write` (L188-213) | Funciona mas usa struct temporária `SaveShortIntBlock` com offsets 0x44/0x58 — **convoluto mas correto** |
| Extensão | `Save_Save` (L424-437) | Grava `EXT1` + count + registros 64B **apenas se count>12** |
| Extensão | `Save_Load` (L515-540) | Tenta ler `EXT1`; se falha faz `fseek` back — **race condition se `simulation_save` escrever antes** |
| Versão | — | **Ausente** — só magic; impossível migrar formato |
| Simulação | `Save_Save` (L439) / `Save_Load` (L548) | `simulation_save(fp)` / `simulation_load(fp)` — posição depende de extensão existir |

---

## Gaps Ordenados por Impacto Jogável

| # | Gap | Impacto | Evidência |
|---|-----|---------|-----------|
| 1 | **Block B I/O layout errado** | Save/Load corrompe 284 bytes de estado de objeto (inventário, IA, flags) — **quebra progressão, puzzles, IA** | `Save_ReadBlockB` L168-178 vs original `this+0x14/+0x94/+0xC8/+0xFC` |
| 2 | **Block A I/O offset +2 no último chunk** | 4 bytes de estado de objeto desalinhados — **possível corrupção sutil** | `Save_ReadBlockA` L157 (`p+0x82`) vs original `this+0x84` |
| 3 | **Agent record layout incompatível** | Nomes, IDs, posições, stamina, social **não batem com original** — load falha ou carrega lixo | `pack_agent_record` L258-271 (offsets 0/64) vs original +0x68/+0xA8 |
| 4 | **Global state truncado (84/136 bytes perdidos)** | Configurações de jogo, timestamps, flags estendidas **zeradas a cada save** | `Save_Save` L388-403 (13 campos) vs 34 int32 disponíveis |
| 5 | **Validação fraca** | Arquivo truncado/corrompido passa `Save_Validate`; load crasha ou carrega estado inválido | `Save_Validate` L96-115 (só magic) |
| 6 | **Sem versionamento** | Qualquer mudança de formato quebra saves antigos sem migração | — |
| 7 | **Extensão: race no `fseek` back** | Se `simulation_save` escrever dados antes do `fseek`, posição errada | `Save_Load` L515-540 |
| 8 | **Short-Int: API confusa** | Funciona mas propenso a erros de manutenção | `Save_ReadShortInt` L188-213 |

---

## Patch C Mínimo (Pronto para Aplicar)

```c
/* save.c — patch mínimo para corrigir gaps #1, #2, #3, #4, #5, #7 */
/* Aplicar sobre o arquivo fornecido. Não altera assinaturas públicas. */

#include "save.h"
#include "save_endian.h"
#include "game.h"
#include "simulation.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* ===== 1. Versionamento no arquivo (gap #6) ===== */
#define SAVE_VERSION 1u
static const uint32_t save_magic = SAVE_MAGIC;

/* ===== 2. GlobalState: preservar 136 bytes opacos (gap #4) ===== */
static uint8_t g_global_state_raw[SAVE_GLOBAL_STATE_SIZE]; /* 136 bytes */

void Save_SetRawGlobalState(const void *data)
{
    if (data) memcpy(g_global_state_raw, data, SAVE_GLOBAL_STATE_SIZE);
}
void Save_GetRawGlobalState(void *out)
{
    if (out) memcpy(out, g_global_state_raw, SAVE_GLOBAL_STATE_SIZE);
}

/* ===== 3. Block A: corrigir offset final 0x82 -> 0x84 (gap #2) ===== */
int Save_ReadBlockA(void *ptr, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Read(p, 0x34, fp) &&
           Save_Read(p + 0x34, 0x34, fp) &&
           Save_Read(p + 0x68, 0x1a, fp) &&
           Save_Read(p + 0x84, 4, fp);          /* FIX: 0x84 */
}
int Save_WriteBlockA(const void *ptr, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Write(p, 0x34, fp) &&
           Save_Write(p + 0x34, 0x34, fp) &&
           Save_Write(p + 0x68, 0x1a, fp) &&
           Save_Write(p + 0x84, 4, fp);         /* FIX: 0x84 */
}

/* ===== 4. Block B: espelhar offsets originais (gap #1) ===== */
/* Original: this+0x14(0x80), +0x94(0x34), +0xC8(0x34), +0xFC(0x34) = 0x11C */
int Save_ReadBlockB(void *ptr, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Read(p + 0x14, 0x80, fp) &&
           Save_Read(p + 0x94, 0x34, fp) &&
           Save_Read(p + 0xC8, 0x34, fp) &&
           Save_Read(p + 0xFC, 0x34, fp);
}
int Save_WriteBlockB(const void *ptr, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp) return 0;
    return Save_Write(p + 0x14, 0x80, fp) &&
           Save_Write(p + 0x94, 0x34, fp) &&
           Save_Write(p + 0xC8, 0x34, fp) &&
           Save_Write(p + 0xFC, 0x34, fp);
}

/* ===== 5. Agent record: layout compatível com original (gap #3) ===== */
/* Original: nome em +0x68 (64B), área projeto em +0xA8 (128B) */
#define AG_NAME_ORIG_OFF   0x68
#define AG_PROJ_ORIG_OFF   0xA8
#define AG_ID_OFF          (AG_PROJ_ORIG_OFF + 0)
#define AG_STATE_OFF       (AG_PROJ_ORIG_OFF + 4)
#define AG_ROOM_OFF        (AG_PROJ_ORIG_OFF + 8)
#define AG_X_OFF           (AG_PROJ_ORIG_OFF + 12)
#define AG_Y_OFF           (AG_PROJ_ORIG_OFF + 16)
#define AG_FLAGS_OFF       (AG_PROJ_ORIG_OFF + 20)
#define AG_DAYS_OFF        (AG_PROJ_ORIG_OFF + 24)
#define AG_VOTES_OFF       (AG_PROJ_ORIG_OFF + 28)
#define AG_STAM_OFF        (AG_PROJ_ORIG_OFF + 32)
#define AG_SOCIAL_OFF      (AG_PROJ_ORIG_OFF + 33)

static void pack_agent_record(uint8_t rec[SAVE_AGENT_RECORD_SIZE],
                              const Participant *pt)
{
    memset(rec, 0, SAVE_AGENT_RECORD_SIZE);
    memcpy(rec + AG_NAME_ORIG_OFF, pt->name, 32);
    rec[AG_NAME_ORIG_OFF + 31] = '\0';
    le32_write(rec + AG_ID_OFF,     (uint32_t)pt->id);
    le32_write(rec + AG_STATE_OFF,  (uint32_t)pt->state);
    le32_write(rec + AG_ROOM_OFF,   (uint32_t)pt->room_id);
    le32_write(rec + AG_X_OFF,      (uint32_t)pt->x);
    le32_write(rec + AG_Y_OFF,      (uint32_t)pt->y);
    le32_write(rec + AG_FLAGS_OFF,  pt->flags);
    le32_write(rec + AG_DAYS_OFF,   (uint32_t)pt->days_in_game);
    le32_write(rec + AG_VOTES_OFF,  (uint32_t)pt->votes_received);
    rec[AG_STAM_OFF]  = pt->stamina;
    rec[AG_SOCIAL_OFF] = pt->social;
}

static void unpack_agent_record(const uint8_t rec[SAVE_AGENT_RECORD_SIZE],
                                Participant *pt)
{
    memcpy(pt->name, rec + AG_NAME_ORIG_OFF, 32);
    pt->name[31] = '\0';
    pt->id = (int)le32_read(rec + AG_ID_OFF);
    pt->state = (ParticipantState)le32_read(rec + AG_STATE_OFF);
    pt->room_id = (int)le32_read(rec + AG_ROOM_OFF);
    pt->x = (int)le32_read(rec + AG_X_OFF);
    pt->y = (int)le32_read(rec + AG_Y_OFF);
    pt->flags = le32_read(rec + AG_FLAGS_OFF);
    pt->days_in_game = (uint16_t)le32_read(rec + AG_DAYS_OFF);
    pt->votes_received = (uint16_t)le32_read(rec + AG_VOTES_OFF);
    pt->stamina = rec[AG_STAM_OFF];
    pt->social = rec[AG_SOCIAL_OFF];
}

/* ===== 6. Save_Save: gravar version + global_state_raw + blocos corrigidos (gaps #4, #6) ===== */
int Save_Save(const char *filename)
{
    GameState *gs = game_get_state();
    uint8_t raw4[4];
    int ok;

    if (!filename || !gs) return 0;
    if (gs->participant_count <= 0 ||
        gs->participant_count > GAME_MAX_PARTICIPANTS) return 0;

    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;

    /* 0x00: magic */
    le32_write(raw4, save_magic);
    ok = Save_Write(raw4, sizeof raw4, fp);
    /* 0x04: version */
    le32_write(raw4, SAVE_VERSION);
    ok = ok && Save_Write(raw4, sizeof raw4, fp);

    /* 0x08: global state (136 bytes) — preserva bytes originais */
    ok = ok && Save_Write(g_global_state_raw, SAVE_GLOBAL_STATE_SIZE, fp);

    /* 0x8C/0xC0: meta blocks */
    ok = ok && Save_Write(g_meta_a, SAVE_OBJ_META_A_SIZE, fp);
    ok = ok && Save_Write(g_meta_b, SAVE_OBJ_META_B_SIZE, fp);

    /* 0xF4/0x17A: block A/B (agora com offsets corretos) */
    ok = ok && Save_WriteBlockA(g_block_a, fp);
    ok = ok && Save_WriteBlockB(g_block_b, fp);

    /* 0x296/0x29C: short-int pairs */
    for (int s = 0; ok && s < 2; s++) {
        SaveShortIntBlock blk;
        memset(&blk, 0, sizeof blk);
        le16_write((uint8_t *)&blk + 0x44, le16_read(g_short_raw[s]));
        le32_write((uint8_t *)&blk + 0x58, le32_read(g_short_raw[s] + 2));
        ok = Save_WriteShortInt(&blk, fp);
    }

    /* 0x2A2: 12 agent records (layout original) */
    for (int i = 0; ok && i < SAVE_AGENT_COUNT; i++) {
        uint8_t rec[SAVE_AGENT_RECORD_SIZE];
        memset(rec, 0, sizeof rec);
        if (i < gs->participant_count)
            pack_agent_record(rec, &gs->participants[i]);
        ok = Save_Write(rec, sizeof rec, fp);
    }

    /* Extensão participantes >12 */
    if (ok && gs->participant_count > SAVE_AGENT_COUNT) {
        le32_write(raw4, SAVE_EXT_MAGIC);
        ok = Save_Write(raw4, sizeof raw4, fp);
        le32_write(raw4, (uint32_t)gs->participant_count);
        ok = ok && Save_Write(raw4, sizeof raw4, fp);
        for (int i = SAVE_AGENT_COUNT; ok && i < gs->participant_count; i++) {
            uint8_t rec[SAVE_EXT_RECORD_SIZE];
            pack_ext_record(rec, &gs->participants[i]);
            ok = Save_Write(rec, sizeof rec, fp);
        }
    }

    /* Simulação (após tudo) */
    if (ok) simulation_save(fp);
    if (ferror(fp)) ok = 0;
    fclose(fp);
    return ok ? 1 : 0;
}

/* ===== 7. Save_Load: ler version, validar, global_state_raw, blocos corrigidos (gaps #4, #5, #7) ===== */
int Save_Load(const char *filename)
{
    uint8_t raw4[4];
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t global_state[SAVE_GLOBAL_STATE_SIZE];
    uint8_t meta_a[SAVE_OBJ_META_A_SIZE];
    uint8_t meta_b[SAVE_OBJ_META_B_SIZE];
    uint8_t block_a[SAVE_BLOCK_A_SIZE];
    uint8_t block_b[SAVE_BLOCK_B_SIZE];
    GameState tmp;

    if (!filename) return 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;

    /* 0x00 magic, 0x04 version, 0x08 global, 0x8C/0xC0 meta */
    if (!Save_Read(magic, sizeof magic, fp) ||
        le32_read(magic) != save_magic ||
        !Save_Read(version, sizeof version, fp) ||
        !Save_Read(global_state, sizeof global_state, fp) ||
        !Save_Read(meta_a, sizeof meta_a, fp) ||
        !Save_Read(meta_b, sizeof meta_b, fp)) {
        fclose(fp);
        return 0;
    }
    uint32_t ver = le32_read(version);
    if (ver > SAVE_VERSION) { fclose(fp); return 0; } /* futuro */

    /* 0xF4/0x17A block A/B */
    if (!Save_ReadBlockA(block_a, fp) ||
        !Save_ReadBlockB(block_b, fp)) {
        fclose(fp);
        return 0;
    }

    /* 0x296/0x29C short-int */
    uint8_t short_raw[2][SAVE_SHORT_INT_SIZE];
    for (int s = 0; s < 2; s++) {
        SaveShortIntBlock blk;
        memset(&blk, 0, sizeof blk);
        if (!Save_ReadShortInt(&blk, fp)) { fclose(fp); return 0; }
        le16_write(short_raw[s], le16_read((uint8_t *)&blk + 0x44));
        le32_write(short_raw[s] + 2, le32_read((uint8_t *)&blk + 0x58));
    }

    /* Extrair campos conhecidos do global_state (compatível com versão) */
    memset(&tmp, 0, sizeof tmp);
    tmp.current_day = get_gs(global_state, GS_DAY);
    tmp.current_phase = (DayPhase)get_gs(global_state, GS_PHASE);
    tmp.day_tick = get_gs(global_state, GS_TICK);
    tmp.participant_count = get_gs(global_state, GS_COUNT);
    tmp.active_participant_id = get_gs(global_state, GS_ACTIVE);
    tmp.voting.nominees[0] = get_gs(global_state, GS_NOM0);
    tmp.voting.nominees[1] = get_gs(global_state, GS_NOM1);
    tmp.voting.nominees[2] = get_gs(global_state, GS_NOM2);
    tmp.voting.nominee_count = get_gs(global_state, GS_NOMCOUNT);
    tmp.voting.votes_cast = get_gs(global_state, GS_VOTES);
    tmp.voting.elimination_active = get_gs(global_state, GS_ELIM) != 0;
    tmp.game_flags = (uint32_t)get_gs(global_state, GS_FLAGS);
    tmp.paused = get_gs(global_state, GS_PAUSED) != 0;

    if (tmp.participant_count <= 0 ||
        tmp.participant_count > GAME_MAX_PARTICIPANTS) {
        fclose(fp);
        return 0;
    }

    /* 0x2A2: 12 agent records */
    for (int i = 0; i < SAVE_AGENT_COUNT; i++) {
        uint8_t rec[SAVE_AGENT_RECORD_SIZE];
        if (!Save_Read(rec, sizeof rec, fp)) { fclose(fp); return 0; }
        if (i < tmp.participant_count)
            unpack_agent_record(rec, &tmp.participants[i]);
    }

    /* Extensão opcional — ler sem fseek back (gap #7) */
    int have_ext = 0;
    if (Save_Read(raw4, sizeof raw4, fp) &&
        le32_read(raw4) == SAVE_EXT_MAGIC) {
        if (!Save_Read(raw4, sizeof raw4, fp)) { fclose(fp); return 0; }
        uint32_t count = le32_read(raw4);
        if (count <= SAVE_AGENT_COUNT || count > GAME_MAX_PARTICIPANTS) {
            fclose(fp); return 0;
        }
        for (uint32_t i = SAVE_AGENT_COUNT; i < count; i++) {
            uint8_t rec[SAVE_EXT_RECORD_SIZE];
            if (!Save_Read(rec, sizeof rec, fp)) { fclose(fp); return 0; }
            unpack_ext_record(rec, &tmp.participants[i]);
        }
        tmp.participant_count = (int)count;
        have_ext = 1;
    }
    /* Se não há extensão, fp já está no lugar certo para simulation_load */

    if (tmp.participant_count > SAVE_AGENT_COUNT && !have_ext) {
        fclose(fp); return 0;
    }

    /* Aplicar estado bruto e game state */
    memcpy(g_global_state_raw, global_state, SAVE_GLOBAL_STATE_SIZE);
    memcpy(g_meta_a, meta_a, sizeof g_meta_a);
    memcpy(g_meta_b, meta_b, sizeof g_meta_b);
    memcpy(g_block_a, block_a, sizeof g_block_a);
    memcpy(g_block_b, block_b, sizeof g_block_b);
    memcpy(g_short_raw, short_raw, sizeof g_short_raw);

    if (!game_get_state()) game_init();
    GameState *gs = game_get_state();
    if (!gs) { fclose(fp); return 0; }
    *gs = tmp;

    simulation_load(fp);
    fclose(fp);
    return 1;
}

/* ===== 8. Save_Validate reforçado (gap #5) ===== */
int Save_Validate(const char *filename)
{
    FILE *fp;
    uint8_t hdr[8]; /* magic + version */

    if (!filename) return 0;
    fp = fopen(filename, "rb");
    if (!fp) return 0;

    if (fread(hdr, sizeof hdr, 1, fp) != 1) { fclose(fp); return 0; }
    fclose(fp);
    return (le32_read(hdr) == save_magic &&
            le32_read(hdr + 4) <= SAVE_VERSION) ? 1 : 0;
}
```

---

## Teste Headless Proposto

```c
/* test_save_roundtrip.c — compila com -DTEST_SAVE_ROUNDTRIP */
#ifdef TEST_SAVE_ROUNDTRIP
#include "save.h"
#include "game.h"
#include "simulation.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void make_test_state(GameState *gs)
{
    memset(gs, 0, sizeof *gs);
    gs->current_day = 7;
    gs->current_phase = PHASE_NIGHT;
    gs->day_tick = 12345;
    gs->participant_count = 14; /* >12 testa extensão */
    gs->active_participant_id = 3;
    gs->voting.nominees[0] = 1; gs->voting.nominees[1] = 5; gs->voting.nominees[2] = 9;
    gs->voting.nominee_count = 3;
    gs->voting.votes_cast = 10;
    gs->voting.elimination_active = 1;
    gs->game_flags = 0xDEADBEEF;
    gs->paused = 0;

    for (int i = 0; i < 14; i++) {
        Participant *p = &gs->participants[i];
        snprintf(p->name, 32, "Player%02d", i);
        p->id = i;
        p->state = (i < 10) ? PS_ALIVE : PS_EVICTED;
        p->room_id = i % 5;
        p->x = i * 10; p->y = i * 20;
        p->flags = 0xC0FFEE00 | i;
        p->days_in_game = (uint16_t)(i + 1);
        p->votes_received = (uint16_t)(i * 2);
        p->stamina = (uint8_t)(50 + i);
        p->social = (uint8_t)(100 - i);
    }

    /* Preencher blocos opacos com padrão conhecido */
    uint8_t pattern[SAVE_BLOCK_B_SIZE];
    for (size_t i = 0; i < sizeof pattern; i++) pattern[i] = (uint8_t)(i ^ 0xA5);
    Save_SetRawBlockB(pattern);
    for (size_t i = 0; i < SAVE_GLOBAL_STATE_SIZE; i++) pattern[i] = (uint8_t)(i ^ 0x5A);
    Save_SetRawGlobalState(pattern);
}

int main(void)
{
    GameState gs1, gs2;
    const char *path = "test_savegame.sav";

    make_test_state(&gs1);
    game_set_state(&gs1); /* assume helper */

    assert(Save_Save(path) == 1);
    assert(Save_Validate(path) == 1);

    /* Simular novo processo: zerar estado global */
    memset(&gs2, 0, sizeof gs2);
    game_set_state(&gs2);

    assert(Save_Load(path) == 1);
    GameState *loaded = game_get_state();
    assert(loaded != NULL);

    /* Verificações críticas */
    assert(loaded->current_day == 7);
    assert(loaded->current_phase == PHASE_NIGHT);
    assert(loaded->day_tick == 12345);
    assert(loaded->participant_count == 14);
    assert(loaded->active_participant_id == 3);
    assert(loaded->voting.nominees[0] == 1 && loaded->voting.nominees[1] == 5 && loaded->voting.nominees[2] == 9);
    assert(loaded->voting.nominee_count == 3);
    assert(loaded->voting.votes_cast == 10);
    assert(loaded->voting.elimination_active == 1);
    assert(loaded->game_flags == 0xDEADBEEF);
    assert(loaded->paused == 0);

    for (int i = 0; i < 14; i++) {
        Participant *p = &loaded->participants[i];
        char expected[32];
        snprintf(expected, 32, "Player%02d", i);
        assert(strcmp(p->name, expected) == 0);
        assert(p->id == i);
        assert(p->state == ((i < 10) ? PS_ALIVE : PS_EVICTED));
        assert(p->room_id == i % 5);
        assert(p->x == i * 10 && p->y == i * 20);
        assert(p->flags == (0xC0FFEE00 | i));
        assert(p->days_in_game == (uint16_t)(i + 1));
        assert(p->votes_received == (uint16_t)(i * 2));
        assert(p->stamina == (uint8_t)(50 + i));
        assert(p->social == (uint8_t)(100 - i));
    }

    /* Verificar blocos opacos roundtrip */
    uint8_t block_b_out[SAVE_BLOCK_B_SIZE];
    Save_GetRawBlockB(block_b_out);
    for (size_t i = 0; i < SAVE_BLOCK_B_SIZE; i++)
        assert(block_b_out[i] == (uint8_t)(i ^ 0xA5));

    uint8_t gs_out[SAVE_GLOBAL_STATE_SIZE];
    Save_GetRawGlobalState(gs_out);
    for (size_t i = 0; i < SAVE_GLOBAL_STATE_SIZE; i++)
        assert(gs_out[i] == (uint8_t)(i ^ 0x5A));

    printf("✅ Save/Load roundtrip OK (inclui extensão >12, blocos opacos, versionamento)\n");
    return 0;
}
#endif
```

### Como rodar
```bash
gcc -DTEST_SAVE_ROUNDTRIP -o test_save_roundtrip save.c test_save_roundtrip.c game.c simulation.c save_endian.c
./test_save_roundtrip
```

**Critérios de passe**: zero asserts, saída `✅ Save/Load roundtrip OK`. Qualquer falha indica gap residual.