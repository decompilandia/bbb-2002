# Frente 14 — Auditoria de fidelidade tela a tela (PARIDADE.md)

Canônico: `AUDITORIA.md` (na raiz). Este arquivo registra o histórico da frente.

Escopo: menu, escolha, perfil, casa, HUD, prova, votos, público, final, ajuda,
créditos, opções. Fontes: `extracted/strings.txt` (313 IDs),
`src/original_strings.h`, `extracted/BBB.DAT`, `analysis/func-FUN_0040f5b0.md`,
`analysis/func-FUN_004073e0.md`, `analysis/func-FUN_00415da0.md`,
`Big Brother Brasil/Manual/*.htm`.

## Ferramentas adicionadas

- `src/audit.c` / `src/audit.h`: tabela de IDs originais por tela, checagem de
  STRINGS (não vazias, não `???`), `[CREDITS_INFO]` (72 linhas), sprites GRAPH
  (0,1,2,3,11,15,18-27,31). CLI: `./bbb --audit` (rc 0 = 0 falhas).
- `src/credits.c` / `src/credits.h`: loader da seção `[CREDITS_INFO]` do
  BBB.DAT, formato u32 count/u32 size + linhas NUL-terminadas Latin-1 com tags
  `<C=7>` (título) / `<C=4>` (corpo), a partir de
  `FUN_0040f5b0 -> FUN_00416a60(..., "CREDITS_INFO")`.
- Selftest: bloco 17d com 8 testes novos (créditos, strings de menu, abandono,
  sair, Menu da pausa, ajuda, auditoria). Total 162 passed, 0 failed.

## Divergências encontradas e corrigidas

| Tela | Divergência (texto inventado/ausente) | Correção com evidência |
|---|---|---|
| menu principal | título `"BBB 2002"` hardcoded; rodapé `"Big Brother Brasil"` e dicas `"SETAS:..."` inventados | título STRING 0 `Menu Principal`; rodapé/dicas removidos; itens 20-24 já eram STRINGS |
| pausa | faltava STRING 330 `Abandonar Jogo`; só tinha 4 itens | itens 328,329,330,332,331 na ordem do bloco original |
| confirmação | `"Sair do jogo?"` / `"Confirme para encerrar a partida."` inventados | STRING 333 `Deseja realmente abandonar o jogo?` (via 330) ou 334 `Deseja realmente sair do jogo?` (via 331); botões 335 `Sim` / 336 `Não` |
| ajuda | `"COMO JOGAR"` e 7 linhas de texto inventado | STRING 349 `Ajuda` + abas 351 `Características`, 352 `Relacionamentos`, 353 `Popularidade`, 354 `Teclas de Atalho`; corpo 355-368 (níveis e textos) e 369-372 (atalhos: F1/Print Screen/Esc/Pause); botão 374 `OK` |
| créditos | `"CREDITOS"`, `"Big Brother Brasil - 2002"`, `"Decompilacao e port"`, `"Palhaco Cosquinha"` inventados | capa STRING 1 `Créditos`; corpo integral de `[CREDITS_INFO]` (72 linhas originais, Brasoft/Continuum/agradecimentos/© 2002) com rolagem; fallback STRING 16; botão STRING 25 `Voltar` |
| CLI `--creditos` | `"Big Brother Brasil 2002 - decompilacao por Palhaco Cosquinha"` | imprime as 72 linhas de `[CREDITS_INFO]` (fallback STRING 16) |
| CLI `--ajuda` | texto de ajuda inventado | imprime STRINGS 349,351-372 |
| paredão/votação/final | rótulos `"Eliminado"`, `"Líder"`, `"Paredão (Líder)"`, `"Você"`, `"%dº lugar"`, `"Continua"`, `"Clique no retrato..."`, `"Acompanhar o restante da temporada"` inventados | STRING 453 `%sEliminado do BBB`, 450 `%sLíder da Semana`, 451 `%sParedão (Líder)`, 62 `votos`; dica usa 42 `Escolha o eliminado` / 51 `Escolha o seu voto`; textos sem ID original removidos |
| HUD | linha de evento exibia `eventlog` com texto livre (`"Voce entrou na casa..."`, `"Jogo salvo (F5)"`) | linha passa a exibir `simulation_message()`, sempre uma STRING original (42/43/51-64/perfil) |
| créditos/ajuda (mouse) | botão em y=340 colidia com o corpo | botão em y=423; hitbox atualizado em `menu.c` e `tools/visual_check.c` |
| pausa | item 328 `Menu` tinha ação NONE e não voltava | `MENU_ACTION_MAIN` leva ao menu principal |
| final | STRING 64 era desenhada duas vezes (título e mensagem) | mensagem só é desenhada quando difere do título |
| HUD (relações) | aliado exibia STRING 388 `Fazer Complô`, que não é rótulo de aliança | overlay usa só nome + STRING 457 |
| casa (visão geral) | nomes de cômodos hardcoded, fora das STRINGS | legenda removida; mapa original permanece |
| STRING 16 | extração com U+FFFD entre `licença` e `TV Globo` | `©` conforme byte 0x81 do DAT e `creditos.htm` |
| auditoria (`audit.c`) | créditos listava 23 e omitia 25; escolha listava 16; sprites sem GRAPH 33/packed | listas por tela corrigidas; auditoria valida GRAPH 33, props 13321..13363 e frames de ator 0..11 |

## Conferência por tela (após correção)

| Tela | STRINGS conferidas | Sprites/evidência |
|---|---|---|
| Menu principal | 0,20-24,25,26 | GRAPH 0 (fundo), 11 (botões) |
| Escolha participante | 2,3,4-16,26 | GRAPH 31 retratos, roster TYPES |
| Perfil (8 minijogos) | 80,81-88,90-101,102-197 | GRAPH 18-26 |
| Casa | 350,380-392,394,399-416 | TERRAIN/MAPS, GRAPH 33 |
| HUD | 300-312,349,350,355-364,450-470 | GRAPH 27,31 |
| Prova do Líder | 30-34,198-219 | GRAPH 15 envelope |
| Voto do Líder / Grupo | 40-43,50-54 | GRAPH 31 |
| Votação do Público | 60-64 | GRAPH 31 |
| Final | 64,220-223,453,454 | GRAPH 31 |
| Ajuda | 349,351-372,374 | GRAPH 3 |
| Créditos | 1,16,25 + `[CREDITS_INFO]` 72 linhas | GRAPH 3 |
| Opções | 337-342,335,336 | GRAPH 1,11 |

## Inferências (marcadas)

- Ação de `Abandonar Jogo`: reinicia a temporada no menu principal; comportamento
  não encontrado no decomp disponível.
- `Eliminado do BBB` usa STRING 453 para todos; não há gênero no roster/TYPES para
  escolher 453/454.
- Paginação (ajuda 4 abas, créditos 15 linhas) é layout; todo o texto é original.
- Byte 0x81 em `[CREDITS_INFO]` convertido para `©` (manual `creditos.htm`).

## Verificação

- `make` com `-O2 -Wall -Wextra -std=gnu99 -DBBB_SDL_STUB`: 0 warnings.
- `./bbb --selftest`: 162 passed, 0 failed.
- `./bbb --audit`: 0 falhas em 13 telas (inclui GRAPH 33 e packed de atores/props).
- `make visual-test`: ok (13416 sprites RLE, menu teclado/mouse, save, HUD).
- Screenshots olhados: menu, ajuda, créditos, confirmação de sair, paredão
  (`/tmp/f14-*.png` gerados a partir dos PPM do próprio jogo).
