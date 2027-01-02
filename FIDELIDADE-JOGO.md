# BBB 2002: fluxo do participante e evidências

Esta versão substitui o controle alternado de moradores pelo personagem escolhido
pelo jogador. Foram lidas as **313 linhas** de `extracted/strings.txt`, as análises
relevantes de interface, strings, FSM, TYPES e loop, o carregador no decomp e o
manual HTML local. As strings originais completas estão em
`src/original_strings.h`; `tools/extract-roster.py` reproduz essa tabela e o elenco.

## Fluxo implementado

| Etapa | Comportamento implementado | Evidência original |
|---|---|---|
| Menu | Jogar abre a seleção; Continuar carrega a partida | IDs **0, 20–24** |
| Opções pela pausa | Duração de 3–10 min (padrão 3); volume 0–100, passo 1, aplicado ao mixer SDL; Exibir Paredes alterna/persiste, ainda sem ocultação visual; Voltar/Esc gravam e retornam | **328–342**; `00406ba0/00406e40/00406f50/00407040`; assembly `00407928–00407940`; manual `duvidas.htm` |
| Participante | Doze retratos; seleção mostra nome, idade, profissão e oito atributos; Aceitar fixa quem você controla | **2–15, 26**; `TYPES`; manual `menus.htm` |
| Perfil | Doze bolas clicáveis; a escolha revela um dos doze traços e precisa ser aceita | **80–81, 90–113, 26**; bolas de GRAPH **19** |
| Casa | Chão: andar; pessoa/objeto: menu de ações; os outros onze são autônomos. Tab só recentra a câmera | **380–416**; `jogando.htm`, “Menu de ações”, “Foto do jogador”; FSM WALK/WALK_PERSON |
| Prova | “Aguarde os participantes”, confirmação, envelope com área de clique própria, revelação do líder e da bola vencedora | **30–34, 199**; envelope de GRAPH **15** |
| Líder humano | “Escolha o eliminado”: jogador clica em alguém elegível, vê a indicação e confirma | **40, 42–43** |
| Outro líder | “Aguarde a escolha do Líder”; IA escolhe por relacionamento e mostra o indicado | **40–41, 43** |
| Grupo | “Escolha o seu voto”; clique registra um voto; espera; “Votos computados”; indicado do grupo e contagem por pessoa | **50–54, 62** |
| Público | Dupla de indicados, “Aguarde a votação do Público”; público calculado pelo jogo, sem voto extra do jogador | **60–63** |
| Eliminação | Nome e porcentagens; se o eliminado é o jogador, mensagem própria e opção de acompanhar a temporada, mantendo a identidade | **63, 223, 453–454** |
| Final | Três finalistas, voto para vencer, colocações e mensagem correspondente à posição do jogador | **64, 220–222, 347**; `regras.htm` especifica três finalistas |

As telas usam os textos da tabela, inclusive acentos. As escolhas não são puladas
por um clique no fundo. Enter não substitui a escolha de perfil, a indicação do
líder humano ou o voto do grupo. O envelope pode ser aberto pelo clique em sua
imagem ou por Enter, como alternativa de teclado. As telas congelam o calendário.
Renderizar uma tela não decide votos nem elimina ninguém.

## Dados reais e arte

O diretório de BBB.DAT é lido em registros de 36 bytes. `TYPES` começa em
`0x16da9a7`. Os registros do elenco têm nome em `TYPES + 0x50d + i*0x54e`:
nome CP1252 em 16 bytes, profissão em 32, idade em um byte e oito atributos em
bytes de **1 a 5**, na ordem dos IDs 8–15. Não foi necessário derivar atributos
por aparência ou gerar participantes do programa televisivo.

O carregador em `decomp/clean/clean-04.c`, função **00404bf0**, lê os campos de
nome/profissão nos offsets do objeto **0x508/0x518** e os nove bytes individuais
**0x548–0x550**. A ordem semântica foi conferida nas doze fichas ilustradas
`Big Brother Brasil/Manual/images/p01.jpg` a `p12.jpg`. Elas também confirmam a
associação entre retratos e nomes. O JSON reproduzível está em
`analysis/roster-original.json`.

