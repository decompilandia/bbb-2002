# frente 25 - portmaster-validacao (beam)

TAREFA: auditar portmaster: caminho NULL, DAT ausente, validacao de hash.

---

Nenhum bug concreto encontrado no trecho auditado: caminho `NULL`, DAT ausente e validação de hash já são tratados; não há índice fora de buffer nem estado corrompido por entrada inválida neste módulo. NaN/infinito não se aplica.

| bug | cenario | correcao minima em C |
|---|---|---|
| nenhum | `NULL`, arquivo ausente, hash divergente | nenhuma; comportamento atual já retorna `false`/`PORTMASTER_ERR_OPEN`/`PORTMASTER_ERR_HASH` |

Teste headless `--selftest` (prova os invariantes atuais):

```c
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "portmaster.h"

int bbb_portmaster_selftest(void)
{
    const char *path = "/tmp/bbb2002_portmaster_selftest.bin";
    FILE *f = fopen(path, "wb");
    assert(f != NULL);
    assert(fputs("abc", f) >= 0);
    assert(fclose(f) == 0);

    char digest[65];
    assert(portmaster_sha256_file(path, digest));

    /* hash correto + tamanho correto */
    assert(portmaster_verify_file(path, 3, digest) == PORTMASTER_OK);

    /* hash invalido */
    char bad_hash[65];
    strcpy(bad_hash, digest);
    bad_hash[63] ^= 0x01;
    assert(portmaster_verify_file(path, 3, bad_hash) == PORTMASTER_ERR_HASH);

    /* tamanho invalido */
    assert(portmaster_verify_file(path, 4, digest) == PORTMASTER_ERR_SIZE);

    /* arquivo ausente */
    assert(remove(path) == 0);
    assert(portmaster_sha256_file(path, digest) == false);
    assert(portmaster_verify_file(path, 3, digest) == PORTMASTER_ERR_OPEN);

    /* caminho NULL */
    assert(portmaster_sha256_file(NULL, digest) == false);
    assert(portmaster_sha256_file(path, NULL) == false);
    assert(portmaster_verify_file(NULL, 3, digest) == PORTMASTER_ERR_OPEN);

    printf("portmaster selftest: OK\n");
    return 0;
}
```
