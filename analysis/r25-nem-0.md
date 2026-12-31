# Relatório de Análise de Código Descompilado: BBB 2002 (IA de Combate - Engine Outlive)

## 1. Visão Geral
O código apresentado implementa a **Inteligência Artificial de Combate** de um jogo baseado na engine **Outlive (2000)**. A estrutura sugere um RTS (Real-Time Strategy) onde a IA controla facções (jogadores 1-12) gerenciando construção, coleta de recursos, produção de unidades, decisões táticas (ataque/defesa) e uso de superarmas.

**Arquitetura Principal:**
- **Contexto Global:** `DAT_0044958c` (Ponteiro para `GameContext`/`World`).
- **Estrutura da IA por Jogador:** `this` (Ponteiro para `AIPlayerContext`, ~0x88 bytes).
- **Estrutura de Dados do Jogador/Unidade Base:** Acessada via `DAT_0044958c + 0x40` (Array de 13 ponteiros para `PlayerData`/`BaseData`).
- **Tabela de Constantes/Config:** `DAT_004495c0` (Ponteiro para `GameConfig`/`DifficultySettings`).
- **RNG:** `FUN_004378e0` (Gera número aleatório 0..N-1).
- **Comando de Execução:** `FUN_004238a0` (Enfileira comando no motor do jogo: mover, atacar, construir, habilidade).
- **Utilitários de Caminho/Alvo:** `FUN_004202a0` (Lista alvos válidos/habilidades disponíveis).

---

## 2. Estruturas de Dados Inferidas (Offsets baseados no código)

### `struct GameConfig` (DAT_004495c0)
| Offset | Tipo | Nome Sugerido | Uso Observado |
| :--- | :--- | :--- | :--- |
| `+0xE10` | `int` | `retreatChanceThreshold` | Chance de recuar/usar habilidade especial (0x14). |
| `+0xE14` | `int` | `strategicThinkInterval` | Intervalo (ms) para pensamento estratégico pesado (FUN_00401b90). |
| `+0xE18` | `int` | `allyHelpInterval` | Intervalo para ajudar aliado (FUN_00401770 case 2). |
| `+0xE1C` | `int` | `allyHelpChance` | Chance extra para ajudar aliado. |
| `+0xE20` | `int` | `patrolInterval` | Intervalo para patrulha aleatória (Case 6). |
| `+0xE24` | `int` | `patrolChance` | Chance de iniciar patrulha. |
| `+0xE28` | `int` | `attackLeaderBonusTime` | Tempo extra de "fúria" ao atacar líder (DAT_004491dc). |
| `+0xE2C` | `int` | `attackDelayHighThreat` | Delay entre ataques se ameaça alta (>=5 inimigos próximos). |
| `+0xE30` | `int` | `attackDelayLowThreat` | Delay entre ataques se ameaça baixa. |
| `+0xE34` | `int` | `superweaponCheckInterval` | Intervalo para checar superarma (Nuclear/Satélite). |
| `+0xE38` | `int` | `superweaponChance` | Chance de disparar superarma. |

### `struct PlayerData` (Elementos em `DAT_0044958c + 0x40 + index*4`)
| Offset | Tipo | Nome Sugerido | Notas |
| :--- | :--- | :--- | :--- |
| `+0x00` | `int*` | `vtable` / `UnitListHead` | Usado em `**(code**)(*ptr + 0x38)` (verifica área). |
| `+0x0E` | `short` | `unitTypeID` | Tipo da unidade/base principal (0=Comando, 0x35=Nuclear, 0x25=Satélite, 0x23=Construtor?). |
| `+0x54` | `short` | `posX` | Coordenada X (tile). |
| `+0x56` | `short` | `posY` | Coordenada Y (tile). |
| `+0x5C` | `short` | `targetX` | Alvo X atual. |
| `+0x5E` | `short` | `targetY` | Alvo Y atual. |
| `+0x48` | `byte` | `flags` | Bit 0: Ocupado/Em movimento? |
| `+0xD8` | `int` | `resource_0` | Recurso primário (Dinheiro/Créditos). 1000 = Cheio? |
| `+0x1FC` | `int` | `resource_1` | Recurso secundário (Energia/Minério). Usado p/ Superarmas. |
| `+0x200` | `int` | `resource_2` | Terceiro recurso. |
| `+0x204` | `int` | `resource_3` | Quarto recurso. |
| `+0x208` | `int` | `resource_4` | Quinto recurso. |
| `+0x20C` | `int` | `resource_5` | Sexto recurso. |
| `+0xA8` | `int[5]` | `buildingCount[5]` | Contagem de prédios por tipo (índice 0-4). Offset `+0xA8 + type*4`. |
| `+0x128` | `int[13]` | `threatMap[13]` | Nível de ameaça/conhecimento por jogador (0-12). 800k=Conhecido, 900k=Forte. |

