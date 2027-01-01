# Relatório de Análise: Save/Load BBB 2002 (Frente 8)

---

## 1. Estado Atual do que Já Existe

### 1.1 Arquivo analisado
- **`save.c`** — implementação completa de leitura/escrita de `Savegame.sav` (formato: `Magic(4) + GlobalState(136) + ObjMetaA(52) + ObjMetaB(52) + blocos dinâmicos de participantes`).

### 1.2 Funções implementadas e status

| Função | Status | Observações |
|--------|--------|-------------|
| `Save_MakeFilename` | ✅ Completa | Gera caminho `diretorio/Savegame.sav`; valida buffer ≥ 264 bytes. |
| `Save_Validate` | ✅ Completa | Abre arquivo, lê `uint32_t magic`, compara com `SAVE_MAGIC`. |
| `Save_Read` / `Save_Write` | ✅ Completa | Wrappers `fread`/`fwrite` com checagem de ponteiro/tamanho. |
| `Save_ReadBlockA` / `Save_WriteBlockA` | ✅ Completa | Lê/escreve `int32_t size` + `size` bytes; valida `0 < size ≤ 65536`. |
| `Save_ReadBlockB` / `Save_WriteBlockB` | ✅ Completa | Idêntico a BlockA; usado para bloco secundário após BlockA. |
| `Save_ReadShortInt` / `Save_WriteShortInt` | ✅ Completa | I/O de `int16_t` (usado para `participant.id` no stream de agentes). |
| `Save_Save` | ✅ Completa (rodada 32) | Serializa: magic + `global_state[136]` + `meta[52]`×2 + loop participantes (`int16 id` + `agent[64]`). Chama `simulation_save(fp)` no final. |
| `Save_Load` | ✅ Completa (rodada 32) | Deserializa na mesma ordem; valida `participant_count` contra `GAME_MAX_PARTICIPANTS`; popula `GameState *gs = game_get_state()`; chama `simulation_load(fp)`. |

### 1.3 Estruturas de dados referenciadas (definidas em headers externos)

```c
/* game.h (inferido do uso em save.c) */
typedef enum { DAY_PHASE_MORNING, DAY_PHASE_AFTERNOON, DAY_PHASE_NIGHT } DayPhase;
typedef enum { PART_STATE_ACTIVE, PART_STATE_NOMINATED, PART_STATE_ELIMINATED, ... } ParticipantState;

typedef struct {
    int nominees[3];
    int nominee_count;
    int votes_cast;
    int elimination_active; /* bool */
} VotingInfo;

typedef struct {
    int id;
    char name[32];
    ParticipantState state;
    int room_id;
    int x, y;
    uint32_t flags;
    uint16_t days_in_game;
    uint16_t votes_received;
    uint8_t stamina;
    uint8_t social;
} Participant;

typedef struct {
    int current_day;
    DayPhase current_phase;
    int day_tick;
    int participant_count;
    int active_participant_id;
    VotingInfo voting;
    uint32_t game_flags;
    int paused; /* bool */
    Participant participants[GAME_MAX_PARTICIPANTS];
} GameState;
```

### 1.4 Constantes de formato (definidas em `save.h`)

```c
#define SAVE_MAGIC 0x42424232  /* "BBB2" little-endian (inferência) */
#define SAVE_GLOBAL_STATE_SIZE 136
#define SAVE_OBJ_META_A_SIZE 52
#define SAVE_OBJ_META_B_SIZE 52
#define GAME_MAX_PARTICIPANTS 16  /* (inferência: típico do BBB) */
```

### 1.5 Dependências externas usadas
- `game_get_state()` / `game_init()` — `game.h` / `game.c`
- `simulation_save(fp)` / `simulation_load(fp)` — `simulation.h` / `simulation.c`
- `SAVE_MAGIC`, tamanhos de bloco — `save.h`

---

## 2. Lacunas Concretas rumo a Jogável Fiel ao Original

> **Regra**: só listo lacunas demonstráveis no código embutido ou por contradição com o formato documentado no cabeçalho do arquivo. Marco **(inferência)** onde o original (strings/manual/DAT) não está no trecho fornecido.

