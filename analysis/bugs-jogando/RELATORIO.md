# Correções dos quatro bugs observados jogando

Fontes usadas: PARIDADE.md, DAT local, carregadores/blitters do executável e código do port. Não foi executado o original com Wine. As capturas são do framebuffer real do port com os DATs locais; não são reconstruções dos screenshots do dono.

## 1. Ajuda e Créditos

Causa: GRAPH 3 já é uma composição 640×480 com grade de logos, painel, placa do título e botão em (246,340). O port acrescentava outro botão em (246,423), título fora da placa em y=58 e corpo em x=32..608, apesar de a área interna começar perto de x=100. Créditos desenhavam 15 linhas sem considerar o painel; a quebra da Ajuda não limitava a altura.

Agora o fundo contém um único logo de GRAPH 2 ampliado. `artwork_overlay(3,2)` separa o painel original por diferença de pixels com o fundo original, detectando os limites de cada linha e tolerando diferenças de dither de até 24/255 entre os dois recursos (inferência de recorte), preservando suas curvas, moldura, placa e botão. O botão embutido recebe somente o rótulo original; o hitbox acompanha (246,340,148,37). A posição antiga não aceita mais clique. Título em y=103, subtítulo em y=144 e corpo em (112,163), largura 416, onze linhas de 15 pixels. A quebra conserva os pares UTF-8 e as palavras; o excedente fica acessível por rolagem, não é descartado.

Controles: esquerda/direita trocam as quatro seções da Ajuda; cima/baixo rolam a Ajuda; PgUp/PgDn e os indicadores `<`/`>` clicáveis rolam o corpo. Créditos aceitam também as setas. Enter/Esc/Space e o único botão visível retornam. Textos continuam em STRINGS 349,351..372,374,1,25 e CREDITS_INFO completo, com suas cores e copyright.

A escolha do fundo único, do viewport e do passo de paginação é adaptação de layout solicitada, não posição do executável original recuperada. Registrada em PARIDADE.md.

## 2. Pessoas piscando/trocando de pose

Causa reproduzida: `house_render_frame` calculava a direção a partir da diferença entre posições inteiras e atualizava a posição anterior durante o desenho. Em movimentos fracionários, dx/dy alternavam entre zero e um, mudando a orientação/espelhamento. Ao parar, o sprite voltava sempre para frame 6 sem espelhamento. A tela já era redesenhada inteira; o defeito reproduzido não exigia invalidar regiões nem mudar a ordenação estável por y.

Agora `walk_direction` fornece o deslocamento aceito antes do arredondamento; `house_render_update` escolhe a orientação. O desenho não modifica a pose. A orientação e o espelhamento persistem ao parar. A inspeção dos GRAPH packed 0..71 confirma nove orientações por linha: costas em 0, lado em 4, frente em 8; as quatro linhas da caminhada estão em 36..71. O ritmo de 8 Hz e os bancos de 909 sprites já usados foram preservados; não se inventaram animações de ações não decodificadas. A interpolação angular entre essas orientações é escolha do port.

O teste a 240 FPS compara sessenta renderizações com os frames DAT esperados e verifica também redraw idêntico e parada para a direita/esquerda.

## 3. Armário e outros sólidos

Causa: `walk_blocked` só consultava treze elipses de móveis adicionados. Não lia a máscara estática original, que inclui o armário já pintado em TERRAIN.

MAPS real tem 13.456 bytes:

| Offset relativo à seção | Dados |
| --- | --- |
| 0 | quantidade de mapas = 1 |
| 4 | deslocamento do único mapa = 0 |
| 8,12 | 56 colunas, 80 linhas |
| 16..8975 | 4.480 índices uint16 de TERRAIN, ordem x*80+y |
| 8976..13455 | 4.480 flags uint8, mesma ordem |

Há 2.990 flags 0 e 1.490 flags 4. Bit **0x04 significa passagem**. O loader original em **00422d60**, ausente dos recortes de decomp desta árvore, foi conferido com:

```sh
objdump -d -Mintel --start-address=0x422af0 --stop-address=0x422e80 BBB.exe
```

Em 00422d7a lê `rows*2` bytes para cada coluna de terreno, avançando 0x200 na tabela interna; em 00422dc0 lê `rows` bytes por coluna de flags, avançando 0x100. Em 00422bbf o inicializador preenche o bit 4 e limpa esse bit nas bordas. Em 00422e20 o mutador faz `or BYTE PTR [eax],0x4`. O mapa deixa esse bit zerado sobre obstáculos. Isso concorda com a sobreposição visual à casa original, não com as antigas hipóteses de polígonos/custos em `analysis/sec-maps.md` e `analysis/move-terrain-maps.md`.

