# BBB 2002 — como jogar

## Linux

```bash
make
./bbb                       # janela SDL2 real
./bbb --selftest            # testes de simulação e integração
./bbb --play 700            # duas semanas com o mesmo passo da janela
./bbb --play 5000           # até o vencedor, pelo mesmo calendário
./bbb --season 2002         # temporada completa; argumento é a seed
make visual-test           # assets originais e render read-only do paredão
make window-test           # eventos e apresentação SDL2, até o vencedor
```

A janela requer o runtime SDL2 (`libsdl2-2.0-0`). Não exige headers de
desenvolvimento: o build padrão carrega a biblioteca dinamicamente.
`make WINDOW=1` usa headers/bibliotecas de desenvolvimento quando disponíveis,
ou a ponte de runtime. Os modos headless funcionam mesmo sem SDL2.
Execute da pasta do jogo, com `extracted/BBB.DAT`; os três DAT estão no pacote.

Menu: setas ou W/S escolhem; Enter ou mouse confirma. Continuar aparece quando
existe `bbb_save.sav`. Na casa, clicar no corpo seleciona; outro participante
muda a seleção; clicar no chão dá uma ordem de caminhada e mantém a seleção.

| Controle | Ação |
|---|---|
| C / botão Comer | Caminhar à cozinha e comer |
| D / Dormir | Ir ao quarto e dormir |
| B / Banho | Ir ao banheiro e recuperar higiene |
| T / Papo | Encontrar outro participante na sala e conversar |
| A / Pisc. | Ir à piscina e recuperar diversão |
| M | Alternar planta completa e câmera seguindo o participante |
| Tab | Selecionar e acompanhar o próximo participante ativo |
| Setas | Deslocar a câmera na visão de detalhe; selecionar alguém retoma o acompanhamento |
| R | Abrir/fechar todas as relações do selecionado; mostra alianças |
| Espaço | Pausar/retomar relógio, deslocamentos e necessidades |
| + / - | Velocidades até 64×; 1 dia = 240 s em 1× |
| Enter / clique | Continuar após prova, indicação, paredão e eliminação |
| 1 / 2 / 3 no paredão | Um voto extra do público por semana |
| F5 / F9 | Salvar/carregar posição, calendário, líder, necessidades, relações e votação |
| P | Captura PPM da tela atual |
| ESC | Menu da partida |
| Enter na tela final | Nova temporada |

Ordens dadas em pausa ficam preparadas para a retomada. Os demais participantes
continuam autônomos; a seleção não controla a IA de todos. Comer/dormir/banho
só recuperam a barra após chegar ao local. Conversas presenciais aumentam
afinidade e podem formar alianças. As necessidades também influenciam stamina
e social usados nos resultados da prova. Barras em 100% significam bem-estar.

O relógio começa às 06h; a iluminação muda ao entardecer e à noite. O calendário
usa dias do jogo: prova na manhã do dia 2; indicação na tarde do 4; formação do
paredão ao entardecer do 7; eliminação na noite do 8. Repete a cada sete dias
(9/11/14/15 etc.) até restar um vencedor, normalmente no dia 78. As telas param
a simulação até confirmação, inclusive em 64×. A prova é resolvida por atributos
e sorte; sua tela mostra os escores. A indicação e os votos automáticos usam
as afinidades. Não há minigame manual de prova nesta versão.

Os saves novos incluem uma extensão do port com as necessidades e relações.
Saves anteriores continuam aceitos, com necessidades reinicializadas e o líder
recalculado quando necessário. Ao carregar, os atores replanejam suas rotinas.

## Visual e validação

[Casa viva](docs/visual/janela-casa-viva.png), [noite](docs/visual/janela-noite.png),
[menu](docs/visual/janela-menu.png), [paredão](docs/visual/janela-paredao.png) e
[vencedor](docs/visual/janela-vencedor.png) foram renderizados pelo SDL2 real,
com driver `dummy`, e comparados pixel a pixel com o framebuffer RGB565 640×480.
As imagens foram abertas e inspecionadas. O teste percorre as 11 eliminações,
testa seleção/mouse, ordens, pausa, velocidade e reinício. Este ambiente bloqueia
os sockets do Xvfb, portanto não foi possível conferir a janela num desktop X11.

