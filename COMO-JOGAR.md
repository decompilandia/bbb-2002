# BBB 2002 — como jogar

Compile com `make` e abra `./bbb`. É necessário ter o runtime SDL2 instalado e
os DAT originais em `extracted/`. No pacote atualizado, `./jogar.sh` abre o
executável incluído; `make` recompila para sua máquina.

No menu, escolha **Jogar**. Clique no retrato do participante, confira nome,
idade, profissão e os oito atributos de 1 a 5, e pressione **Aceitar**. Escolha
uma das doze bolas para revelar um traço de perfil e aceite para entrar na casa.
A bola também identifica seu participante na escolha do líder.

Você controla sempre a mesma pessoa. Clique no chão para andar. Clique em
outro participante para abrir Conversar, Contar Piada, Elogiar, Abraçar, Dançar,
Paquerar, Beijar, Convidar para Dormir, Fazer Complô, Fofocar, Dar um Tempo,
Reconciliar ou Xingar. Opções cinzentas exigem relacionamento, necessidades ou
contexto apropriados. Fazer Complô abre uma segunda lista para escolher o alvo.
Fofocar exige ter presenciado um complô, traição ou roubo contra o interlocutor.
Elogiar exige que a pessoa esteja cozinhando ou varrendo. Clique no X ou use o
botão direito para fechar o menu de ações.

Camas, sofás, mesa, frigobar, vassoura, academia, banheiro, piscina e
confessionário também abrem ações. Seu personagem primeiro anda até o destino;
as necessidades mudam quando a ação começa. Aceitação, motivação, energia,
alimentação e higiene aparecem no painel, junto ao perfil e à popularidade.
Carisma, humor, comunicação, caráter, preparo físico, libido, higiene,
emocional e o traço afetam respostas, necessidades e aceitação do público.

| Controle | Ação |
|---|---|
| Clique em pessoa/objeto | Menu de ações sobre o alvo; mantém seu personagem |
| Clique no chão | Caminhar |
| C / D / B / T / A | Comer / deitar / banho / conversar / piscina |
| M | Planta completa ou detalhe |
| Tab | Câmera volta a seguir seu personagem |
| Setas na casa | Mover a câmera |
| R | Relacionamentos do seu personagem |
| Espaço | Pausar/retomar |
| + / - | Velocidade de 1× a 64× |
| F5 / F9 | Salvar/carregar, inclusive durante as escolhas |
| P | Salvar captura PPM |
| Esc | Menu da partida |

O primeiro dia é terça-feira. Há uma prova nessa terça; nas semanas seguintes,
a prova ocorre na quinta, a indicação no sábado, o voto do grupo no domingo e
a eliminação pelo público na terça. Cada dia dura 240 segundos em 1×. As telas
de eventos param o relógio até você completar a escolha e confirmar.

Na prova, confirme “Aguarde os participantes” e **clique no envelope** para
revelar o líder. Se você for líder, clique no retrato do indicado. Caso outro
participante seja líder, confirme a espera e veja sua escolha. No voto do grupo,
clique no retrato de alguém elegível; você não pode votar em si, no líder ou em
quem já foi indicado pelo líder. Confirme a espera para ver os votos computados
e a dupla do paredão. A votação do público é calculada pelo jogo: você não dá
um voto extra como espectador. A final reúne três pessoas e mostra as colocações.

Se você sair, aparece “Você foi eliminado do Big Brother Brasil!”. OK permite
acompanhar o restante da temporada; o controle não passa para outra pessoa.
A tela final permite começar de novo. O save do port preserva o personagem,
perfil, necessidades, relações, contexto social, votos e calendário. Ao carregar,
as caminhadas/ações transitórias são replanejadas; extensões antigas usam
valores iniciais para os campos novos.

`make test`, `make play`, `make season`, `make visual-test` e `make window-test`
verificam o mesmo fluxo. Na CLI, uma política explícita escolhe perfil e votos
para permitir os testes automáticos. Evidências, capturas e limitações em
[FIDELIDADE-JOGO.md](FIDELIDADE-JOGO.md). Os documentos anteriores de integração
visual registram versões históricas; o fluxo atual é o descrito aqui.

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
| 15 | 180×36 | Três envelopes | Envelope clicável na prova |
| 16 | 112×45 | Seis barras de progresso coloridas | Não usado |
| 17 | 148×30 | Duas faixas de gradiente vermelho/verde | Não usado |
| 18 | 144×99 | Doze rostos amarelos com expressões | Não usado |
| 19 | 144×99 | Doze esferas coloridas | Escolha de perfil |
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