### `struct AIPlayerContext` (`this` nas funções `__thiscall`)
Tamanho estimado: **0x8C (140 bytes)**.
| Offset | Tipo | Nome Sugerido | Descrição |
| :--- | :--- | :--- | :--- |
| `+0x00` | `int[13]` | `personality` | `param_1[0..12]`. Valores: 1=Agressivo, 2=Defensivo, 3=Equilibrado, 4=Expansão, 5=Oportunista, 6=Patrulha. (Zerados em `FUN_00401000`). |
| `+0x34` | `int[13]` | `playerState` | Estado por jogador alvo (0=Ignorar, 1..6=Personalidade ativa contra ele). |
| `+0x68` | `ushort[13]` | `currentTargetPlayer` | ID do jogador alvo atual (0=nenhum). |
| `+0x84` | `int` | `globalCooldown` | Timer global de ação (decrementado em `FUN_00401200`). |
| `+0x88` | `int` | `padding` | Fim da struct. |

### Globais de Jogo (Endereços Fixos)
| Símbolo | Endereço | Tipo | Descrição |
| :--- | :--- | :--- | :--- |
| `DAT_004491dc` | `0x004491DC` | `uint32` | **LeaderID (Low Word)** + **HumanPlayerID (High Word)**. Jogador "Chefe" / Humano alvo prioritário. |
| `DAT_004491da` | `0x004491DA` | `ushort` | `SecondaryTargetID` / `LastAttackerID`. |
| `DAT_004491e2` | `0x004491E2` | `ushort` | `SpecialTargetID` (Usado em FUN_004010b0 case 0xE). |
| `DAT_004491cc` | `0x004491CC` | `byte[13]` | `playerActiveFlags[13]` (1=Ativo/Vivo, 0=Morto/Inativo). Index 1-12. |
| `DAT_004491cd` | `0x004491CD` | `byte[12]` | Alias para `playerActiveFlags+1` (Acesso relativo em loops). |
| `DAT_004495ac` | `0x004495AC` | `RNGContext*` | Contexto do Gerador de Números Aleatórios. |
| `DAT_00449598` | `0x00449598` | `Pathfinder*` | Interface de Pathfinding (`vtable`: `+0x4`=FindPath, `+0x38`=CheckArea). |
| `DAT_004495c0` | `0x004495C0` | `GameConfig*` | Ponteiro para tabela de dificuldade/config. |
| `DAT_0044958c` | `0x0044958C` | `GameWorld*` | Contexto principal do jogo (`+0x40` = Array `PlayerData*[13]`). |

---

## 3. Análise Detalhada das Funções

### 3.1 `FUN_00401000` - `AI_InitContext`
**Assinatura:** `AIPlayerContext* __fastcall AI_InitContext(AIPlayerContext* ctx)`
**Lógica:** Zera 3 arrays de 13 `int` (0x34 bytes cada = `personality`, `playerState`, `currentTargetPlayer` expandido) e o `globalCooldown`.
**Reimplementação:**
```cpp
void AIPlayerContext::Reset() {
    std::fill_n(personality, 13, 0);
    std::fill_n(playerState, 13, 0);
    std::fill_n(currentTargetPlayer, 13, 0);
    globalCooldown = 0;
}
```

### 3.2 `FUN_00401030` - `AI_SetupPersonalities`
**Assinatura:** `int __fastcall AI_SetupPersonalities(AIPlayerContext* ctx)`
**Lógica:**
1. Chama `FUN_004031e0` (Init interno?).
2. Zera array local `local_18[6]` (contador de personalidades atribuídas? Max 2 por tipo?).
3. Loop `uVar5 = 1 to 12` (Jogadores):
   - Se `uVar5 == HumanPlayerID (DAT_004491dc & 0xFFFF)`: `personality[uVar5] = 0` (Humano não tem IA).
   - Senão: Sorteia `uVar1 = RNG(6)` (0-5) até achar tipo com `count < 2`. Atribui `personality[uVar5] = uVar1 + 1` (1 a 6). Incrementa contador.
   - Sorteia `resourceStart = RNG(5)` (0-4) -> Salva em `playerState[uVar5 - 1]` (Offset `-0xD` = `-13` ints = `playerState`).
**Observação:** Garante distribuição balanceada de 6 personalidades (max 2 cada) para 11 IAs.

### 3.3 `FUN_004010b0` - `AI_UpdateTargetSelection`
**Assinatura:** `void __thiscall AI_UpdateTargetSelection(AIPlayerContext* this, int personalityType)`
**Lógica:** Itera jogadores ativos (1-12) exceto o Humano (`DAT_004491dc`).
- **Case 10 (Agressivo/Leader Hunter):** Se `personality == 5` (Oportunista?), procura o jogador com **menor `threatMap`** (mais fraco/conhecido) que não seja o Líder, Humano ou `SecondaryTarget`. Define como `currentTarget`.
- **Case 0xE (14 - Reset/Comportamento Especial):** Se `personality == 5`, limpa alvo (`0`). Se `currentTarget == SpecialTarget (DAT_004491e2)`, limpa alvo.