Detalhes em [JANELA-JOGAVEL.md](JANELA-JOGAVEL.md) e
[INTEGRACAO-VISUAL.md](INTEGRACAO-VISUAL.md), com antes/depois.
A casa inteira usa os tiles originais de TERRAIN/MAPS e móveis de GRAPH,
sem pisos ou piscina artificiais sobre o cenário. A câmera, os sprites,
as sombras e o mouse compartilham a mesma projeção; M permite localizar os
oito ambientes na planta. O deslocamento separa personagens próximos,
mas ainda não tem navegação com colisão de móveis/paredes.
A renderização das atividades usa as poses existentes e a descrição no HUD.
O áudio continua parcial e não é requisito para a simulação.

## Android / Termux (headless)

```bash
pkg install clang make
make CC=clang
./bbb --play 700
```

## Inventário das 48 imagens RGB565 de GRAPH

Numeração a partir de zero. Inspeção das 48 imagens extraídas, sem adivinhar
funções internas a partir do tamanho. O conteúdo visual está descrito abaixo;
nomes de telas específicas não confirmados são apresentados como painéis.
A [folha de contato](docs/visual/graph-48.png) permite conferir cada imagem.

| ID | Dimensões | Conteúdo observado | Uso nesta versão |
|---:|:---:|---|---|
| 00 | 640×480 | Logos BBB repetidos e painel violeta com cinco botões | Fundo do menu inicial |
| 01 | 640×480 | Mesmo fundo; painel largo com dois botões inferiores | Confirmação de saída |
| 02 | 640×480 | Mosaico dos logos BBB, sem painel central | Fundo das telas de evento |
| 03 | 640×480 | Painel largo com um botão inferior | Ajuda e Créditos, com botão Voltar |
| 04 | 640×480 | Jardim: piso, grama, bancos, espreguiçadeira e piscina | Referência do jardim; a cena jogável usa a casa contínua de TERRAIN/MAPS |
| 05 | 116×45 | Três estados de contornos/campos retangulares | Não usado |
| 06 | 80×80 | Ícone quadrado de interrogação | Não usado |
| 07 | 80×16 | Atlas de cinco ícones: coroa, muro, corações e símbolo circular | Não usado |
| 08 | 60×10 | Versão pequena dos cinco ícones | Não usado |
| 09 | 48×46 | X vermelho com transparência magenta | Não usado |
| 10 | 36×33 | X vermelho menor | Não usado |
| 11 | 148×111 | Três estados de botão horizontal, 148×37 cada | Botões normais, selecionados e desabilitados |
| 12 | 108×33 | Três molduras transparentes de 36×33 | Não usado |
| 13 | 36×33 | Campo preto com contorno | Não usado |
| 14 | 144×46 | Três molduras transparentes de 48×46 | Não usado |
| 15 | 180×36 | Três envelopes | Não usado |
| 16 | 112×45 | Seis barras de progresso coloridas | Não usado |
| 17 | 148×30 | Duas faixas de gradiente vermelho/verde | Não usado |
| 18 | 144×99 | Doze rostos amarelos com expressões | Não usado |
| 19 | 144×99 | Doze esferas coloridas | Não usado |
| 20 | 144×99 | Doze figuras de cartas (rei, rainha e valete) | Não usado |
| 21 | 144×132 | Cartas de baralho numeradas e verso | Não usado |
| 22 | 180×99 | Combinações de dados | Não usado |
| 23 | 144×66 | Sete caixas/baús abertos, alguns com moedas | Não usado |
| 24 | 180×66 | Dez medalhões/conchas com variações internas | Não usado |
| 25 | 108×33 | Esfera dourada e dois emblemas em moldura | Não usado |
| 26 | 108×33 | Porta com interrogação e duas peças de xadrez | Não usado |
| 27 | 640×128 | HUD azul com logo BBB, relógio e áreas de ícones/retratos | Base do HUD inferior |
| 28 | 108×132 | Doze retratos, células 36×33 | Não usado |
| 29 | 144×184 | Os mesmos retratos, células 48×46 | Não usado |
| 30 | 204×272 | Os mesmos retratos, células 68×68 | Não usado |
| 31 | 240×320 | Os mesmos retratos, células 80×80 | Retrato do selecionado |
| 32 | 56×38 | Dois estados de botão azul, 56×19 | Não usado |
| 33 | 16×32 | Dois estados de pequeno botão X | Não usado |
| 34 | 116×90 | Peças de janelas azuis: título, X e barras | Não usado |
| 35 | 124×62 | Dois estados de botão azul, 124×31 | Não usado |
| 36 | 256×272 | Painel azul alto com quatro botões | Não usado |
| 37 | 256×118 | Painel azul baixo com dois botões | Não usado |
| 38 | 64×62 | Dois estados de botão azul, 64×31 | Não usado |
| 39 | 256×272 | Painel azul alto com controles deslizantes e botão inferior | Não usado |
| 40 | 40×40 | Quatro pequenos botões de seta em grade 2×2 | Não usado |
| 41 | 256×118 | Painel azul baixo com um botão | Não usado |
| 42 | 600×272 | Painel azul largo com botão no canto inferior direito | Não usado |
| 43 | 80×15 | Cinco ícones de ações/atividades (troféu, bandeira, raio etc.) | Não usado |
| 44 | 72×33 | Duas molduras transparentes de 36×33 | Não usado |
| 45 | 48×19 | Cursores de seta e mão | Não usado |
| 46 | 60×20 | Três estados de caixa de seleção/visto | Não usado |
| 47 | 48×24 | Losango isométrico ciano sobre transparência magenta | Não usado |

