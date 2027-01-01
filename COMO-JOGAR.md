# BBB 2002 — como jogar

## Linux (PC)
```bash
make
./bbb --play 700        # simulação na casa
./bbb --season 2002     # temporada completa
./bbb --selftest        # testes
./bbb --screenshot casa.ppm
```
Dados: coloque BBB.DAT, BBBMUSIC.DAT, BBBSOUND.DAT em extracted/ (já inclusos neste pacote).
Janela SDL real: sem -DBBB_SDL_STUB, com libsdl2-dev instalado:
```bash
gcc -O2 src/*.c -o bbb -lm -ldl $(sdl2-config --cflags --libs)
./bbb
```
Teclas: espaço pausa, +/- velocidade, F5 salva, F9 carrega, P screenshot.

## Android (Termux)
```bash
pkg install clang sdl2
clang -O2 -DBBB_SDL_STUB src/*.c -o bbb -lm -ldl
./bbb --play 700
```