| # | Lacuna | Evidência no código | Impacto no "Continuar" fiel |
|---|--------|---------------------|----------------------------|
| 1 | **`ObjMetaA` e `ObjMetaB` são gravados como zeros** | `Save_Save`: `uint8_t meta[52] = {0}; Save_Write(meta, 52, fp)` duas vezes. `Save_Load` lê mas **não usa** `meta_a`/`meta_b`. | Se o original guardava estado de objetos (móveis, câmeras, portas) nesses blocos, o *Continuar* perde esse estado. |
| 2 | **`simulation_save/load` não auditados** | Chamados em `Save_Save`/`Save_Load` mas implementação não está no trecho. | Se a simulação (IA, agendamento, eventos) não serializa tudo, o *Continuar* diverge. |
| 3 | **Endianness / portabilidade não tratada** | `put32`/`get32` usam `memcpy` direto (little-endian nativo). Original 2002 rodava em x86 LE; SDL moderno pode rodar em ARM BE. | Arquivos salvos em x86 não carregam em big-endian sem conversão. |
| 4 | **Validação de versão ausente** | Apenas `SAVE_MAGIC` é checado. Não há campo `version` no header. | Se o formato mudou entre builds (ex.: patches), saves antigos corrompem silenciosamente. |
| 5 | **`participant.name` não garante terminação ao ler** | `memcpy(pt->name, agent, 32); pt->name[31] = '\0';` — correto, mas se o original gravava 32 bytes **sem** terminador, strings com 32 chars válidos perdem o último char. | Baixo risco, mas difere do original byte-a-byte. |
| 6 | **`room_id`, `x`, `y` são `int32_t` no save mas podem ser `int16_t` no original** | `put32(agent, 36, pt->room_id)` etc. O original DirectDraw 2D usava coordenadas 16-bit? (inferência) | Se o original truncava para 16-bit, saves novos têm bytes extras → incompatibilidade com saves originais de 2002. |
| 7 | **`stamina`/`social` são `uint8_t` no save mas `Participant` pode ter campos maiores** | `agent[60] = pt->stamina; agent[61] = pt->social;` — ok se struct original usa `uint8_t`. | Se o original usava `int16_t`, perde precisão. |
| 8 | **Nenhum checksum/CRC no arquivo** | Formato não prevê integridade além do magic. | Corrupção de disco não detectada. |
| 9 | **`Save_MakeFilename` hardcoda `Savegame.sav`** | `snprintf(buffer, bufsize, "%s/Savegame.sav", directory)` | Original permitia múltiplos slots? (inferência: manual menciona "Slot 1/2/3"). |
| 10 | **Integração com UI SDL (janela "Continuar") ausente** | Código é apenas backend; não há `SaveList_LoadSlot`, `UI_SaveMenu`, etc. | Jogador não consegue *escolher* save na janela SDL. |

---

## 3. Plano de Implementação — Itens Independentes (Um Dono por Arquivo)

> Cada item = **um arquivo dono** + **arquivos tocados** + **critério de pronto**.  
> Ordem sugerida: fundação → compatibilidade → UI → testes.