| Nome | Idade | Profissão | Carisma/Humor/Comunicativo/Caráter/Físico/Libido/Higiene/Emocional |
|---|---:|---|---|
| Nakata | 27 | Gerente de Hotel | 3/2/3/4/2/3/5/2 |
| Henrique | 25 | Ator | 5/3/4/3/3/1/1/4 |
| Marcão | 24 | Personal Trainer | 3/3/2/2/5/4/4/1 |
| Paulinho | 23 | Jogador de Futebol | 1/5/1/1/4/5/2/5 |
| Vítor | 24 | Empresário | 2/4/5/3/1/3/3/3 |
| Guga | 21 | Estudante de Jornalismo | 4/1/3/5/3/2/3/3 |
| Sheila | 27 | Dançarina | 5/2/3/1/5/4/1/3 |
| Ana Lúcia | 28 | Escritora | 3/4/5/2/1/1/3/5 |
| Joana | 38 | Advogada | 2/3/4/3/2/3/4/3 |
| Thayná | 23 | Estilista | 1/5/3/3/3/2/3/4 |
| Patrícia | 19 | Modelo | 4/1/2/5/4/5/2/1 |
| Natália | 25 | Dentista | 3/3/1/4/3/3/5/2 |

Retratos: GRAPH 31; atores: banco de 909 quadros por pessoa; casa: TERRAIN/MAPS;
móveis: GRAPH 13320–13415; fonte: glifos originais. Não foram geradas imagens por
modelo. Os hotspots dos objetos compartilham as âncoras do renderer em
`house_objects.c`; a projeção é a mesma usada no chão e nos participantes.

## Calendário: correção das inferências anteriores

`Big Brother Brasil/Manual/regras.htm` é explícito: entrada e primeira prova na
**terça**, próximas provas às **quintas**, indicação aos **sábados**, grupo aos
**domingos**, público às **terças** e final com **três** moradores. O dia 1 agora é
terça. A janela usa dias de 180 segundos por padrão (3 min, recuperado do original);
configurações existentes entre 3 e 10 min são preservadas. O relógio interno/CLI
continua tendo referência de 240 segundos. A primeira prova abre à tarde do dia 1; as demais
abrem na manhã de quinta. Indicação e grupo abrem à tarde; o resultado do público
sai à noite de terça. Os horários dentro do dia são decisões do port.

Com seed 2002, são nove eliminações ordinárias (12 → 3), seguidas pela final de
três, encerrada no dia **71**. A final tem voto para vencer; nos paredões, o mais
votado sai. Empates usam a ordem dos indicados; é uma regra explícita desta
reconstrução, sem alegação de equivalência ao executável original.

`analysis/r13-leader.md` propunha prova no sábado usando o estado do port, e
análises antigas de TYPES diziam não haver nomes. Essas inferências foram
superadas pelo manual e pelos registros binários. `analysis/sec-strings.md`
também contém IDs exemplificativos inconsistentes; a referência para IDs nesta
entrega é o dump integral solicitado, `extracted/strings.txt`.

## Interações e atributos

O FSM segue **ordem → aproximação → ação → resposta → espera** por ator. O
jogador não recebe ordens autônomas. A separação entre corpos também preserva a
posição do jogador parado. NPCs podem se aproximar dele sem assumir seu controle.

O menu contém IDs **380–392**. Beijo, complô e reconciliação têm respostas
**YES/NO**; separação usa **BREAK_CORRECT/WRONG**; elogio reconhece
**PRAISE_SWEEP/COOK**. Cozinhar, varrer, comer, dormir, sentar, lavar roupa,
banheiro, banho, exercício, piscina, roubo e confessionário executam ações de
objeto. As famílias de estados vêm de `analysis/fsm-social.md`, confirmadas pelos
nomes no executável. Os limiares de relacionamento/contexto/necessidades usam o
manual `jogando.htm`: elogio durante tarefa; paquera acima de 600, beijo acima de
700 e reconciliação abaixo de 200 na escala original. A afinidade interna do port
usa -100..100, equivalente a `(valor_original - 500)/5`. As barras usam 0..100.
Necessidades insuficientes usam as mensagens **375–379**.

Carisma e comunicação afetam respostas e ganho de relacionamento; humor afeta
piadas e motivação; físico afeta dança e gasto de exercício; libido afeta
paquera/beijo; higiene afeta respostas e banho; emocional afeta reconciliação;
caráter entra na predisposição para complô e na popularidade inicial. O perfil
influencia ações sociais e/ou motivação, sono, fome e rotinas: Conversador,
Paquerador, Piadista e Estrategista favorecem suas ações; Calado reduz conversa;
Desconfiado resiste a complô/fofoca; Feliz, Mau-Humorado, Triste e Chorão alteram
respostas/motivação; Dorminhoco e Guloso alteram necessidades e rotinas.

