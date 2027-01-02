# Paridade sem oráculo — como garantir

O original não roda nesta VM (Wine instalado, mas sandbox bloqueia syscall).
Paridade se garante por evidência + testes automáticos, não por olho humano
em cada coisinha.

## Fontes de verdade (em ordem)
1. **Decomp** (decomp/clean + analysis/): comportamento, números, offsets.
2. **Strings originais** (extracted/strings.txt, 313): textos e fluxo.
3. **DATs**: sprites, TYPES (atributos), TALK, MAPS/TERRAIN/MOVE, FONT.
4. **Manual HTML local**: regras declaradas.
5. Inferência: só marcada (inferência) e listada aqui embaixo.

## Regras automáticas
- Nenhum texto de tela fora da tabela de strings (grep no CI local:
  literais em português em src/ que não estejam em original_strings.h
  são suspeitos e revisados).
- Nenhum sprite desenhado por código onde existe sprite no DAT.
- Números de gameplay (dias, votos, atributos) citam a fonte no código.
- Selftest cobre: ciclo semanal, votos, eliminação, colisão, save/load,
  TALK, eventos. Cada frente nova adiciona teste.
- Screenshot de cada tela gerado e olhado antes de entregar a frente.

## Auditoria de fidelidade (frente 14)
Varredura tela a tela: menu, escolha, perfil, casa, HUD, prova, votos,
público, final, ajuda, créditos, opções. Para cada tela: textos conferem
com IDs, sprites conferem com índices, comportamento confere com decomp.
Divergência vira item de correção, não opinião.

## Inferências abertas (preencher conforme surgirem)
- Painel de opções (base `bb1b69d`, 2027-01-01): `analysis/next-opcoes-painel.md`
  estava superada pela frente 4: os quatro itens 338/340/341/342, render,
  teclado/mouse, duração e persistência já existiam. STRINGS 337–342 e
  `Manual/duvidas.htm` sustentam Duração do Dia, Volume e Exibir Paredes;
  não sustentam acrescentar Som/Tela ao painel. Corrigidos nesta rodada:
  duração **3–10 min**, padrão **3**, passo **1 min** (`00406ba0`,
  `00406e40`, `00406f50`: 900–3000 ticks, passo 300; assembly
  `00407928–00407940`: divisão por 300 na exibição); volume **0–100**, passo
  **1** (`00407040`). Esses números substituem as inferências de 1–10 min,
  padrão 4 e passo 5 de volume da frente 4. O volume agora alcança o mixer
  SDL ativo também no build padrão `BBB_SDL_STUB`, ao carregar e ao ajustar.
  A ponte `(percentual*128+99)/100` preserva todos os 101 índices inteiros
  originais ao voltar a percentual no mixer; truncar a ida perdia um ponto.
  **Inferências mantidas:** layout dos botões/valores, clique nas metades da
  linha, Enter/Espaço incrementando, `bbb.cfg` em lugar do registro Windows
  (`00406ba0/00406d30`) e escala `4/min` sobre o relógio do port. O motor
  interno/CLI mantém a referência de 240 s; a janela carrega o padrão de 3 min
  ou a preferência existente. **Lacuna nomeada:** Exibir Paredes alterna e
  persiste, mas ainda não oculta paredes. O original muda entidades 0x50–0xea
  (`00404370/004043d0`, comando 0x43 em `0040aa30`); o port compõe o fundo
  TERRAIN/MAPS sem essa camada. Não foram apagados tiles nem criadas paredes.
  Evidência, teste SDL e capturas: `analysis/opcoes-painel-20270101/`.
- Frente 11 (diário/confessionário): `DIARY_CAPACITY=128` e `DIARY_TEXT_MAX=160` sem constante no DAT/decomp; validação `day>=0` e `hour` em `0..23` (hora derivada do relógio `(tempo/10+6)%24` e STRING 464); gravação de entrada ao concluir ação 413 (STRING 413) e formato texto de `diary_dump`. Não existe prosa de diário no DAT `[STRINGS]` (313 IDs, 0..470) nem tela original de diário.
- Frente 8 (save): campos de `GameState` mapeados nos offsets 0..48 dos 136
  bytes de global state e campos de `Participant` na área opaca (+64) do
  registro de agente de 503 bytes; sem prova do significado dos campos originais.
- Frente 8 (save): extensão `EXT1` após os 6710 bytes fixos para participantes
  13..16 e blob `simulation_save` anexado ao final (original tem 12 slots e não
  tem esses dados).
