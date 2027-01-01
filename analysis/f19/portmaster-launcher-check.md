# frente 19 - portmaster-launcher-check (beam)

TAREFA: auditar launcher PortMaster: valida os 3 DATs (SHA-256), mensagem clara se faltar arquivo, teste headless; patch do que faltar.

---

## 1. Auditoria curta (segundo os headers)

- `portmaster.h` já define o contrato completo: nomes, tamanhos, SHA-256 esperados dos 3 DATs, enum de status e as funções públicas.
- `dat.h` expõe o loader e o tamanho dos DATs, mas não há, nos headers, implementação de SHA-256, validação de arquivo, tratamento de arquivo ausente nem ponto de entrada headless.
- O que falta: implementar `portmaster_sha256_file`, `portmaster_verify_file`, `portmaster_verify_dat/sound/music`, `portmaster_verify_strerror`, mais um selftest `--selftest` que prove a validação e a mensagem clara para arquivo ausente.

## 2. Patch C completo (C11, sem dependências novas)

```c
/* src/portmaster.c */
#include "portmaster.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t h[8];
    uint64_t total;
    unsigned char buf[64];
    size_t len;
} sha256_ctx;

static uint32_t rotr32(uint32_t value, unsigned int count)
{
    return (value >> count) | (value << (32u - count));
}

static const uint32_t sha256_k[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
    0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
    0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
    0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
    0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

static void sha256_init(sha256_ctx *ctx)
{
    ctx->h[0] = 0x6a09e667u;
    ctx->h[1] = 0xbb67ae85u;
    ctx->h[2] = 0x3c6ef372u;
    ctx->h[3] = 0xa54ff53au;
    ctx->h[4] = 0x510e527fu;
    ctx->h[5] = 0x9b05688cu;
    ctx->h[6] = 0x1f83d9abu;
    ctx->h[7] = 0x5be0cd19u;
    ctx->total = 0u;
    ctx->len = 0u;
}

static void sha256_transform(sha256_ctx *ctx, const unsigned char *data)
{
    uint32_t w[64];
    uint32_t a, b, c, d, e, f, g, h;
    unsigned int i;

    for (i = 0u; i < 16u; ++i) {
        w[i] = ((uint32_t)data[i * 4u] << 24) |
               ((uint32_t)data[i * 4u + 1u] << 16) |
               ((uint32_t)data[i * 4u + 2u] << 8) |
               ((uint32_t)data[i * 4u + 3u]);
    }
    for (i = 16u; i < 64u; ++i) {
        uint32_t s0 = rotr32(w[i - 15u], 7u) ^ rotr32(w[i - 15u], 18u) ^ (w[i - 15u] >> 3u);
        uint32_t s1 = rotr32(w[i - 2u], 17u) ^ rotr32(w[i - 2u], 19u) ^ (w[i - 2u] >> 10u);
        w[i] = w[i - 16u] + s0 + w[i - 7u] + s1;
    }

    a = ctx->h[0];
    b = ctx->h[1];
    c = ctx->h[2];
    d = ctx->h[3];
    e = ctx->h[4];
    f = ctx->h[5];
    g = ctx->h[6];
    h = ctx->h[7];

    for (i = 0u; i < 64u; ++i) {
        uint32_t s1 = rotr32(e, 6u) ^ rotr32(e, 11u) ^ rotr32(e, 25u);
        uint32_t ch = (e & f) ^ (~e & g);
        uint32_t temp1 = h + s1 + ch + sha256_k[i] + w[i];
        uint32_t s0 = rotr32(a, 2u) ^ rotr32(a, 13u) ^ rotr32(a, 22u);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t temp2 = s0 + maj;

        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
    }

    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
    ctx->h[5] += f;
    ctx->h[6] += g;
    ctx->h[7] += h;
}

static void sha256_update(sha256_ctx *ctx, const unsigned char *data, size_t len)
{
    ctx->total += (uint64_t)len;

    while (len != 0u) {
        size_t space = 64u - ctx->len;
        size_t take = len < space ? len : space;

        memcpy(ctx->buf + ctx->len, data, take);
        ctx->len += take;
        data += take;
        len -= take;

        if (ctx->len == 64u) {
            sha256_transform(ctx, ctx->buf);
            ctx->len = 0u;
        }
    }
}

static void sha256_final(sha256_ctx *ctx, unsigned char *digest)
{
    unsigned int i;

    ctx->buf[ctx->len++] = 0x80u;

    if (ctx->len > 56u) {
        memset(ctx->buf + ctx->len, 0, 64u - ctx->len);
        sha256_transform(ctx, ctx->buf);
        ctx->len = 0u;
    }

    memset(ctx->buf + ctx->len, 0, 56u - ctx->len);

    {
        uint64_t bit_count = ctx->total * 8u;
        for (i = 0u; i < 8u; ++i) {
            ctx->buf[56u + i] = (unsigned char)((bit_count >> (56u - i * 8u)) & 0xffu);
        }
    }

    sha256_transform(ctx, ctx->buf);

    for (i = 0u; i < 8u; ++i) {
        digest[i * 4u] = (unsigned char)((ctx->h[i] >> 24) & 0xffu);
        digest[i * 4u + 1u] = (unsigned char)((ctx->h[i] >> 16) & 0xffu);
        digest[i * 4u + 2u] = (unsigned char)((ctx->h[i] >> 8) & 0xffu);
        digest[i * 4u + 3u] = (unsigned char)(ctx->h[i] & 0xffu);
    }
}

bool portmaster_sha256_file(const char *path, char out_hex[65])
{
    sha256_ctx ctx;
    FILE *file;
    unsigned char buffer[8192];
    size_t read_count;

    if (path == NULL || out_hex == NULL) {
        return false;
    }

    out_hex[0] = '\0';

    file = fopen(path, "rb");
    if (file == NULL) {
        return false;
    }

    sha256_init(&ctx);

    for (;;) {
        read_count = fread(buffer, 1u, sizeof(buffer), file);
        if (read_count != 0u) {
            sha256_update(&ctx, buffer, read_count);
        }
        if (read_count < sizeof(buffer)) {
            if (ferror(file)) {
                fclose(file);
                out_hex[0] = '\0';
                return false;
            }
            break;
        }
    }

    {
        unsigned char digest[32];
        sha256_final(&ctx, digest);
        for (size_t i = 0u; i < 32u; ++i) {
            (void)sprintf(out_hex + i * 2u, "%02x", digest[i]);
        }
        out_hex[64] = '\0';
    }

    if (fclose(file) != 0) {
        out_hex[0] = '\0';
        return false;
    }

    return true;
}

int portmaster_verify_file(const char *path, unsigned long long expected_size,
                           const char *expected_sha256)
{
    FILE *file;
    long file_size;

    if (path == NULL || expected_sha256 == NULL) {
        return PORTMASTER_ERR_OPEN;
    }

    file = fopen(path, "rb");
    if (file == NULL) {
        return PORTMASTER_ERR_OPEN;
    }

    if (fseek(file, 0L, SEEK_END) != 0) {
        fclose(file);
        return PORTMASTER_ERR_READ;
    }

    file_size = ftell(file);
    if (file_size < 0L) {
        fclose(file);
        return PORTMASTER_ERR_READ;
    }

    fclose(file);

    if ((unsigned long long)file_size != expected_size) {
        return PORTMASTER_ERR_SIZE;
    }

    {
        char actual_sha256[65];

        if (!portmaster_sha256_file(path, actual_sha256)) {
            return PORTMASTER_ERR_READ;
        }

        if (strcmp(actual_sha256, expected_sha256) != 0) {
            return PORTMASTER_ERR_HASH;
        }
    }

    return PORTMASTER_OK;
}

int portmaster_verify_dat(const char *path)
{
    return portmaster_verify_file(path, PORTMASTER_BBB_DAT_SIZE,
                                 PORTMASTER_BBB_DAT_SHA256);
}

int portmaster_verify_sound(const char *path)
{
    return portmaster_verify_file(path, PORTMASTER_SOUND_DAT_SIZE,
                                 PORTMASTER_SOUND_DAT_SHA256);
}

int portmaster_verify_music(const char *path)
{
    return portmaster_verify_file(path, PORTMASTER_MUSIC_DAT_SIZE,
                                 PORTMASTER_MUSIC_DAT_SHA256);
}

const char *portmaster_verify_strerror(int status)
{
    switch (status) {
        case PORTMASTER_OK:
            return "OK";
        case PORTMASTER_ERR_OPEN:
            return "cannot open file (missing or inaccessible)";
        case PORTMASTER_ERR_READ:
            return "read error while validating file";
        case PORTMASTER_ERR_SIZE:
            return "file size does not match the original DAT";
        case PORTMASTER_ERR_HASH:
            return "SHA-256 does not match the original DAT";
        default:
            return "unknown PortMaster validation error";
    }
}
```