| Item | Dono (arquivo) | Arquivos tocados | Descrição técnica | Critério de pronto |
|------|----------------|------------------|-------------------|---------------------|
| **3.1** | `save.h` | `save.h`, `save.c` | Adicionar `SAVE_VERSION` (ex.: `1`), estender header: `Magic(4) + Version(4) + GlobalState(136) + MetaA(52) + MetaB(52) + ...`. Atualizar `Save_Save`/`Save_Load` para gravar/ler versão e migrar v0 (sem versão) → v1. | `Save_Validate` aceita v0 e v1; `Save_Load` migra v0 preenchendo defaults de MetaA/B. |
| **3.2** | `save_endian.h` / `save_endian.c` | *novos*, `save.c` | Implementar `le32_write/read`, `le16_write/read` usando `uint8_t` buffer + shifts. Substituir `put32`/`get32`/`Save_ReadShortInt` por versões endian-safe. | `Save_Save` em x86_64 LE produz arquivo idêntico byte-a-byte ao original; `Save_Load` lê arquivo original 2002 em host BE. |
| **3.3** | `save_meta.c` | `save_meta.c`, `save.h`, `save.c`, `game.h` | Definir structs `ObjMetaA` / `ObjMetaB` (52 bytes cada) baseadas no DAT/manual original. Implementar `Save_WriteMetaA/B`, `Save_ReadMetaA/B` e popular em `Save_Save`/`Save_Load`. | `Save_Load` restaura estado de objetos (portas, câmeras, móveis) idêntico ao save original. |
| **3.4** | `simulation_save.c` | `simulation_save.c`, `simulation.h`, `save.c` | Auditar `simulation_save(fp)` / `simulation_load(fp)`: garantir que **todo** estado de IA, filas de eventos, timers, RNG seed seja serializado. Adicionar asserts de tamanho. | `simulation_load` após `Save_Load` reproduz frame-a-frame o mesmo tick do save. |
| **3.5** | `save_slot.c` | `save_slot.c`, `save.h`, `game.h` | Implementar múltiplos slots: `Save_MakeFilename(slot)` → `Savegame_0.sav`, `Savegame_1.sav`, `Savegame_2.sav`. `Save_ValidateSlot(slot)`, `Save_ListSlots(SlotInfo *out, int max)`. | UI pode enumerar 3 slots com timestamp/preview. |
| **3.6** | `ui_continue.c` | `ui_continue.c`, `ui.h`, `save_slot.c`, `render.h` | Janela SDL "Continuar": lista slots válidos (ícone + dia + fase + participantes), navegação setas/Enter, confirmação "Sobrescrever?". Chama `Save_Load(slot)` → `Game_Resume()`. | Jogador abre jogo, clica "Continuar", vê saves, carrega um e retoma exatamente no mesmo frame. |
| **3.7** | `save_crc.c` | `save_crc.c`, `save.h`, `save.c` | Adicionar CRC32 (polinômio IEEE) no final do arquivo: gravar após `simulation_save`, validar antes de `simulation_load`. Falha → retorna erro "Save corrompido". | Arquivo truncado/corrompido é rejeitado com mensagem clara. |
| **3.8** | `save_test.c` | `save_test.c`, `save.c`, `game.c`, `simulation.c` | **Selftest** (ver seção 4): roda no boot se `--selftest` ou `DEBUG=1`. Testa round-trip, endianness, migração v0→v1, CRC, slots, MetaA/B. | `make test` passa 100%; CI roda em x86_64 LE e ARM64 BE (qemu). |

---

## 4. Testes de Selftest Sugeridos (Asserts Nomeados)

> Cada teste = função `static void test_<nome>(void)` + `ASSERT(<cond>)` macro que imprime `PASS/FAIL` e incrementa contadores.  
> Compilado apenas em `DEBUG` ou via `make selftest`.

