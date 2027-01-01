# Relatório — Frente 17 / módulo `portmaster` (verificação de DATs)

## 1. API pública exata do módulo embutido

Funções públicas observáveis no código:

- `bool portmaster_sha256_file(const char *path, char out_hex[65]);`
- `int portmaster_verify_file(const char *path, unsigned long long expected_size, const char *expected_sha256);`
- `int portmaster_verify_dat(const char *path);`
- `int portmaster_verify_sound(const char *path);`
- `int portmaster_verify_music(const char *path);`
- `const char *portmaster_verify_strerror(int status);`

Constantes/macro esperadas em `portmaster.h` (referenciadas, valores não mostrados no trecho):

- Status: `PORTMASTER_OK`, `PORTMASTER_ERR_OPEN`, `PORTMASTER_ERR_READ`, `PORTMASTER_ERR_SIZE`, `PORTMASTER_ERR_HASH`
- DAT: `PORTMASTER_BBB_DAT_SIZE`, `PORTMASTER_BBB_DAT_SHA256`
- Som: `PORTMASTER_SOUND_DAT_SIZE`, `PORTMASTER_SOUND_DAT_SHA256`
- Música: `PORTMASTER_MUSIC_DAT_SIZE`, `PORTMASTER_MUSIC_DAT_SHA256`

Structs públicas: nenhuma exposta no trecho; `Sha256Ctx` é `static` e interna (inferência).

## 2. Onde ligar no jogo real

Inferência: este módulo é de empacotamento/verificação, não de gameplay. Deve rodar antes do carregamento de recursos, não em `simulation.c`, `hud.c`, `menu.c`, `house_render.c` ou `autonomy.c`.

- Provável chamador principal: `main.c`, em `main()`, após resolver caminhos/argumentos e antes da inicialização DirectDraw/recursos.
- Alternativa: `game.c`, na função de inicialização de dados, se `main.c` apenas delega.
- Teste headless/selftest: chamador de selftest, para provar ligação sem depender de janela DirectDraw.
- Launcher PortMaster: pode chamar a mesma verificação antes de executar o binário; o binário também pode revalidar.

Não inventar nomes de DATs além dos já implícitos: `BBB.DAT`, som e música (inferência a partir dos nomes das funções).

## 3. Patch mínimo sugerido em C

```c
#include "portmaster.h"

/* Chamada cedo em main.c, antes de init de DirectDraw/recursos. */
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
        fprintf(stderr, "sound.dat: %s\n", portmaster_verify_strerror(rc));
        return rc;
    }

    rc = portmaster_verify_music(path_music);
    if (rc != PORTMASTER_OK) {
        fprintf(stderr, "music.dat: %s\n", portmaster_verify_strerror(rc));
        return rc;
    }

    return PORTMASTER_OK;
}
```

Compatível com `-DBBB_SDL_STUB`: `portmaster` não usa SDL/DirectDraw; a verificação pode rodar em modo headless. Guardar apenas a inicialização gráfica, não esta chamada.

## 4. Asserts de selftest nomeados

```c
BBB_SELFTEST_ASSERT(portmaster_sha256_file(path_dat, digest) == true,
                    "BBB_SELFTEST_PORTMASTER_SHA256_FILE");

BBB_SELFTEST_ASSERT(portmaster_verify_file(path_dat,
                                          PORTMASTER_BBB_DAT_SIZE,
                                          PORTMASTER_BBB_DAT_SHA256) == PORTMASTER_OK,
                    "BBB_SELFTEST_PORTMASTER_VERIFY_FILE_OK");

BBB_SELFTEST_ASSERT(portmaster_verify_dat(path_dat) == PORTMASTER_OK,
                    "BBB_SELFTEST_PORTMASTER_VERIFY_DAT");

BBB_SELFTEST_ASSERT(portmaster_verify_sound(path_sound) == PORTMASTER_OK,
                    "BBB_SELFTEST_PORTMASTER_VERIFY_SOUND");

BBB_SELFTEST_ASSERT(portmaster_verify_music(path_music) == PORTMASTER_OK,
                    "BBB_SELFTEST_PORTMASTER_VERIFY_MUSIC");

BBB_SELFTEST_ASSERT(strcmp(portmaster_verify_strerror(PORTMASTER_OK), "ok") == 0,
                    "BBB_SELFTEST_PORTMASTER_STRERROR");
```

Esses asserts provam que o módulo embutido está ligado ao selftest e que a verificação de DATs funciona em modo headless.