### 3.4 `FUN_004011c0` - `AI_SetMutualTarget`
**Assinatura:** `void __thiscall AI_SetMutualTarget(AIPlayerContext* this, ushort p1, ushort p2)`
**Lógica:** Bidirecional. Se `playerState[p1] == 2` (Defensivo/Aliança?), define `currentTarget[p1] = p2`. Vice-versa para `p2`. Usado para pactos/alianças forçadas.

### 3.5 `FUN_00401200` - `AI_MainThinkLoop` (Coração da IA)
**Assinatura:** `uint __fastcall AI_MainThinkLoop(AIPlayerContext* this)`
**Fluxo Principal (Executado periodicamente):**
1. **Cooldown Global:** Decrementa `globalCooldown`.
2. **Ordem Aleatória de Jogadores:** `startIdx = RNG(12)`. Itera 12 jogadores em ordem circular (`uVar7 = (startIdx + i) % 12 + 1`).
3. **Validação:** Pula se inativo, se for Humano, ou se `playerState[uVar7] == 0`.
4. **Pega `PlayerData* base = World->players[uVar7]`.**
5. **Checagem Superarma (Nuclear/Satélite):**
   - Se `unitType == 0x35 (Nuclear)` e `resource_1 > 900.000` -> `FUN_004013d0` (Dispara Nuclear nas coords `posX/Y`).
   - Se `unitType == 0x25 (Satélite)` e `resource_1 > 500.000` -> `FUN_004013d0` (Dispara Satélite).
6. **Lógica Principal (Se `unitType == 0` -> Centro de Comando/Base Principal):**
   - **Pathfinder Check:** `CheckArea(targetX, targetY)`. Se falha (0) ou `flags & 1` (ocupado):
     - Se `commandQueueEmpty` (`base->queue < 1`):
       - **Cadeia de Prioridade (Retorna 1 se executou ação):**
         1. `FUN_00401430` -> **Construir/Expandir** (Procura local vazio p/ prédio tipo `0x17` ou `0x15`).
         2. `FUN_00401570` -> **Produzir Unidades/Prédios de Recurso** (Prioriza: Recurso 0, 1, 2, 3, 4 baseado em thresholds e contagem `buildingCount`).
         3. `FUN_00401680` -> **Ataque Especial / Habilidade 0x14** (Se `resource_0 > 100k` e chance config). Enfileira ataque com skill `0x14`.
         4. `FUN_00401770` -> **Tática Avançada** (Ajuda aliado, Patrulha, Ataque Coordenado, Superarma).
         5. `FUN_00401b90` -> **Seleção Estratégica de Alvo** (Complexo, baseado em personalidade).
         6. `FUN_004026a0` -> (Não mostrado, fallback).
         7. `FUN_004027a0` -> (Não mostrado, fallback).
         8. **Fallback Aleatório:** `RNG(10) + 10` ticks cooldown.
     - Se fila não vazia: Decrementa timer da unidade base.
   - **Pathfinder Sucesso (Área livre):**
     - Move unidade base para alvo (`FindPath` + `ExecuteCommand(0x0A Move)`). Seta cooldown `RNG(10)+10`.
7. Retorna último `uVar3` (ticks até próxima ação?).

### 3.6 `FUN_004013d0` - `AI_TriggerSuperweapon`
**Assinatura:** `void AI_TriggerSuperweapon(uint playerId)`
**Lógica:** Se `unitType == 0x35 (Nuclear)` e `resource_1 > 900k` OU `unitType == 0x25 (Satélite)` e `resource_1 > 500k`. Enfileira comando `0x0A` (ou similar) com coords `posX, posY` da base (alvo em si mesmo? ou alvo guardado?). *Correção:* Passa `param_1` (playerId) e coords `posX/Y` da struct `PlayerData` para `FUN_004238a0`. Provavelmente dispara a superarma **na posição atual da base inimiga alvo** (coords guardadas em `targetX/Y` ou `posX/Y`). O código lê `iVar1 + 0x56` e `+0x54` (Posição Atual).

### 3.7 `FUN_00401430` - `AI_TryBuildExpand`
**Assinatura:** `bool AI_TryBuildExpand(uint playerId)`
**Lógica:**
1. Procura jogador alvo `uVar7` (ordem aleatória) ativo, não si mesmo, e `allyFlag[this][uVar7] != 0` (Offset `+0x1C5` em `PlayerData`?).
2. Define `buildType`: `0x17` (Padrão) ou `0x15` (Se `resource_0 == 0` OU `threatMap[uVar7] < 800k` -> RNG 50% chance).
3. `FUN_004202a0(base, uVar7, &validBuildSkills)` -> Lista skills de construção válidas contra alvo.
4. Procura `buildType` na lista. Se achou:
   - `FUN_004027b0` (Valida/Prepara alvo?).
   - Enfileira comando: `Skill=buildType, Target=uVar7`.
   - Zera `commandQueue` (offset `+0` em `AIPlayerContext`? `local_8`).
   - Retorna `true`.
