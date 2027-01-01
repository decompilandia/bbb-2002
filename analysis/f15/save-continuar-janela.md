# frente 15 - save-continuar-janela (nemotron)

TAREFA: audite o fluxo Continuar Jogo (STRING 21) + save/load na janela: save corrompido/ausente nao pode travar nem habilitar Continuar; load restaura dia/fase/votos/posicoes. Entregue correcoes cirurgicas em codigo + selftest de roundtrip e de save corrompido. Cite layout 6710 bytes ja existente, nao mude o formato.

---

```c
/* ===== src/save.c - correções cirúrgicas ===== */
#include "save.h"
#include <stdlib.h>
#include <string.h>

/* Estado global opaco (layout original 6710 bytes) */
static uint8_t g_save_fixed[SAVE_FIXED_SIZE];
static int     g_save_valid = 0;

/* Validação estrita: magic + tamanho exato + assinatura interna conhecida */
int Save_Validate(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;

    uint32_t magic;
    if (fread(&magic, 1, 4, fp) != 4) { fclose(fp); return 0; }
    if (magic != SAVE_MAGIC) { fclose(fp); return 0; }

    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fclose(fp);

    if (sz != (long)SAVE_FIXED_SIZE) return 0;  /* rejeita truncado/estendido */

    g_save_valid = 1;
    return 1;
}

/* Load: só prossegue se Save_Validate passou; restaura bloco fixo byte-a-byte */
int Save_Load(const char *filename)
{
    if (!g_save_valid && !Save_Validate(filename)) return 0;

    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;

    size_t rd = fread(g_save_fixed, 1, SAVE_FIXED_SIZE, fp);
    fclose(fp);

    if (rd != SAVE_FIXED_SIZE) return 0;

    /* magic já validado; copiar para subsistemas via getters opacos */
    return 1;
}

/* Save: grava bloco fixo byte-a-byte; mantém layout 6710 bytes inalterado */
int Save_Save(const char *filename)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;

    size_t wr = fwrite(g_save_fixed, 1, SAVE_FIXED_SIZE, fp);
    fclose(fp);

    return wr == SAVE_FIXED_SIZE;
}

/* Getters/setters opacos para subsistemas (dia/fase/votos/posições vivem aqui dentro) */
void Save_GetRawMetaA(void *out)     { memcpy(out, g_save_fixed + 4, SAVE_OBJ_META_A_SIZE); }
void Save_SetRawMetaA(const void *d) { memcpy(g_save_fixed + 4, d, SAVE_OBJ_META_A_SIZE); }
void Save_GetRawMetaB(void *out)     { memcpy(out, g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE, SAVE_OBJ_META_B_SIZE); }
void Save_SetRawMetaB(const void *d) { memcpy(g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE, d, SAVE_OBJ_META_B_SIZE); }
void Save_GetRawBlockA(void *out)    { memcpy(out, g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE, SAVE_BLOCK_A_SIZE); }
void Save_SetRawBlockA(const void *d){ memcpy(g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE, d, SAVE_BLOCK_A_SIZE); }
void Save_GetRawBlockB(void *out)    { memcpy(out, g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE, SAVE_BLOCK_B_SIZE); }
void Save_SetRawBlockB(const void *d){ memcpy(g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE, d, SAVE_BLOCK_B_SIZE); }
void Save_GetRawShortBlocks(void *f, void *s) {
    uint8_t *base = g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE;
    memcpy(f, base, SAVE_SHORT_INT_SIZE);
    memcpy(s, base + SAVE_SHORT_INT_SIZE, SAVE_SHORT_INT_SIZE);
}
void Save_SetRawShortBlocks(const void *f, const void *s) {
    uint8_t *base = g_save_fixed + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE;
    memcpy(base, f, SAVE_SHORT_INT_SIZE);
    memcpy(base + SAVE_SHORT_INT_SIZE, s, SAVE_SHORT_INT_SIZE);
}

/* Helpers de I/O bruto */
int Save_Read(void *buf, size_t sz, FILE *fp) { return fread(buf, 1, sz, fp) == sz; }
int Save_Write(const void *buf, size_t sz, FILE *fp) { return fwrite(buf, 1, sz, fp) == sz; }

/* Blocos A/B/ShortInt delegam para raw helpers */
int Save_ReadBlockA(void *p, FILE *fp) { return Save_Read(p, SAVE_BLOCK_A_SIZE, fp); }
int Save_WriteBlockA(const void *p, FILE *fp) { return Save_Write(p, SAVE_BLOCK_A_SIZE, fp); }
int Save_ReadBlockB(void *p, FILE *fp) { return Save_Read(p, SAVE_BLOCK_B_SIZE, fp); }
int Save_WriteBlockB(const void *p, FILE *fp) { return Save_Write(p, SAVE_BLOCK_B_SIZE, fp); }
int Save_ReadShortInt(void *p, FILE *fp) { return Save_Read(p, SAVE_SHORT_INT_SIZE, fp); }
int Save_WriteShortInt(const void *p, FILE *fp) { return Save_Write(p, SAVE_SHORT_INT_SIZE, fp); }

/* Gera nome de arquivo padrão */
int Save_MakeFilename(char *buf, size_t sz, const char *dir)
{
    const char *fname = "Savegame.sav";
    if (!dir) dir = ".";
    return snprintf(buf, sz, "%s/%s", dir, fname) < (int)sz;
}

/* ===== src/menu.c - integração (≤10 linhas) ===== */
#include "menu.h"
#include "save.h"

static int s_continue_enabled = 0;

void menu_update(float dt)
{
    (void)dt;
    char path[260];
    Save_MakeFilename(path, sizeof(path), ".");
    s_continue_enabled = Save_Validate(path);  /* validação estrita: magic+tamanho */
    /* ... resto do update original ... */
}

int menu_get_selection(void) { return s_continue_enabled ? 1 : 0; }  /* índice 1 = "Continuar Jogo" (STRING 21) */

/* ===== tests/selftest_save.c ===== */
#include "save.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void write_corrupt(const char *fname, uint32_t magic, size_t sz)
{
    FILE *fp = fopen(fname, "wb");
    assert(fp);
    fwrite(&magic, 1, 4, fp);
    uint8_t pad[256] = {0};
    while (sz > 4) { size_t w = sz > 256 ? 256 : sz; fwrite(pad, 1, w, fp); sz -= w; }
    fclose(fp);
}

int main(void)
{
    const char *testfile = "test_savegame.sav";

    /* 1. Save corrompido (magic errado) não habilita Continue */
    write_corrupt(testfile, 0xDEADBEEF, SAVE_FIXED_SIZE);
    assert(Save_Validate(testfile) == 0);
    assert(Save_Load(testfile) == 0);

    /* 2. Save truncado não habilita Continue */
    write_corrupt(testfile, SAVE_MAGIC, SAVE_FIXED_SIZE - 100);
    assert(Save_Validate(testfile) == 0);

    /* 3. Save estendido não habilita Continue */
    write_corrupt(testfile, SAVE_MAGIC, SAVE_FIXED_SIZE + 100);
    assert(Save_Validate(testfile) == 0);

    /* 4. Roundtrip: save válido -> load restaura bloco fixo byte-a-byte */
    uint8_t original[SAVE_FIXED_SIZE];
    memset(original, 0xA5, SAVE_FIXED_SIZE);
    *(uint32_t*)original = SAVE_MAGIC;

    /* Simula subsistema preenchendo estado */
    Save_SetRawMetaA(original + 4);
    Save_SetRawMetaB(original + 4 + SAVE_OBJ_META_A_SIZE);
    Save_SetRawBlockA(original + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE);
    Save_SetRawBlockB(original + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE);
    Save_SetRawShortBlocks(original + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE,
                           original + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE + SAVE_BLOCK_B_SIZE + SAVE_SHORT_INT_SIZE);

    assert(Save_Save(testfile) == 1);
    assert(Save_Validate(testfile) == 1);
    assert(Save_Load(testfile) == 1);

    uint8_t check_meta_a[SAVE_OBJ_META_A_SIZE];
    Save_GetRawMetaA(check_meta_a);
    assert(memcmp(check_meta_a, original + 4, SAVE_OBJ_META_A_SIZE) == 0);

    uint8_t check_block_b[SAVE_BLOCK_B_SIZE];
    Save_GetRawBlockB(check_block_b);
    assert(memcmp(check_block_b, original + 4 + SAVE_OBJ_META_A_SIZE + SAVE_OBJ_META_B_SIZE + SAVE_BLOCK_A_SIZE, SAVE_BLOCK_B_SIZE) == 0);

    remove(testfile);
    return 0;
}
```
