# AUDITORIA — frente 14 (fidelidade tela a tela)

Escopo: menu, escolha, perfil, casa, HUD, prova, votos, público, final,
ajuda, créditos, opções. Fontes em ordem (PARIDADE.md):
`decomp/` + `analysis/func-FUN_0040f5b0.md`, `func-FUN_004073e0.md`,
`func-FUN_00415da0.md`; `extracted/strings.txt` / `src/original_strings.h`
(313 IDs, 0..470); `extracted/BBB.DAT` (`[STRINGS]`, `[GRAPH]`, `[CREDITS_INFO]`,
`[TERRAIN]`, `[MAPS]`); manual HTML local.

Ferramentas de verificação: `./bbb --audit` (13 entradas de tela, STRINGS,
`CREDITS_INFO`, GRAPH 0..47 e packed de atores/props), `./bbb --selftest`
(162 testes), `make test`, `make visual-test`.

## Conferência por tela (estado final)

| Tela (código) | Textos × IDs originais | Sprites × índices | Comportamento × evidência |
|---|---|---|---|
| **Menu principal** (`MENU_STATE_MAIN`, `src/menu.c`) | título 0 `Menu Principal`; itens 20 `Jogar`, 21 `Continuar Jogo`, 22 `Ajuda`, 23 `Créditos`, 24 `Sair do Jogo` | GRAPH 0 (fundo), GRAPH 11 (botão 148x37; recortes y=0/37/74 normal/selecionado/desabilitado) | Lista vertical do case 0 de `FUN_004073e0` (menu/estado); entrada por teclado/setas/Enter/Esc e mouse (`PeekMessageA`/`GetCursorPos` em `decomp/filtered/clean-08.c`, `clean-34.c`). `Continuar Jogo` só habilita com `bbb_save.sav` (`Save_Load`). |
| **Pausa / confirmação** (`MENU_STATE_PAUSE`, `MENU_STATE_CONFIRM_QUIT`) | título 328 `Menu`; itens 328 `Menu`, 329 `Opções`, 330 `Abandonar Jogo`, 332 `Continuar Jogo`, 331 `Sair do Jogo`; confirmação 333 `Deseja realmente abandonar o jogo?` ou 334 `Deseja realmente sair do jogo?`; botões 335 `Sim`, 336 `Não` | GRAPH 1 (fundo), GRAPH 11 (botões) | Bloco 328..336 de STRINGS; item 328 volta ao menu principal (`MENU_ACTION_MAIN`), 330 abre confirmação 333, 331 abre 334, 332 retoma (fecha menu). Ação de abandono em si é inferência (ver abaixo). |
| **Opções** (`MENU_STATE_OPTIONS`, `src/menu.c`, `config.c`) | título 337 `Opções`; itens 338 `Duração do Dia`, 340 `Volume`, 341 `Exibir Paredes`, 342 `Voltar`; valores 339 `min`, 335 `Sim`, 336 `Não` | GRAPH 1 (fundo), GRAPH 11 (botões) | Strings 337..342; ajuste esquerda/direita e clique; persiste `day_minutes`, `volume`, `show_walls` em `bbb.cfg` (`config_save`). Valores/limites são código do port; texto todo original. |
| **Escolha de participante** (`SIM_SELECT`, `src/paredao_screen.c`) | 2 `Menu de Escolha`, 3 `Selecione um participante`, 4 `Nome:`, 5 `Idade:`, 6 `anos`, 7 `Profissão:`, 8..15 atributos (`Carisma`..`Emocional`), 26 `Aceitar` | GRAPH 2 (fundo), GRAPH 31 (retratos 12 participantes, atlas 3x4 de 78x78), painel vetorial | 12 participantes/atributos vêm de `[TYPES]` (`src/roster.c`, `roster_data.h`, `analysis/roster-original.json`); setas/click escolhem, 26 avança. |
| **Perfil — 8 minijogos** (`SIM_PROFILE`, `src/profile.c`) | 80 título; prompts 81..88 (bolas, personagem, carta, dados, balão, xadrez, baú, concha); traços 90..101; 12 itens por jogo em 102..113, 114..125, 126..137, 138..149, 150..161, 162..173, 174..185, 186..197; 26 `Aceitar` | GRAPH 2 (fundo), GRAPH 31 (retrato), GRAPH 18 (prévia do escolhido), GRAPH 19..26 (tiles 36x33 dos 8 jogos) | Strings 80..197; seleção de jogo/segredo por `(seed+player)` é inferência documentada (`analysis/fidelidade-perfil-opcoes.md`); 12 escolhas por jogo. |
| **Casa** (`SIM_HOUSE`, `src/house_render.c`, `house_view.c`, `house_input.c`, `house_objects.c`) | menu de ação social 380..392; complô 394; menu de objeto 399..416; título de objeto 350 `Menu`; nomes de participantes vêm de `[TYPES]` (não de STRINGS) | fundo contínuo `[TERRAIN]` + `[MAPS]` (56x80 tiles 48x24, mundo 1/4 672x480); atores packed `art_order[i]*909+frame` (idle 6, caminhada 36..69); móveis packed 13321..13363; ícone fechar GRAPH 33 | Clique no chão caminha, em pessoa abre 13 ações sociais, em objeto abre ações do objeto; bounds do MAPS e móveis em `walk.c`/`house_objects.c`; manual `jogando.htm` itens B/H (ações e mapa). Visão geral não desenha nomes de cômodos (não existem STRINGS para isso). |
| **HUD** (`src/hud.c`) | 300 `Dia`; 301..307 dias da semana; 308 `Popularidade`; 309 `Características`; 310 `Relacionamentos`; 311/312 `Jogo Pausado/Despausado`; 349 `Ajuda`; 350 `Menu`; 355/357/359/361/363 rótulos dos 5 medidores; 450 `%sLíder da Semana`; 457 `%sRelacionamento: %d`; linha de evento = `simulation_message()` (sempre STRING original 3/32..34/41..43/51..54/61/63/64/81..88/90..101/223/347) | GRAPH 27 (HUD 640x128 em y=368..480), GRAPH 31 (retrato e grade 6x2), texto do original; sem botões de ação inventados | Manual `jogando.htm` itens D–J (foto, características, popularidade, relacionamentos, ajuda, menu); fundo GRAPH 27 e fatias de barra conforme `analysis/next2-f9-hud.md`. `eventlog` não é mais desenhado na HUD. |
| **Prova do Líder** (`SIM_PROVA`, `src/paredao_screen.c`, `simulation.c`) | 30 título `Prova do Líder`, 31 `Abrir Envelope`, 32 `Clique no Envelope...`, 33 `O Líder desta semana é:`, 34 `Aguarde os participantes`, 70 `OK`; regra 199 + 102..113 (variante bola); regras 198..219 existem em STRINGS | GRAPH 2 (fundo), GRAPH 15 (envelope, região 0,0,60,36 -> 230,165,180,108), GRAPH 31 (retrato do líder) | Fluxo stage 0->1->2: botão 70, clique no envelope (230..410,165..273), `open_envelope` sorteia líder e exibe 33 + 199 + 102+ball; `analysis/next2-f10-prova.md`. Variantes de prova 198..219 além da bola não estão ligadas (item aberto). |
| **Voto do Líder / Voto do Grupo** (`SIM_NOMINATION`, `SIM_GROUP`) | 40 `Voto do Líder`, 41 `Aguarde a escolha do Líder`, 42 `Escolha o eliminado`, 43 `O Escolhido do Líder foi:`; 50 `Voto do Grupo`, 51 `Escolha o seu voto`, 52 `Aguarde a escolha do Grupo`, 53 `Votos computados`, 54 `O Escolhido do Grupo foi:`; 62 `votos`; 70 `OK`; 450 `%sLíder da Semana`, 451 `%sParedão (Líder)`, 453 `%sEliminado do BBB` | GRAPH 2 (fundo), GRAPH 31 (retratos) | `FUN_00415da0` (cabeçalho, subcabeçalho, foto, lista de nomes/votos e confirmação); fluxo em `simulation.c` (líder indica -> `SIM_NOMINATION`, casa vota -> `SIM_GROUP`, contagem e mensagens 53/54). |
| **Votação do Público** (`SIM_PAREDAO`, `SIM_RESULT`) | 60 `Votação do Público`, 61 `Aguarde a votação do Público`, 62 `votos`, 63 `O Eliminado pelo Público foi:`, 70 `OK`, 347 `Dia da escolha do Vencedor do BBB` (quando final), 453 `%sEliminado do BBB` | GRAPH 2 (fundo), GRAPH 31 (retratos dos emparedados) | `FUN_00415da0` (lista/votos); `simulation.c` chama `publicvote_run` (percentuais somam 100), mostra `%` + 62 e resolve eliminação; pesos/fórmula são reconstrução do port (ver itens abertos). |
| **Final / eliminado** (`SIM_WINNER`, `SIM_GAMEOVER`) | 64 `O Vencedor foi:`, 220/221/222 textos de 1º/2º/3º lugar, 223 `Você foi eliminado do Big Brother Brasil!`, 62 `votos`, 20 `Jogar`, 70 `OK`, 453 `%sEliminado do BBB` | GRAPH 2 (fundo), GRAPH 31 (retratos/finalista) | Final com 3 participantes (`start_public` final), ranking 1..3 em `simulation.c`; `SIM_WINNER` usa 64 no título e não repete a mesma STRING na linha de mensagem; `SIM_GAMEOVER` usa 223 + nome + 70. |
| **Ajuda** (`MENU_STATE_HELP`, `src/menu.c`, CLI `--ajuda`) | 349 `Ajuda`; abas 351 `Características`, 352 `Relacionamentos`, 353 `Popularidade`, 354 `Teclas de Atalho`; corpo 355..368 (5 níveis + relacionamentos + popularidade); atalhos 369..372; botão 374 `OK` | GRAPH 3 (fundo), GRAPH 11 (botão) | Quatro páginas com setas/A-D; texto integral de STRINGS; paginação/layout é de tela (inferência, não há prova de layout no decomp disponível). |
| **Créditos** (`MENU_STATE_CREDITS`, `src/credits.c`, CLI `--creditos`) | 1 `Créditos` (capa), 25 `Voltar`; corpo integral de `[CREDITS_INFO]` (72 linhas, tags `<C=7>`/`<C=4>`); fallback 16 `© 2002 Endemol...` | GRAPH 3 (fundo), GRAPH 11 (botão) | `FUN_0040f5b0` -> `FUN_00416a60(..., "CREDITS_INFO")` (`analysis/func-FUN_0040f5b0.md`); seção `[CREDITS_INFO]` de BBB.DAT; rolagem de 15 linhas/página (layout inferido); byte 0x81 -> `©`. |

