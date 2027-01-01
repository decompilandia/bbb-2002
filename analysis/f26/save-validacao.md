# Auditoria de Validação — `src/save.c` (BBB 2002)

> **Escopo**: Apenas o código apresentado. Funções/offsets não mostrados não são inventados.  
> **Legenda**: **(inferência)** = deduzido do contexto (ex.: tamanho de `SaveShortIntBlock`, layout de `Participant`).

---

## 1. Entradas aceitas sem validação

| Função / Ponto | Entrada | Validação Ausente | Risco |
|----------------|---------|-------------------|-------|
| `Save_MakeFilename` | `directory` | Não verifica terminação nula nem comprimento máximo antes de `snprintf("%s\\Savegame.sav")`. | Leitura fora dos limites se `directory` não for C-string válida. |
| `Save_MakeFilename` | `buffer` | Checa `bufsize < 264`, mas escreve *magic* em `buffer+0x100` (256). Requer `bufsize ≥ 260`; 260–263 passam. | Seguro no limite, mas margem de 4 bytes frágil. |
| `Save_Validate` | `filename` | Nenhuma sanitização de caminho (traversal, nulos embutidos). | Comportamento de `fopen` da libc. |
| `Save_Read` / `Save_Write` | `size` vs. buffer real | Confia no chamador; não há como saber capacidade real do `buf`. | Estouro de heap/stack se chamador errar. |
| `Save_ReadBlockA` / `Save_WriteBlockA` | `ptr` | Assume buffer ≥ `0x86` (134) bytes; offsets fixos `0, 0x34, 0x68, 0x82`. | Escrita/leitura fora dos limites se buffer menor. |
| `Save_ReadBlockB` / `Save_WriteBlockB` | `ptr` | Assume buffer ≥ `0x11C` (284) bytes; offsets `0, 0x80, 0xB4, 0xE8`. | Idem. |
| `Save_ReadShortInt` / `Save_WriteShortInt` | `ptr` | Assume struct `SaveShortIntBlock` com pelo menos `0x5C` bytes (short em `+0x44`, int em `+0x58`). **(inferência)** | Estouro se struct menor. |
| `Save_SetRaw*` / `Save_GetRaw*` | `data` / `out` | Só checa `NULL`; não valida alinhamento, permissão de escrita/leitura, nem vida do objeto. | UB se ponteiro inválido. |
| `pack_agent_record` / `unpack_agent_record` | `pt` (`Participant*`) | **Nenhuma checagem de `NULL`**. Acessa `pt->name`, `pt->id`, etc. diretamente. | **Crash imediato** se `pt == NULL`. |
| `pack_agent_record` / `pack_ext_record` | `pt->name` | `memcpy(dest, pt->name, 32)` sem garantir que `pt->name` tem 32 bytes legíveis. | Leitura fora dos limites (source overrun) se string curta e não terminada. |
| `pack_agent_record` | `pt->days_in_game`, `pt->votes_received` (uint16_t) | Gravados como 32 bits no disco; no *load* lidos 32 bits e truncados para 16 bits sem checar `> 0xFFFF`. | Truncamento silencioso / inconsistência save/load. |
| `pack_ext_record` | `pt->id` (int32_t) | Gravado como `uint16_t` (offset 62). Se `id > 65535`, valor corrompido no disco. | Perda de ID ao salvar >12 participantes. |
| `Save_Save` | `gs->participants[i]` (i < count) | Não verifica se ponteiros do array são `NULL` nem válidos. | Crash em `pack_agent_record`. |
| `Save_Save` | Campos de `GameState` (`current_day`, `phase`, `active_participant_id`, `nominees[]`, `nominee_count`, `votes_cast`, etc.) | **Validação semântica zero**: dias negativos, fase inválida, IDs fora do range, `nominee_count > 3`, votos negativos. | Save corrompido logicamente; *load* propaga estado inválido. |
| `Save_Load` | `global_state` lido do disco | Mesma ausência de validação semântica antes de popular `tmp` e checar `participant_count`. | Estado de jogo inválido aceito. |
| `Save_Load` | `fseek(fp, pos, SEEK_SET)` | Retorno não verificado. | Se stream não seekable (pipe), `simulation_load` lê offset errado. |
| `Save_Load` | `simulation_load(fp)` / `ferror(fp)` | `ferror` não checado após `simulation_load` antes de `return 1`. | Erro de I/O silencioso → sucesso reportado. |
| `Save_Load` | Extensão `EXT1` | Checa `count > 12 && count ≤ MAX`, mas não valida cada registro lido (nome, IDs, coords). | Registros malformados aceitos. |

