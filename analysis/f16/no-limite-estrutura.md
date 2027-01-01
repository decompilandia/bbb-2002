# Relatório de integração inicial — No Limite

## Onde colar (max 10 linhas)
1. Substituir `NO-LIMITE.md` na raiz pelo bloco `NO-LIMITE.md` abaixo.
2. Criar, se ausentes, `src/{core,sim,ui,bbb,nolim}`, `data`, `tests`, `build`.
3. Mover os arquivos atuais do BBB para `src/bbb/` por responsabilidade; não apagar a origem até `make test` ficar verde.
4. Manter `data/bbb.dat` somente leitura; não criar `data/nolim.dat` sem fonte original.
5. Atualizar o build com listas explícitas de arquivos, evitando glob que compile `nolim` no alvo `bbb`.

## Árvore de pastas inicial

```text
.
├── NO-LIMITE.md
├── src/
│   ├── core/          # engine generica
│   ├── sim/           # simulacao pura
│   ├── ui/            # widgets/HUD parametrizavel
│   ├── bbb/           # jogo 1 pronto
│   ├── nolim/         # jogo 2 em construcao
│   └── main.c         # seletor por argv/#define (inferência)
├── data/
│   ├── bbb.dat        # read-only
│   └── nolim.dat      # read-only, quando obtido
├── tests/
│   ├── selftest_bbb.c
│   └── selftest_nl.c
└── build/
    └── Makefile
```

## O que mover / compartilhar sem quebrar o BBB

| Ação | Origem atual (inferência) | Destino | Regra |
|---|---|---|---|
| Mover | `src/game.c`, `src/social.c`, arquivos BBB-específicos | `src/bbb/` | Isolar Paredão, casa, hotspots e voto público |
| Mover | selftest atual do BBB | `tests/selftest_bbb.c` | Preservar 179 testes verdes |
| Compartilhar | `sdl_stub.c`, `dat.c`, `render.c`, `audio.c`, `input.c`, `timer.c`, `rng.c`, `save.c`, `selftest.c` | `src/core/` | Engine genérica, sem regra de jogo |
| Compartilhar | `simulation.c`, `needs.c`, `fsm.c`, `social_base.c` | `src/sim/` | Estado puro, sem SDL |
| Compartilhar | `font.c`, `widget.c`, `hud.c` | `src/ui/` | HUD parametrizado por DAT |
| Criar | — | `src/nolim/tribe.c`, `challenge.c`, `survival.c`, `council.c` | Novo módulo, sem gameplay inicial |
| Criar | — | `src/nolim/strings_nl.h`, `assets_nl.h` | Índices novos apenas no final |
| Manter | `data/bbb.dat` | `data/bbb.dat` | Read-only |
| Não tocar | assets originais do BBB | — | Paridade de strings/sprites |

Regra de migração: primeiro criar a estrutura e o build com listas explícitas; só remover arquivos da origem após `make test` continuar verde.

## NO-LIMITE.md (texto completo)

```markdown
# No Limite (2002) — segundo alvo do par Continuum

Atualizado para a estrutura inicial do monorepo (frente 15). O BBB 2002 permanece intacto em `src/bbb/`.

## Contexto
- No Limite: setembro de 2002, Continuum Entertainment, Brasoft/Globo; survival sim do reality brasileiro.
- Single player em PC Windows; 12 participantes, tribos Sol e Lua.
- Mesma equipe e período do BBB 2002; BBB reaproveitou sistemas/engine do No Limite.
- Engine esperada: DirectDraw 2D compartilhada, sistemas sociais e ciclos de eliminação.
- Preservação/estudo; não distribuir assets.

## Status
- Planejamento concreto em `analysis/f15/no-limite-plano.md`.
- Estrutura inicial: `src/core`, `src/sim`, `src/ui`, `src/bbb`, `src/nolim`, `data`, `tests`, `build`.
- Nenhum gameplay de No Limite implementado ainda.
- `data/bbb.dat` é somente leitura.
- `data/nolim.dat` entra apenas quando a fonte original for obtida.

## Estrutura
```text
src/core/   engine generica
src/sim/    simulacao pura
src/ui/     widgets/HUD parametrizavel
src/bbb/    jogo 1 pronto
src/nolim/  jogo 2 em construcao
data/       assets read-only
tests/      selftests headless
build/      Makefile
```

## Compartilhado vs específico
- Compartilhar: loop, SDL stub, DAT, render, audio, input, timer, RNG, save, needs, FSM, font, widgets, HUD.
- BBB: casa, Paredão, voto público, hotspots, strings/assets BBB.
- No Limite: tribos, conselho tribal, provas, sobrevivência, strings/assets NL.

## Build
- `make -C build bbb`: alvo atual; deve manter 179 selftests verdes.
- `make -C build nolim`: alvo futuro, headless (inferência).
- `make -C build test_all`: BBB + NL headless, meta < 5s (inferência).

## Regras de paridade
- Índices de strings BBB não mudam.
- Índices NL novos apenas no final.
- Sprites parametrizados por DAT; sem `case SP_*` fixo em jogo.
- Save com magic/version por `game_id`.

## Riscos
- Voto tribal vs Paredão: usar `VoteSystem` configurável.
- Provas: state machine + callbacks, sem física nova.
- Assets NL ainda não disponíveis.

## Próximos passos
1. Refatorar `core/` e `sim/` em libs estáticas sem quebrar BBB.
2. Extrair dependências BBB de `simulation.h`.
3. Implementar `tribe.c` e `council.c`.
4. Implementar `challenge.c`.
5. Integrar `survival.c`.
6. Gerar strings/assets NL a partir do DAT original.

## Jurídico
Preservação/estudo; não distribuir assets. Mesmo critério do BBB.
```
```