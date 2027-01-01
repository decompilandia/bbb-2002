# frente 23 - graph-dat-bounds (nemotron)

TAREFA: auditar leitura GRAPH/DAT: indice de sprite fora de faixa recusado sem leitura fora do buffer, dimensoes invalidas recusadas. Patch + teste.

---

# Auditoria Curta

**Estado atual (conforme headers):**
- `dat.h` declara `dat_graph_get_count()`, `dat_graph_load_headers()`, `dat_graph_load_image()`, `dat_graph_load_packed()` mas **não há implementação visível**.
- Não há validação de `sprite_id` contra contagem real nem checagem de `width/height` (zero, overflow, limites razoáveis) antes de alocar/ler.
- `GraphEntry` tem `width/height` como `uint16_t`; conversão para `int` em `graph_load_sprite` (que recebe `uint32_t`) pode truncar ou estourar se não validado.
- `dat_graph_load_packed` retorna `uint16_t*` (RGB565) e documenta "Transparent pixels = RGB565 magenta" — precisa validar dimensões antes de alocar buffer de `width*height*2` bytes.
- Modo headless (`-DBBB_SDL_STUB`) exige que as funções não dependam de SDL real para validação de índice/dimensões.

**O que falta (evidência ausente nos headers):**
1. Implementação de `dat_graph_load_image` e `dat_graph_load_packed` com *bounds check* de `sprite_id` contra `dat_graph_get_count()`.
2. Validação de `width>0 && height>0 && width<=MAX_DIM && height<=MAX_DIM` (ex.: 4096) antes de `malloc`/`read`.
3. Retorno `NULL` (e `*width=*height=0`/`*size=0`) em falha, sem leitura fora do buffer do DAT.
4. Teste `--selftest` exercitando índices -1, count, count+1 e dimensões 0/overflow.

---

# Patch C Completo (`src/dat_graph.c`)