**Nota:** `local_8` parece ser `this` (AI Context) passado por referência confusa no decompilado.

### 3.8 `FUN_00401570` - `AI_TryProduceEconomy`
**Assinatura:** `bool __thiscall AI_TryProduceEconomy(AIPlayerContext* this, uint playerId)`
**Lógica:** Decide **o que construir** baseado em recursos (`resource_0` a `resource_4` em `+0x1FC..+0x20C`) e contagem de prédios (`buildingCount[0..4]` em `+0xA8`).
- Thresholds: `(buildingCount[i] + 1) * 100.000`.
- Prioridade:
  1. `resource_0` (Idx 0) -> `buildType = 0`.
  2. `resource_1` (Idx 1) -> `buildType = 1`.
  3. `resource_2` (Idx 2) -> `buildType = 2` (Limite fixo 200k).
  4. `resource_3` (Idx 3) -> `buildType = 3` (Limite fixo 200k).
  5. `resource_4` (Idx 4) -> `buildType = 4`.
- Chama `FUN_00402880(this, playerId, buildType)` (Executa construção interna).
- Retorna `true` se construiu, `false` se nenhum recurso precisava/permitia.

### 3.9 `FUN_00401680` - `AI_TrySpecialAttack`
**Assinatura:** `bool __thiscall AI_TrySpecialAttack(AIPlayerContext* this, uint playerId)`
**Lógica:**
- Se `base->resource_0 (offset 0x1F0) > 100.000` (Dinheiro alto).
- Chance baseada em `GameConfig->retreatChanceThreshold (0xE10)` vs `RNG(1000)`.
- Verifica se alvo atual (`currentTarget[playerId]`) tem skill `0x14` disponível (`FUN_004202a0`).
- Se sim: Enfileira `Skill=0x14, Target=currentTarget`. Seta cooldown `RNG(5)+5`. Retorna `true`.

### 3.10 `FUN_00401770` - `AI_TacticalManeuvers`
**Assinatura:** `bool __thiscall AI_TacticalManeuvers(AIPlayerContext* this, uint playerId)`
**Lógica Complexa (Switch `playerState[playerId]`):**
- **Case 2 (Defensivo/Ajuda Aliado):**
  - Timer `GameConfig->allyHelpInterval (0xE18)` + Chance `0xE1C`.
  - Procura aliado (`playerState[ally] < 750k` = fraco) **exceto** Líder/Humano.
  - Lado A (Player < 7): Procura aliado Lado B (> 6) forte (`threat > 800k`).
  - Lado B (Player > 6): Procura aliado Lado A (< 7) forte.
  - Se achou: `currentTarget = ally`. Enfileira `Skill=0x10` (Reparar/Ajudar?) ou `0x11/0x12`.
- **Case 6 (Patrulha):**
  - Timers `0xE20`, `0xE24`. Seta `currentTarget` para jogador aleatório (1-12) sequencial.
- **Comum (Ataque/Superarma):**
  - Calcula `threatLevel = FUN_00402620(playerId)` (Inimigos próximos).
  - Delay = `GameConfig->attackDelayHighThreat (0xE2C)` se `threat >= 5` else `LowThreat (0xE30)`.
  - Se Timer `Delay` expirou:
    - Tenta **Superarma** (Timer `0xE34`, Chance `0xE38`, condição: `SecondaryTarget` ativo ou `playerId == SecondaryTarget`).
      - Procura alvo mais forte (`threatMap > 800k` e `< 900k`) no lado oposto.
      - Skill `0x11` (Nuclear?) ou `0x21` (Satélite? `0x33` param).
    - Senão **Ataque Padrão**:
      - Procura alvo válido (`FUN_004202a0` com alvo selecionado acima ou `SecondaryTarget`).
      - Skills: `0x11` (Atacar), `0x12` (Atacar Forte), `0x17` (Raid?), `0x13` (Invasão?), `0x15` (Harass?), `0xB` (Move), `0xD` (Patrol), `0xF` (Guard), `0x10` (Repair), `0x16` (Build).
      - Lógica específica p/ `playerState`:
        - State 6 (Patrol): Skills `0xB, 0xD, 0xF, 0x10, 0x16, 0x17`.
        - State 5 (Oportunista): Skill `0x13` (Invasão) se alvo != `currentTarget` e alvo fraco (`< 500k`).
        - State 2 (Defensivo): Skill `0x15` (Contra-ataque) se alvo == `SecondaryTarget` (quem atacou).
        - Default: Skills `0x11, 0x12` (Ataque direto).

