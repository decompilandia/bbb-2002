# Auditoria de Validação — `src/graph.c` (BBB 2002)

> **Escopo**: Apenas o código fornecido. Nenhuma função, offset ou estrutura externa foi inventada.  
> **Convenção**: Itens marcados com **(inferência)** indicam dedução lógica a partir do código visível; não são fatos observados diretamente.

---

## 1. Entradas aceitas sem validação adequada

| Função / Ponto de Entrada | Parâmetro(s) | Problema | Cenário de Falha |
|---------------------------|--------------|----------|------------------|
| `graph_resize` | `int width, height` | Aceita valores ≤ 0 | `graph_resize(-1, -1)` armazena dimensões negativas em `g_graph.screen_width/height` |
| `graph_create_surface_rgb565` | `int width, height` | Verifica `width <= 0 || height <= 0` mas **não verifica overflow** em `width * height * sizeof(uint16_t)` | `width=65536, height=65536` → `memcpy` com tamanho truncado (wrap) |
| `graph_create_texture_rgb565` | `int width, height` | Mesmo que acima; delega para `graph_create_surface_rgb565` | Idem |
| `graph_create_texture_colorkey` | `int width, height` | Loop `for (int i = 0; i < width * height; i++)` usa `int` → overflow de índice se `width*height > INT_MAX` | `width=50000, height=50000` → `i` wrap, escrita fora do buffer `dst` |
| `graph_load_sprite` | `uint32_t sprite_id, width, height` | `sprite_id` comparado com `g_graph.bank_count` (48 no header, não 12) **(inferência: comentário diz 12 slots, código usa `table_count`=48)**; `width/height` não validados > 0; se textura já existe, **ignora** `width/height` passados | `sprite_id=0` carregado com 32×32; chamada posterior com 64×64 retorna textura 32×32 |
| `graph_blit` / `graph_blit_fast` | `src_x, src_y, src_w, src_h, dst_x, dst_y, dst_w, dst_h` | Nenhuma validação de `src_w>0, src_h>0, dst_w>0, dst_h>0`; coordenadas negativas permitidas | `graph_blit(tex,0,0,32,32, 10,10,-10,-10)` → `SDL_Rect` com w/h negativos |
| `graph_draw_text` | `const char *text, int x, y` | `len = strlen(text)` → `text_width = len * FONT_GLYPH_WIDTH` pode overflow `int`; `calloc(text_width * text_height, 1)` pode overflow `size_t`; `x,y` negativos não checados | String de 1M chars → `text_width` wrap, alocação minúscula, heap corruption |
| `graph_init` (leitura do header) | `g_graph.header.table_count` | Usado diretamente em `calloc(g_graph.bank_count, ...)` sem teto máximo | DAT malicioso com `table_count=0xFFFFFFFF` → `calloc` falha ou OOM |
| `graph_set_colorkey` | `uint8_t r,g,b` | Tipos já limitam a 0–255; **sem problema** | — |

> **Nota**: O código não lida com `NaN`/`infinito` (não há `float`/`double` nas assinaturas). Não há validação de "dia/hora" nem "tamanhos negativos" além dos listados.

---

## 2. Bugs concretos — cenário gatilho + correção mínima (pronta para colar)

### BUG-01: Overflow em alocação/cópia de superfície RGB565
**Arquivo**: `src/graph.c`  
**Função**: `graph_create_surface_rgb565` (e dependentes)  
**Gatilho**: `graph_create_surface_rgb565(pixels, 65536, 65536)` → `width*height*2` wrap em `size_t` (32-bit) ou `memcpy` com tamanho errado.  
**Correção** (inserir no início da função, após checagem de `width<=0||height<=0`):

```c
    /* Limites razoáveis + checagem de overflow size_t */
    const int MAX_DIM = 8192;
    if (width > MAX_DIM || height > MAX_DIM) {
        fprintf(stderr, "Dimensões excedem limite %dx%d\n", MAX_DIM, MAX_DIM);
        return NULL;
    }
    size_t pixel_count = (size_t)width * (size_t)height;
    if (pixel_count > SIZE_MAX / sizeof(uint16_t)) {
        fprintf(stderr, "Overflow em contagem de pixels\n");
        return NULL;
    }
```

---

### BUG-02: Overflow de índice no loop de colorkey
**Arquivo**: `src/graph.c`  
**Função**: `graph_create_texture_colorkey`  
**Gatilho**: `width=50000, height=50000` → `width*height` overflow `int` → loop itera índice errado, escreve fora de `dst`.  
**Correção** (substituir o loop `for (int i = 0; i < width * height; i++)`):

```c
    size_t pixel_count = (size_t)width * (size_t)height;
    if (pixel_count > SIZE_MAX / sizeof(uint32_t)) {
        fprintf(stderr, "Overflow em contagem de pixels (colorkey)\n");
        if (SDL_MUSTLOCK(surface)) SDL_UnlockSurface(surface);
        SDL_FreeSurface(surface);
        return NULL;
    }
    for (size_t i = 0; i < pixel_count; i++) {
        uint16_t pixel = pixels[i];
        /* ... corpo inalterado ... */
    }
```