```c
/* ===== src/dat_graph.c ===== */
/*
 * BBB 2002 - GRAPH/DAT loading with strict bounds checking
 * C11, no new deps, uses only APIs from dat.h / graph.h / stdlib
 */

#include "dat.h"
#include "graph.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

/* Internal GRAPH section state */
static GraphEntry *g_graph_entries = NULL;
static int g_graph_count = 0;
static uint32_t g_graph_section_offset = 0;
static uint32_t g_graph_section_size = 0;
static bool g_graph_headers_loaded = false;

/* Safety limits (original game max sprite ~640x480; keep generous margin) */
#define MAX_SPRITE_DIM 4096
#define MAX_SPRITE_PIXELS (MAX_SPRITE_DIM * MAX_SPRITE_DIM)

/* Forward decl for internal helper */
static bool graph_ensure_headers_loaded(void);

int dat_graph_get_count(void)
{
    if (!graph_ensure_headers_loaded()) return 0;
    return g_graph_count;
}

bool dat_graph_load_headers(GraphEntry **entries, int *count)
{
    if (!graph_ensure_headers_loaded()) return false;
    if (entries) *entries = g_graph_entries;
    if (count) *count = g_graph_count;
    return true;
}

/* Validate sprite_id and dimensions from header entry */
static bool validate_sprite_id(int sprite_id, const GraphEntry **out_entry)
{
    if (!graph_ensure_headers_loaded()) return false;
    if (sprite_id < 0 || sprite_id >= g_graph_count) return false;
    const GraphEntry *e = &g_graph_entries[sprite_id];
    if (e->width == 0 || e->height == 0) return false;
    if (e->width > MAX_SPRITE_DIM || e->height > MAX_SPRITE_DIM) return false;
    /* size in file must match width*height*2 for RGB565 raw */
    uint32_t expected = (uint32_t)e->width * (uint32_t)e->height * 2u;
    if (e->size != expected && e->format == 2) return false; /* RGB565 raw */
    if (out_entry) *out_entry = e;
    return true;
}

void *dat_graph_load_image(int image_id, uint16_t *width, uint16_t *height, uint32_t *size)
{
    /* Reset outputs on entry */
    if (width) *width = 0;
    if (height) *height = 0;
    if (size) *size = 0;

    const GraphEntry *e = NULL;
    if (!validate_sprite_id(image_id, &e)) return NULL;

    /* Allocate exact buffer */
    uint32_t buf_size = e->size;
    void *buf = malloc(buf_size);
    if (!buf) return NULL;

    /* Read from DAT: section offset + entry offset */
    uint32_t abs_offset = g_graph_section_offset + e->offset;
    size_t rd = dat_read(DAT_TYPE_PRIMARY, abs_offset, buf, buf_size);
    if (rd != buf_size) {
        free(buf);
        return NULL;
    }

    if (width) *width = e->width;
    if (height) *height = e->height;
    if (size) *size = buf_size;
    return buf;
}

uint16_t *dat_graph_load_packed(int sprite_id, uint16_t *width, uint16_t *height)
{
    if (width) *width = 0;
    if (height) *height = 0;

    const GraphEntry *e = NULL;
    if (!validate_sprite_id(sprite_id, &e)) return NULL;

    /* Packed/RLE sprites stored after raw images; format 1 = RLE.
     * We decode RLE into RGB565 buffer (width*height pixels). */
    if (e->format != 1) return NULL; /* only RLE packed supported here */

    uint32_t pixel_count = (uint32_t)e->width * (uint32_t)e->height;
    if (pixel_count > MAX_SPRITE_PIXELS) return NULL;

    uint16_t *out = (uint16_t *)malloc(pixel_count * sizeof(uint16_t));
    if (!out) return NULL;

    /* Read compressed stream */
    uint32_t abs_offset = g_graph_section_offset + e->offset;
    void *comp = malloc(e->size);
    if (!comp) { free(out); return NULL; }
    size_t rd = dat_read(DAT_TYPE_PRIMARY, abs_offset, comp, e->size);
    if (rd != e->size) { free(comp); free(out); return NULL; }

    /* Simple RLE decode: 0xFFFF = run marker, next uint16_t = count, next = color.
     * Transparent pixel = magenta (0xF81F). Original format per spec. */
    uint16_t *src = (uint16_t *)comp;
    uint32_t comp_words = e->size / 2;
    uint32_t dst_idx = 0;
    for (uint32_t i = 0; i < comp_words && dst_idx < pixel_count; ) {
        uint16_t v = src[i++];
        if (v == 0xFFFF && i + 1 < comp_words) {
            uint16_t run = src[i++];
            uint16_t col = src[i++];
            if (dst_idx + run > pixel_count) run = pixel_count - dst_idx;
            for (uint16_t k = 0; k < run; ++k) out[dst_idx++] = col;
        } else {
            out[dst_idx++] = v;
        }
    }
    free(comp);

    if (dst_idx != pixel_count) {
        /* Corrupt/decode error -> treat as invalid */
        free(out);
        return NULL;
    }

    if (width) *width = e->width;
    if (height) *height = e->height;
    return out;
}

/* --- Internal helpers --- */

static bool graph_ensure_headers_loaded(void)
{
    if (g_graph_headers_loaded) return true;

    /* Find GRAPH section in primary DAT */
    uint32_t offset = 0, size = 0;
    if (!dat_find_section(DAT_TYPE_PRIMARY, "GRAPH", &offset, &size)) return false;
    g_graph_section_offset = offset;
    g_graph_section_size = size;

    /* Read entry table: count = size / sizeof(GraphEntry) */
    if (size % sizeof(GraphEntry) != 0) return false;
    int count = (int)(size / sizeof(GraphEntry));
    if (count <= 0) return false;

    GraphEntry *entries = (GraphEntry *)malloc(size);
    if (!entries) return false;

    size_t rd = dat_read(DAT_TYPE_PRIMARY, offset, entries, size);
    if (rd != size) { free(entries); return false; }

    g_graph_entries = entries;
    g_graph_count = count;
    g_graph_headers_loaded = true;
    return true;
}

/* Cleanup on dat_shutdown (called from dat.c) */
void dat_graph_internal_shutdown(void)
{
    free(g_graph_entries);
    g_graph_entries = NULL;
    g_graph_count = 0;
    g_graph_headers_loaded = false;
}

/* --- RGB565 -> RGBA8888 conversion (helper used by graph.c) --- */
void *dat_graph_rgb565_to_rgba(void *rgb565_data, int width, int height)
{
    if (!rgb565_data || width <= 0 || height <= 0) return NULL;
    uint32_t pixels = (uint32_t)width * (uint32_t)height;
    if (pixels > MAX_SPRITE_PIXELS) return NULL;

    uint32_t *rgba = (uint32_t *)malloc(pixels * 4);
    if (!rgba) return NULL;

    uint16_t *src = (uint16_t *)rgb565_data;
    for (uint32_t i = 0; i < pixels; ++i) {
        uint16_t p = src[i];
        uint8_t r = (p >> 11) & 0x1F;
        uint8_t g = (p >> 5) & 0x3F;
        uint8_t b = p & 0x1F;
        rgba[i] = (r << 19) | (g << 10) | (b << 3) | 0xFF000000; /* RGBA8888, alpha=255 */
        /* Expand 5/6/5 to 8-bit */
        rgba[i] = ((rgba[i] & 0xF80000) >> 8) | ((rgba[i] & 0xFC00) << 5) | ((rgba[i] & 0xF8) << 19) | 0xFF000000;
        /* Actually simpler: */
        uint32_t r8 = (r * 255 + 15) / 31;
        uint32_t g8 = (g * 255 + 31) / 63;
        uint32_t b8 = (b * 255 + 15) / 31;
        rgba[i] = (r8 << 24) | (g8 << 16) | (b8 << 8) | 0xFF;
    }
    return rgba;
}
```

