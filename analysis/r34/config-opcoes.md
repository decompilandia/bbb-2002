# Relatório — `src/config.c` (opções persistentes)

## 1. O que já funciona de verdade

- `config_defaults()` inicializa as quatro opções: volume `100`, velocidade `1`, tela cheia `false`, dificuldade `1`.
- `config_load()` lê arquivo `key=value`, ignora linhas vazias/comentários, faz `trim`, interpreta booleanos comuns e aplica `clamp_config()` ao final.
- `config_save()` persiste as quatro opções em formato simples e legível.
- `config_apply()` aplica ao menos o volume via `sound_set_master_volume()`.
- `clamp_config()` limita volume, velocidade e dificuldade aos intervalos esperados.

## 2. Lacunas concretas rumo ao jogável completo

- **Persistência não normalizada na gravação:** `config_save()` escreve os valores crus do `Config`; se a estrutura estiver fora dos limites, o arquivo pode conter valores inválidos até um futuro `config_load()`.
- **Aplicação parcial:** `config_apply()` só aplica volume; velocidade, tela cheia e dificuldade não têm chamada de runtime visível neste arquivo (inferência: dependem de APIs do jogo/SDL não mostradas).
- **Carga não aplica automaticamente:** `config_load()` não chama `config_apply()`; depende do chamador aplicar as opções após carregar.
- **Parsing tolerante demais:** `atoi()` aceita prefixos numéricos inválidos; `parse_bool()` aceita apenas `1/true/on/yes`, não outros valores comuns.
- **Sem atomicidade/backup:** gravação direta no caminho final; falha parcial pode corromper o arquivo de configuração.
- **Fora deste módulo:** janela SDL, casa, participantes, paredão, áudio além do volume mestre e save de estado de jogo não são tratados por `config.c`.

## 3. Patch exato e pequeno

Substituir `config_save()` por uma versão que normaliza uma cópia local antes de gravar:

```c
bool config_save(const Config *config, const char *path)
{
    Config normalized;

    if (config == NULL || path == NULL) {
        return false;
    }

    normalized = *config;
    clamp_config(&normalized);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return false;
    }

    fprintf(f, "volume=%d\n", normalized.volume);
    fprintf(f, "game_speed=%d\n", normalized.game_speed);
    fprintf(f, "fullscreen=%d\n", normalized.fullscreen ? 1 : 0);
    fprintf(f, "difficulty=%d\n", normalized.difficulty);

    return fclose(f) == 0;
}
```

## 4. Como testar headless

Compile com o stub SDL e um pequeno programa de teste:

```sh
cat > /tmp/test_config.c <<'EOF'
#include "config.h"
#include <stdio.h>

int main(void)
{
    Config c;

    c.volume = 150;
    c.game_speed = 0;
    c.fullscreen = true;
    c.difficulty = 9;

    if (!config_save(&c, "/tmp/bbb_config.txt")) {
        return 1;
    }

    if (!config_load(&c, "/tmp/bbb_config.txt")) {
        return 2;
    }

    printf("volume=%d game_speed=%d fullscreen=%d difficulty=%d\n",
           c.volume, c.game_speed, c.fullscreen, c.difficulty);

    return (c.volume == 100 && c.game_speed == 1 &&
            c.fullscreen == true && c.difficulty == 2) ? 0 : 3;
}
EOF

gcc -DBBB_SDL_STUB /tmp/test_config.c src/*.c -lm -ldl -o /tmp/test_config
/tmp/test_config
```

Saída esperada:

```text
volume=100 game_speed=1 fullscreen=1 difficulty=2
```