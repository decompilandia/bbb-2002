# Frente 4 — Minijogos de Perfil + Painel de Opções (BBB 2002)

## 1. Evidência de strings (FATO)

`src/original_strings.h` / `extracted/strings.txt`:

| IDs | Texto | Uso |
|---|---|---|
| 80 | `Escolha o seu perfil no BBB` | título da tela de perfil |
| 81..88 | `Escolha uma das bolas`, `Escolha um personagem`, `Escolha uma carta`, `Escolha um trio de dados`, `Escolha um balão`, `Escolha uma peça de xadrez`, `Escolha um baú`, `Escolha uma concha` | prompts dos 8 minijogos |
| 90..101 | `Feliz`, `Mau-Humorado`, ... `Estrategista` (12) | traço/personalidade |
| 102..113 | `Bola Vermelha Escura` ... `Bola Lilás` (12) | itens do jogo 0 |
| 114..125 | `Rei` ... `Fada Azul` (12) | itens do jogo 1 |
| 126..137 | `Carta 1` ... `Carta 12` | itens do jogo 2 |
| 138..149 | `Trio de dados 1` ... `Trio de dados 12` | itens do jogo 3 |
| 150..161 | `Balão 1` ... `Balão 12` | itens do jogo 4 |
| 162..173 | `Peça de xadrez 1` ... `Peça de xadrez 12` | itens do jogo 5 |
| 174..185 | `Baú 1` ... `Baú 12` | itens do jogo 6 |
| 186..197 | `Concha 1` ... `Concha 12` | itens do jogo 7 |
| 337 | `Opções` | título do painel |
| 338 | `Duração do Dia` | opção 1 |
| 339 | `min` | unidade da duração |
| 340 | `Volume` | opção 2 |
| 341 | `Exibir Paredes` | opção 3 |
| 342 | `Voltar` | opção 4 |
| 335/336 | `Sim`/`Não` | valor do toggle Exibir Paredes |

Manual local (`Big Brother Brasil/Manual/duvidas.htm`): "Clique no botão Menu ... Selecione o item Opções ... Desmarque a opção Exibir Paredes" — confirma os itens 337/338/340/341/342 e que "Exibir Paredes" é toggle.

## 2. Evidência de sprites reais (FATO, extração GRAPH)

Extraído `extracted/sprites/graph-*.ppm`; cada tile tem 36x33 (33x33 + borda magenta transparente):

| GRAPH | Conteúdo | Tiles |
|---|---|---|
| 18 | 12 rostos de personalidade (4x3) | 90..101 |
| 19 | 12 bolas coloridas (4x3) | 102..113 |
| 20 | 12 personagens (4x3) | 114..125 |
| 21 | 1 verso + 12 cartas A..Dama (4x4, 13 usados) | 126..137 |
| 22 | 1 trio oculto + 12 trios (5x3, 13 usados) | 138..149 |
| 23 | baú abrindo em 7 quadros (4x2) | 174..185 |
| 24 | concha abrindo até a pérola em 10 quadros (5x2) | 186..197 |
| 25 | balão / coroa / X (3x1) | 150..161 |
| 26 | peça oculta / Rei / outra peça (3x1) | 162..173 |

Os tiles das imagens 19..26 são usados por `artwork_region()` direto do BBB.DAT
(36x33 -> 72x66 na grade 4x3 da tela, mesma geometria da tela de bola anterior).

## 3. Implementação

### 3.1 Perfil (`src/profile.c`, `src/profile.h`)

- Tabela `games[8]` com prompt (81+g), base de nomes, imagem GRAPH, colunas e tipo.
- `profile_render()` desenha:
  - prompt original 81+g (ou traço 90+escolha após escolher);
  - 12 células 4x3 com sprite real do tile correspondente e número 1..12;
  - após escolha: célula destacada, sprite revelado (carta/trio/baú/concha/
    balão/xadrez), rosto 18+escolha e nome original do item (102..197).