- Frente 14 (auditoria): comportamento de "Abandonar Jogo" (STRING 330/333)
  não está no decomp disponível; o port reinicia a temporada no menu principal
  (inferência). "Eliminado do BBB" usa STRING 453 para todos porque TYPES/roster
  não trazem gênero (as strings 453/454 existem). Layout de paginação da ajuda
  (4 abas 351-354) e dos créditos (15 linhas/página) é de tela; o texto vem
  inteiro de STRINGS e de `[CREDITS_INFO]` do DAT. O byte 0x81 da seção de
  créditos e da STRING 16 é convertido para "©" (o manual creditos.htm usa © no
  mesmo ponto). Legendas de cômodos na visão geral foram removidas (não há
  STRINGS para nomes de cômodos). As strings de regra da prova 198-219 existem,
  mas só a variante bola (199 + 102-113) está ligada; as outras regras não têm
  lógica/arte provada no DAT/decomp e ficam como divergência aberta em
  AUDITORIA.md.
- Frente 13 (input/touch Android): dedo primário emulando mouse (ligado por padrão só em `__ANDROID__`), `SDLK_AC_BACK=270` → `KEY_ESCAPE` e fallback de conversão 640x480 quando não há janela SDL. Evidência do controle por mouse: `PeekMessageA` em `decomp/filtered/clean-08.c:351`, `GetCursorPos` em `clean-34.c:754`, cursor `DAT_00449588` em `analysis/func-FUN_00413b10.md`. AndroidManifest/build.gradle e integração no `main.c` ficaram pendentes (ver `analysis/fidelidade-input-f13.md`).
- Frente 12 (PortMaster): estrutura de pacote (`BBB 2002.sh` + pasta `bbb2002/`) segue layout de launcher PortMaster, não o executável original (Windows, EXE único); os SHA-256 dos três DATs são identidade dos arquivos extraídos, não constantes do decomp.
- Bugs jogando (2027-01-01): a grade de logos já existe em GRAPH 2/3; a composição solicitada de fundo único amplia um único logo de GRAPH 2 e extrai somente o painel de GRAPH 3 por diferença com GRAPH 2 (limites por linha, tolerância de 24/255 às diferenças de dither; inferência de composição). Viewport 416×165, 11 linhas, paginação por setas/PgUp/PgDn são decisões de layout do port (inferência), sem texto/arte novos. Substitui as 15 linhas/página da frente 14.
- Bugs jogando (2027-01-01): bloqueios estáticos vêm dos 4.480 bytes finais de MAPS (bit 0x04 = passagem); não são elipses novas inferidas do desenho. As elipses já existentes continuam para os props adicionais de house_objects.c. BFS em células de 6×6 unidades, amostragem de segmento a cada unidade e subpassos de até 0,01 s são escolhas do port (inferência), não algoritmo/velocidade originais recuperados. Evidência, limites e capturas em `analysis/bugs-jogando/RELATORIO.md`.
- Bugs do jogador (2027-01-01, correção posterior): o jogador ficava preso nos quartos porque as soleiras de MAPS conectam células pela diagonal e a busca anterior só tinha quatro vizinhos. A navegação agora usa oito vizinhos em grade 6×3, com passagem de uma unidade nos cantos entre duas células livres diagonais, segmentos livres e desvio de pessoas. Os 2.990 centros de células sólidas continuam bloqueados. Grade, tolerância do canto, aproximação aos objetos/pessoas e ajuste de spawns são adaptações do port, não algoritmo original recuperado. Menu fixo no canto foi corrigido para abrir no clique, limitado à tela, com as mesmas coordenadas no desenho/hitbox e entrada aceita sobre o HUD. Cliques em props consultam os pixels opacos do sprite GRAPH original. Evidências do DAT/executável, teste SDL e capturas em `analysis/bugs-jogador/RELATORIO.md`.
- Frente 15 (2027-01-01): gênero por participante inferido dos nomes do [TYPES] (0..5 masculinos, 6..11 femininos; sem campo no DAT), destravando STRINGS 454/456. Variantes da Prova do Líder (198-219) em rodízio por semana (inferência, sem tabela no decomp); dados menor/maior (214/215) alternam. Swarm 8 Nemotron + 8 Beam em analysis/f15/ (15/16 respostas úteis; tabela de gênero do swarm descartada por usar nomes do BBB real, não do roster).
- Frente 16 (2027-01-01): integracao das analises f15 nao integradas. Swarm
  8 Nemotron + 8 Beam em analysis/f16/ (16/16 respostas). Integrado e testado:
  pool (STRING 469, ganhos/s inferencia), relations_status (455/456/458,
  limiares 75/-50 inferencia), credits_scroll (11 linhas), participant_anim
  (layout de frames por acao inferencia), final_ranking (64+220-223, empate
  mantem ordem = inferencia), status_lines (459-464, mapeamento needs
  inferencia), conserto window_check (Continuar = indice 3, STRING 332),
  android/ (manifest+gradle+mk; SDL2 pre-compilado fora do repo, nao testado
  em aparelho). Nao integrado: substituicoes inteiras de save/audio/voto
  (APIs inventadas, sem bug concreto provado), reestruturacao No Limite
  (quebraria o build), prova-envelope (auditoria citou modulo inexistente;
  clique real esta em paredao_screen). Strings 300-312 ja estavam ligadas.
  Selftest 187/187, --audit 0 falhas, make test rc0.
