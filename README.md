# BBB 2002 — port em C

A janela executa uma temporada completa: participantes autônomos, necessidades,
relações, dia/noite, prova do líder, indicação, paredão, eliminações e vencedor.
Mouse seleciona participantes e dá destinos; ordens de atividade e o voto do
público permitem interferir na casa.

A casa contínua, os móveis, sprites, retratos, fonte e menu vêm de
`extracted/BBB.DAT` (GRAPH, TERRAIN e MAPS). A câmera acompanha o participante;
M abre a planta completa. Nomes usam contorno fino, sem caixas sobre a cena.
Sombras e barras são desenhadas por código. A simulação e o
áudio são reconstruções parciais do original. Não há imagens geradas por IA.

![Casa original em simulação](docs/visual/integracao-depois.png)

## Compilar e jogar

```sh
make
./bbb
```

A janela usa o SDL2 instalado, inclusive quando só há a biblioteca de runtime
(`libsdl2-2.0-0` no Debian/Ubuntu). `make WINDOW=1` prefere headers do sistema
quando disponíveis e usa a mesma ponte de runtime caso estejam ausentes.
Os comandos headless funcionam sem SDL2 nem display:

```sh
./bbb --selftest
./bbb --play 700
./bbb --play 5000
./bbb --season 2002
./bbb --screenshot casa.ppm
./bbb --screenshot-menu menu.ppm
make visual-test
make window-test
```

Clique no participante para selecionar e no chão para andar. C: comer;
D: dormir; B: banho; T: conversar; A: piscina; R: relações.
M: planta/detalhe; Tab: próximo participante; setas: mover a câmera. Espaço pausa;
+/- varia de 1× a 64×; F5/F9 salva/carrega; P captura; ESC abre o menu.
Enter ou clique avança as telas de evento; 1/2/3 dá um voto extra no paredão.
A tela final permite reiniciar com Enter.

[Como jogar](COMO-JOGAR.md) explica o calendário e os controles.
[Integração visual e antes/depois](INTEGRACAO-VISUAL.md) documenta a arte e a câmera.
[Auditoria e validação](JANELA-JOGAVEL.md) registra as desconexões corrigidas,
os testes e as limitações. As capturas SDL foram conferidas visualmente e
comparadas com os pixels lidos do renderer.

## Pacote com fontes e dados

```sh
sh tools/package-playable.sh
```

Atualiza `bbb-2002-jogavel.tar.gz`: fontes, Makefile, testes, documentação,
capturas e os três DAT locais. Extraia, entre em `bbb-pacote` e execute `make`.
Não inclui saves ou configurações pessoais. Um argumento escolhe o destino.

## Créditos

Port e engenharia reversa: **Palhaco Cosquinha**.
Jogo e assets originais: direitos dos respectivos titulares.
