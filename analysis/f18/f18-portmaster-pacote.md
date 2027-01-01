# Relatório — Frente 17 / `portmaster`

## Bug/lacuna concreta

`bbb2002.sh:22` define apenas `DAT_FILE="$DATA_DIR/BBB.DAT"`. Em seguida, `bbb2002.sh:43-47` verifica a existência apenas de `BBB.DAT`, e `bbb2002.sh:49-54` valida por hash/tamanho apenas `BBB.DAT`. Isso deixa `BBBSOUND.DAT` e `BBBMUSIC.DAT` sem verificação de existência no launcher, embora `src/portmaster.h` defina contrato completo para os três arquivos. (inferência: a integração C em `main.c` também não está visível no trecho fornecido; o patch abaixo cobre essa ligação.)

## Patch C11 pronto para colar

```c
#include "portmaster.h"

#include <stdio.h>

/* Ligar cedo em main.c, antes da inicializacao de DirectDraw/recursos.
 * (inferencia: ponto de chamada exato depende da estrutura atual de main.c) */
static int bbb_verify_original_data(const char *path_dat,
                                    const char *path_sound,
                                    const char *path_music)
{
    int rc;

    rc = portmaster_verify_dat(path_dat);
    if (rc != PORTMASTER_OK) {
        fprintf(stderr, "BBB.DAT: %s\n", portmaster_verify_strerror(rc));
        return rc;
    }

    rc = portmaster_verify_sound(path_sound);
    if (rc != PORTMASTER_OK) {
        fprintf(stderr, "BBBSOUND.DAT: %s\n", portmaster_verify_strerror(rc));
        return rc;
    }

    rc = portmaster_verify_music(path_music);
    if (rc != PORTMASTER_OK) {
        fprintf(stderr, "BBBMUSIC.DAT: %s\n", portmaster_verify_strerror(rc));
        return rc;
    }

    return PORTMASTER_OK;
}
```

Chamada sugerida:

```c
if (bbb_verify_original_data("extracted/BBB.DAT",
                            "extracted/BBBSOUND.DAT",
                            "extracted/BBBMUSIC.DAT") != PORTMASTER_OK) {
    return 1;
}
```

Patch auxiliar no launcher para a lacuna concreta de existência:

```sh
for pm_dat in "$DATA_DIR/BBB.DAT" "$DATA_DIR/BBBSOUND.DAT" "$DATA_DIR/BBBMUSIC.DAT"; do
    if [ ! -f "$pm_dat" ]; then
        echo "[bbb2002] ERRO: $pm_dat nao encontrado" >&2
        exit 1
    fi
done
```

## Selftest de regressão

```c
#include "portmaster.h"

#include <stdio.h>
#include <string.h>

int portmaster_selftest(void)
{
    int failures = 0;
    char digest[65];
    char wrong_hash[65];
    const char *tmp_name = "bbb_portmaster_selftest.tmp";
    const char *missing_name = "bbb_portmaster_selftest_missing.tmp";
    const char *empty_sha256 =
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";
    FILE *f;

    memset(wrong_hash, '0', 64);
    wrong_hash[64] = '\0';

    f = fopen(tmp_name, "wb");
    if (f != NULL) {
        fclose(f);
    } else {
        failures++;
    }

    if (f != NULL) {
        if (!portmaster_sha256_file(tmp_name, digest) ||
            strcmp(digest, empty_sha256) != 0) {
            failures++;
        }

        if (portmaster_verify_file(tmp_name, 0ULL, empty_sha256) != PORTMASTER_OK) {
            failures++;
        }

        if (portmaster_verify_file(tmp_name, 1ULL, empty_sha256) != PORTMASTER_ERR_SIZE) {
            failures++;
        }

        if (portmaster_verify_file(tmp_name, 0ULL, wrong_hash) != PORTMASTER_ERR_HASH) {
            failures++;
        }

        remove(tmp_name);
    }

    if (portmaster_sha256_file(missing_name, digest)) {
        failures++;
    }

    if (portmaster_verify_file(missing_name, 0ULL, empty_sha256) != PORTMASTER_ERR_OPEN) {
        failures++;
    }

    if (strcmp(portmaster_verify_strerror(PORTMASTER_OK), "ok") != 0) {
        failures++;
    }

    if (portmaster_verify_strerror(PORTMASTER_ERR_OPEN) == NULL ||
        portmaster_verify_strerror(PORTMASTER_ERR_OPEN)[0] == '\0') {
        failures++;
    }
    if (portmaster_verify_strerror(PORTMASTER_ERR_READ) == NULL ||
        portmaster_verify_strerror(PORTMASTER_ERR_READ)[0] == '\0') {
        failures++;
    }
    if (portmaster_verify_strerror(PORTMASTER_ERR_SIZE) == NULL ||
        portmaster_verify_strerror(PORTMASTER_ERR_SIZE)[0] == '\0') {
        failures++;
    }
    if (portmaster_verify_strerror(PORTMASTER_ERR_HASH) == NULL ||
        portmaster_verify_strerror(PORTMASTER_ERR_HASH)[0] == '\0') {
        failures++;
    }

    {
        const char *paths[3] = {
            "extracted/BBB.DAT",
            "extracted/BBBSOUND.DAT",
            "extracted/BBBMUSIC.DAT"
        };
        int (*verify[3])(const char *) = {
            portmaster_verify_dat,
            portmaster_verify_sound,
            portmaster_verify_music
        };
        size_t i;

        for (i = 0; i < 3; i++) {
            FILE *probe = fopen(paths[i], "rb");
            if (probe != NULL) {
                fclose(probe);
                if (verify[i](paths[i]) != PORTMASTER_OK) {
                    failures++;
                }
            }
        }
    }

    return failures;
}
```

Resultado esperado: `portmaster_selftest()` retorna `0` em caso de sucesso (`PASS`); qualquer valor diferente de zero indica `FAIL`.