- Frente 17 (2027-01-01): swarm 8 Nemotron + 8 Beam em analysis/f17/
  (16/16, 81s). Modulos da f16 ligados ao jogo: participant_anim no
  house_render (tabela corrigida p/ banco real de 72 frames: idle linha
  0, walk linhas 4-7 identico a formula provada; acoes sem sprite
  evidenciado no decomp reusam idle — tabela f16 apontava p/ 72..89,
  fora do banco), credits_scroll na rolagem de creditos do menu,
  relations_status (455/456/458) e status_lines (459-464) no painel de
  relacoes do hud, final_ranking (220-223) na tela do vencedor,
  pool_swim_update na autonomia de nadar com area real da piscina
  (rooms.c) mantendo balanco. Selftest 190/190, --audit 0 falhas.
- Frente 18 (2027-01-01): swarm 8 Nemotron + 8 Beam em analysis/f18/
  (15/16; no-limite Beam curto 4x, sem arquivo). Claims conferidas contra
  o codigo: audio_event_sound ja existia com evidencia de decomp
  (descartado); status_lines.c ja existia. Integrado: --verify-dat
  despacha pelos 3 DATs (BBB/BBBSOUND/BBBMUSIC) e o launcher bbb2002.sh
  valida os tres (antes so BBB.DAT); Android.mk raiz com wildcard
  src/*.c (faltavam 48 fontes; android/jni ja era wildcard); constantes
  RELATIONS_STRING_* 455-458 sem literais magicos em relations_status/hud.
  Selftest 193/193, verify dos 3 DATs rc0.

- Bugs3c / Palhaço Cosquinha (2027-01-01): GRAPH fornece os 72 frames por participante, transparência 0xf81f e pés com margens diferentes; ancorar a última linha opaca no piso é adaptação visual (inferência), não hotspot original recuperado. Velocidade 18 unidades/s (72 pixels originais/s, passada de 36 pixels em ciclo de 0,5 s), fase pela distância aceita e desvio circular de participantes de raio 9 são calibração/inferência do port. O planejador e seus atalhos agora consideram pessoas, além de MAPS/props, evitando escolher segmentos que o passo recusa. Arestas dinâmicas são recalculadas por ordem, sem contaminar o cache estático; revalidar atalhos a cada 0,1 s (em vez de cada subpasso de colisão) é inferência de cadência do port. Replanejar o destino solicitado após 1 s sem reduzir em 0,5 unidade a distância ao waypoint é inferência para tratar bloqueios/oscilações entre pessoas móveis. Escolher móveis compatíveis com STRINGS 399..416, penalizar destinos ocupados (200), limitar filas (2/3), espaçar aproximações, repetir após 0,5..1,1 s e abandonar aproximações em 40/45 s também são inferências, não números extraídos do original. Convites autônomos só reservam destinatários ociosos, permitindo concluir a atividade própria antes de escutar novamente (inferência de arbitragem; a ordem do jogador pode interromper). A espera do destinatário durante a aproximação social é inferência apoiada na presença de FSM_ST_WALK_PERSON/LISTENING no EXE; não é prova do algoritmo original. Exceções dos pré-requisitos para recuperar energia/higiene seguem a finalidade descrita em STRINGS 359..364 (inferência dos limiares). A FSM deixa DEFAULT ao iniciar, LISTENING ao receber conversa e volta a DEFAULT ao terminar/abortar, para não contar estado antigo como atividade. Entrada discreta por borda SDL (incluindo ignorar KEYDOWN.repeat) impede repetição de páginas enquanto o botão fica segurado. Evidências, resultados e limites: `analysis/palhaco-cosquinha/RELATORIO.md`.