Um complô aceito registra o alvo e influencia o voto do aliado. Quem está perto
pode testemunhar complô, beijo com traição ou roubo, habilitando fofoca com a
vítima. Relacionamentos influenciam os votos autônomos. Atos afetam popularidade;
repetir ações reduz seu ganho e a avaliação recente converge à base com os dias,
aplicando o sentido das ajudas **365–368**. O jogador não vota em si, no líder ou
no indicado já escolhido pelo líder. NPCs não votam em si.

## O que continua sendo reconstrução

Os registros, textos e assets são originais. **As probabilidades, pesos de voto
público, deltas sociais, distâncias de testemunho, cadência da IA e distribuição
bola → traço são implementações do port**, não fórmulas recuperadas integralmente
do decomp. A bola de índice 0..11 gera o traço 90..101 na mesma ordem. O envelope
faz um sorteio reproduzível entre vivos e revela a bola daquele participante,
com base na família de texto **199**. NPCs recebem bolas distintas; a bola do
jogador permanece. Os outros sete tipos de escolha de perfil, **82–88**, e seus
critérios **200–219** estão na tabela de strings, mas não são minijogos ativos.

Abraçar e Convidar para Dormir usam resposta social simplificada; este último
não encena duas pessoas na cama. Cozinha/mesa/frigobar não mantêm inventário de
refeições. O frigobar é um hotspot de comida/roubo, sem exclusividade espacial
do quarto do líder. Atividades usam poses/caminhada existentes e descrição no
HUD; não há todas as animações originais de cada ação nem reprodução integral
dos diálogos. Caminhar desvia de móveis sólidos (camas, sofás, mesa, frigobar,
academia, bancos) por elipses nas âncoras MAPS; paredes ainda sem colisão.
Análises das próximas frentes (inventário da cozinha, painel de opções,
minijogos de perfil, animações por ação) em `analysis/next-*.md`. A duração do
dia pode ser ajustada no painel (3–10 min, passo 1), com efeito no calendário
ao retomar e sem avanço enquanto o menu está aberto. Volume (0–100, passo 1)
altera música/efeitos no mixer ativo nos dois caminhos de build, inclusive zero
silencioso. O painel de opções permanece parcial **somente quanto ao efeito
visual de Exibir Paredes**: a preferência é gravada, mas não há camada de paredes
separada no renderer atual. Layout, cliques nas metades das linhas e arquivo
`bbb.cfg` continuam adaptações do port, documentadas em `PARIDADE.md`.
Não se afirma equivalência integral ao executável Windows.

O save do port foi versionado como SIM3 e preserva a seleção, perfil, necessidades,
popularidade, relacionamentos/contexto social, voto pendente e calendário. Ao
carregar, ações e caminhadas em curso são reiniciadas; a identidade e a tela de
evento persistem. Extensões de versões anteriores recebem valores padrão.

## Verificação e capturas

- `make` e `./bbb --selftest` / `make test`: compilação e testes do fluxo, elenco,
  **64 testes passaram, zero falhas**: bloqueios, atributos/perfil, 11 NPCs, necessidade após chegada, calendário,
  votos válidos, save/load pendente, identidade após eliminação e final de três.
- `make play` e `make season`: usam `simulation_update`, como a janela. A política
  automática de CLI escolhe perfil/votos para concluir sem entrada humana.
- `make visual-test`: decodifica todos os **13.416** sprites RLE, verifica fonte,
  pixels do HUD, menus, save/continue e render de votação sem efeitos colaterais.
- `make window-test`: injeta eventos no **SDL2 real**, driver `dummy`, e compara
  a leitura dos pixels apresentados com o framebuffer. Percorre seleção, perfil,
  menu social, chão, envelope (inclusive clique fora), líder humano, grupo,
  save/load de voto, público sem voto extra, nove eliminações, final e reinício.

Capturas abertas e inspecionadas individualmente: **escolha**, **casa**,
**envelope/prova** e **voto**. Também foram abertos o perfil, traço, menu de ações
e vencedor. As imagens estão em `docs/visual/fiel-*.png`, e os logs em
`docs/validation/`. O driver dummy verifica a apresentação SDL, mas não uma
janela interativa em um desktop físico.

Arquivos principais: `simulation.c` (fluxo), `paredao_screen.c` (telas/input),
`autonomy.c` (ações e respostas), `house_input.c` (alvos), `roster_data.h` (dados).
Os módulos antigos de anjo/mercado/bigfone permanecem no código, mas não são
acionados pelo fluxo desta versão.

Identidade dos insumos locais (SHA-256):

- BBB.DAT: `76f3d92dd2739cee5fb509965ffc2cc628ac9bc967ae9957d00f8b11e28d95d9`
- strings.txt: `b51e8494957516cf13395f753915930a7fc7be80fe1ba90f2d38aad3892dc5ff`