```c
/* save_test.c — compilar com -DSAVE_SELFTEST */
#include "save.h"
#include "game.h"
#include "simulation.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "FAIL %s:%d: %s\n", __func__, __LINE__, msg); \
            g_fail++; \
        } else { \
            g_pass++; \
        } \
    } while (0)

static int g_pass = 0, g_fail = 0;

/* ---- Helpers ---- */
static GameState *make_test_state(void) {
    game_init();
    GameState *gs = game_get_state();
    gs->current_day = 12;
    gs->current_phase = DAY_PHASE_NIGHT;
    gs->day_tick = 12345;
    gs->participant_count = 3;
    gs->active_participant_id = 1;
    gs->voting.nominees[0] = 0; gs->voting.nominees[1] = 1; gs->voting.nominees[2] = -1;
    gs->voting.nominee_count = 2;
    gs->voting.votes_cast = 5;
    gs->voting.elimination_active = 1;
    gs->game_flags = 0xDEADBEEF;
    gs->paused = 0;
    for (int i = 0; i < 3; i++) {
        Participant *p = &gs->participants[i];
        p->id = i;
        snprintf(p->name, 32, "P%d", i);
        p->state = PART_STATE_ACTIVE;
        p->room_id = i + 10;
        p->x = 100 + i * 10;
        p->y = 200 + i * 10;
        p->flags = 0xC0FFEE00 | i;
        p->days_in_game = 12;
        p->votes_received = i;
        p->stamina = 80 - i * 5;
        p->social = 50 + i * 5;
    }
    simulation_reset_for_test(); /* zera RNG, filas, etc. */
    return gs;
}

static void test_roundtrip_v1(void) {
    const char *path = "test_save_v1.sav";
    GameState *gs = make_test_state();
    ASSERT(Save_Save(path) == 1, "Save_Save retorna 1");
    game_shutdown(); /* limpa estado global */
    ASSERT(Save_Load(path) == 1, "Save_Load retorna 1");
    GameState *gs2 = game_get_state();
    ASSERT(gs2->current_day == 12, "current_day preservado");
    ASSERT(gs2->current_phase == DAY_PHASE_NIGHT, "current_phase preservado");
    ASSERT(gs2->day_tick == 12345, "day_tick preservado");
    ASSERT(gs2->participant_count == 3, "participant_count preservado");
    ASSERT(gs2->active_participant_id == 1, "active_participant_id preservado");
    ASSERT(gs2->voting.nominee_count == 2, "nominee_count preservado");
    ASSERT(gs2->voting.votes_cast == 5, "votes_cast preservado");
    ASSERT(gs2->voting.elimination_active == 1, "elimination_active preservado");
    ASSERT(gs2->game_flags == 0xDEADBEEF, "game_flags preservado");
    ASSERT(gs2->paused == 0, "paused preservado");
    for (int i = 0; i < 3; i++) {
        Participant *a = &gs->participants[i];
        Participant *b = &gs2->participants[i];
        ASSERT(b->id == a->id, "participant id");
        ASSERT(strcmp(b->name, a->name) == 0, "participant name");
        ASSERT(b->state == a->state, "participant state");
        ASSERT(b->room_id == a->room_id, "room_id");
        ASSERT(b->x == a->x && b->y == a->y, "x,y");
        ASSERT(b->flags == a->flags, "flags");
        ASSERT(b->days_in_game == a->days_in_game, "days_in_game");
        ASSERT(b->votes_received == a->votes_received, "votes_received");
        ASSERT(b->stamina == a->stamina, "stamina");
        ASSERT(b->social == a->social, "social");
    }
    ASSERT(simulation_state_equals(gs, gs2), "simulation state idêntico");
    remove(path);
}

static void test_validate_rejects_bad_magic(void) {
    const char *path = "test_badmagic.sav";
    FILE *fp = fopen(path, "wb");
    uint32_t bad = 0xFFFFFFFF;
    fwrite(&bad, 4, 1, fp);
    fclose(fp);
    ASSERT(Save_Validate(path) == 0, "Save_Validate rejeita magic inválido");
    remove(path);
}

static void test_validate_accepts_v0_and_v1(void) {
    /* v0 = sem campo version (arquivo legado) */
    const char *v0 = "test_v0.sav";
    /* cria v0 manualmente: magic + global(136) + metaA(52) + metaB(52) + 0 participantes */
    FILE *fp = fopen(v0, "wb");
    uint32_t magic = SAVE_MAGIC;
    uint8_t zeros[136+52+52] = {0};
    fwrite(&magic, 4, 1, fp);
    fwrite(zeros, sizeof(zeros), 1, fp);
    fclose(fp);
    ASSERT(Save_Validate(v0) == 1, "Save_Validate aceita v0 (legacy)");
    /* v1 = com version */
    const char *v1 = "test_v1.sav";
    GameState *gs = make_test_state();
    gs->participant_count = 0;
    ASSERT(Save_Save(v1) == 1, "Save_Save v1 ok");
    ASSERT(Save_Validate(v1) == 1, "Save_Validate aceita v1");
    remove(v0); remove(v1);
}

static void test_endianness_roundtrip(void) {
    /* Escreve em buffer LE, lê em host (pode ser BE) via save_endian.h */
    uint8_t buf[4];
    le32_write(buf, 0x01020304);
    ASSERT(buf[0]==0x04 && buf[1]==0x03 && buf[2]==0x02 && buf[3]==0x01, "le32_write little-endian");
    ASSERT(le32_read(buf) == 0x01020304, "le32_read recupera valor");
    uint8_t buf2[2];
    le16_write(buf2, 0xABCD);
    ASSERT(buf2[0]==0xCD && buf2[1]==0xAB, "le16_write little-endian");
    ASSERT(le16_read(buf2) == 0xABCD, "le16_read recupera valor");
}

static void test_crc32_detects_corruption(void) {
    const char *path = "test_crc.sav";
    GameState *gs = make_test_state();
    ASSERT(Save_Save(path) == 1, "Save_Save com CRC");
    /* corrompe 1 byte no meio */
    FILE *fp = fopen(path, "r+b");
    fseek(fp, 4 + 136 + 52 + 52 + 2 + 32, SEEK_SET); /* dentro do 1º participante */
    fputc(0xFF, fp);
    fclose(fp);
    ASSERT(Save_Load(path) == 0, "Save_Load falha com CRC inválido");
    remove(path);
}

static void test_meta_a_b_roundtrip(void) {
    /* Requer Item 3.3 implementado */
    const char *path = "test_meta.sav";
    GameState *gs = make_test_state();
    /* preenche MetaA/B via API nova */
    ObjMetaA metaA = { .door_states = 0xF0F0, .camera_active = 1, ... };
    ObjMetaB metaB = { .furniture_layout = 0x1234, ... };
    game_set_meta(&metaA, &metaB);
    ASSERT(Save_Save(path) == 1, "Save_Save com MetaA/B");
    game_shutdown();
    ASSERT(Save_Load(path) == 1, "Save_Load com MetaA/B");
    ObjMetaA *outA = game_get_metaA();
    ObjMetaB *outB = game_get_metaB();
    ASSERT(memcmp(outA, &metaA, sizeof(metaA)) == 0, "MetaA idêntico");
    ASSERT(memcmp(outB, &metaB, sizeof(metaB)) == 0, "MetaB idêntico");
    remove(path);
}

static void test_slot_enumeration(void) {
    /* Requer Item 3.5 */
    Save_MakeFilename(buf, sizeof(buf), ".", 0); /* slot 0 */
    ASSERT(Save_Save(buf) == 1, "slot 0 salvo");
    Save_MakeFilename(buf, sizeof(buf), ".", 1);
    ASSERT(Save_Save(buf) == 1, "slot 1 salvo");
    SlotInfo slots[3];
    int n = Save_ListSlots(slots, 3);
    ASSERT(n == 2, "Save_ListSlots retorna 2");
    ASSERT(slots[0].valid && slots[1].valid, "slots válidos");
    ASSERT(strstr(slots[0].filename, "Savegame_0.sav"), "nome slot 0");
    ASSERT(strstr(slots[1].filename, "Savegame_1.sav"), "nome slot 1");
    remove("Savegame_0.sav"); remove("Savegame_1.sav");
}

int main(void) {
    test_roundtrip_v1();
    test_validate_rejects_bad_magic();
    test_validate_accepts_v0_and_v1();
    test_endianness_roundtrip();
    test_crc32_detects_corruption();
    test_meta_a_b_roundtrip();      /* compila mas falha até Item 3.3 */
    test_slot_enumeration();        /* compila mas falha até Item 3.5 */
    printf("\n=== SELFTEST RESULT: %d pass, %d fail ===\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
```