Cada célula mede 48×24 pixels originais (também demonstrado por `house_view.c` e multiplicações 0x30/0x18 em `decomp/filtered/clean-23.c`). Nas coordenadas de simulação, a célula mede 12×6 unidades.

Exemplo verificável: o armário do quarto, em torno de (183,65), consulta célula (15,10), byte relativo **10186 = 0x27ca**, valor 0. O teste verifica também todas as 2.990 células bloqueadas, camas, mesa, frigobar, jardim livre, aproximação ao armário, frame longo, percurso contornando móveis e separação de duas pessoas na borda da mesa.

A máscara estática soma-se aos sólidos dos props existentes. A navegação procura um percurso acessível e um ponto de aproximação quando o alvo fica dentro de um sólido. Os subpassos e a validação dos segmentos, inclusive no afastamento entre pessoas, impedem atravessar obstáculos em frames longos. BFS/grade de 6×6/subpassos são implementação do port, explicitada em PARIDADE.md.

O teste antigo de cozinha foi isolado de NPCs concorrentes: com a navegação corrigida, um NPC alcança a cozinha e pode preparar comida antes do jogador. Mantêm-se as verificações de caminhar antes de recuperar necessidade, cozinhar, identificar o autor e consumir a mesa.

## 4. Câmera

Causa: qualquer seta chamava `house_view_pan`, que gravava `following=false`. Nenhum movimento do jogador religava esse estado; era preciso descobrir Tab ou alternar a planta.

A trava foi removida. Cada preparação da visão normal deriva a câmera da posição atual do jogador e aplica somente os limites da casa. As setas não desligam o acompanhamento. A planta acionada por M continua sendo uma visão explícita; sair dela volta imediatamente ao jogador. O teste faz oitenta movimentos após setas, entra/sai da planta, toca os quatro limites e retorna ao interior.

## Validação e capturas

Build `make` usa `-O2 -Wall -Wextra -std=gnu99 -DBBB_SDL_STUB`, sem avisos. **Selftest: 179 passaram, 0 falharam.** Inclui regressões dos quatro bugs em `src/bug_selftest.c`, usando os DATs e fonte originais. A verificação visual existente percorre os 13.416 sprites packed e testa menu por teclado/mouse, save/continue, HUD e redraw.

O harness SDL local também passou com eventos reais e leitura de volta RGB565, nove eliminações e final. A primeira execução de `make window-test` encontrou uma expectativa antiga no arquivo local não versionado `tools/window_check.c`: ele escolhe índice 2 da pausa como Continuar, mas desde a frente 14 esse índice é Abandonar e Continuar é 3. Para a verificação adicional foi usada uma cópia em `/tmp/bbb-window-bugs-check.c` com apenas esse índice corrigido e o include absoluto; o arquivo local original foi preservado. O teste obrigatório `--selftest` e `make visual-test` são executados diretamente, sem essa adaptação.

Reproduzir as capturas PPM: `BBB_BUG_SHOTS_DIR=/tmp/bbb-bugs ./bbb --selftest`. As imagens PNG abaixo são conversões sem alteração visual desses PPMs. Foram abertas e inspecionadas, incluindo o contato com todas as posições capturadas da Ajuda/Créditos, os quatro frames da pessoa e a câmera antes/depois.

- [Ajuda: início](ajuda-1-00.png), [restante do texto](ajuda-1-01.png), [relacionamento](ajuda-2-00.png), [popularidade](ajuda-3-00.png), [atalhos](ajuda-4-00.png).
- [Créditos: início](creditos-00.png), [copyright e final](creditos-06.png).
- [Pessoa: frame inicial](pessoa-00.png), [outro frame da caminhada](pessoa-45.png).
- [Armário: jogador na borda](armario.png).
- [Câmera antes](camera-antes.png), [depois do deslocamento](camera-depois.png).

## Entrega do commit neste ambiente

A pasta `.git` do workspace está montada como somente leitura. O `git add` autorizado falhou com `Unable to create .../.git/index.lock: Read-only file system`; não foi possível atualizar índice/HEAD originais. As mudanças foram versionadas numa cópia local em `/tmp/bbb-bugs-commit`, com a árvore de trabalho deste workspace, autoria Palhaço Cosquinha e pai `8c5edb2`. O commit é entregue nos arquivos `bbb-bugs-jogando.bundle` e `bbb-bugs-jogando.patch` na raiz do workspace. Nenhuma tag ou push. Os arquivos e alterações locais anteriores ao trabalho foram preservados.