- `profile_cell_at()` é a hitbox única usada por render e clique.
- `simulation.c`: ao entrar em `SIM_PROFILE` avisa com
  `profile_prompt_id(profile_game_for(seed, player))`; **não** fixa mais 81.
  `simulation_profile(i)` continua setando `ball=i`, `trait=i`, `message(90+i)`.
- **INFERÊNCIA MARCADA:** qual dos 8 jogos e qual slot "premiado" (coroa/pérola/Rei)
  aparecem não têm fórmula recuperada do binário; usa-se
  `game = (seed + player) % 8` e `secret = ((seed >> 3) + player*5) % 12`
  (determinístico, cobre os 8 jogos).

### 3.2 Painel de Opções (`src/menu.c`, `src/menu.h`, `src/config.c/h`, `src/main.c`)

- `options_menu_items` agora tem 4 itens na ordem original:
  338 Duração do Dia, 340 Volume, 341 Exibir Paredes, 342 Voltar.
- Render dedicado `MENU_STATE_OPTIONS`: título 337, botão original (GRAPH 11)
  com rótulo original, valor ao lado (`4 min` usando 339, `100`, `Sim`/`Não`).
- Teclado: Cima/Baixo navega; Esquerda/Direita ajusta; Enter/Space confirma
  (range incrementa, toggle alterna, Voltar sai); Esc volta ao estado anterior
  (pausa ou menu principal).
- Mouse: hover seleciona; clique na metade esquerda/direita decrementa/incrementa;
  clique em Exibir Paredes alterna; clique em Voltar executa BACK.
- Persistência: `Config` ganhou `day_minutes` (padrão 4, coerente com
  `DAY_SECONDS 240` do daycycle) e `show_walls` (padrão true). `config_save/load`
  gravam `day_minutes` e `show_walls` em `bbb.cfg`; salva ao Voltar/Esc.
- `main.c` liga `menu_bind_config(&g_config)` e aplica volume
  (`config_apply` + `audio_events_set_volume`, sem tocar `audio*`), duração do
  dia (`simulation_set_day_minutes`) e mantém o cfg salvo no shutdown.
- `simulation.c`: `day_scale = 4.0/day_minutes` aplicado só a `daycycle_update`
  (dia padrão de 4 min continua idêntico quando `day_minutes == 4`).
- **INFERÊNCIA MARCADA:** limites 1..10 min e passo 5 do volume; a tabela de
  strings só prova a unidade `min` e `Volume`.

### 3.3 Limitação declarada

`Exibir Paredes` é gravado/alternado/persistido (strings 341/335/336), mas o
port desenha a casa como um único terreno pré-renderizado (TERRAIN/MAPS), sem
camada separada de paredes; portanto ainda não há efeito visual de ocultar
apenas paredes. Nada foi inventado para simular esse efeito.

## 4. Testes (selftest verde)

Novos testes em `src/selftest.c` (bloco "Frente 4"):
- 8 prompts 81..88, bases de nomes 102/114/126/138/150/162/174/186, nomes reais;
- 8 jogos alcançáveis, segredo 0..11, hitbox 4x3;
- fluxo completo dos 8 jogos (trava calendário, não pula sem escolha, escolhe
  bola/traço 90+i, entra na casa);
- opções: 4 itens, padrões, persistência cfg, ajuste/clamp 1..10 min,
  volume 0..100, toggle Exibir Paredes, Voltar/Esc, clique esquerdo/direito,
  setas só no painel.

Resultado: `./bbb --selftest` -> **92 passed, 0 failed**.
`make visual-test` e `make window-test` verdes (menu, perfil, janela SDL).

## 5. Arquivos

- novos: `src/profile.c`, `src/profile.h`, `analysis/fidelidade-perfil-opcoes.md`
- alterados: `src/menu.c`, `src/menu.h`, `src/config.c`, `src/config.h`,
  `src/main.c`, `src/paredao_screen.c`, `src/simulation.c`, `src/simulation.h`,
  `src/selftest.c`
- não tocados: `src/audio*`, `src/sdl_dyn*`, `src/talk*`, `src/daycycle.c`
