# BBB 2002 — port em C

Port e reconstrução de Big Brother Brasil 2002, com simulação de temporada,
menu navegável, seleção e movimento pelo mouse, necessidades, paredão e save.
O cenário atual é o jardim/piscina original; os cômodos interiores ainda não
foram reconstruídos. A simulação e o áudio continuam sendo implementações
parciais do jogo original.

O menu, o jardim, os personagens, os retratos e a fonte são carregados dos
assets locais de `extracted/BBB.DAT`. Sombras, seleção e barras são desenhadas
por código. Não há imagens geradas por IA.

![Casa com os sprites originais e HUD](docs/visual/casa.png)

## Compilar e executar

Na pasta do jogo, com compilador C e Make:

```sh
make
./bbb --selftest
./bbb --play 700
./bbb --season 2002
./bbb --screenshot casa.ppm
./bbb --screenshot-menu menu.ppm
make visual-test
```

O build padrão funciona sem SDL2 e executa simulações e capturas headless.
Para jogar em uma janela, instale `libsdl2-dev` e `pkg-config` e compile:

```sh
make WINDOW=1
./bbb
```

Setas/Enter ou mouse controlam o menu. Na casa, clique em um participante e
depois no chão para andar, ou em outro participante para conversar. Espaço
pausa; +/- muda a velocidade; F5 salva; F9 carrega; P captura; ESC sai.

Veja [COMO-JOGAR.md](COMO-JOGAR.md) para controles, validação, limitações e
inventário das 48 imagens GRAPH. As [capturas verificadas](docs/visual/)
são exportadas do mesmo framebuffer RGB565 640×480 apresentado pela janela.

## Pacote com fontes e dados

```sh
sh tools/package-playable.sh
```

Cria `bbb-2002-jogavel.tar.gz`, contendo `bbb-pacote/` com fontes, Makefile,
testes visuais, documentação, capturas e os três DAT locais. Extraia o arquivo,
entre em `bbb-pacote` e compile com os comandos acima. Não inclui saves nem
configurações pessoais. Para escolher o destino, passe o caminho como argumento.

## Créditos

Port e engenharia reversa: **Palhaco Cosquinha**.
Jogo e assets originais: direitos dos respectivos titulares.