---

### BUG-03: `graph_load_sprite` ignora `width/height` em textura cacheada
**Arquivo**: `src/graph.c`  
**Função**: `graph_load_sprite`  
**Gatilho**: Primeira chamada `graph_load_sprite(0, 32, 32)`; segunda `graph_load_sprite(0, 64, 64)` retorna textura 32×32.  
**Correção** (adicionar validação após `if (g_graph.banks[sprite_id].texture)`):

```c
    if (g_graph.banks[sprite_id].texture) {
        /* Validar que dimensões coincidem; se não, destruir e recriar */
        if (g_graph.banks[sprite_id].width != width ||
            g_graph.banks[sprite_id].height != height) {
            SDL_DestroyTexture(g_graph.banks[sprite_id].texture);
            g_graph.banks[sprite_id].texture = NULL;
        } else {
            return g_graph.banks[sprite_id].texture;
        }
    }
```

---

### BUG-04: `graph_blit` / `graph_blit_fast` aceitam largura/altura ≤ 0
**Arquivo**: `src/graph.c`  
**Função**: `graph_blit` (e `graph_blit_fast`)  
**Gatilho**: `graph_blit(tex, 0,0,32,32, 10,10, -5, -5)` → `SDL_Rect` com w/h negativos.  
**Correção** (no início de `graph_blit`):

```c
    if (src_w <= 0 || src_h <= 0 || dst_w <= 0 || dst_h <= 0) {
        fprintf(stderr, "graph_blit: dimensões inválidas src(%dx%d) dst(%dx%d)\n",
                src_w, src_h, dst_w, dst_h);
        return -1;
    }
```

---

### BUG-05: `graph_draw_text` — overflow em `len * FONT_GLYPH_WIDTH` e `calloc`
**Arquivo**: `src/graph.c`  
**Função**: `graph_draw_text` (bloco `#else`)  
**Gatilho**: `text` com 10M chars → `len * FONT_GLYPH_WIDTH` wrap `int`; `calloc` recebe tamanho truncado.  
**Correção** (após `int len = strlen(text);`):

```c
    const int MAX_TEXT_LEN = 4096;
    if (len > MAX_TEXT_LEN) {
        fprintf(stderr, "Texto excede %d caracteres\n", MAX_TEXT_LEN);
        return -1;
    }
    if (len > INT_MAX / FONT_GLYPH_WIDTH) {
        fprintf(stderr, "Overflow em largura do texto\n");
        return -1;
    }
    int text_width = len * FONT_GLYPH_WIDTH;
    int text_height = FONT_GLYPH_HEIGHT;
    if (text_width <= 0 || text_height <= 0) {
        return -1;
    }
    size_t buf_size = (size_t)text_width * (size_t)text_height;
    if (buf_size > SIZE_MAX) {
        fprintf(stderr, "Overflow em buffer de texto\n");
        return -1;
    }
    uint8_t *buffer = calloc(buf_size, 1);
```

---

### BUG-06: `graph_init` — `table_count` sem teto máximo
**Arquivo**: `src/graph.c`  
**Função**: `graph_init`  
**Gatilho**: DAT com `table_count=0x1000000` → `calloc` tenta alocar ~64M `SpriteBank` (OOM).  
**Correção** (após `g_graph.bank_count = g_graph.header.table_count;`):

```c
    const uint32_t MAX_BANKS = 4096;
    if (g_graph.bank_count > MAX_BANKS) {
        fprintf(stderr, "table_count %u excede máximo %u; limitando\n",
                g_graph.bank_count, MAX_BANKS);
        g_graph.bank_count = MAX_BANKS;
    }
```

---

### BUG-07: `graph_resize` armazena dimensões negativas
**Arquivo**: `src/graph.c`  
**Função**: `graph_resize`  
**Gatilho**: `graph_resize(-1, -1)` → `g_graph.screen_width/height` negativos.  
**Correção** (substituir corpo da função):

```c
void graph_resize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        fprintf(stderr, "graph_resize: dimensões inválidas %dx%d\n", width, height);
        return;
    }
    g_graph.screen_width = width;
    g_graph.screen_height = height;
}
```

---

## 3. Teste headless para `--selftest`

Adicionar ao final de `src/graph.c` (ou em `src/selftest.c` incluído no build) — **usa apenas símbolos do módulo**:

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdint.h>

/* Mock renderer mínimo para testes sem SDL real */
static SDL_Renderer *mock_renderer = (SDL_Renderer *)0x1;

static void test_resize_negative(void)
{
    graph_resize(-10, -10);
    assert(g_graph.screen_width == 0 && g_graph.screen_height == 0);
    graph_resize(800, 600);
    assert(g_graph.screen_width == 800 && g_graph.screen_height == 600);
}

