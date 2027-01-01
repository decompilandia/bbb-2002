# frente 25 - config-validacao (nemotron)

TAREFA: auditar config: valores fora de faixa, arquivo ausente/corrompido, NULL.

---

### Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **UB em `atoi` + corrupção silenciosa** | `volume=2147483648` (overflow `int`) → Comportamento Indefinido. `volume=abc` → `0` silencioso (diferente do default `100`). | Substituir `atoi` por `strtol` com validação de `endptr`, `errno` e faixa; falha ignora a linha (mantém default/clamp). |
| **`parse_bool` aceita lixo como `false`** | `fullscreen=garbage` → `false` (default `false` maska erro). `show_walls=0` → `false` (ok), mas `show_walls=false` → `false` (ok). `show_walls=garbage` → `false` corrompe `true` default. | `parse_bool` retorna `int` (`1`=true, `0`=false, `-1`=inválido). Em `config_load`, se `-1`, ignora a linha. |
| **Truncamento de linha longa (`fgets` 256)** | Linha > 255 chars (ex: path longo injetado) → `fgets` lê pedaço, resto vira próxima "linha" → parse corrupto. | Aumentar buffer p/ 1024 (cobre qualquer `key=val` razoável) e verificar `strchr(line, '\n')`; se ausente, consumir resto da linha e ignorar entrada. |

---

### Correções (prontas para colar)

```c
/* ===== src/config.c (substituir trechos) ===== */

#include <errno.h>
#include <limits.h>

/* Substitui parse_bool */
static int parse_bool(const char *s)
{
    if (strcmp(s, "1") == 0 || strcmp(s, "true") == 0 ||
        strcmp(s, "on") == 0  || strcmp(s, "yes") == 0)
        return 1;
    if (strcmp(s, "0") == 0 || strcmp(s, "false") == 0 ||
        strcmp(s, "off") == 0 || strcmp(s, "no") == 0)
        return 0;
    return -1; /* inválido */
}

/* Helper robusto para int */
static bool parse_int(const char *s, int *out, int min, int max)
{
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (end == s || *end != '\0' || errno == ERANGE || v < min || v > max)
        return false;
    *out = (int)v;
    return true;
}

/* No while(fgets...) de config_load, substituir bloco if/else por: */
        if (strcmp(key, "volume") == 0) {
            if (!parse_int(value, &config->volume, 0, 100)) continue;
        } else if (strcmp(key, "game_speed") == 0) {
            if (!parse_int(value, &config->game_speed, 1, 64)) continue;
        } else if (strcmp(key, "fullscreen") == 0) {
            int b = parse_bool(value);
            if (b < 0) continue;
            config->fullscreen = b;
        } else if (strcmp(key, "difficulty") == 0) {
            if (!parse_int(value, &config->difficulty, 0, 2)) continue;
        } else if (strcmp(key, "day_minutes") == 0) {
            if (!parse_int(value, &config->day_minutes, 1, 10)) continue;
        } else if (strcmp(key, "show_walls") == 0) {
            int b = parse_bool(value);
            if (b < 0) continue;
            config->show_walls = b;
        }

/* Aumentar buffer e proteger truncamento: em config_load */
    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
        if (strchr(line, '\n') == NULL) { /* linha truncada */
            int ch;
            while ((ch = fgetc(f)) != EOF && ch != '\n') {} /* descarta resto */
            continue;                                       /* ignora entrada inválida */
        }
        trim(line);
        /* ... resto igual ... */
```

---

### Teste Headless (`--selftest`)

```c
/* ===== tests/config_selftest.c ===== */
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_tmp(const char *name, const char *content)
{
    FILE *f = fopen(name, "w");
    if (f) { fputs(content, f); fclose(f); }
}

static void assert_config(const char *tag, const Config *c, int vol, int gs, int fs, int diff, int dm, int sw)
{
    if (c->volume != vol || c->game_speed != gs || c->fullscreen != fs ||
        c->difficulty != diff || c->day_minutes != dm || c->show_walls != sw) {
        fprintf(stderr, "FALHA %s: vol=%d gs=%d fs=%d diff=%d dm=%d sw=%d\n",
                tag, c->volume, c->game_speed, c->fullscreen,
                c->difficulty, c->day_minutes, c->show_walls);
        exit(1);
    }
}

int main(void)
{
    Config c;
    const char *tmp = "cfg_test_tmp.ini";

    /* 1. Overflow/lixo numérico -> mantém defaults/clamp */
    write_tmp(tmp, "volume=2147483648\n"
                   "game_speed=abc\n"
                   "difficulty=-5\n"
                   "day_minutes=999\n");
    config_load(&c, tmp);
    assert_config("num_invalido", &c, 100, 1, 0, 1, 4, 1); /* defaults */

    /* 2. Booleanos inválidos -> ignora linha (mantém default) */
    write_tmp(tmp, "fullscreen=garbage\n"
                   "show_walls=lixo\n");
    config_defaults(&c); /* fullscreen=0, show_walls=1 */
    config_load(&c, tmp);
    assert_config("bool_invalido", &c, 100, 1, 0, 1, 4, 1);

    /* 3. Valores válidos aplicam */
    write_tmp(tmp, "volume=50\n"
                   "game_speed=32\n"
                   "fullscreen=1\n"
                   "difficulty=2\n"
                   "day_minutes=7\n"
                   "show_walls=0\n");
    config_load(&c, tmp);
    assert_config("validos", &c, 50, 32, 1, 2, 7, 0);

    /* 4. Linha longa (>1024) truncada -> ignorada, não quebra parse posterior */
    {
        char long_line[2000];
        memset(long_line, 'x', sizeof(long_line) - 1);
        long_line[sizeof(long_line) - 1] = '\0';
        char payload[3000];
        snprintf(payload, sizeof(payload), "%s=1\nvolume=25\n", long_line);
        write_tmp(tmp, payload);
        config_load(&c, tmp);
        assert_config("linha_longa", &c, 25, 32, 1, 2, 7, 0); /* volume=25 aplicado, lixo ignorado */
    }

    remove(tmp);
    puts("config_selftest: OK");
    return 0;
}
```

**Compilação teste**: `gcc -DBBB_SDL_STUB -I src -o test_bin tests/config_selftest.c src/config.c src/sound.c` (sound.c stub vazio p/ link). Executa `./test_bin`.