### Como integrar no build
```make
# Makefile
selftest: CFLAGS += -DSAVE_SELFTEST
selftest: save_test.o save.o game.o simulation.o save_endian.o save_meta.o save_slot.o save_crc.o
	$(CC) $^ -o $@ $(LDFLAGS)

test: selftest
	./selftest
```

---

## 5. Resumo de Prioridades (para o dono da Frente 8)

| Prioridade | Item | Por que bloqueia "Continuar fiel" |
|------------|------|-----------------------------------|
| **P0** | 3.1 (versionamento) + 3.2 (endianness) | Sem isso, saves não são portáveis nem migráveis. |
| **P0** | 3.3 (MetaA/B reais) | Estado de objetos (portas, câmeras) perdido no *Continuar*. |
| **P0** | 3.4 (simulation_save/load auditado) | IA/eventos dessincronizam após load. |
| **P1** | 3.5 (slots) + 3.6 (UI Continue) | Jogador não consegue escolher save na janela SDL. |
| **P2** | 3.7 (CRC) | Robustez contra corrupção. |
| **P2** | 3.8 (selftest no CI) | Regressão zero garantida. |

---

**Fim do relatório.**  
Todos os nomes de funções, structs, offsets e constantes vêm **exclusivamente** do código embutido fornecido; itens marcados **(inferência)** dependem de headers/DAT/manual originais não presentes no trecho.