### 3.11 `FUN_00401b90` - `AI_StrategicTargetSelection` (O "Cérebro" Estratégico)
**Assinatura:** `bool __thiscall AI_StrategicTargetSelection(AIPlayerContext* this, uint playerId)`
**Lógica:** Executada se timers estratégicos (`GameConfig->strategicThinkInterval 0xE14`) permitirem.
Constrói lista de candidatos `DAT_00448200` (max 12) ordenados por **Ameaça (`threatMap` offset `+0x128`)**.
**Por Personalidade (`playerState`):**

| State | Nome | Lógica de Seleção de Alvos (Ordem de Prioridade na Lista) |
| :--- | :--- | :--- |
| **1** | **Agressivo Direto** | 1. `threat < 750k` (Fraco) -> Menor ameaça primeiro.<br>2. `750k <= threat < 900k` (Médio/Forte) -> Maior ameaça primeiro. |
| **2** | **Defensivo / Oportunista** | **Lado A (<7):** 1. Fraco (`<750k`) Lado B. 2. Forte (`>800k`) Lado B. 3. Fraco (`<400k`) Lado A.<br>**Lado B (>6):** Espelhado. |
| **3** | **Equilibrado / Em Massa** | Todos ativos (exceto si) -> Ordena por ameaça. Pega **Top 1/3** com `threat < 750k`. Se sobrar espaço, preenche com `threat < 400k`. Prioriza `local_20` (último forte visto). |
| **4** | **Expansão / Econômico** | **Lado A:** 1. Fraco (`<750k`) Lado A. 2. Fraco (`<400k`) Lado B.<br>**Lado B:** Espelhado. |
| **5** | **Caçador de Líder (Anti-Humano)** | 1. `SecondaryTarget (DAT_004491da)` se válido e fraco (`<750k`).<br>2. Qualquer outro fraco (`<750k`) exceto Líder, `SecondaryTarget`, `currentTarget`. |
| **6** | **Patrulha / Contenção** | 1. `currentTarget` se `threat > 100k` e `base->resource_0 == 1000`.<br>2. Qualquer fraco (`<500k`) exceto `currentTarget`. |

**Validação Final do Alvo Escolhido (`local_24`):**
Itera candidatos. Para cada, pega `PlayerData* targetBase`. Checa `unitType` (0=Comando, 10, 0x23=Construtor?, 0x22, 0x20).
Chama `FUN_004202a0(thisBase, targetId, &validSkills)`.
Itera `validSkills` contra **Whitelist por Personalidade/Contexto**:
- **Comuns:** `0xC` (Move?), `0xF` (Patrol?), `0x10` (Repair?), `0x16` (Build?) -> Requer `buildingCount[skillIdx] == 1000` (Prédio pronto) **EM AMBOS** (Atacante e Alvo). *(Inferência: Verifica se ambos têm a tech/building necessária)*.
- **State 6 + Alvo == currentTarget:** `0x17` (Assault?).
- **State 5 + Skill 0x13 (Invasão):** Alvo == `SecondaryTarget`, `SecondaryTarget != currentTarget`, `targetThreat < 500k`.
- **State 2 + Skill 0x15 (Counter):** Alvo == `SecondaryTarget` (Quem me bateu).
- **Skill 0x11/0x12 (Attack/Raid):** Alvo == `local_20` (Alvo prioritário forte).

Se skill válida achada:
- `FUN_004027b0` (Finaliza path/alvo).
- `FUN_004238a0` (Enfileira comando).
- Seta Cooldown `RNG(5)+5`.
- **Bônus:** Se alvo == **Líder (DAT_004491dc)**, adiciona `GameConfig->attackLeaderBonusTime (0xE28)` ao `globalCooldown`.
- Retorna `true`.

### 3.12 `FUN_00402620` - `AI_CountNearbyEnemies`
**Assinatura:** `int AI_CountNearbyEnemies(uint playerId)`
**Lógica:** Conta quantos jogadores **ativos** (`DAT_004491cc`) têm base (`unitType` qualquer) a **distância Chebyshev < 7 tiles** (max(dx, dy) < 7) da base do `playerId`.
Usado para medir "Pressão Local" (Ajusta delay de ataque em `FUN_00401770`).

---

## 4. Mapeamento de Skills/Comandos (Inferido de `FUN_004238a0` args)