### Sprites e fonte, além das 48 superfícies

O cabeçalho de GRAPH é `1, 48, 1792, 13416, 15587371`.
Depois das superfícies RGB565 há 13.416 registros de 20 bytes e um bloco
comprimido de 15.587.371 bytes. Registros contêm offset dos runs, offset da
paleta, largura, altura e quantidade de paletas. Runs guardam deslocamento
vertical, deslocamento horizontal em bytes, tamanho e índices de cor;
`0xffffffff` encerra o sprite. O renderer original está em `0042fa80`.

- Registros 0–10907: 12 personagens × 909 quadros, canvas 100×120.
  A cena usa poses originais e quadros de caminhada, transparência RGB565,
  ordenação pela posição vertical e âncora nos pés. Não usa bonecos substitutos.
- FONT contém nove registros de 280 bytes após o contador; são métricas,
  espaçamento e referências aos sprites, não bitmaps 1bpp embutidos.
  A primeira fonte referencia GRAPH 11146–11369: 224 glifos de 9×11.
  A versão usa esses glifos com cobertura antialias e suporta textos UTF-8
  latinos. Espaço avança sem desenhar, como no executável original.
- GRAPH 13164–13319 contém 156 peças de paredes; 13320–13367 contém
  móveis, camas, sofás, mesa, academia e poltrona do confessionário.
  A [folha de móveis](docs/visual/graph-mobiliario.png) identifica cada ID.
  O fundo contínuo usa 2.330 tiles 48×24 de TERRAIN, com 28 paletas,
  montados na ordem original de MAPS 56×80. Não há telas completas
  separadas de cada cômodo entre as 48 superfícies.
  Veja a [casa original](docs/visual/casa-original.png) e o mapeamento
  dos oito ambientes em [INTEGRACAO-VISUAL.md](INTEGRACAO-VISUAL.md).
  Todos os 13.416 sprites são decodificados no teste visual.

Reprodução da inspeção: `python3 tools/extract_graph.py` extrai as 48
superfícies para `extracted/sprites/graph-N.ppm` (e a tela GRAPH_LOAD).
`python3 tools/inspect-house.py` extrai também a casa contínua e o catálogo
de móveis (requer Pillow apenas para essa inspeção).
Para converter uma captura, opcionalmente use Pillow:
`python3 -c 'from PIL import Image; Image.open("casa.ppm").save("casa.png")'`.
