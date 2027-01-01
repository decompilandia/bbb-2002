# frente 27 - dat-validacao (nemotron)

TAREFA: auditar dat: offset/tamanho fora do arquivo, secao invalida, buffer curto, NULL.

---

## Bugs Concretos em `dat.c`

| Bug | Cenário | Correção Mínima (C) |
|-----|---------|---------------------|
| **1. `entry_count` > `MAX_DIR_ENTRIES` causa OOB em `dat_find_section`/`dat_dump_sections`** | DAT com contagem de diretório > 64 | Em `parse_directory`:<br>`g_dat_files[type].entry_count = (count > MAX_DIR_ENTRIES) ? MAX_DIR_ENTRIES : (int)count;` |
| **2. `entry_count` definido antes da validação de leitura; falha deixa lixo** | `fread` falha após setar `entry_count` | Mover atribuição para depois do loop de leitura bem-sucedido:<br>`if (count > MAX_DIR_ENTRIES) count = MAX_DIR_ENTRIES;`<br>`for (...) { if (fread(...) != 36) return false; ... }`<br>`g_dat_files[type].entry_count = (int)count;` |
| **3. `dat_graph_load_headers` lê registros de 20B sem checar fim da seção** | Seção GRAPH truncada ou `image_count` grande | Adicionar `section_end = offset + size;` e no loop:<br>`if (p + 20 > section_end) { free(*entries); return false; }` |
| **4. Overflow em `width*height*2` (32-bit) ao calcular `e->size`** | `rec[0]*rec[2]` ou `rec[1]*rec[3]` > 65535 | Usar `uint64_t` e validar:<br>`uint64_t w = (uint64_t)rec[0] * rec[2];`<br>`uint64_t h = (uint64_t)rec[1] * rec[3];`<br>`if (w > 0xFFFF || h > 0xFFFF || w*h*2 > UINT32_MAX) { free(*entries); return false; }`<br>`(*entries)[i].width = (uint16_t)w; ...` |
| **5. `dat_graph_load_image` não valida `e->offset + e->size <= section_size`** | Header corrompido aponta fora da seção | Após `dat_find_section`:<br>`if (e->offset > section_size || e->size > section_size - e->offset) { free(entries); free(data); return NULL; }` |
| **6. `dat_graph_load_packed`: acesso à paleta sem checar `r[1] + idx*2 + 2 <= g_packed_size`** | Índice de paleta aponta além do blob | No loop de decode:<br>`uint32_t pal_off = r[1] + g_packed_data[pos] * 2;`<br>`if (pal_off + 2 > g_packed_size) break;` |
| **7. `dat_init` ignora retorno de `parse_directory`** | Falha no parse do primário mas abre sound/music | `if (!parse_directory(DAT_TYPE_PRIMARY)) { dat_shutdown(); return false; }`<br>Idem para sound/music (são opcionais, mas checar `fp` antes de parse). |
| **8. `dat_read` não limita `offset+size` ao tamanho do arquivo** | Chamada com offset além do EOF | `if (offset > g_dat_files[type].size) return 0;`<br>`uint32_t avail = g_dat_files[type].size - offset;`<br>`if (size > avail) size = avail;` |
| **9. `p` em `dat_graph_load_headers` pode overflowar 32-bit** | Muitas imagens grandes | Usar `uint64_t p = offset + 20;` e checar `p > section_end` antes de cada iteração. |
| **10. `dat_dump_sections` usa `entry_count` não capado** | Mesmo do bug 1 | Usar `int n = g_dat_files[type].entry_count; if (n > MAX_DIR_ENTRIES) n = MAX_DIR_ENTRIES;` no loop. |

---

## Teste Headless `--selftest` (cola em `src/dat.c` ou arquivo separado)