| Skill ID (Hex) | Nome Sugerido | Contexto de Uso |
| :--- | :--- | :--- |
| `0x0A` | `CMD_MOVE` / `CMD_ATTACK_MOVE` | Movimento básico, disparo superarma (coords), fallback. |
| `0x0B` | `CMD_MOVE_SIMPLE` | State 6 (Patrulha). |
| `0x0C` | `CMD_BUILD_PREP` | Whitelist comum (Requer Building 1000). |
| `0x0D` | `CMD_SELL` / `CMD_SPECIAL` | Whitelist State 6/5. |
| `0x0F` | `CMD_PATROL` | Whitelist comum / State 6. |
| `0x10` | `CMD_REPAIR` / `CMD_ASSIST` | Ajudar aliado (State 2), Whitelist comum. |
| `0x11` | `CMD_ATTACK` | Ataque padrão, Superarma Nuclear (State 3/6). |
| `0x12` | `CMD_RAID` / `CMD_ATTACK_STRONG` | Ataque forte, Superarma Satélite (State 3/6 param 0x33). |
| `0x13` | `CMD_INVADE` / `CMD_DROP` | State 5 (Oportunista) contra alvo fraco. |
| `0x14` | `CMD_SPECIAL_ABILITY` | `FUN_00401680` (Habilidade única base rica). |
| `0x15` | `CMD_COUNTER_ATTACK` | State 2 (Defensivo) contra `SecondaryTarget`. |
| `0x16` | `CMD_BUILD_BASE` | Whitelist comum (Construtor). |
| `0x17` | `CMD_EXPAND` / `CMD_BUILD_OUTPOST` | `FUN_00401430` (Expandir), State 6. |
| `0x21` | `CMD_SUPERWEAPON_SAT` | Superarma Satélite explícita (State 3/6 fallback). |
| `0x22` | `CMD_NUKE_LAUNCH` | Tipo unidade 0x22 (Silos?). |
| `0x23` | `CMD_CONSTRUCTOR_ACTION` | Tipo unidade 0x23 (Construtor Móvel?). |
| `0x33` | `PARAM_SAT_TARGET` | Parâmetro extra para Skill `0x12` (Satélite). |

---

## 5. Plano de Reimplementação em `src/`

### 5.1 Estrutura de Diretórios Sugerida
```text
src/
├── core/
│   ├── GameContext.h/.cpp       // Wraps DAT_0044958c, PlayerData array, RNG, Pathfinder
│   ├── Config.h/.cpp            // Wraps DAT_004495c0 (Difficulty settings)
│   ├── Globals.h                // DAT_004491dc, DAT_004491da, DAT_004491cc (Active players)
│   └── Commands.h               // Enum GameCommand (0x0A..0x33), CommandQueue
├── ai/
│   ├── AIPlayerContext.h/.cpp   // Struct + Reset(), Update()
│   ├── AIPersonality.h          // Enum PersonalityType { Aggro=1, Def=2, Bal=3, Exp=4, Opp=5, Pat=6 }
│   ├── AIThinker.h/.cpp         // MainThinkLoop (FUN_00401200)
│   ├── modules/
│   │   ├── BuildModule.cpp      // FUN_00401430, FUN_00401570, FUN_00402880
│   │   ├── CombatModule.cpp     // FUN_00401680, FUN_00401770, FUN_00402620
│   │   ├── StrategicModule.cpp  // FUN_00401b90 (Target Selection)
│   │   ├── SuperweaponModule.cpp// FUN_004013d0
│   │   └── DiplomaticModule.cpp // FUN_004010b0, FUN_004011c0
│   └── AIManager.cpp            // Loop global, chama Thinker para cada IA ativa
├── game/
│   ├── PlayerData.h/.cpp        // Struct PlayerData (Offsets mapeados)
│   ├── Unit.h/.cpp              // Tipos 0, 0x22, 0x23, 0x25, 0x35
│   └── Pathfinder.h             // Interface FUN_004202a0, FUN_004378e0 (RNG)
└── main.cpp
```

### 5.2 Classes Principais (C++17)

#### `PlayerData` (Mapeamento Direto Memória -> Struct)
```cpp
// src/game/PlayerData.h
#pragma once
#include <cstdint>

struct PlayerData {
    // 0x00
    uintptr_t vtable;             // 0x00
    // ... gaps ...
    int16_t unitType;             // 0x0E
    // ... gaps ...
    int16_t posX;                 // 0x54
    int16_t posY;                 // 0x56
    int16_t targetX;              // 0x5C
    int16_t targetY;              // 0x5E
    uint8_t flags;                // 0x48 (Bit 0: Busy)
    // ... gaps ...
    int32_t resource_0;           // 0x1F0 (Money)
    int32_t resource_1;           // 0x1FC (Energy/Uranium - Superweapon)
    int32_t resource_2;           // 0x200
    int32_t resource_3;           // 0x204
    int32_t resource_4;           // 0x208
    int32_t resource_5;           // 0x20C
    int32_t buildingCount[5];     // 0xA8 .. 0xBC
    int32_t threatMap[13];        // 0x128 .. 0x15C (Index 1-12)
    // Ally/Relation flags? Offset 0x1C5 (byte) -> bool isAlly[13]
    
    bool IsActive() const { return g_GameGlobals.activePlayers[id] != 0; }
    bool IsCommandCenter() const { return unitType == 0; }
    bool IsNuclearSilo() const { return unitType == 0x35; }
    bool IsSatelliteUplink() const { return unitType == 0x25; }
    bool CanBuild(int buildingIdx) const { return buildingCount[buildingIdx] >= 1000; } // (Inferência: 1000 = Ready)
};
```