## Divergências encontradas e corrigidas

| Tela | Divergência | Correção |
|---|---|---|
| Menu principal | título `BBB 2002` e rodapé/dicas `Big Brother Brasil`/`SETAS:...` inventados | título STRING 0; rodapé e dicas removidos; itens só 20..24 |
| Pausa | faltava STRING 330 `Abandonar Jogo`; item `Menu` (328) não fazia nada | 5 itens 328/329/330/332/331; `MENU_ACTION_MAIN` para 328; confirmação 333/334 e botões 335/336 |
| Ajuda | `COMO JOGAR` e 7 linhas de ajuda inventadas | 349 + abas 351..354 + corpo 355..372 + botão 374 |
| Créditos | `CREDITOS`, `Big Brother Brasil - 2002`, `Decompilacao e port`, `Palhaco Cosquinha` inventados; CLI com texto inventado | STRING 1, `[CREDITS_INFO]` 72 linhas, fallback 16, botão 25; `--creditos` imprime a seção |
| Paredão / votos / final | rótulos `Eliminado`, `Líder`, `Paredão (Líder)`, `Você`, `%dº lugar`, `Continua`, `Clique no retrato...`, `Acompanhar o restante...` inventados; STRING 64 repetida no final | 450/451/453, dica 42/51, 453; textos sem ID removidos; mensagem do final só quando difere do título (evita 64 duplicada) |
| HUD | linha de evento exibia texto livre do `eventlog`; overlay de relações rotulava aliado com STRING 388 `Fazer Complô` (não existe STRING de aliança) | linha usa `simulation_message()` (só STRING original); overlay mostra nome + STRING 457, sem 388 |
| Casa (visão geral) | nomes de cômodos `Quarto/Sala/Cozinha/...` hardcoded na tela, fora de STRINGS | removida a legenda de nomes; fundo continua o mapa original `[TERRAIN]`/`[MAPS]` |
| Créditos (STRING 16) | extração trazia `\uFFFD` no lugar do 0x81 entre `licença` e `TV Globo` | `src/original_strings.h` usa `©` nos dois pontos (byte 0x81 do DAT; `creditos.htm`) |
| Ferramenta de auditoria | listas de IDs por tela continham IDs de outras telas (ex.: créditos listava 23 e omitia 25; escolha listava 16); sprites não cobriam GRAPH 33 nem packed | listas separadas por tela; auditoria cobre GRAPH 33 + props 13321..13363 + frames de ator 0..11; `--audit` = 0 falhas |

