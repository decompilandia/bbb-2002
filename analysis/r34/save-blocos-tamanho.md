# Relatório da Rodada 34 — Save_WriteBlockA/B: Tamanho Real e Roundtrip

## 1) O que já funciona de verdade

- **Save_MakeFilename / Save_Validate**: Geração de caminho e verificação de magic (`0x42424232` = "BBB2") operacionais.
- **Save_Read / Save_Write**: Wrappers `fread`/`fwrite` com checagem de ponteiro e tamanho.
- **Save_ReadBlockA / Save_ReadBlockB**: Leem prefixo `int32` (tamanho), validam (1..65536) e leem exatamente esse número de bytes no buffer `ptr`. **Formato no disco: `[size][data]`**.
- **Save_ReadShortInt / Save_WriteShortInt**: I/O de `int16_t` (little-endian nativo) correto.
- **Save_Save / Save_Load** (rodada 32): Serializam **magic + global_state(136) + metaA(52) + metaB(52) + agentes(64 cada)** com contagem de participantes e campos de votação. **Não usam** `Save_WriteBlockA/B` — estes são para *blocos dinâmicos* posteriores ao cabeçalho fixo.

## 2) Lacunas concretas rumo a jogável completo

| Área | Estado | Lacuna |
|------|--------|--------|
| **Janela SDL** | Stub (`BBB_SDL_STUB`) | Loop de eventos, renderer, surface/texture, redimensionamento |
| **Casa (mapa/quartos)** | Ausente | Grafo de salas, colisão, navegação, *pathfinding* |
| **Participantes (IA)** | Estrutura `Participant` existe | FSM de necessidades, interações sociais, votação, *elimination* |
| **Paredão** | `VotingState` serializado | Lógica de indicação, votação do público, eliminação, transição de fase |
| **Áudio** | Ausente | Mixer, *streaming* OGG/MP3, SFX, música dinâmica |
| **Save (blocos dinâmicos)** | **Stub 1024 fixo** | `Save_WriteBlockA/B` escrevem 1024 bytes cegos; leitura espera tamanho real do arquivo → **roundtrip quebrado** |

> (inferência) Blocos dinâmicos (BlockA/BlockB) correspondem a dados variáveis por save: *scripts*, *eventos*, *histórico de diálogos*, *estado de objetos da casa*. O formato original armazena o tamanho no **primeiro campo da estrutura** (comentário do stub: *"Assume first field is size"*).

## 3) Patch exato e mínimo — `Save_WriteBlockA` / `Save_WriteBlockB`

**Princípio**: ler o tamanho do **primeiro `int32_t` do buffer `ptr`** (estrutura *self-describing*), validar igual à leitura (1..65536), escrever prefixo + dados. Mantém assinatura, não inventa API, compila com `gcc -DBBB_SDL_STUB src/*.c -lm -ldl`.

```c
/*******************************************************************************
 * Save_WriteBlockA - Primary object data I/O (fixed: real size from struct)
 * Matches BBB_WriteBlockA at 004218a0 (inferred)
 ******************************************************************************/
int Save_WriteBlockA(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Real size stored as first field of the structure (self-describing) */
    size = *(const int *)ptr;
    
    /* Validate size matches reader constraints */
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
    /* Write size prefix */
    if (!Save_Write(&size, sizeof(int), fp)) {
        return 0;
    }
    
    /* Write the block data (includes the size field itself) */
    if (!Save_Write(ptr, size, fp)) {
        return 0;
    }
    
    return 1;
}

/*******************************************************************************
 * Save_WriteBlockB - Secondary object data I/O (fixed: real size from struct)
 * Matches BBB_WriteBlockB at 00421920 (inferred)
 ******************************************************************************/
int Save_WriteBlockB(void *ptr, FILE *fp)
{
    int size;
    
    if (!ptr || !fp) {
        return 0;
    }
    
    /* Real size stored as first field of the structure */
    size = *(const int *)ptr;
    
    /* Validate size */
    if (size <= 0 || size > 65536) {
        return 0;
    }
    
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
```

**Por que funciona no roundtrip**:
- **Escrita**: `size = *(int*)ptr` → escreve `size` → escreve `size` bytes de `ptr` (inclui o próprio campo `size` no início).
- **Leitura** (inalterada): lê `size` do arquivo → valida → lê `size` bytes para `ptr` → o primeiro `int` de `ptr` passa a conter o mesmo `size` lido.
- Estrutura esperada (inferida do original):
  ```c
  typedef struct { int size; /* ... campos variáveis ... */ } BlockA;
  typedef struct { int size; /* ... campos variáveis ... */ } BlockB;
  ```