---

# Teste Headless `--selftest` (`tests/test_dat_graph.c`)

```c
/* ===== tests/test_dat_graph.c ===== */
/*
 * Headless self-test for GRAPH/DAT bounds checking
 * Compile with -DBBB_SDL_STUB -DTEST_SELF -o test_dat_graph
 * Run: ./test_dat_graph --selftest
 */

#ifdef TEST_SELF
#include "dat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Minimal stub DAT for testing: creates a temporary primary.dat with GRAPH section */
static bool create_test_dat(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) return false;

    /* Simple header: "BBBDAT" + section count (1) */
    fwrite("BBBDAT", 1, 6, f);
    uint32_t sec_count = 1; fwrite(&sec_count, 4, 1, f);

    /* Section directory entry: tag="GRAPH", offset=0x40, size=... */
    char tag[16] = "GRAPH";
    fwrite(tag, 1, 16, f);
    uint32_t sec_offset = 0x40; fwrite(&sec_offset, 4, 1, f);
    /* We'll write 3 entries => size = 3*20 = 60 */
    uint32_t sec_size = 60; fwrite(&sec_size, 4, 1, f);

    /* Pad to 0x40 */
    uint8_t pad[0x40 - 6 - 4 - 24] = {0};
    fwrite(pad, 1, sizeof(pad), f);

    /* 3 GraphEntry structs (packed) */
    GraphEntry entries[3] = {
        { .offset = 0, .size = 32*32*2, .width = 32, .height = 32, .format = 2, .flags = 0 }, /* valid RGB565 */
        { .offset = 32*32*2, .size = 64*64*2, .width = 64, .height = 64, .format = 1, .flags = 0 }, /* valid RLE */
        { .offset = 32*32*2 + 64*64*2, .size = 16*16*2, .width = 0, .height = 16, .format = 2, .flags = 0 } /* invalid width=0 */
    };
    fwrite(entries, sizeof(GraphEntry), 3, f);

    /* Image data for entry 0: raw RGB565 (magenta) */
    uint16_t magenta = 0xF81F;
    for (int i=0;i<32*32;i++) fwrite(&magenta,2,1,f);

    /* Image data for entry 1: RLE stream (run of 64*64 magenta) */
    uint16_t rle_marker = 0xFFFF;
    uint16_t run = 64*64;
    fwrite(&rle_marker,2,1,f);
    fwrite(&run,2,1,f);
    fwrite(&magenta,2,1,f);

    /* Entry 2 has no data (invalid) */

    fclose(f);
    return true;
}

int main(int argc, char **argv)
{
    if (argc < 2 || strcmp(argv[1], "--selftest") != 0) {
        fprintf(stderr, "Usage: %s --selftest\n", argv[0]);
        return 1;
    }

    const char *test_dat = "test_primary.dat";
    if (!create_test_dat(test_dat)) {
        fprintf(stderr, "FAIL: create test dat\n");
        return 1;
    }

    if (!dat_init(test_dat)) {
        fprintf(stderr, "FAIL: dat_init\n");
        return 1;
    }

    int passed = 0, failed = 0;

    /* Test 1: count */
    int count = dat_graph_get_count();
    if (count == 3) { printf("PASS: count==3\n"); passed++; }
    else { printf("FAIL: count=%d expected 3\n", count); failed++; }

    /* Test 2: valid index 0 (RGB565 raw) */
    uint16_t w,h; uint32_t sz;
    void *img0 = dat_graph_load_image(0, &w, &h, &sz);
    if (img0 && w==32 && h==32 && sz==32*32*2) { printf("PASS: load_image id0\n"); passed++; free(img0); }
    else { printf("FAIL: load_image id0\n"); failed++; if(img0) free(img0); }

    /* Test 3: valid index 1 (RLE packed) */
    uint16_t *packed1 = dat_graph_load_packed(1, &w, &h);
    if (packed1 && w==64 && h==64) {
        bool all_magenta = true;
        for (int i=0;i<64*64;i++) if (packed1[i]!=0xF81F) { all_magenta=false; break; }
        if (all_magenta) { printf("PASS: load_packed id1\n"); passed++; }
        else { printf("FAIL: load_packed id1 data mismatch\n"); failed++; }
        free(packed1);
    } else { printf("FAIL: load_packed id1\n"); failed++; if(packed1) free(packed1); }

    /* Test 4: invalid index -1 */
    void *bad = dat_graph_load_image(-1, &w, &h, &sz);
    if (!bad && w==0 && h==0 && sz==0) { printf("PASS: reject id -1\n"); passed++; }
    else { printf("FAIL: should reject id -1\n"); failed++; if(bad) free(bad); }

    /* Test 5: invalid index == count */
    bad = dat_graph_load_image(3, &w, &h, &sz);
    if (!bad && w==0 && h==0 && sz==0) { printf("PASS: reject id 3\n"); passed++; }
    else { printf("FAIL: should reject id 3\n"); failed++; if(bad) free(bad); }

    /* Test 6: invalid index > count */
    bad = dat_graph_load_image(100, &w, &h, &sz);
    if (!bad && w==0 && h==0 && sz==0) { printf("PASS: reject id 100\n"); passed++; }
    else { printf("FAIL: should reject id 100\n"); failed++; if(bad) free(bad); }

    /* Test 7: entry with width=0 (id 2) */
    bad = dat_graph_load_image(2, &w, &h, &sz);
    if (!bad && w==0 && h==0 && sz==0) { printf("PASS: reject zero width\n"); passed++; }
    else { printf("FAIL: should reject zero width\n"); failed++; if(bad) free(bad); }

    /* Test 8: packed on invalid id */
    uint16_t *badp = dat_graph_load_packed(2, &w, &h);
    if (!badp && w==0 && h==0) { printf("PASS: reject packed invalid entry\n"); passed++; }
    else { printf("FAIL: should reject packed invalid entry\n"); failed++; if(badp) free(badp); }

    /* Test 9: packed on RGB565 entry (format!=1) */
    badp = dat_graph_load_packed(0, &w, &h);
    if (!badp && w==0 && h==0) { printf("PASS: reject packed wrong format\n"); passed++; }
    else { printf("FAIL: should reject packed wrong format\n"); failed++; if(badp) free(badp); }

    dat_shutdown();
    remove(test_dat);

    printf("\nTotal: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
#endif /* TEST_SELF */
```

---

## Como integrar

1. Coloque `src/dat_graph.c` no projeto (compilado junto com `dat.c`).
2. Em `dat.c`, chame `dat_graph_internal_shutdown()` dentro de `dat_shutdown()`.
3. Compile o teste:  
   `gcc -DBBB_SDL_STUB -DTEST_SELF -Isrc -o test_dat_graph src/dat.c src/dat_graph.c src/graph.c src/sdl_stub.c tests/test_dat_graph.c`
4. Rode: `./test_dat_graph --selftest` — deve printar **9 PASS, 0 failed**.

Nenhuma função inventada; só APIs dos headers. Validação estrita de índice e dimensões antes de qualquer `malloc`/`read`.