---

## 2. Bugs concretos — cenário gatilho + correção mínima (C)

> Cada correção é **autocontida** e pronta para colar no arquivo.  
> Alterações de assinatura (`Save_ReadBlockA` etc.) atualizam os dois únicos chamadores internos (`Save_Save`, `Save_Load`).

---

### Bug 1 — Desreferência de `Participant*` nulo em `pack_*` / `unpack_*`

**Cenário**: `gs->participants[i] == NULL` para algum `i < participant_count` (ex.: array parcialmente inicializado).  
**Efeito**: *Segmentation fault* em `Save_Save` / `Save_Load`.

**Correção** — adicionar guarda em `pack_agent_record`, `pack_ext_record`, `unpack_agent_record`, `unpack_ext_record` e checar retorno em `Save_Save`/`Save_Load`.

```c
/* pack_agent_record: retorna 0 em erro, 1 em sucesso */
static int pack_agent_record(uint8_t rec[SAVE_AGENT_RECORD_SIZE], const Participant *pt)
{
    if (!pt) return 0;
    memset(rec, 0, SAVE_AGENT_RECORD_SIZE);
    /* cópia segura do nome */
    size_t nlen = strnlen(pt->name, 31);
    memcpy(rec + AG_NAME_OFF, pt->name, nlen);
    rec[AG_NAME_OFF + nlen] = '\0';
    /* validação de ranges que cabem no disco */
    if ((uint32_t)pt->days_in_game > 0xFFFFu) return 0;
    if ((uint32_t)pt->votes_received > 0xFFFFu) return 0;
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
    return 1;
}

static int pack_ext_record(uint8_t rec[SAVE_EXT_RECORD_SIZE], const Participant *pt)
{
    if (!pt) return 0;
    if ((uint32_t)pt->id > 0xFFFFu) return 0;          /* ID cabe em 16 bits no disco */
    if ((uint32_t)pt->days_in_game > 0xFFFFu) return 0;
    if ((uint32_t)pt->votes_received > 0xFFFFu) return 0;
    memset(rec, 0, SAVE_EXT_RECORD_SIZE);
    size_t nlen = strnlen(pt->name, 31);
    memcpy(rec, pt->name, nlen);
    rec[nlen] = '\0';
    le32_write(rec + 32, (uint32_t)pt->state);
    le32_write(rec + 36, (uint32_t)pt->room_id);
    le32_write(rec + 40, (uint32_t)pt->x);
    le32_write(rec + 44, (uint32_t)pt->y);
    le32_write(rec + 48, pt->flags);
    le32_write(rec + 52, (uint32_t)pt->days_in_game);
    le32_write(rec + 56, (uint32_t)pt->votes_received);
    rec[60] = pt->stamina;
    rec[61] = pt->social;
    le16_write(rec + 62, (uint16_t)pt->id);
    return 1;
}

static void unpack_agent_record(const uint8_t rec[SAVE_AGENT_RECORD_SIZE], Participant *pt)
{
    if (!pt) return;
    memcpy(pt->name, rec + AG_NAME_OFF, 32);
    pt->name[31] = '\0';
    pt->id = (int)le32_read(rec + AG_ID_OFF);
    pt->state = (ParticipantState)le32_read(rec + AG_STATE_OFF);
    pt->room_id = (int)le32_read(rec + AG_ROOM_OFF);
    pt->x = (int)le32_read(rec + AG_X_OFF);
    pt->y = (int)le32_read(rec + AG_Y_OFF);
    pt->flags = le32_read(rec + AG_FLAGS_OFF);
    uint32_t days = le32_read(rec + AG_DAYS_OFF);
    uint32_t votes = le32_read(rec + AG_VOTES_OFF);
    pt->days_in_game = (days > 0xFFFFu) ? 0xFFFFu : (uint16_t)days;
    pt->votes_received = (votes > 0xFFFFu) ? 0xFFFFu : (uint16_t)votes;
    pt->stamina = rec[AG_STAM_OFF];
    pt->social = rec[AG_SOCIAL_OFF];
}

static void unpack_ext_record(const uint8_t rec[SAVE_EXT_RECORD_SIZE], Participant *pt)
{
    if (!pt) return;
    memcpy(pt->name, rec, 32);
    pt->name[31] = '\0';
    pt->state = (ParticipantState)le32_read(rec + 32);
    pt->room_id = (int)le32_read(rec + 36);
    pt->x = (int)le32_read(rec + 40);
    pt->y = (int)le32_read(rec + 44);
    pt->flags = le32_read(rec + 48);
    uint32_t days = le32_read(rec + 52);
    uint32_t votes = le32_read(rec + 56);
    pt->days_in_game = (days > 0xFFFFu) ? 0xFFFFu : (uint16_t)days;
    pt->votes_received = (votes > 0xFFFFu) ? 0xFFFFu : (uint16_t)votes;
    pt->stamina = rec[60];
    pt->social = rec[61];
    pt->id = (int)le16_read(rec + 62);
}
```