- Chamador deve preencher `block->size = sizeof(BlockA)` (ou tamanho real do bloco alocado) antes de chamar `Save_WriteBlockA(&block, fp)`.

## 4) Como testar headless (sem SDL)

```bash
# 1. Compilar
gcc -DBBB_SDL_STUB -Isrc -o bbb_test src/save.c src/game.c -lm -ldl

# 2. Teste unitário de roundtrip BlockA/BlockB
cat > /tmp/test_block.c <<'EOF'
#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int size; char payload[256]; } BlockA;
typedef struct { int size; int values[64]; } BlockB;

int main(void) {
    const char *path = "/tmp/bbb_block_test.sav";
    FILE *fp;
    BlockA a = { .size = sizeof(BlockA) };
    BlockB b = { .size = sizeof(BlockB) };
    BlockA a2 = {0};
    BlockB b2 = {0};

    strcpy(a.payload, "dynamic block A content");
    for (int i = 0; i < 64; i++) b.values[i] = i * 7;

    fp = fopen(path, "wb");
    if (!fp) return 1;
    Save_Write(&save_magic, 4, fp);
    Save_WriteBlockA(&a, fp);
    Save_WriteBlockB(&b, fp);
    fclose(fp);

    fp = fopen(path, "rb");
    if (!fp) return 1;
    uint32_t magic;
    Save_Read(&magic, 4, fp);
    Save_ReadBlockA(&a2, fp);
    Save_ReadBlockB(&b2, fp);
    fclose(fp);

    int ok = (magic == save_magic) &&
             (a2.size == a.size) && (memcmp(a2.payload, a.payload, sizeof(a.payload)) == 0) &&
             (b2.size == b.size) && (memcmp(b2.values, b.values, sizeof(b.values)) == 0);
    printf("Roundtrip BlockA/BlockB: %s\n", ok ? "OK" : "FAIL");
    return ok ? 0 : 1;
}
EOF
gcc -DBBB_SDL_STUB -Isrc -o /tmp/test_block /tmp/test_block.c src/save.c -lm -ldl
/tmp/test_block
# Saída esperada: "Roundtrip BlockA/BlockB: OK"

# 3. Teste integrado Save_Save / Save_Load (rodada 32)
cat > /tmp/test_full.c <<'EOF'
#include "save.h"
#include "game.h"
#include <stdio.h>

int main(void) {
    game_init();
    GameState *gs = game_get_state();
    gs->current_day = 12;
    gs->current_phase = PHASE_NIGHT;
    gs->participant_count = 2;
    gs->participants[0] = (Participant){ .id=1, .name="Joao", .room_id=3, .x=100, .y=200, .stamina=80, .social=70 };
    gs->participants[1] = (Participant){ .id=2, .name="Maria", .room_id=5, .x=150, .y=250, .stamina=90, .social=60 };
    gs->voting.nominee_count = 1;
    gs->voting.nominees[0] = 1;
    gs->voting.votes_cast = 1;
    gs->voting.elimination_active = 1;

    if (!Save_Save("/tmp/bbb_full.sav")) { puts("Save_Save FAIL"); return 1; }
    game_shutdown();
    game_init();
    if (!Save_Load("/tmp/bbb_full.sav")) { puts("Save_Load FAIL"); return 1; }
    gs = game_get_state();
    int ok = (gs->current_day == 12) &&
             (gs->participant_count == 2) &&
             (strcmp(gs->participants[0].name, "Joao") == 0) &&
             (gs->voting.nominees[0] == 1);
    printf("Full save/load roundtrip: %s\n", ok ? "OK" : "FAIL");
    return ok ? 0 : 1;
}
EOF
gcc -DBBB_SDL_STUB -Isrc -o /tmp/test_full /tmp/test_full.c src/save.c src/game.c -lm -ldl
/tmp/test_full
# Saída esperada: "Full save/load roundtrip: OK"
```

**Critérios de aceite**:
1. `test_block` imprime `OK` → `Save_WriteBlockA/B` usam tamanho real da estrutura.
2. `test_full` imprime `OK` → cabeçalho fixo + agentes continuam funcionando (regressão zero).
3. Valgrind/ASan sem erros de memória nos dois testes.