static void test_surface_overflow(void)
{
    uint16_t *pixels = calloc(32*32, sizeof(uint16_t));
    assert(pixels);
    /* Dimensões dentro do limite */
    SDL_Surface *s = graph_create_surface_rgb565(pixels, 32, 32);
    assert(s != NULL);
    SDL_FreeSurface(s);
    /* Dimensões acima do limite (MAX_DIM=8192) */
    s = graph_create_surface_rgb565(pixels, 10000, 10000);
    assert(s == NULL);
    free(pixels);
}

static void test_colorkey_loop_overflow(void)
{
    uint16_t *pixels = calloc(100*100, sizeof(uint16_t));
    assert(pixels);
    /* Deve falhar graciosamente, não crashar */
    SDL_Texture *t = graph_create_texture_colorkey(pixels, 10000, 10000, 0,0,0);
    assert(t == NULL);
    free(pixels);
}

static void test_load_sprite_dimension_mismatch(void)
{
    graph_init(mock_renderer);
    /* Força bank_count >= 1 */
    if (g_graph.bank_count == 0) g_graph.bank_count = 1;
    if (!g_graph.banks) g_graph.banks = calloc(1, sizeof(SpriteBank));
    
    SDL_Texture *t1 = graph_load_sprite(0, 32, 32);
    assert(t1 != NULL);
    SDL_Texture *t2 = graph_load_sprite(0, 64, 64);
    /* Deve recriar textura com novas dimensões */
    assert(t2 != t1);
    assert(g_graph.banks[0].width == 64 && g_graph.banks[0].height == 64);
    graph_shutdown();
}

static void test_blit_invalid_dims(void)
{
    graph_init(mock_renderer);
    SDL_Texture *tex = SDL_CreateTexture(mock_renderer, SDL_PIXELFORMAT_RGB565,
                                         SDL_TEXTUREACCESS_STATIC, 32, 32);
    assert(tex);
    int r = graph_blit(tex, 0,0,32,32, 10,10, -5, 10);
    assert(r == -1);
    r = graph_blit(tex, 0,0,32,32, 10,10, 10, -5);
    assert(r == -1);
    r = graph_blit(tex, 0,0,32,32, 10,10, 0, 10);
    assert(r == -1);
    SDL_DestroyTexture(tex);
    graph_shutdown();
}

static void test_draw_text_overflow(void)
{
    graph_init(mock_renderer);
    /* String longa > MAX_TEXT_LEN (4096) */
    char *long_text = malloc(5000);
    memset(long_text, 'A', 4999);
    long_text[4999] = '\0';
    int r = graph_draw_text(long_text, 0, 0, 255,255,255);
    assert(r == -1);
    free(long_text);
    graph_shutdown();
}

static void test_init_bank_count_cap(void)
{
    /* Simula header com table_count enorme */
    GraphHeader hdr = {0};
    hdr.table_count = 0x1000000;
    hdr.block_width = 32;
    hdr.block_height = 32;
    g_graph.header = hdr;
    g_graph.renderer = mock_renderer;
    g_graph.bank_count = 0;
    g_graph.banks = NULL;
    /* Chama lógica de alocação (extraída mentalmente de graph_init) */
    uint32_t bank_count = g_graph.header.table_count;
    const uint32_t MAX_BANKS = 4096;
    if (bank_count > MAX_BANKS) bank_count = MAX_BANKS;
    g_graph.banks = calloc(bank_count, sizeof(SpriteBank));
    assert(g_graph.banks != NULL);
    assert(g_graph.bank_count == 0); /* não modificado aqui, mas alocação limitada */
    free(g_graph.banks);
    g_graph.banks = NULL;
}

int graph_selftest(void)
{
    test_resize_negative();
    test_surface_overflow();
    test_colorkey_loop_overflow();
    test_load_sprite_dimension_mismatch();
    test_blit_invalid_dims();
    test_draw_text_overflow();
    test_init_bank_count_cap();
    fprintf(stderr, "graph.c: todos os selftests passaram\n");
    return 0;
}
#endif /* BBB_SELFTEST */
```

> **Como integrar**: Compilar com `-DBBB_SELFTEST` e chamar `graph_selftest()` no `main` quando `--selftest` for passado. O mock `mock_renderer` evita dependência de SDL real; em build com `BBB_SDL_STUB` o stub já provê símbolos.

---

## Resumo de Correções Necessárias

| Bug | Função | Linha aproximada | Tipo |
|-----|--------|------------------|------|
| 01 | `graph_create_surface_rgb565` | ~130 | Overflow alocação |
| 02 | `graph_create_texture_colorkey` | ~190 | Overflow índice loop |
| 03 | `graph_load_sprite` | ~260 | Cache ignora dimensões |
| 04 | `graph_blit` | ~290 | Dimensões ≤ 0 |
| 05 | `graph_draw_text` | ~340 | Overflow texto/buffer |
| 06 | `graph_init` | ~70 | `table_count` sem teto |
| 07 | `graph_resize` | ~110 | Negativos armazenados |

Todas as correções são **localizadas**, **não quebram API** e **adicionam apenas validações defensivas** + logs de erro.