## Itens abertos / inferências (marcados, não escondidos)

1. **Abandonar Jogo** (330/333): o comportamento não aparece no decomp disponível; o port reinicia a temporada no menu principal. Inferência registrada em PARIDADE.md.
2. **Eliminado do BBB**: o port usa STRING 453 para todos porque `[TYPES]`/roster não trazem gênero; 454 existe e seria a variante feminina, sem fonte para escolher.
3. **Ajuda e créditos**: paginação (4 abas; 15 linhas por página) é layout de tela; todo texto vem de STRINGS/`[CREDITS_INFO]`. O byte 0x81 em `[CREDITS_INFO]` e na STRING 16 vira `©` (manual `creditos.htm`).
4. **Prova do Líder**: as strings 198..219 existem (8 regras/variantes), mas o port só usa a variante bola (199 + 102..113). As demais regras não têm lógica/arte provada no DAT/decomp; ficam como divergência aberta, sem inventar regra.
5. **Perfil**: escolha do minijogo/segredo por `(seed+player)` é inferência (`analysis/fidelidade-perfil-opcoes.md`), não há tabela no DAT/decomp.
6. **Votação do público / final**: fórmula de pesos e percentuais é reconstrução do port (STRINGs dão 60..64/220..223; não há constantes numéricas no decomp/STRINGS).
7. **Casa**: bounds dos cômodos (`src/rooms.c`) são identificadores internos; não são desenhados como texto. Rótulos de cômodo foram removidos da visão geral por não existirem em STRINGS.
8. **Logs/CLI**: `eventlog`, `--play`/`--season` e mensagens de diagnóstico em `src/main.c`/`simulation.c`/`autonomy.c` continuam com texto livre; não são texto de tela (a HUD deixou de desenhá-los na frente 14).
9. **Escolha de participante / perfil / casa**: nomes e atributos vêm de `[TYPES]`/roster original, não de STRINGS; comportamento de fluxo é o de `simulation.c` (sem função de render específica localizada no decomp além de `FUN_004073e0`/`FUN_00415da0`).

## Verificação executada

- `make`: `-O2 -Wall -Wextra -std=gnu99 -DBBB_SDL_STUB`, 0 warnings.
- `./bbb --selftest`: **162 passed, 0 failed** (bloco 17d cobre CREDITS_INFO, STRINGS de menu/ajuda/créditos, abandono/sair, Menu da pausa, páginas da ajuda, auditoria).
- `./bbb --audit`: 0 falhas em 13 telas; STRINGS 313 originais; `CREDITS_INFO` 72 linhas; GRAPH 0,1,2,3,11,15,18-27,31,33; packed de atores/props.
- `make test`: selftest + `--play 100` + `--season 2002`, rc 0.
- `make visual-test`: verde (13416 sprites RLE, fonte, menu teclado/mouse, save/continue, HUD, colisão/seleção).
- Screenshots gerados e conferidos: `/tmp/bbb-menu.png`, `/tmp/bbb-ajuda.png`, `/tmp/bbb-creditos.png`, `/tmp/bbb-sair.png`, `/tmp/bbb-paredao.png`, `/tmp/bbb-hud-lider.png`.
