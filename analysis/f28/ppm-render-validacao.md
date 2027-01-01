# frente 28 - ppm-render-validacao (nemotron)

TAREFA: auditar ppm_render: dimensoes invalidas, NULL, buffer curto, caminho invalido.

---

## Bugs Concretos em `ppm_render.c`

| Bug | Cenário | Correção Mínima (C) |
|-----|---------|---------------------|
| **fprintf sem checagem** | Disco cheio / erro de escrita → `fprintf` falha silenciosamente, função retorna `true`, `g_last_size`/`g_last_path` atualizados, arquivo incompleto | Verificar retorno de `fprintf`; em falha, `fclose`, remover arquivo, zerar globais, retornar `false` |
| **`ftell` em modo texto** | Windows: `fopen(path,"w")` abre em texto → `ftell` não reflete bytes reais (tradução CRLF) → `g_last_size` errado | Abrir com `"wb"` e escrever `\n` como `0x0A` (binário) ou aceitar que tamanho é aproximado; correção mínima: `"wb"` + `fwrite`/`fprintf` (mantém `\n`) |
| **Estado residual em falha** | `path==NULL` ou `width<=0` ou `fopen` falha → globais **não** limpos → `ppm_get_last_path()` retorna caminho da execução anterior bem-sucedida | Zerar `g_last_size=0; g_last_path[0]='\0';` no início de `ppm_render_frame` |
| **Truncamento silencioso de caminho** | `strlen(path) >= 512` → `strncpy` trunca, `g_last_path` guarda caminho inválido → `ppm_get_last_path()` retorna lixo truncado | Rejeitar `path` com `strlen(path) >= sizeof(g_last_path)` (retornar `false`) |

---

### Correções Prontas para Colar

```c
/* ===== src/ppm_render.c (trechos corrigidos) ===== */
bool ppm_render_frame(const char *path, int width, int height)
{
    FILE *fp = NULL;
    int x, y;
    uint32_t size = 0;
    int fprintf_rc;

    /* Limpa estado anterior */
    g_last_size = 0;
    g_last_path[0] = '\0';

    if (!path || width <= 0 || height <= 0) {
        return false;
    }
    if (strlen(path) >= sizeof(g_last_path)) {
        fprintf(stderr, "[PPM] Path too long (max %zu)\n", sizeof(g_last_path) - 1);
        return false;
    }

    fp = fopen(path, "wb");                 /* binário: ftell confiável em Windows */
    if (!fp) {
        fprintf(stderr, "[PPM] Failed to open %s for writing\n", path);
        return false;
    }

    fprintf_rc = fprintf(fp, "P3\n");
    if (fprintf_rc < 0) goto write_err;
    fprintf_rc = fprintf(fp, "# BBB 2002 Frame Render\n");
    if (fprintf_rc < 0) goto write_err;
    fprintf_rc = fprintf(fp, "# Generated: %u\n", (unsigned)time(NULL));
    if (fprintf_rc < 0) goto write_err;
    fprintf_rc = fprintf(fp, "%d %d\n", width, height);
    if (fprintf_rc < 0) goto write_err;
    fprintf_rc = fprintf(fp, "255\n");
    if (fprintf_rc < 0) goto write_err;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            uint8_t r = get_pixel_r(x, y, width, height);
            uint8_t g = get_pixel_g(x, y, width, height);
            uint8_t b = get_pixel_b(x, y, width, height);
            fprintf_rc = fprintf(fp, "%3d %3d %3d\n", r, g, b);
            if (fprintf_rc < 0) goto write_err;
        }
    }

    fflush(fp);
    long pos = ftell(fp);
    if (pos > 0) size = (uint32_t)pos;

    fclose(fp);

    g_last_size = size;
    strncpy(g_last_path, path, sizeof(g_last_path) - 1);
    g_last_path[sizeof(g_last_path) - 1] = '\0';
    return true;

write_err:
    fprintf(stderr, "[PPM] Write error on %s\n", path);
    fclose(fp);
    remove(path);                           /* apaga arquivo parcial */
    return false;
}
```

---

### Teste Headless `--selftest` (cola em `src/ppm_render.c` no final)

```c
#ifdef BBB_SELFTEST
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_invalid_dims(void)
{
    assert(!ppm_render_frame("/tmp/ppm_test.ppm", 0, 480));
    assert(!ppm_render_frame("/tmp/ppm_test.ppm", 640, -1));
    assert(!ppm_render_frame("/tmp/ppm_test.ppm", 640, 0));
    assert(ppm_get_last_size() == 0);
    assert(ppm_get_last_path() == NULL);
    puts("[SELFTEST] invalid_dims OK");
}

static void test_null_path(void)
{
    assert(!ppm_render_frame(NULL, 640, 480));
    assert(ppm_get_last_size() == 0);
    assert(ppm_get_last_path() == NULL);
    puts("[SELFTEST] null_path OK");
}

static void test_path_too_long(void)
{
    char long_path[600];
    memset(long_path, 'a', sizeof(long_path) - 1);
    long_path[sizeof(long_path) - 1] = '\0';
    assert(!ppm_render_frame(long_path, 10, 10));
    assert(ppm_get_last_path() == NULL);
    puts("[SELFTEST] path_too_long OK");
}

static void test_write_failure_simulated(void)
{
    /* Simula falha de escrita: caminho em diretório inexistente */
    assert(!ppm_render_frame("/nonexistent/dir/frame.ppm", 10, 10));
    assert(ppm_get_last_size() == 0);
    assert(ppm_get_last_path() == NULL);
    puts("[SELFTEST] write_failure OK");
}

static void test_success_clears_previous(void)
{
    /* Sucesso anterior */
    assert(ppm_render_frame("/tmp/ppm_ok1.ppm", 10, 10));
    uint32_t sz1 = ppm_get_last_size();
    const char *p1 = ppm_get_last_path();
    assert(sz1 > 0 && p1 && strcmp(p1, "/tmp/ppm_ok1.ppm") == 0);

    /* Falha posterior não deve manter estado antigo */
    assert(!ppm_render_frame("/nonexistent/dir/frame.ppm", 10, 10));
    assert(ppm_get_last_size() == 0);
    assert(ppm_get_last_path() == NULL);
    puts("[SELFTEST] state_cleared_on_failure OK");
}

int ppm_selftest(void)
{
    test_invalid_dims();
    test_null_path();
    test_path_too_long();
    test_write_failure_simulated();
    test_success_clears_previous();
    puts("[SELFTEST] ppm_render: ALL OK");
    return 0;
}
#endif
```

**Como rodar:**
```bash
gcc -DBBB_SDL_STUB -DBBB_SELFTEST -o ppm_test src/ppm_render.c
./ppm_test   # chama ppm_selftest() no main ou via script de teste
```
