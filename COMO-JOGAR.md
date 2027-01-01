# BBB 2002 — como jogar

## Linux

```bash
make                     # build headless, sem SDL2
./bbb --play 700          # simulação na casa
./bbb --season 2002       # temporada completa
./bbb --selftest          # 41 testes da simulação
./bbb --screenshot casa.ppm
./bbb --screenshot-menu menu.ppm
make visual-test         # integração com os assets reais
```

Dados: `extracted/BBB.DAT`, `BBBMUSIC.DAT` e `BBBSOUND.DAT` estão no pacote.
Execute a partir da pasta do jogo. As capturas usam o mesmo framebuffer RGB565
640×480 apresentado pela janela; não são montagens.

Para abrir a janela real, instale SDL2 e pkg-config:

```bash
sudo apt install build-essential libsdl2-dev pkg-config
make WINDOW=1
./bbb
```

`make WINDOW=1` exclui `sdl_stub.c` e exige os headers/bibliotecas de SDL2.
Se SDL2 não estiver disponível, informa a dependência ausente.

Menu: setas ou W/S escolhem; Enter confirma. Mouse também funciona.
Continuar fica disponível quando existe `bbb_save.sav`, criado com F5.
Ajuda e Créditos voltam com Enter/ESC ou pelo botão Voltar. Sair pede
confirmação; setas horizontais também alternam entre Sim e Não.
Na casa, clique no corpo de um participante para selecionar; clique no chão
para andar ou em outro participante para conversar. O retrato e as barras
acompanham o participante selecionado, inclusive enquanto ele anda.
Espaço pausa; +/- altera velocidade; F5 salva; F9 carrega; P captura; ESC sai.
As barras mostram bem-estar: 100% é bom. O líder aparece após a prova.

## Android / Termux (headless)

```bash
pkg install clang make
make CC=clang
./bbb --play 700
```

## Visual e validação

Capturas conferidas visualmente: [casa](docs/visual/casa.png) e
[menu](docs/visual/menu.png). A cena exibida é o jardim/piscina original de
GRAPH 04; não é uma reconstrução dos cômodos interiores. Personagens,
retratos, painéis e fonte vêm de BBB.DAT. Sombras, anel de seleção,
fundos das legendas e barras de necessidades são desenhados por código.
Não foram usadas imagens geradas por IA.

Validação: `make`; `--selftest` 41/41; `--play 700`; `--season 2002` até um
vencedor; `make visual-test`. O teste visual decodifica os 13.416 registros
RLE, verifica fonte/espaços, teclado e mouse do menu, save/Continuar,
seleção pelo corpo (priorizando quem está na frente), alteração das barras com
necessidades reais e direção estável da animação entre redesenhos.
Também passou com AddressSanitizer e UndefinedBehaviorSanitizer
(`ASAN_OPTIONS=detect_leaks=0`; LeakSanitizer não funciona neste sandbox).
`make WINDOW=1` foi tentado nesta máquina: bloqueado pela ausência dos
headers SDL2/pkg-config sdl2. A janela real não foi executada aqui.

## Inventário das 48 imagens RGB565 de GRAPH

Numeração a partir de zero. Inspeção das 48 imagens extraídas, sem adivinhar
funções internas a partir do tamanho. O conteúdo visual está descrito abaixo;
nomes de telas específicas não confirmados são apresentados como painéis.
A [folha de contato](docs/visual/graph-48.png) permite conferir cada imagem.

| ID | Dimensões | Conteúdo observado | Uso nesta versão |
|---:|:---:|---|---|
| 00 | 640×480 | Logos BBB repetidos e painel violeta com cinco botões | Fundo do menu inicial |
| 01 | 640×480 | Mesmo fundo; painel largo com dois botões inferiores | Confirmação de saída |
| 02 | 640×480 | Mosaico dos logos BBB, sem painel central | Não usado |
| 03 | 640×480 | Painel largo com um botão inferior | Ajuda e Créditos, com botão Voltar |
| 04 | 640×480 | Jardim: piso, grama, bancos, espreguiçadeira e piscina | Cenário da casa |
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
- Os demais registros incluem ícones, outras fontes e objetos/cenário;
  todos foram decodificados pelo teste, mas não foram todos catalogados
  individualmente nesta tarefa, cujo inventário pedido é das 48 superfícies.

Reprodução da inspeção: `python3 tools/extract_graph.py` extrai as 48
superfícies para `extracted/sprites/graph-N.ppm` (e a tela GRAPH_LOAD).
Para converter uma captura, opcionalmente use Pillow:
`python3 -c 'from PIL import Image; Image.open("casa.ppm").save("casa.png")'`.