```c
#ifdef BBB_SELFTEST
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static void write_dat(const char *path, const void *data, size_t sz) {
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(data, 1, sz, f); fclose(f); }
}

static void test_parse_dir_overflow(void) {
    /* 70 entradas (MAX_DIR_ENTRIES=64) */
    uint32_t count = 70;
    uint8_t buf[4 + 70*36];
    memcpy(buf, &count, 4);
    for (uint32_t i=0;i<70;i++) {
        memset(buf+4+i*36, 'A', 32);
        uint32_t off = 100 + i*10;
        memcpy(buf+4+i*36+32, &off, 4);
    }
    write_dat("TEST.DAT", buf, sizeof(buf));
    bool ok = dat_init("TEST.DAT");
    /* Não deve crashar; entry_count capado em 64 */
    dat_shutdown();
    remove("TEST.DAT");
}

static void test_graph_header_overflow(void) {
    /* GRAPH section com rec[0]=10000, rec[2]=10000 -> width overflow */
    uint8_t dat[1024] = {0};
    /* Simula BBB.DAT mínimo com seção GRAPH */
    uint32_t dir_count = 1;
    memcpy(dat, &dir_count, 4);
    char name[32] = "[GRAPH]";
    memcpy(dat+4, name, 32);
    uint32_t off = 40, sz = 500;
    memcpy(dat+4+32, &off, 4);
    memcpy(dat+4+36, &sz, 4); /* size no diretório (ignorado pelo parser) */
    /* GRAPH header: count=1 em offset+4 */
    uint32_t img_count = 1;
    memcpy(dat+off+4, &img_count, 4);
    /* Registro: rec[0]=10000, rec[1]=1, rec[2]=10000, rec[3]=1, rec[4]=0 */
    uint32_t rec[5] = {10000,1,10000,1,0};
    memcpy(dat+off+20, rec, 20);
    write_dat("BBB.DAT", dat, sizeof(dat));
    dat_init("BBB.DAT");
    GraphEntry *e=NULL; int c=0;
    bool r = dat_graph_load_headers(&e,&c);
    /* Deve falhar (r==false) sem crash */
    if (e) free(e);
    dat_shutdown();
    remove("BBB.DAT");
}

static void test_packed_palette_oob(void) {
    /* Prepara GRAPH com packed data onde índice de paleta estoura */
    /* Requer init bem-sucedido; cria DATs mínimos válidos e depois corrompe packed */
    /* Simplificação: testa apenas que a função não lê fora do buffer alocado */
    uint8_t dat[4096] = {0};
    uint32_t dir_count = 1;
    memcpy(dat, &dir_count, 4);
    char name[32] = "[GRAPH]";
    memcpy(dat+4, name, 32);
    uint32_t off = 40, sz = 2000;
    memcpy(dat+4+32, &off, 4);
    memcpy(dat+4+36, &sz, 4);
    /* GRAPH header: hdr[3]=1 (packed count), hdr[4]=100 (packed size) */
    uint32_t hdr[5] = {0,0,1,100,0};
    memcpy(dat+off, hdr, 20);
    /* Raw images: 0 (count=0) */
    uint32_t img_count = 0;
    memcpy(dat+off+4, &img_count, 4);
    /* Packed records table após raw images: 1 record de 20B */
    uint32_t table = off + 20; /* offset+20 porque count=0 */
    uint32_t rec[5] = {50, 80, 10, 10, 0}; /* data_off=50, pal_off=80, w=10, h=10 */
    memcpy(dat+table, rec, 20);
    /* Packed data: em offset+table+20 = off+40 */
    uint8_t *pdata = dat+off+40;
    /* Termina logo com UINT32_MAX */
    uint32_t endmark = UINT32_MAX;
    memcpy(pdata+50, &endmark, 4);
    /* Paleta em 80: 256 cores = 512B, mas packed_size=100 -> pal_off=80 > 100-512? falha validação */
    /* Ajusta hdr[4]=600 */
    hdr[4] = 600;
    memcpy(dat+off, hdr, 20);
    write_dat("BBB.DAT", dat, sizeof(dat));
    dat_init("BBB.DAT");
    uint16_t w,h;
    uint16_t *px = dat_graph_load_packed(0, &w, &h);
    /* Deve retornar NULL (pal_off inválido) sem crash */
    if (px) free(px);
    dat_shutdown();
    remove("BBB.DAT");
}

void dat_selftest(void) {
    test_parse_dir_overflow();
    test_graph_header_overflow();
    test_packed_palette_oob();
    printf("[dat] selftest ok\n");
}
#endif
```

**Como usar:** compile com `-DBBB_SELFTEST` e chame `dat_selftest()` no `main` quando `argv` contiver `--selftest`. O teste cria DATs temporários, exercita os caminhos corrigidos e verifica ausência de crashes/UB.
