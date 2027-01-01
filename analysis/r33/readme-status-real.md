```markdown
## Status

**Status real do projeto**: base de código com aproximadamente **9030 linhas em 33 arquivos C** (`src/*.c`), temporada completa executável em modo headless por **11 semanas**, e **selftest com 26/26 verificações passando**.

A janela SDL já cobre o fluxo interativo principal: **casa, mouse, ordens, HUD, paredão, áudio e save**. O build headless com stub SDL e o build com SDL2 são caminhos suportados.

- **Headless**: temporada completa de 11 semanas sem dependência de SDL2.
- **SDL**: interface gráfica interativa com casa, mouse, ordens, HUD, paredão, áudio e save.
- **Testes**: `--selftest` reporta 26/26 verificações.
- **Código**: ~9030 linhas em 33 arquivos C em `src/`.

## Build

### Headless (stub SDL, sem SDL2)

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

### SDL (interface gráfica)

```bash
gcc src/*.c -o /tmp/bbb-sdl -lm -ldl -lSDL2 -lSDL2_mixer
```

## Run

### Headless

```bash
/tmp/bbb --season
/tmp/bbb --selftest
```

### SDL interativo

```bash
/tmp/bbb-sdl --play
```

### Opções de linha de comando

- `--play`: abre a janela SDL para jogo interativo.
- `--season`: executa a temporada completa headless de 11 semanas.
- `--selftest`: executa as 26 verificações do selftest.
- `--ajuda`: mostra ajuda, opções e teclas/atalhos disponíveis.
- `--creditos`: mostra os créditos.

### Como jogar

Na janela SDL, use o **mouse** para navegar na casa, selecionar ordens e interagir com o HUD/paredão. Para o mapa completo de teclas e atalhos, consulte:

```bash
/tmp/bbb-sdl --ajuda
```
```