**Ajuste nos chamadores** (`Save_Save` / `Save_Load`):

```c
/* Save_Save — loop dos 12 fixos */
for (int i = 0; ok && i < SAVE_AGENT_COUNT; i++) {
    uint8_t rec[SAVE_AGENT_RECORD_SIZE];
    memset(rec, 0, sizeof rec);
    if (i < gs->participant_count) {
        if (!pack_agent_record(rec, &gs->participants[i])) { ok = 0; break; }
    }
    ok = Save_Write(rec, sizeof rec, fp);
}

/* Save_Save — extensão */
for (int i = SAVE_AGENT_COUNT; ok && i < gs->participant_count; i++) {
    uint8_t rec[SAVE_EXT_RECORD_SIZE];
    if (!pack_ext_record(rec, &gs->participants[i])) { ok = 0; break; }
    ok = Save_Write(rec, sizeof rec, fp);
}

/* Save_Load — 12 fixos */
for (int i = 0; i < SAVE_AGENT_COUNT; i++) {
    uint8_t rec[SAVE_AGENT_RECORD_SIZE];
    if (!Save_Read(rec, sizeof rec, fp)) { fclose(fp); return 0; }
    if (i < tmp.participant_count)
        unpack_agent_record(rec, &tmp.participants[i]);
}

/* Save_Load — extensão */
for (uint32_t i = SAVE_AGENT_COUNT; i < count; i++) {
    uint8_t rec[SAVE_EXT_RECORD_SIZE];
    if (!Save_Read(rec, sizeof rec, fp)) { fclose(fp); return 0; }
    unpack_ext_record(rec, &tmp.participants[i]);
}
```

---

### Bug 2 — Validação semântica ausente no *load* do `global_state`

**Cenário**: Save editado manualmente com `current_day = -1`, `phase = 99`, `active_participant_id = 999`, `nominee_count = 10`.  
**Efeito**: Jogo carrega estado impossível; crashes posteriores ou lógica quebrada.

**Correção** — inserir bloco de validação logo após popular `tmp` em `Save_Load`:

```c
    /* ... após preencher tmp a partir de global_state ... */

    /* Validação semântica mínima */
    if (tmp.current_day < 0) { fclose(fp); return 0; }
    if (tmp.current_phase >= DAY_PHASE_COUNT) { fclose(fp); return 0; }  /* (inferência: enum DAY_PHASE_COUNT) */
    if (tmp.day_tick < 0) { fclose(fp); return 0; }
    if (tmp.active_participant_id < 0 || tmp.active_participant_id >= tmp.participant_count) {
        fclose(fp); return 0;
    }
    if (tmp.voting.nominee_count < 0 || tmp.voting.nominee_count > 3) { fclose(fp); return 0; }
    for (int n = 0; n < tmp.voting.nominee_count; n++) {
        int id = (&tmp.voting.nominees[0])[n];
        if (id < 0 || id >= tmp.participant_count) { fclose(fp); return 0; }
    }
    if (tmp.voting.votes_cast < 0) { fclose(fp); return 0; }
    /* flags/paused são bitmasks/bool — aceitos como estão */
```

> **Nota**: `DAY_PHASE_COUNT` não está no trecho; substitua pelo valor real do enum (ex.: `3` ou `4`).

---

### Bug 3 — `fseek` sem checar retorno + `ferror` não verificado após `simulation_load`

**Cenário**: Arquivo em pipe / socket / device não seekable; ou erro de disco durante `simulation_load`.  
**Efeito**: Leitura de offset errado / sucesso reportado com dados corrompidos.

**Correção** — em `Save_Load`, bloco de extensão e final:

```c
    /* ... dentro do else (sem EXT1) ... */
    } else if (pos >= 0) {
        if (fseek(fp, pos, SEEK_SET) != 0) { fclose(fp); return 0; }
    }

    /* ... após simulation_load(fp) ... */
    simulation_load(fp);
    if (ferror(fp)) { fclose(fp); return 0; }
    fclose(fp);
    return 1;
```

---

### Bug 4 — Funções de bloco (`Save_ReadBlockA/B`, `Save_ReadShortInt`, `Save_Write*`) sem parâmetro de tamanho

**Cenário**: Reuso futuro com buffer menor que o layout fixo.  
**Efeito**: *Buffer overflow* silencioso.

**Correção** — adicionar `size_t size` e validar; atualizar chamadores (apenas `Save_Save` e `Save_Load` neste arquivo).

```c
int Save_ReadBlockA(void *ptr, size_t size, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp || size < SAVE_BLOCK_A_SIZE) return 0;
    return Save_Read(p, 0x34, fp) &&
           Save_Read(p + 0x34, 0x34, fp) &&
           Save_Read(p + 0x68, 0x1a, fp) &&
           Save_Read(p + 0x82, 4, fp);
}

int Save_WriteBlockA(const void *ptr, size_t size, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp || size < SAVE_BLOCK_A_SIZE) return 0;
    return Save_Write(p, 0x34, fp) &&
           Save_Write(p + 0x34, 0x34, fp) &&
           Save_Write(p + 0x68, 0x1a, fp) &&
           Save_Write(p + 0x82, 4, fp);
}

int Save_ReadBlockB(void *ptr, size_t size, FILE *fp)
{
    uint8_t *p = (uint8_t *)ptr;
    if (!p || !fp || size < SAVE_BLOCK_B_SIZE) return 0;
    return Save_Read(p, 0x80, fp) &&
           Save_Read(p + 0x80, 0x34, fp) &&
           Save_Read(p + 0xb4, 0x34, fp) &&
           Save_Read(p + 0xe8, 0x34, fp);
}

int Save_WriteBlockB(const void *ptr, size_t size, FILE *fp)
{
    const uint8_t *p = (const uint8_t *)ptr;
    if (!p || !fp || size < SAVE_BLOCK_B_SIZE) return 0;
    return Save_Write(p, 0x80, fp) &&
           Save_Write(p + 0x80, 0x34, fp) &&
           Save_Write(p + 0xb4, 0x34, fp) &&
           Save_Write(p + 0xe8, 0x34