#### `AIPlayerContext` (Estado da IA)
```cpp
// src/ai/AIPlayerContext.h
#pragma once
#include <array>
#include <cstdint>
#include "../core/Globals.h"

enum class Personality : uint8_t { None=0, Aggressive=1, Defensive=2, Balanced=3, Expansionist=4, Opportunist=5, Patrol=6 };
enum class PlayerState : uint8_t { Inactive=0, Aggressive=1, Defensive=2, Balanced=3, Expansion=4, Opportunist=5, Patrol=6 };

class AIPlayerContext {
public:
    // Offsets match decompilation exactly
    std::array<Personality, 13> personalities{};   // +0x00
    std::array<PlayerState, 13> states{};          // +0x34
    std::array<uint16_t, 13> currentTargets{};     // +0x68
    int32_t globalCooldown = 0;                    // +0x84

    void Reset() { personalities.fill(Personality::None); states.fill(PlayerState::Inactive); currentTargets.fill(0); globalCooldown = 0; }
    
    // Helpers
    Personality GetPersonality(uint8_t playerId) const { return personalities[playerId]; }
    void SetPersonality(uint8_t playerId, Personality p) { personalities[playerId] = p; }
    // ...
};
```

#### `AIThinker` (Orquestrador)
```cpp
// src/ai/AIThinker.h
#pragma once
#include "AIPlayerContext.h"
#include "../game/PlayerData.h"
#include "../core/GameContext.h"

class AIThinker {
    AIPlayerContext& ctx;
    GameContext& game;
    Config& cfg;

public:
    AIThinker(AIPlayerContext& c, GameContext& g, Config& cf) : ctx(c), game(g), cfg(cf) {}

    // FUN_00401200
    uint32_t MainThinkLoop() {
        if (ctx.globalCooldown > 0) ctx.globalCooldown--;
        
        uint32_t startIdx = game.rng.Next(12); // 0-11 -> Player 1-12
        uint32_t lastWait = 10;

        for (int i = 0; i < 12; ++i) {
            uint8_t pid = (startIdx + i) % 12 + 1; // 1-12
            if (pid == game.globals.humanPlayerId) continue;
            if (!game.players[pid].IsActive()) continue;
            if (ctx.states[pid] == PlayerState::Inactive) continue;

            PlayerData& base = game.players[pid];
            uint32_t waitTime = ProcessPlayerTurn(pid, base);
            if (waitTime > 0) lastWait = waitTime;
        }
        return lastWait;
    }

private:
    uint32_t ProcessPlayerTurn(uint8_t pid, PlayerData& base) {
        // 1. Superweapons (Nuclear/Satellite)
        if (base.IsNuclearSilo() && base.resource_1 > 900000) { SuperweaponModule::TriggerNuclear(pid, base); return 0; }
        if (base.IsSatelliteUplink() && base.resource_1 > 500000) { SuperweaponModule::TriggerSatellite(pid, base); return 0; }

        // 2. Only Command Centers run full economy/strategy
        if (!base.IsCommandCenter()) return 0;

        // 3. Pathfinder Check / Move Command
        if (base.flags & 1 || !game.pathfinder.CheckArea(base.targetX, base.targetY)) {
            if (base.commandQueueEmpty) {
                // Priority Chain
                if (BuildModule::TryExpand(ctx, pid, base, game, cfg)) return 0;
                if (EconomyModule::TryProduce(ctx, pid, base, game)) return 0;
                if (CombatModule::TrySpecialAttack(ctx, pid, base, game, cfg)) return 0;
                if (CombatModule::TryTacticalManeuver(ctx, pid, base, game, cfg)) return 0;
                if (StrategicModule::SelectTarget(ctx, pid, base, game, cfg)) return 0;
                // Fallbacks 26a0, 27a0 missing -> Random Wait
                return game.rng.Next(10) + 10;
            } else {
                base.commandQueueTimer--; // Simplified
            }
        } else {
            // Area clear -> Move/Attack Move
            game.pathfinder.FindPath(0, base.targetX, base.targetY); // Simplified
            game.commandQueue.Issue(pid, GameCommand::Move, base.targetX, base.targetY);
            return game.rng.Next(10) + 10;
        }
        return 0;
    }
};
```

#### Módulos Especializados (Exemplos)