## 3. Teste headless curto para `--selftest`

```c
/* tests/portmaster_selftest.c */
#include "portmaster.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int check_missing_file(void)
{
    const char *path = "portmaster_missing_file_for_selftest.dat";
    int status;

    remove(path);
    status = portmaster_verify_dat(path);
    if (status != PORTMASTER_ERR_OPEN) {
        fprintf(stderr, "missing-file test: expected ERR_OPEN, got %d\n", status);
        return 1;
    }

    printf("missing file: %s -> %s\n", path, portmaster_verify_strerror(status));
    return 0;
}

static int check_sha256(void)
{
    const char *path = "portmaster_sha_selftest.tmp";
    const char *expected = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
    char actual[65];
    FILE *file;
    int failures = 0;

    file = fopen(path, "wb");
    if (file == NULL) {
        fprintf(stderr, "cannot create SHA-256 test file\n");
        return 1;
    }
    if (fputs("abc", file) == EOF || fclose(file) != 0) {
        fprintf(stderr, "cannot write SHA-256 test file\n");
        remove(path);
        return 1;
    }

    if (!portmaster_sha256_file(path, actual) || strcmp(actual, expected) != 0) {
        fprintf(stderr, "SHA-256 test failed: got %s\n", actual);
        failures = 1;
    } else {
        printf("sha256(\"abc\") = %s OK\n", actual);
    }

    remove(path);
    return failures;
}

static int check_optional_dat(const char *directory, const char *filename,
                             int (*verify)(const char *))
{
    char path[4096];
    FILE *file;
    int status;

    if (snprintf(path, sizeof(path), "%s/%s", directory, filename) >= (int)sizeof(path)) {
        fprintf(stderr, "path too long: %s/%s\n", directory, filename);
        return 1;
    }

    file = fopen(path, "rb");
    if (file == NULL) {
        printf("%s: %s\n", filename, portmaster_verify_strerror(PORTMASTER_ERR_OPEN));
        return 0;
    }
    fclose(file);

    status = verify(path);
    printf("%s: %s\n", filename, portmaster_verify_strerror(status));
    return status == PORTMASTER_OK ? 0 : 1;
}

int main(int argc, char **argv)
{
    const char *directory = ".";
    int failures = 0;

    if (argc < 2 || strcmp(argv[1], "--selftest") != 0) {
        fprintf(stderr, "usage: %s --selftest [directory]\n", argv[0]);
        return 2;
    }
    if (argc > 2) {
        directory = argv[2];
    }

    failures += check_missing_file();
    failures += check_sha256();
    failures += check_optional_dat(directory, PORTMASTER_BBB_DAT, portmaster_verify_dat);
    failures += check_optional_dat(directory, PORTMASTER_SOUND_DAT, portmaster_verify_sound);
    failures += check_optional_dat(directory, PORTMASTER_MUSIC_DAT, portmaster_verify_music);

    if (failures != 0) {
        fprintf(stderr, "portmaster selftest: %d failure(s)\n", failures);
        return 1;
    }

    printf("portmaster selftest: OK\n");
    return 0;
}
```

Compilação headless:

```sh
gcc -std=c11 -O2 -Wall -Wextra -DBBB_SDL_STUB -I src \
    src/portmaster.c tests/portmaster_selftest.c -o portmaster_selftest
./portmaster_selftest --selftest
```
