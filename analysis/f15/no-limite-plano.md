# frente 15 - no-limite-plano (nemotron)

TAREFA (analise, sem codigo): No Limite e o segundo jogo do par Continuum 2002, mesma engine DirectDraw 2D e sistemas sociais. Plano concreto para reaproveitar este port: o que e engine generica x especifico do BBB, estrutura de pastas, ordem de ataque, riscos. Maximo 150 linhas, direto.

---

### 1. Engine Generica vs Especifico BBB
**Generico (reutilizavel direto ou com `ifdef`/`vtable`):**
- `core/` : Loop principal, `SDL2` stub headless, timer fixed-step, `DAT` loader (sprites/strings/paletas RGB565), renderizador `DirectDraw` blit/scale/flip, audio mixer stub, input abstraction, `selftest` harness.
- `sim/` : `simulation.h` **estado puro** (sem `SDL`), `needs.h` (fome/higiene/social), `fsm.h` (maquina de estados generica), `rng.h` (deterministico p/ replay/teste), `save.h` (serializacao binaria versionada).
- `ui/` : `font.c` (tabela de strings original), `widget.c` (caixas/botoes/listas), `hud.c` (layout parametrizavel por coordenadas no `DAT`).

**Especifico BBB (isolar em `bbb/`):**
- `game.c` : `GameState`, fases `DAY_PHASE_*`, `PARTICIPANT_STATE_*`, logica de **Paredao** (voto aberto, 3 indicados, publico), rotina da casa (quartos/cozinha/banheiro/piscina), `HOTSPOT` mapas 640x480.
- `social.c` : `relationship`, `affinity`, `diary_room`, `camera_focus`, `strategy_weights` (BBB usa voto popular externo; No Limite usa voto tribal interno).
- `assets/bbb.dat` : Sprites casa, participantes, strings (indice fixo p/ paridade).

**Especifico No Limite (novo em `nolim/`):**
- `tribe.c` : Duas tribos (cor/id), fusao, conselho tribal (voto secreto, desempate `fire_challenge`).
- `challenge.c` : `Prova Imunidade`/`Recompensa` (minigames: mira, memoria, equilíbrio, resistencia) — **novo modulo**, nao existe em BBB.
- `survival.c` : `fire`, `water`, `food` (recursos coletivos), `camp_build`, `explore` (mapa mundo aberto vs hotspots fixos).
- `council.c` : `TribalCouncil` state machine (fala, voto, urna, revelacao, eliminacao).
- `assets/nolim.dat` : Sprites praia/mata, tribos, UI conselho, strings indices novos (manter tabela original BBB intacta).

---

### 2. Estrutura de Pastas (monorepo)
```
src/
  core/           # engine generica (compila libcontinuum.a)
    sdl_stub.c    # -DBBB_SDL_STUB
    dat.c, render.c, audio.c, input.c, timer.c, rng.c, save.c, selftest.c
  sim/            # simulacao pura (compila libsim.a)
    simulation.c, needs.c, fsm.c, social_base.c
  ui/             # widgets genericos
    font.c, widget.c, hud.c
  bbb/            # jogo 1 (ja pronto)
    game.c, social.c, strings_bbb.h, assets_bbb.h
  nolim/          # jogo 2 (novo)
    tribe.c, challenge.c, survival.c, council.c, strings_nl.h, assets_nl.h
  main.c          # entry point: seleciona jogo via argv / #define GAME_BBB / GAME_NOLIM
data/
  bbb.dat         # original (read-only)
  nolim.dat       # original (read-only)
tests/
  selftest_bbb.c  # 179 testes verdes
  selftest_nl.c   # espelhar cobertura BBB
build/
  Makefile        # targets: bbb, nolim, test, headless
```

---

### 3. Ordem de Ataque (incremental, sem quebrar BBB)
1. **Refatorar `core/` e `sim/` para libs estaticas** (`libcontinuum.a`, `libsim.a`). Mover `main.c` BBB para `bbb/main_bbb.c`. Verificar `make test` continua verde (179).
2. **Extrair `simulation.h` dependencias de BBB**: `simulation_screen` vira `enum` generico; `simulation_message` passa a ler `string_table[game_id][index]`. Adicionar `game_id` em `SimulationContext`.
3. **Implementar `nolim/tribe.c` + `council.c`** usando `fsm.h` e `needs.h` existentes. Testar headless: `simulation_auto()` roda 1 temporada sem crash.
4. **Implementar `nolim/challenge.c`** (minigames). Isolar input/render em callbacks `ChallengeOps {init, update, draw, cleanup}`. Selftest: rodar 50 provas determinísticas, assert `winner != -1`.
5. **Integrar `survival.c`** (recursos coletivos) no loop `simulation_update`. Verificar `needs.h` atender fome/sede com `food/water` globais da tribo.
6. **Assets & Strings**: Gerar `strings_nl.h` / `assets_nl.h` a partir do `DAT` original (script python). **Regra**: indices novos so no final; indices BBB intocados.
7. **UI/HUD No Limite**: `ui/hud.c` recebe `HudLayout*` do `DAT` (coordenadas, sprites). Zero hardcode.
8. **Build targets**: `make nolim` + `make test_nl` (meta: 179 testes equivalentes verdes).
9. **Selftest cruzado**: `make test_all` roda BBB + No Limite headless em < 5s.

---

### 4. Riscos Principais
- **Paridade de Strings**: No Limite tem textos unicos (conselho, provas). *Mitigacao*: Tabela unificada `string_table[GAME_COUNT][MAX_STR]` carregada do `DAT`; asserts em `selftest` comparam CRC das strings originais.
- **Sprites hardcoded em BBB**: Buscar `sprite_draw(id)` em `bbb/` e mover para `ui/hud.c` parametrizado por `DAT`. Qualquer `case SP_*` fixo vira bug de paridade.
- **Minigames (Provas)**: Engine 2D nao tem fisica. *Inferencia*: Provas originais sao `sprite_animation` + `input_timing` (DDR/Simon/Barra). Implementar como `ChallengeOps` state machine puramente `sim/` + callbacks render.
- **Voto Tribal vs Paredao**: `simulation_vote` assume voto publico BBB. *Fix*: `simulation_vote` recebe `VoteSystem {secret, public, tiebreak}` configurado no `game_init`.
- **Save/Load**: Estrutura `GameState` difere (tribos, fogueira, recursos). *Fix*: Versionamento no header do save (`magic = 'NLIM'`, `version`), `simulation_load` despacha por `game_id`.
- **SDL Stub Headless**: `challenge.c` usa `timer` e `input` simulado. Garantir `SDL_PumpEvents` stub nao trava loop.
- **Scope Creep**: Nao reescrever `core/`. Se precisar feature nova (ex: particula fogo), add em `core/particle.c` generico, nao em `nolim/`.