**`BuildModule.cpp` (FUN_00401430, FUN_00401570)**
```cpp
// FUN_00401430
bool BuildModule::TryExpand(AIPlayerContext& ctx, uint8_t pid, PlayerData& base, GameContext& game, Config& cfg) {
    // Find valid ally target (offset 0x1C5 check)
    uint8_t targetPid = FindValidAllyTarget(pid, base, game); 
    if (!targetPid) return false;

    GameCommand skill = (base.resource_0 == 0 || base.threatMap[targetPid] < 800000) && game.rng.Next(100) < 50 
                        ? GameCommand::BuildOutpost_15 : GameCommand::Expand_17;

    if (game.pathfinder.HasValidSkill(base, targetPid, skill)) {
        if (CombatModule::ValidateTarget(ctx, pid, targetPid, skill)) {
            game.commandQueue.Issue(pid, skill, targetPid);
            base.commandQueueTimer = 0; // Clear queue flag
            return true;
        }
    }
    return false;
}

// FUN_00401570
bool EconomyModule::TryProduce(AIPlayerContext& ctx, uint8_t pid, PlayerData& base, GameContext& game) {
    // Priority: Res0(Idx0), Res1(Idx1), Res2(Idx2<200k), Res3(Idx3<200k), Res4(Idx4)
    // Threshold: (buildingCount[i] + 1) * 100000
    struct ResourceNeed { int idx; int32_t threshold; int32_t current; };
    ResourceNeed needs[] = {
        {0, (base.buildingCount[0]+1)*100000, base.resource_0},
        {1, (base.buildingCount[1]+1)*100000, base.resource_1},
        {2, 200000, base.resource_2},
        {3, 200000, base.resource_3},
        {4, (base.buildingCount[4]+1)*100000, base.resource_4}
    };

    for (auto& n : needs) {
        if (n.current < n.threshold) {
            return InternalBuild(ctx, pid, n.idx); // Calls FUN_00402880
        }
    }
    return false;
}
```

**`StrategicModule.cpp` (FUN_00401b90 - O mais complexo)**
```cpp
// Implementa a lógica de Switch(State) para montar vetor 'candidates' ordenado por threatMap
// Depois itera candidates validando Skills via Pathfinder::GetValidSkills(attacker, target)
// Aplica Whitelist por State (Tabela Seção 4)
// Se achar: IssueCommand, SetCooldown, BonusSeLeader.
bool StrategicModule::SelectTarget(AIPlayerContext& ctx, uint8_t pid, PlayerData& base, GameContext& game, Config& cfg) {
    if (game.rng.Next(1000) >= cfg.strategicThinkInterval) return false; // Timer check simplified

    std::vector<uint8_t> candidates;
    BuildCandidateList(ctx, pid, base, game, candidates); // Switch(State) logic here

    for (uint8_t targetPid : candidates) {
        PlayerData& targetBase = game.players[targetPid];
        // Check Unit Type validity (0, 10, 0x23, 0x22, 0x20)
        if (!IsValidTargetType(targetBase.unitType)) continue;

        auto validSkills = game.pathfinder.GetValidSkills(base, targetPid);
        for (auto skill : validSkills) {
            if (IsSkillAllowedForState(ctx.states[pid], skill, targetPid, ctx, base, targetBase, game)) {
                if (CombatModule::ValidateTarget(ctx, pid, targetPid, skill)) {
                    game.commandQueue.Issue(pid, skill, targetPid, GetSkillParam(skill, targetPid));
                    ctx.globalCooldown = game.rng.Next(5) + 5;
                    if (targetPid == game.globals.leaderPlayerId) 
                        ctx.globalCooldown += cfg.attackLeaderBonusTime;
                    return true;
                }
            }
        }
    }
    return false;
}
```

**`CombatModule.cpp` (FUN_00401770, FUN_00402620)**
```cpp
// FUN_00402620
int CombatModule::CountNearbyEnemies(uint8_t pid, GameContext& game) {
    int count = 0;
    PlayerData& me = game.players[pid];
    for (int i = 1; i <= 12; ++i) {
        if (i == pid) continue;
        if (!game.globals.activePlayers[i]) continue;
        PlayerData& other = game.players[i];
        int dx = abs(me.posX - other.posX);
        int dy = abs(me.posY - other.posY);
        if (dx < 7 && dy < 7) count++; // Chebyshev < 7
    }
    return count;
}

// FUN_00401770 (Parte Tática)
bool CombatModule::TryTacticalManeuver(AIPlayerContext& ctx, uint8_t pid, PlayerData& base, GameContext& game, Config& cfg) {
    PlayerState state = ctx.states[pid];
    // ... Timers checks (cfg.allyHelpInterval, cfg.patrolInterval) ...
    
    // Common Attack Logic
    int threat = CountNearbyEnemies(pid, game);
    int delay = (threat >= 5) ? cfg.attackDelayHighThreat : cfg.attackDelayLowThreat;
    if (game.rng.Next(1000) >= delay) return false; // Timer not ready

    // Superweapon Check
    if (game.rng.Next(1000) < cfg.superweaponChance && (ctx.currentTargets[pid] == game.globals.secondaryTargetId || pid == game.globals.secondaryTargetId)) {
        // Find strongest target on opposite side...
        // Issue Nuke (0x11) or Sat (0x21/0x33)
    }

    // Standard Attack
    uint8_t target = SelectAttackTarget(ctx, pid, base, game); // Logic from 00401770/0040